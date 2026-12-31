#include <havok/hkError.h>
#include <havok/hkIostream.h>
#include <havok/hkPoolMemory.h>
#include <havok/hkThreadMemory.h>

static inline int getRow(int size) {
    int row;
    if (size <= 8) {
        row = 1;
    } else if (size <= 0x10) {
        row = 2;
    } else if (size <= 0x20) {
        row = 3;
    } else if (size <= 0x30) {
        row = 4;
    } else if (size <= 0x40) {
        row = 5;
    } else if (size <= 0x60) {
        row = 6;
    } else if (size <= 0x80) {
        row = 7;
    } else if (size <= 0xA0) {
        row = 8;
    } else if (size <= 0xC0) {
        row = 9;
    } else if (size <= 0x100) {
        row = 10;
    } else if (size <= 0x140) {
        row = 11;
    } else if (size <= 0x200) {
        row = 12;
    } else if (size <= 0x400) {
        row = 13;
    } else if (size <= 0x800) {
        row = 14;
    } else if (size <= 0x1000) {
        row = 15;
    } else if (size <= 0x2000) {
        row = 16;
    } else {
        *(int*)0 = 0;
        row = -1;
    }
    return row;
}

int hkPoolMemory::getAllocatedSize(int nbytes) {
    if (nbytes <= 0x2000) {
        int row;
        if (nbytes <= 0x200) {
            row = m_sizeToRow[nbytes];
        } else {
            row = m_largeSizeToRow[(nbytes - 1) >> 10];
        }
        return m_rowToSize[row];
    }
    return hkMemory::getAllocatedSize(nbytes);
}

hkPoolMemory::hkPoolMemory() {
    m_blockStart = 0;
    m_blockEnd = 0;
    m_blockCur = 0;
    m_blockHead = 0;
    for (int i = 16; i >= 0; i--) {
        m_freeList[i] = 0;
        m_numFree[i] = 0;
    }
    for (int size = 0; size < 0x201; size++) {
        int row = getRow(size);
        m_sizeToRow[size] = row;
        m_rowToSize[row] = size;
    }
    for (int k = 0; k < 8; k++) {
        int size = (k + 1) << 10;
        int row = getRow(size);
        m_largeSizeToRow[k] = row;
        m_rowToSize[row] = size;
    }
    m_stats[0] = 0;
    m_stats[1] = 0;
    m_stats[2] = 0;
    m_stats[3] = 0;
    m_stats[4] = 0x2000;
    m_stats[5] = 0x40;
    m_stats[6] = 0;
    m_numRuntimeBlocks = 0;
}

hkPoolMemory::~hkPoolMemory() {
    freeRuntimeBlocks();
    while (m_blockHead != 0) {
        void* head = m_blockHead;
        m_blockHead = *(void**)head;
        g_hkFree(head);
    }
}

void hkPoolMemory::printStatistics(hkOstream* os) {
    os->printf("Statistics are disabled, please enable them in hkbase/config/hkConfigMemoryStats.h\n");
}

void* hkPoolMemory::allocate(int nbytes, int cl) {
    int* p = (int*)allocateChunk(nbytes + 0x10, cl);
    p[0] = 0x2345656;
    p[1] = nbytes;
    p[2] = cl;
    return p + 4;
}

void hkPoolMemory::deallocate(void* p) {
    if (p != 0) {
        int* h = (int*)p - 4;
        h[0] = 0xDEADBEEF;
        deallocateChunk(h, h[1] + 0x10, h[2]);
    }
}

void* hkPoolMemory::alignedAllocate(int alignment, int nbytes, int cl) {
    int total = alignment + nbytes;
    char* raw = (char*)allocateChunk(total + 0x10, cl);
    char* aligned = (char*)((alignment + (unsigned)raw + 0xF) & ~(alignment - 1));
    int* h = (int*)aligned - 4;
    h[0] = 0x2345656;
    h[1] = total;
    h[2] = cl;
    h[3] = aligned - raw;
    return aligned;
}

void hkPoolMemory::alignedDeallocate(void* p) {
    if (p != 0) {
        int* h = (int*)p - 4;
        h[0] = 0xDEADBEEF;
        int size = h[1] + 0x10;
        int offset = h[3];
        deallocateChunk((char*)p - offset, size, h[2]);
    }
}

// Row allocation helpers shared by allocateChunk and allocateChunkByRow.
// HYPOTHESIS: hkPoolMemory::_updateStatsAllocate (PC SDK 6.6.0 header): empty with the memory statistics disabled.
static inline void pmUpdateStatsAllocate(int nbytes, int cl) {}

