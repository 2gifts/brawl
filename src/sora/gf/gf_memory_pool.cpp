#include <gf/gf_memory_pool.h>
#include <new>
#include <revolution/BASE/PPCArch.h>
#include <revolution/OS/OSError.h>
#include <revolution/OS/OSMutex.h>
#include <string.h>
#include <types.h>

// HYPOTHESIS: local name; a scoped lock that only locks pools with m_useMutex set.
struct gfMemoryPoolLock {
    OSMutex* m_mutex;
    u8 m_locked : 8;

    gfMemoryPoolLock(OSMutex* mutex, bool locked) : m_mutex(mutex), m_locked(locked) {
        if (m_locked) {
            OSLockMutex(m_mutex);
        }
    }
    ~gfMemoryPoolLock() {
        if (m_locked) {
            OSUnlockMutex(m_mutex);
        }
    }
};

gfMemoryPool* gfMemoryPool::create(void* heapAddr, size_t size, const char* heapName) {
    return new (heapAddr) gfMemoryPool(heapName, heapAddr, size);
}

gfMemoryPool* gfMemoryPool::create(void* heapAddr, size_t size) {
    gfMemoryPool* pool = create(alloc(heapAddr, size, 0x20), size, NULL);
    if (pool != NULL) {
        pool->m_isSubPool = true;
    }
    return pool;
}

void gfMemoryPool::clear() {
    gfMemoryPoolBlock* head = reinterpret_cast<gfMemoryPoolBlock*>((reinterpret_cast<u32>(this) + sizeof(gfMemoryPool) + 0x1F) & ~0x1F);
    gfMemoryPoolBlock* body = head + 1;
    u32 bodySize = static_cast<u8*>(m_end) - reinterpret_cast<u8*>(body);
    m_blocks = head;
    head->m_pool = this;
    head->m_size = 0;
    head->m_next = body;
    head->m_file = NULL;
    head->m_line = 0;
    head->m_id = 0;
    head->m_flags = 0;
    body->m_pool = this;
    body->m_size = bodySize;
    body->m_next = head;
    body->m_file = NULL;
    body->m_line = 0;
    body->m_id = 0;
    body->m_flags = 0;
}

// HYPOTHESIS: the checked free shared by destory and gfPoolFree.
static inline void freeChecked(void* ptr) {
    if (ptr != NULL) {
        gfMemoryPoolTag* tag = static_cast<gfMemoryPoolTag*>(ptr) - 1;
        if (tag->m_magic != 0xCCCCCCCC) {
            OSReport("gfPoolFree Error:\n");
            if (tag->m_magic == 0xDDDDDDDD) {
                gfMemoryPoolBlock* block = tag->m_block;
                OSReport("<<This memory block Already free>>\n");
                OSReport("address: 0x%08x, %s(%d)\n", ptr, block->m_file, block->m_line);
            } else {
                u8* dumpAddr = reinterpret_cast<u8*>(reinterpret_cast<u32>(ptr) & ~0xF);
                OSReport("address: 0x%08x\n", ptr);
                for (int i = 0; i < 2; i++) {
                    u32* line = reinterpret_cast<u32*>(dumpAddr + i * 0x10);
                    OSReport("0x%08x: 0x%08x, 0x%08x, 0x%08x, 0x%08x\n", line, line[0], line[1], line[2], line[3]);
                }
            }
        }
        tag->m_block->m_pool->free(ptr);
    }
}

void gfMemoryPool::destory(gfMemoryPool* pool) {
    if (pool != NULL && pool->m_isSubPool) {
        freeChecked(pool);
    }
}

gfMemoryPool::gfMemoryPool(const char* heapName, void* heapAddr, size_t size) {
    m_name = heapName;
    m_id = 0;
    m_isSubPool = false;
    m_debugFlags = 0;
    m_allocCount = 0;
    m_peakAllocCount = 0;
    m_peakUsage = 0;
    m_usage = 0;
    m_useMutex = false;
    OSInitMutex(&m_mutex);
    m_start = heapAddr;
    u8* end = static_cast<u8*>(heapAddr) + size;
    m_end = end;
    m_size = size;
    gfMemoryPoolBlock* head = reinterpret_cast<gfMemoryPoolBlock*>((reinterpret_cast<u32>(this) + sizeof(gfMemoryPool) + 0x1F) & ~0x1F);
    m_blocks = head;
    gfMemoryPoolBlock* body = head + 1;
    head->m_pool = this;
    head->m_size = 0;
    head->m_next = body;
    head->m_file = NULL;
    head->m_line = 0;
    head->m_id = 0;
    head->m_flags = 0;
    body->m_pool = this;
    body->m_size = end - reinterpret_cast<u8*>(body);
    body->m_next = head;
    body->m_file = NULL;
    body->m_line = 0;
    body->m_id = 0;
    body->m_flags = 0;
}

