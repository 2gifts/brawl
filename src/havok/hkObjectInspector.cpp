#include <havok/hkObjectInspector.h>
#include <havok/hkError.h>
#include <havok/hkIostream.h>

struct ArrayHeader {
    void* m_data;
    int m_size;
};
struct HomogeneousArrayHeader {
    const hkClass* m_class;
    void* m_data;
    int m_size;
};

// The pointers of an array of pointers to one class.
// HYPOTHESIS: the parameter order (data, count, class, out) of the three add helpers.
static inline void addPointers(const void* data, int n, const hkClass* klass, hkArray<hkObjectInspector::Pointer>& pointersOut) {
    int oldSize = pointersOut.getSize();
    pointersOut.setSize(oldSize + n);
    hkObjectInspector::Pointer* p = pointersOut.begin() + oldSize;
    int size = sizeof(void*);
    for (int k = 0; k < n; k++) {
        p[k].m_address = (void**)((const char*)data + k * size);
        p[k].m_class = klass;
    }
}

// The pointers of an array of variants (each names its own class).
struct Variant {
    void* m_object;
    const hkClass* m_class;
};
static inline void addVariants(const void* data, int n, hkArray<hkObjectInspector::Pointer>& pointersOut) {
    int oldSize = pointersOut.getSize();
    pointersOut.setSize(oldSize + n);
    hkObjectInspector::Pointer* p = pointersOut.begin() + oldSize;
    const Variant* v = (const Variant*)data;
    for (int k = 0; k < n; k++) {
        p[k].m_address = (void**)&v[k];
        p[k].m_class = v[k].m_class;
    }
}

// The pointers inside an array of structs.
static inline hkResult addStructPointers(const void* data, int n, const hkClass& klass, hkArray<hkObjectInspector::Pointer>& pointersOut) {
    int size = klass.getObjectSize();
    for (int k = 0; k < n; k++) {
        if (hkObjectInspector::getPointers((const char*)data + k * size, klass, pointersOut) == HK_FAILURE) {
            return HK_FAILURE;
        }
    }
    return HK_SUCCESS;
}

// HYPOTHESIS: the PC SDK library has a helper of this name; 0 (not an array) counts as one element.
static inline int calcCArraySize(const hkClassMember& member) {
    return member.getCstyleArraySize() ? member.getCstyleArraySize() : 1;
}

// HYPOTHESIS: the PC SDK library has this split: getPointers only forwards to a scan function of the unit.
static inline hkResult scanBody(const void* object, const hkClass& klass, hkArray<hkObjectInspector::Pointer>& pointersOut) {
    for (int i = 0; i < klass.getNumMembers(); i++) {
        const hkClassMember& member = klass.getMember(i);
        const char* base = (const char*)object + member.m_offset;
        switch (member.m_type) {
        case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10:
        case 11: case 12: case 13: case 14: case 15: case 16: case 17: case 18: case 19:
        case 21: case 24: case 29:
            break;
        case hkClassMember::TYPE_POINTER:
            if ((int)member.m_subtype == hkClassMember::TYPE_STRUCT) {
                addPointers((void**)base, calcCArraySize(member),
                            member.getStructClass(), pointersOut);
            }
            break;
        case hkClassMember::TYPE_ARRAY:
        case hkClassMember::TYPE_INPLACEARRAY:
        case hkClassMember::TYPE_SIMPLEARRAY: {
            int sub = member.getArrayType();
            ArrayHeader* array = (ArrayHeader*)base;
            if (array->m_data != 0) {
                if (sub == hkClassMember::TYPE_POINTER) {
                    addPointers((void**)array->m_data, array->m_size, member.getStructClass(), pointersOut);
                } else if (sub == hkClassMember::TYPE_STRUCT) {
                    if (addStructPointers(array->m_data, array->m_size, *member.getStructClass(), pointersOut) == HK_FAILURE) {
                        return HK_FAILURE;
                    }
                } else if (sub == hkClassMember::TYPE_VARIANT) {
                    addVariants((Variant*)array->m_data, array->m_size, pointersOut);
                }
            }
            break;
        }
        case hkClassMember::TYPE_HOMOGENEOUSARRAY: {
            HomogeneousArrayHeader* array = (HomogeneousArrayHeader*)base;
            if (array->m_data != 0 && array->m_class != 0) {
                if (addStructPointers(array->m_data, array->m_size, *array->m_class, pointersOut) == HK_FAILURE) {
                    return HK_FAILURE;
                }
            }
            break;
        }
        case hkClassMember::TYPE_STRUCT: {
            if (addStructPointers(base, calcCArraySize(member),
                                  *member.getStructClass(), pointersOut) == HK_FAILURE) {
                return HK_FAILURE;
            }
            break;
        }
        case hkClassMember::TYPE_VARIANT: {
            addVariants((Variant*)base, calcCArraySize(member), pointersOut);
            break;
        }
        default: {
            char buf[0x200];
            hkOstream os(buf, sizeof(buf), hkBool(true));
            os << "Unknown class member found during write of data.";
            hkError::s_instance->message(3, 0x641E3E03, buf, "hkObjectInspector.cpp", 0xFC);
            return HK_FAILURE;
        }
        }
    }
    return HK_SUCCESS;
}

hkResult hkObjectInspector::getPointers(const void* object, const hkClass& klass, hkArray<Pointer>& pointersOut) {
    return scanBody(object, klass, pointersOut);
}

hkResult hkObjectInspector::walkPointers(void* object, const hkClass& klass, Listener& listener) {
    hkArray<Pointer> pointers;
    if (getPointers(object, klass, pointers) == HK_SUCCESS && listener.objectCallback(object, klass, pointers) == HK_SUCCESS) {
        for (int i = 0; i < pointers.getSize(); i++) {
            if (*pointers[i].m_address != 0 && walkPointers(*pointers[i].m_address, *pointers[i].m_class, listener) == HK_FAILURE) {
                return HK_FAILURE;
            }
        }
        return HK_SUCCESS;
    }
    return HK_FAILURE;
}