// HYPOTHESIS: the row lookup as one conditional.
static inline int pmRowForSize(hkPoolMemory* self, int nbytes) {
    return nbytes <= 0x200 ? self->m_sizeToRow[nbytes] : self->m_largeSizeToRow[(nbytes - 1) >> 10];
}

static inline void pmPushFree(hkPoolMemory* self, int row, void* q) {
    void** entry = (void**)q;
    self->m_numFree[row]--;
    *entry = self->m_freeList[row];
    self->m_freeList[row] = entry;
}

// Allocates from the current small-row block, or carves a fresh block into a large row. HYPOTHESIS: one helper for both
// cases, each with its own copy of the row (the image keeps two row slots and one return slot).
static inline void* pmAllocateNew(hkPoolMemory* self, int rowIn) {
    if (rowIn < 13) {
        int row = rowIn;
        int sz = self->m_rowToSize[row];
        int accum = sz;
        if (self->m_blockCur + sz > self->m_blockEnd) {
            int size = 0x2040;
            char* blk = (char*)g_hkMalloc(size, 0x40);
            *(void**)blk = self->m_blockHead;
            self->m_blockHead = blk;
            self->m_blockCur = (char*)(self->m_blockStart = blk + 0x40);
            self->m_blockEnd = self->m_blockCur + 0x2000;
            self->m_stats[3]++;
        }
        void* p = self->m_blockCur;
        self->m_blockCur += sz;
        int saved = self->m_numFree[row];
        while (accum < 0x200) {
            if (self->m_blockCur + sz >= self->m_blockEnd) {
                break;
            }
            pmPushFree(self, row, self->m_blockCur);
            self->m_blockCur += sz;
            accum += sz;
        }
        self->m_numFree[row] = saved;
        return p;
    } else {
        int row = rowIn;
        int sz = self->m_rowToSize[row];
        int size = 0x2040;
        void** blk = (void**)g_hkMalloc(size, 0x40);
        if (self->m_blockHead != 0) {
            *blk = *(void**)self->m_blockHead;
            *(void**)self->m_blockHead = blk;
        } else {
            *blk = 0;
            self->m_blockHead = blk;
        }
        self->m_stats[3]++;
        int saved = self->m_numFree[row];
        void* p = (char*)blk + 0x40;
        char* q = (char*)p + sz;
        int accum = sz;
        while (accum < 0x2000) {
            pmPushFree(self, row, q);
            q += sz;
            accum += sz;
        }
        self->m_numFree[row] = saved;
        return p;
    }
}

// MATCH-ONLY: optimization level 0; the image keeps every inlined local of these helpers in its own stack slot and
// never shares address arithmetic.
#pragma optimization_level 0
void* hkPoolMemory::allocateChunk(int nbytes, int cl) {
    void* result;
    if (nbytes <= 0x2000) {
        int row = pmRowForSize(this, nbytes);
        m_numFree[row]++;
        m_stats[6] += m_rowToSize[row];
        void* p = m_freeList[row];
        if (p != 0) {
            m_freeList[row] = *(void**)p;
            result = p;
        } else {
            result = pmAllocateNew(this, row);
        }
    } else {
        m_stats[0]++;
        m_stats[1] += nbytes;
        if (m_stats[1] > m_stats[2]) {
            m_stats[2] = m_stats[1];
        }
        result = g_hkMalloc(nbytes, 0x40);
    }
    return result;
}

void* hkPoolMemory::allocateChunkByRow(int row, int cl) {
    m_numFree[row]++;
    m_stats[6] += m_rowToSize[row];
    pmUpdateStatsAllocate(m_rowToSize[row], cl);
    void* p = m_freeList[row];
    void* result;
    if (p != 0) {
        m_freeList[row] = *(void**)p;
        result = p;
    } else {
        result = pmAllocateNew(this, row);
    }
    return result;
}
#pragma optimization_level reset

void hkPoolMemory::deallocateChunk(void* p, int nbytes, int cl) {
    if (p == 0) {
        return;
    }
    if (nbytes <= 0x2000) {
        int row;
        if (nbytes <= 0x200) {
            row = m_sizeToRow[nbytes];
        } else {
            row = m_largeSizeToRow[(nbytes - 1) >> 10];
        }
        m_stats[6] -= m_rowToSize[row];
        m_numFree[row]--;
        *(void**)p = m_freeList[row];
        m_freeList[row] = p;
        return;
    }
    m_stats[1] -= nbytes;
    g_hkFree(p);
}

void hkPoolMemory::deallocateChunkByRow(void* p, int row, int cl) {
    m_stats[6] -= m_rowToSize[row];
    m_numFree[row]--;
    *(void**)p = m_freeList[row];
    m_freeList[row] = p;
}

