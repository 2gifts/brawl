// Brawl physics wrapper translation unit ph_container.o (main.dol 0x800800D8-0x80080B40).
// Not yet decompiled. Functions in address order with their map names:
//   0x800800D8    64  __ct
//   0x80080118  1780  applyData
//   0x8008080C    92  __dt
//   0x80080868   212  __dt
//   0x8008093C   296  relAll
//   0x80080A64     4  calcStatistics
//   0x80080A68    20  isOk
//   0x80080A7C   104  read
//   0x80080AE4    92  __dt
#include <ph/ph_container.h>

#include <havok/hkMemory.h>
#include <havok/hkString.h>
#include <havok/hkThreadMemory.h>

phContainer::phContainer() {
    m_arrayA.m_data = NULL;
    m_arrayA.m_size = 0;
    m_arrayA.m_capacityAndFlags = 0x80000000;
    m_arrayB.m_data = NULL;
    m_arrayB.m_size = 0;
    m_arrayB.m_capacityAndFlags = 0x80000000;
    m_arrayC.m_data = NULL;
    m_arrayC.m_size = 0;
    m_arrayC.m_capacityAndFlags = 0x80000000;
    unk30 = 0;
    unk34 = 0;
    unk38 = 0;
    unk3C = 0;
}

// Deleting destructor of a Havok object with a trivial destructor: the chunk goes back to the Havok memory system
// (size from the object's m_memSizeAndFlags, class 0x13).
// TODO: clean up: the class is not identified.
extern "C" void* dtor_8008080C(void* p, s32 flags) {
    if (p != NULL && flags > 0) {
        hkMemory::s_instance->deallocateChunk(p, *(u16*)((char*)p + 4), 0x13);
    }
    return p;
}

inline phContainerArray::~phContainerArray() {
    if (mustDeallocate()) {
        hkThreadMemory::s_instance->deallocateChunk(m_data, (m_capacityAndFlags & 0x3fffffff) * 4, 0x15);
    }
}

phContainer::~phContainer() {
}

void phContainer::relAll() {
    if (m_arrayA.mustDeallocate()) {
        hkThreadMemory::s_instance->deallocateChunk(m_arrayA.m_data, (m_arrayA.m_capacityAndFlags & 0x3fffffff) * 4, 0x15);
    }
    m_arrayA.m_data = NULL;
    m_arrayA.m_size = 0;
    m_arrayA.m_capacityAndFlags = (m_arrayA.m_capacityAndFlags & 0x40000000) | 0x80000000;
    if (m_arrayB.mustDeallocate()) {
        hkThreadMemory::s_instance->deallocateChunk(m_arrayB.m_data, (m_arrayB.m_capacityAndFlags & 0x3fffffff) * 4, 0x15);
    }
    m_arrayB.m_data = NULL;
    m_arrayB.m_size = 0;
    m_arrayB.m_capacityAndFlags = (m_arrayB.m_capacityAndFlags & 0x40000000) | 0x80000000;
    if (m_arrayC.mustDeallocate()) {
        hkThreadMemory::s_instance->deallocateChunk(m_arrayC.m_data, (m_arrayC.m_capacityAndFlags & 0x3fffffff) * 4, 0x15);
    }
    m_arrayC.m_data = NULL;
    m_arrayC.m_size = 0;
    m_arrayC.m_capacityAndFlags = (m_arrayC.m_capacityAndFlags & 0x40000000) | 0x80000000;
    unk4->removeReference();
}

phStreamReader::~phStreamReader() {
}

hkBool phStreamReader::isOk() const {
    hkBool ok;
    ok.m_bool = (m_pos >> 31) ^ 1;
    return ok;
}

int phStreamReader::read(void* buf, int nbytes) {
    if (nbytes > 0) {
        hkString::memCpy(buf, m_buffer + m_pos, nbytes);
        m_pos += nbytes;
        return nbytes;
    }
    return 0;
}

// TODO: clean up, give variables real names
namespace jj_80080A64 {
extern "C" void calcStatistics__18hkReferencedObjectCFP21hkStatisticsCollector(void) {}
}

