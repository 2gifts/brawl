#pragma once

#include <havok/hkPackfile.h>

// Multi-valued pointer map: every key maps to a chain of values threaded through an array.
template <typename Value>
struct hkPointerMultiMap {
    struct Entry {
        Value m_value;  // 0x00
        int m_next;     // 0x04
    };

    hkArray<Entry> m_elements;                       // 0x00
    hkPointerMap<void*, int> m_indexMap;             // 0x0C
    int m_freeList;                                  // 0x18

    hkPointerMultiMap() : m_freeList(-1) {}

    int getFirstIndex(void* key) const;
    void insert(void* key, const Value& value);
    int removeByIndex(void* key, int index);
    int getFreeIndex();
};

// Tracks pointers into a loaded packfile while its objects are replaced during versioning.
struct hkPackfileObjectUpdateTracker : hkObjectUpdateTracker {
    hkPackfileData* m_packfileData;                        // 0x08
    hkPointerMultiMap<void**> m_pointers;                  // 0x0C
    hkPointerMap<void*, const char*> m_finishObjects;      // 0x28
    void* m_topLevelObject;                                // 0x34
    const char* m_topLevelClassName;                       // 0x38

    HK_DECLARE_REF_ALLOCATOR(0x13)

    hkPackfileObjectUpdateTracker(hkPackfileData* data) : m_packfileData(data) {
        m_packfileData->addReference();
        m_topLevelObject = 0;
        m_topLevelClassName = 0;
    }
    virtual ~hkPackfileObjectUpdateTracker();
    virtual void addAllocation(void* p);
    virtual void addChunk(void* p, int nbytes, int cl);
    virtual void objectPointedBy(void* newObject, void* fromWhere);
    virtual void replaceObject(void* oldObject, void* newObject, const hkClass* newClass);
    virtual void addFinish(void* newObject, const char* className);
    virtual hkResult removeFinish(void* oldObject);
};