void* gfMemoryPool::alloc(void* heapAddr, size_t size, int align) {
    gfMemoryPoolLock lock(&static_cast<gfMemoryPool*>(heapAddr)->m_mutex, static_cast<gfMemoryPool*>(heapAddr)->m_useMutex);
    void* result = NULL;
    gfMemoryPool* pool = static_cast<gfMemoryPool*>(heapAddr);
    if (size != 0) {
        if (align < 4) {
            align = 4;
        }
        u32 mask = ~(align - 1);
        u8 id = pool->m_id;
        gfMemoryPoolBlock* block = pool->m_blocks->m_next;
        gfMemoryPoolBlock* prev = pool->m_blocks;
        for (;;) {
            if (block->m_size >= size + sizeof(gfMemoryPoolBlock)) {
                gfMemoryPoolBlock* used;
                u8* end = reinterpret_cast<u8*>(block) + block->m_size;
                u8* ptr = reinterpret_cast<u8*>(reinterpret_cast<u32>(end - size) & mask);
                used = reinterpret_cast<gfMemoryPoolBlock*>(mask & reinterpret_cast<u32>(ptr - sizeof(gfMemoryPoolBlock)));
                if (used >= block) {
                    if (used == block) {
                        prev->m_next = block->m_next;
                        used = block;
                    } else {
                        used->m_pool = pool;
                        used->m_size = end - reinterpret_cast<u8*>(used);
                        used->m_next = NULL;
                        used->m_file = NULL;
                        used->m_line = 0;
                        used->m_id = 0;
                        used->m_flags = 0;
                        block->m_size = reinterpret_cast<u8*>(used) - reinterpret_cast<u8*>(block);
                    }
                    gfMemoryPoolTag* tag = reinterpret_cast<gfMemoryPoolTag*>(ptr) - 1;
                    tag->m_block = used;
                    tag->m_magic = 0xCCCCCCCC;
                    used->m_id = id;
                    used->m_flags &= ~1;
                    pool->m_allocCount++;
                    pool->m_usage += used->m_size;
                    pool->m_peakUsage = pool->m_peakUsage < pool->m_usage ? pool->m_usage : pool->m_peakUsage;
                    pool->m_peakAllocCount = pool->m_peakAllocCount < pool->m_allocCount ? pool->m_allocCount : pool->m_peakAllocCount;
                    result = ptr;
                    goto done;
                }
            }
            gfMemoryPoolBlock* next = block->m_next;
            if (block >= next) {
                break;
            }
            prev = block;
            block = next;
        }
    }
    if (pool->m_debugFlags & 1) {
        OSReport("\x1b[32m gfMemoryPool:  can't alloc memoryblock !!\n");
        gfMemoryPoolBlock* first = pool->m_blocks->m_next;
        u32 totalFree = 0;
        for (gfMemoryPoolBlock* block = first;;) {
            u32 freeSize = block->m_size - sizeof(gfMemoryPoolBlock);
            gfMemoryPoolBlock* next = block->m_next;
            totalFree += freeSize > 0 ? freeSize : 0;
            if (block >= next) {
                break;
            }
            block = next;
        }
        u32 maxFree = 0;
        for (gfMemoryPoolBlock* block = first;;) {
            s32 freeSize = block->m_size - sizeof(gfMemoryPoolBlock);
            freeSize = freeSize > 0 ? freeSize : 0;
            if (maxFree < freeSize) {
                maxFree = freeSize;
            }
            gfMemoryPoolBlock* next = block->m_next;
            if (block >= next) {
                break;
            }
            block = next;
        }
        OSReport("<<gfMemoryPool>>(%s) adr:<0x%08x>,  size:<%d(0x%08x)>\n  total free:  %08x \n  max   free:  %08x \x1b[00m\n",
                 pool->m_name, pool, size, size, totalFree, maxFree);
        pool->dump();
        if (pool->m_debugFlags & 0x20) {
            pool->dump();
        }
    }
    if (pool->m_debugFlags & 0x10) {
        OSReport("<<gfMemoryPool>> alloc failed halt\n");
        PPCHalt();
    }
done:
    return result;
}

