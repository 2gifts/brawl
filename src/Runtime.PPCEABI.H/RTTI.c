#pragma cplusplus on
#pragma exceptions on
#pragma RTTI on // BYTES: the original vtables of bad_cast/bad_typeid carry type_info pointers (RTTI off in cflags_base)

#include <types.h>

namespace std {
class exception {
public:
    exception() {}
    exception(const exception&) {}
    exception& operator=(const exception&) { return *this; }
    virtual ~exception() {}
    virtual const char* what() const;
};

class bad_cast : public exception {
public:
    bad_cast() {}
    bad_cast(const bad_cast&) {}
    bad_cast& operator=(const bad_cast&) { return *this; }
    virtual ~bad_cast() {}
    virtual const char* what() const { return "bad_cast"; }
};

class bad_typeid : public exception {
public:
    bad_typeid() {}
    bad_typeid(const bad_typeid&) {}
    bad_typeid& operator=(const bad_typeid&) { return *this; }
    virtual ~bad_typeid() {}
    virtual const char* what() const { return "bad_typeid"; }
};
}

typedef struct type_info_base_list {
    struct type_info_struct* basetype;
    long offset;
} type_info_base_list;

typedef struct type_info_ambighead {
    void* basetype;
    long offset;
    long bases;
} type_info_ambighead;

typedef struct type_info_struct {
    char* tname;
    type_info_base_list* baselist;
} type_info_struct;

typedef struct RTTIVTableHeader {
    type_info_struct* type_info_ptr;
    long full_offset;
} RTTIVTableHeader;

static type_info_struct unknown_type = { "???" };

static inline int strequal(const char* a, const char* b) {
    while (*a == *b) {
        if (*a == 0) {
            return 0;
        }
        a++;
        b++;
    }
    return *(unsigned char*)a - *(unsigned char*)b;
}

extern "C" void* __get_typeid(void* ptr, long offset) {
    if (ptr == 0) {
        throw std::bad_typeid();
    }
    if ((ptr = (*(RTTIVTableHeader**)((char*)ptr + offset))->type_info_ptr) == 0) {
        return &unknown_type;
    }
    return ptr;
}

extern "C" void* __dynamic_cast(void* objptr, long offset, type_info_struct* typeinfo, type_info_struct* subtypeinfo, short isref) {
    RTTIVTableHeader* vthead;
    type_info_base_list* list;
    long curoffset;
    void* completeclass;
    int i, n;

    if (objptr == 0) {
        return 0;
    }

    vthead = *(RTTIVTableHeader**)((char*)objptr + offset);

    if (vthead->type_info_ptr != 0) {
        completeclass = (char*)objptr + vthead->full_offset;

        if (typeinfo == 0 || strequal(vthead->type_info_ptr->tname, typeinfo->tname) == 0) {
            return completeclass;
        }

        if ((list = vthead->type_info_ptr->baselist) != 0) {
            for (; list->basetype; list++) {
                if (list->offset & 0x80000000) {
                    curoffset = list->offset & 0x7FFFFFFF;
                    n = ((type_info_ambighead*)list)->bases;
                    if (vthead->full_offset + curoffset == 0 && strequal(list->basetype->tname, typeinfo->tname) == 0) {
                        list = (type_info_base_list*)((type_info_ambighead*)list + 1);
                        for (i = 0; i < n; i++, list++) {
                            if (vthead->full_offset + list->offset == 0 && strequal(list->basetype->tname, subtypeinfo->tname) == 0) {
                                return (char*)completeclass + list->offset;
                            }
                        }
                        break;
                    } else {
                        list = (type_info_base_list*)((type_info_ambighead*)list + 1);
                        list += n - 1;
                    }
                } else {
                    if (strequal(list->basetype->tname, typeinfo->tname) == 0) {
                        return (char*)completeclass + list->offset;
                    }
                }
            }
        }
    }

    if (isref) {
        throw std::bad_cast();
    }
    return 0;
}
