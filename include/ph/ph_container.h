#pragma once

#include <havok/hkArray.h>
#include <havok/hkBase.h>
#include <havok/hkMemory.h>
#include <havok/hkStream.h>

// Array header used by phContainer and phActor: data pointer, element count, capacity with a flag in bit 31.
struct phContainerArray {
    ~phContainerArray();
    // Copies other's pointers (hkArray::operator= on four-byte elements): grows the storage when it is too small.
    void copy(const hkArrayBase& other) {
        if ((int)(m_capacityAndFlags & hkArrayBase::CAPACITY_MASK) < other.m_size) {
            if (mustDeallocate()) {
                hkThreadMemory::s_instance->deallocateChunk(m_data, (m_capacityAndFlags & hkArrayBase::CAPACITY_MASK) * 4, 0x15);
            }
            m_data = hkThreadMemory::s_instance->allocateChunk(other.m_size * 4, 0x15);
            m_capacityAndFlags = other.m_size | (m_capacityAndFlags & hkArrayBase::FORCE_SIGN_FLAG);
        }
        m_size = other.m_size;
        hkArray_copy<void*>((void**)m_data, (void* const*)other.m_data, m_size);
    }
    // HYPOTHESIS: ownership accessor follows hkArray::mustDeallocate.
    bool mustDeallocate() const {
        return (m_capacityAndFlags & 0x80000000) == 0;
    }
    void* m_data;             // 0x00
    int m_size;               // 0x04
    u32 m_capacityAndFlags;   // 0x08 HYPOTHESIS: bit 31 = data not owned (constructor stores 0x80000000)
};

struct hkPhysicsSystem;

// The Havok objects applyData looks up in a loaded packfile, as far as it reads them.
// HYPOTHESIS: Havok's hkPhysicsData (vptr, size/refcount, world cinfo, then the systems array at 0x0C).
struct phPhysicsData : hkReferencedObject {
    void* m_worldCinfo;              // 0x08
    hkArray<hkPhysicsSystem*> m_systems; // 0x0C
};
// HYPOTHESIS: Havok's hkAnimationContainer, whose first member is the skeleton array.
struct phAnimationContainer {
    void** m_skeletons;              // 0x00 data of the skeleton array
};

// Physics container (plain struct, no vptr): the objects of one loaded Havok packfile.
struct phContainer {
    phContainer();
    ~phContainer();
    // Loads the packfile in memory at data and keeps its physics systems, skeleton, mappers and ragdoll.
    void applyData(const void* data);
    void relAll();    // HYPOTHESIS: signature not recovered yet

    phPhysicsData* m_physicsData;     // 0x00
    hkReferencedObject* unk4;         // 0x04 the packfile data (holds a reference)
    phContainerArray m_arrayA;   // 0x08 the systems of the physics data
    phContainerArray m_arrayB;   // 0x14 the rigid bodies of the last system
    phContainerArray m_arrayC;   // 0x20 the constraints of the last system
    phAnimationContainer* m_animationContainer; // 0x2C
    void* m_skeleton;            // 0x30 first skeleton of the animation container
    void* m_skeletonMapper;      // 0x34 first skeleton mapper
    void* m_skeletonMapper2;     // 0x38 second skeleton mapper
    void* m_ragdollInstance;     // 0x3C
};

// Stream reader over an in-memory buffer (the target's hkStreamReader subclass).
// Virtual slots and the destructor's size-based deallocation (class 0x18) come from the base and macro.
struct phStreamReader : hkStreamReader {
    phStreamReader(const void* buffer) {
        unkC = 0;
        m_pos = 0;
        m_buffer = (u8*)buffer;
    }
    virtual ~phStreamReader();
    virtual hkBool isOk() const;
    virtual int read(void* buf, int nbytes);

    HK_DECLARE_REF_ALLOCATOR(HK_MEMORY_CLASS_STREAM)

    u8* m_buffer; // 0x08 HYPOTHESIS: source bytes
    u32 unkC;     // 0x0C
    u32 m_pos;    // 0x10 HYPOTHESIS: read offset; bit 31 cleared means ok
};