void* gfMemoryPool::calloc(void* heapAddr, size_t size, int align) {
    void* ptr = alloc(heapAddr, size, align);
    if (ptr != NULL) {
        memset(ptr, 0, size);
    }
    return ptr;
}

void gfMemoryPool::free(void* ptr) {
    gfMemoryPoolLock lock(&m_mutex, m_useMutex);
    if (ptr != NULL) {
        gfMemoryPoolBlock* next;
        u32 size;
        gfMemoryPoolBlock* prev = m_blocks;
        gfMemoryPoolBlock* block = static_cast<gfMemoryPoolTag*>(ptr)[-1].m_block;
        size = block->m_size;
        if (!(block->m_flags & 1)) {
            while (next = prev->m_next, prev < next) {
                if (prev < block && block < next) {
                    break;
                }
                prev = next;
            }
            if (reinterpret_cast<u8*>(block) + size == reinterpret_cast<u8*>(next)) {
                block->m_size = block->m_size + next->m_size;
                block->m_next = prev->m_next->m_next;
            } else {
                block->m_next = next;
            }
            if (reinterpret_cast<u8*>(prev) + prev->m_size == reinterpret_cast<u8*>(block)) {
                prev->m_size = prev->m_size + block->m_size;
                prev->m_next = block->m_next;
            } else {
                prev->m_next = block;
            }
            block->m_flags |= 1;
            static_cast<gfMemoryPoolTag*>(ptr)[-1].m_magic = 0xDDDDDDDD;
            m_allocCount--;
            m_usage -= size;
        }
    }
}

u32 gfMemoryPool::getMaxFreeBlockSize() {
    u32 maxSize = 0;
    gfMemoryPoolBlock* block = m_blocks->m_next;
    for (;;) {
        s32 size = block->m_size - sizeof(gfMemoryPoolBlock);
        size = size > 0 ? size : 0;
        if (maxSize < size) {
            maxSize = size;
        }
        gfMemoryPoolBlock* next = block->m_next;
        if (block >= next) {
            return maxSize;
        }
        block = next;
    }
}

// BYTES: a stripped debug report; the original's .data keeps its strings between alloc's and dump's.
// HYPOTHESIS: name and parameters. The linker drops the function itself.
void gfMemoryPoolReportAlloc(gfMemoryPool* pool, void* ptr, size_t size, const char* file, int line) {
    OSReport("<gfMemoryPool> allocate memory block: %08x %d\n", ptr, size);
    OSReport("\t call from : %s :(%d)\n", file, line);
    if (ptr == NULL) {
        OSReport("<gfMemoryPool> can't alloc memory!!\n");
        OSReport("\t heap name : (%s) Size : %08x / %08x\n", pool->m_name, size, pool->m_size);
    }
}