void hkPoolMemory::getStatSynopsis(int* stats) {
    stats[0] = m_stats[0];
    stats[1] = m_stats[1];
    stats[2] = m_stats[2];
    stats[3] = m_stats[3];
    stats[4] = m_stats[4];
    stats[5] = m_stats[5];
    stats[6] = m_stats[6];
}

bool hkPoolMemory::isAllocateChunkByRowSupported() {
    return true;
}

void hkPoolMemory::preAllocateRuntimeBlock(int nbytes, int cl) {
    int i = m_numRuntimeBlocks++;
    RuntimeBlock* b = &m_blocks[i];
    b->m_free = 1;
    b->m_size = nbytes;
    b->m_ptr = allocateChunk(nbytes, cl);
    b->m_class = cl;
    b->m_provided = 0;
}

void hkPoolMemory::freeRuntimeBlocks() {
    RuntimeBlock* b = &m_blocks[0];
    for (int i = 0; i < m_numRuntimeBlocks; i++) {
        if (!b->m_provided) {
            deallocateChunk(b->m_ptr, b->m_size, b->m_class);
        }
        b++;
    }
    m_numRuntimeBlocks = 0;
}

// HYPOTHESIS: an inline hkBool test (the target materializes the compare before branching on it).
static inline hkBool hkPoolMemory_isFree(const hkPoolMemory::RuntimeBlock* b) { return b->m_free == 1; }
void* hkPoolMemory::allocateRuntimeBlock(int nbytes, int cl) {
    if (nbytes < 0x2000) {
        return hkThreadMemory::s_instance->allocateChunk(nbytes, cl);
    }
    RuntimeBlock* b = &m_blocks[0];
    int numBlocks = m_numRuntimeBlocks;
    RuntimeBlock* best = 0;
    for (int i = 0; i < numBlocks; i++, b++) {
        hkBool fits = false;
        if (hkPoolMemory_isFree(b)) {
            if (b->m_size >= nbytes) {
                fits = true;
            }
        }
        if (fits) {
            if (best == 0 || b->m_size < best->m_size) {
                best = b;
            }
        }
    }
    if (best != 0) {
        best->m_free = 0;
        return best->m_ptr;
    }
    int alloc = 1;
    for (int n = nbytes + 0x40; n > 0; n >>= 1) {
        alloc += alloc;
    }
    if (numBlocks < 0x80) {
        {
            char buf[0x200];
            hkBool isString(true);
            hkOstream os(buf, 0x200, isString);
            os << "No block of size " << nbytes
               << " currently available. Allocating new block from system memory.";
            hkError::getInstance().message(1, 0xAF55ADDE, buf, "hkPoolMemory.cpp", 779);
        }
        RuntimeBlock& blk = m_blocks[m_numRuntimeBlocks++];
        blk.m_free = 0;
        blk.m_size = alloc - 0x40;
        void* p = allocateChunk(alloc - 0x40, cl);
        blk.m_ptr = p;
        blk.m_class = cl;
        blk.m_provided = 0;
        return p;
    }
    {
        char buf[0x200];
        hkBool isString(true);
        hkOstream os(buf, 0x200, isString);
        os << "No block of size " << nbytes
           << " currently available and out of big block memory slots. Allocating unmanaged system memory.";
        hkError::getInstance().message(1, 0xAF55ADDE, buf, "hkPoolMemory.cpp", 792);
    }
    return allocateChunk(nbytes, cl);
}

void hkPoolMemory::deallocateRuntimeBlock(void* p, int nbytes, int cl) {
    if (nbytes < 0x2000) {
        hkThreadMemory::s_instance->deallocateChunk(p, nbytes, cl);
        return;
    }
    int numBlocks = m_numRuntimeBlocks;
    RuntimeBlock* b = &m_blocks[0];
    for (int i = 0; i < numBlocks; i++, b++) {
        if (b->m_ptr == p) {
            b->m_free = 1;
            return;
        }
    }
    {
        char buf[0x200];
        hkBool isString(true);
        hkOstream os(buf, 0x200, isString);
        os << "Deallocating unmanaged big block.";
        hkError::getInstance().message(1, 0xAF55ADDF, buf, "hkPoolMemory.cpp", 820);
    }
    deallocateChunk(p, nbytes, cl);
}

void hkPoolMemory::provideRuntimeBlock(void* p, int nbytes, int cl) {
    int i = m_numRuntimeBlocks++;
    RuntimeBlock* b = &m_blocks[i];
    b->m_free = 1;
    b->m_size = nbytes;
    b->m_ptr = p;
    b->m_class = cl;
    b->m_provided = 1;
}
