#include <gf/gf_archive.h>
#include <gf/gf_file_io.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_scene.h>
#include <mu/mu_resource_loader.h>
#include <revolution/CX/CXCompression.h>
#include <revolution/OS/OSCache.h>
#include <sr/sr_common.h>
#include <st/loader/st_loader_manager.h>
#include <types.h>

// A word of the sora_scene data the memory change scene starts with.
// TODO: clean up - name it (its owner unit is not decompiled).
extern void* lbl_1_data_128;

// The scene that switches the memory layout between modes (module sora_scene).
// HYPOTHESIS: the member names; the constructor, process and the loader parts are not written yet.
class scMemoryChange : public gfScene {
public:
    void* m_unk8;   // 0x08
    int m_step;     // 0x0C
    u8 m_unk10[2];
    u8 m_unk12;     // 0x12
    u8 m_unk13[0x3C - 0x13];

    scMemoryChange();
    static scMemoryChange* create();
    virtual void start();
    virtual s32 process();
    virtual s32 exit();
};
static_assert(sizeof(scMemoryChange) == 0x3C, "Class is wrong size!");

scMemoryChange* scMemoryChange::create() {
    return new (Heaps::GlobalMode) scMemoryChange();
}

void scMemoryChange::start() {
    stLoaderManager::create();
    m_unk8 = lbl_1_data_128;
    m_step = 0;
    m_unk12 = 0;
}

s32 scMemoryChange::exit() {
    return 0;
}

// HYPOTHESIS: m_unk04 is the end of the file data inside the buffer, m_unk08 the buffer size, m_unk0C the size
// once uncompressed, m_unk10 the buffer, m_unk14 its heap and m_unk18 the archive the pack is handed to;
// m_flagC says the read was requested, m_flagA that it is done, m_flagB that it goes through the cache.
void scResourceLoader::freeResource() {
    if (m_unk10) {
        gfHeapManager::free(reinterpret_cast<void*>(m_unk10));
    }
    m_unk04 = 0;
    m_unk08 = 0;
    m_unk0C = 0;
    m_unk10 = 0;
    m_unk18 = 0;
    m_unk14 = 0xFF;
    m_flagA = 0;
    m_flagC = 0;
}

bool scResourceLoader::isLoaded() {
    if (!m_flagC) {
        return false;
    }
    if (m_flagA == 1) {
        return true;
    }
    if (!m_handle.isReady()) {
        return false;
    }
    m_unk0C = CXGetUncompressedSize(reinterpret_cast<void*>(m_unk04));
    CXUncompressLZ(reinterpret_cast<void*>(m_unk04), reinterpret_cast<void*>(m_unk10));
    DCFlushRange(reinterpret_cast<void*>(m_unk10), m_unk0C);
    if (m_unk18) {
        reinterpret_cast<gfArchive*>(m_unk18)->setFileImage(reinterpret_cast<void*>(m_unk10), m_unk0C,
                                                            static_cast<Heaps::HeapType>(m_unk14));
    }
    m_flagA = 1;
    return true;
}

void* scResourceLoader::loadResourceFullWork(Heaps::HeapType heap, const char* path, gfArchive* archive, int size) {
    if (!m_flagC) {
        u32 fileSize = gfFileIO::getFileSize(path);
        if (size == 0) {
            size = (static_cast<u32>(2.5f * fileSize) & ~0x1F) + 0x800;
        }
        m_unk08 = size;
        m_unk10 = reinterpret_cast<u32>(gfHeapManager::alloc(heap, size));
        m_unk04 = m_unk10 + m_unk08 - fileSize;
        if (m_flagB) {
            m_handle.readRequestCached(path, reinterpret_cast<void*>(m_unk04), 0, 0);
        } else {
            m_handle.readRequest(path, reinterpret_cast<void*>(m_unk04), 0, 0);
        }
        m_unk14 = heap;
        m_flagA = 0;
        m_flagC = 1;
        m_unk18 = reinterpret_cast<u32>(archive);
    }
    return reinterpret_cast<void*>(m_unk10);
}