void gfMemoryPool::dump() {
    gfMemoryPoolBlock* blocks = m_blocks;
    OSReport("===================================================================\n");
    OSReport("-HeapName: %s\n", m_name);
    OSReport("===================================================================\n");
    OSReport("MemoryPool: < Start:0x%08x, End:0x%08x, Size:0x%08x >\n", this, m_end, reinterpret_cast<u32>(m_end) - reinterpret_cast<u32>(this));
    gfMemoryPoolBlock* first = m_blocks->m_next;
    u32 totalFree = 0;
    for (gfMemoryPoolBlock* block = first;;) {
        u32 freeSize = block->m_size - sizeof(gfMemoryPoolBlock);
        gfMemoryPoolBlock* next = block->m_next;
        totalFree += freeSize > 0 ? freeSize : 0;
        if (block >= next) {
            break;
        }
        block = next;
    }
    u32 maxFree = 0;
    for (gfMemoryPoolBlock* block = first;;) {
        s32 freeSize = block->m_size - sizeof(gfMemoryPoolBlock);
        freeSize = freeSize > 0 ? freeSize : 0;
        if (maxFree < freeSize) {
            maxFree = freeSize;
        }
        gfMemoryPoolBlock* next = block->m_next;
        if (block >= next) {
            break;
        }
        block = next;
    }
    OSReport("Free              : 0x%08x\nMax Free          : 0x%08x\n", totalFree, maxFree);
    OSReport("Alloc Couner      :   %8d\nPeek Alloc Counter:   %8d\nPeek Usage        : 0x%08x\n\n", m_allocCount, m_peakAllocCount, m_peakUsage);
    gfMemoryPoolBlock* block = blocks;
    int count = 0;
    for (;;) {
        if (block->m_size == 0) {
            block = block->m_next;
            continue;
        }
        gfMemoryPoolBlock* cur = reinterpret_cast<gfMemoryPoolBlock*>(reinterpret_cast<u8*>(block) + block->m_size);
        if (cur == m_end) {
            break;
        }
        gfMemoryPoolBlock* next = block->m_next;
        gfMemoryPoolBlock* end;
        if (block < next) {
            end = next;
        } else {
            end = static_cast<gfMemoryPoolBlock*>(m_end);
        }
        while (cur < end) {
            bool found = false;
            u32* word;
            for (word = reinterpret_cast<u32*>(cur); word < reinterpret_cast<u32*>(end); word++) {
                if (*word == reinterpret_cast<u32>(cur)) {
                    found = true;
                    break;
                }
            }
            if (found) {
                gfMemoryPoolBlock* used = reinterpret_cast<gfMemoryPoolBlock*>(*word);
                u8* ptr = reinterpret_cast<u8*>(word) + 0xC;
                u8* usedEnd = reinterpret_cast<u8*>(used) + used->m_size;
                OSReport(" Address: <0x%08x, 0x%08x> Size: 0x%06x, Id:0x%02x", ptr, usedEnd, usedEnd - ptr, used->m_id);
                if (cur->m_file != NULL) {
                    OSReport(" File:  %s(%d)\n", cur->m_file, cur->m_line);
                } else {
                    OSReport("\n");
                }
                cur = reinterpret_cast<gfMemoryPoolBlock*>(reinterpret_cast<u8*>(cur) + cur->m_size);
            } else {
                OSReport(" Address: <0x%08x, 0x%08x> Size: 0x%08x  Bloken Memory Block found!!", cur, end, reinterpret_cast<u8*>(end) - reinterpret_cast<u8*>(cur));
                cur = end;
            }
            count++;
        }
        next = block->m_next;
        if (block > next) {
            break;
        }
        block = next;
    }
    OSReport("\nMemory Block Num:  %d\n", count);
}

void* gfMemoryPoolMemAllocatorAlloc(MEMAllocator* allocator, u32 size);
void gfMemoryPoolMemAllocatorFree(MEMAllocator* allocator, void* block);

MEMAllocatorFuncs lbl_805A0030;

void gfMemoryPool::createMEMAllocator(int heapId, int param) {
    lbl_805A0030.allocFunc = gfMemoryPoolMemAllocatorAlloc;
    lbl_805A0030.freeFunc = gfMemoryPoolMemAllocatorFree;
    m_allocator.funcs = &lbl_805A0030;
    m_allocator.heap = reinterpret_cast<MEMiHeapHead*>(this);
    m_allocator.heapParam1 = heapId;
    m_allocator.heapParam2 = param;
}

void free(void* ptr) {
    freeChecked(ptr);
}

void* gfMemoryPoolMemAllocatorAlloc(MEMAllocator* allocator, u32 size) {
    // BYTES: declaring the saved id first gives it the target register.
    u8 id;
    gfMemoryPool* pool = reinterpret_cast<gfMemoryPool*>(allocator->heap);
    id = pool->m_id;
    pool->m_id = 0xFE;
    void* ptr = gfMemoryPool::alloc(pool, size, 0x20);
    pool->m_id = id;
    return ptr;
}

void gfMemoryPoolMemAllocatorFree(MEMAllocator* allocator, void* block) {
    reinterpret_cast<gfMemoryPool*>(allocator->heap)->free(block);
}

