#include <gf/gf_archive.h>
#include <gf/gf_file_io.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_scene.h>
#include <gm/gm_global.h>
#include <gm/gm_global_mode_melee.h>
#include <mu/mu_resource_loader.h>
#include <sc/sc_melee_local.h>
#include <sc/sc_memory_change.h>
#include <st/loader/st_loader_player.h>
#include <revolution/CX/CXCompression.h>
#include <revolution/OS/OSCache.h>
#include <revolution/os.h>
#include <sr/sr_common.h>
#include <st/loader/st_loader_manager.h>
#include <types.h>

// A word of the sora_scene data the memory change scene starts with.
// TODO: clean up - name it (its owner unit is not decompiled).
extern void* lbl_1_data_128;

// A static pair of the module that its initializer function fills in (the same shape as the one of scCharacterRoll).
// HYPOTHESIS: the names; the pairs are not read in this unit.
struct scMemoryChangeEntry {
    int m_id;
    int m_shown;
    scMemoryChangeEntry(int id, int shown) : m_id(id), m_shown(shown) { }
};
static scMemoryChangeEntry s_entryHidden(0xFF, 0);
static scMemoryChangeEntry s_entryShown(0xFF, 1);

// HYPOTHESIS: the loader and the archive of the menu pack that the scene module keeps (bss words 0x18, 0x1C).
extern scResourceLoader* lbl_1_bss_18;
extern gfArchive* lbl_1_bss_1C;
extern char lbl_1_data_288[];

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

// HYPOTHESIS: the original hands back the buffer word (the callers ignore it).
extern "C" u32 fn_1_3C68(scResourceLoader* loader, int heap, const char* path, gfArchive* archive, int size) {
    if (!loader->m_flagC) {
        loader->m_unk08 = gfHeapManager::getMaxFreeSize((Heaps::HeapType)heap) - 0x800 - size;
        loader->m_unk10 = (u32)gfHeapManager::alloc((Heaps::HeapType)heap, loader->m_unk08);
        int fileSize = gfFileIO::getFileSize(path);
        loader->m_unk04 = loader->m_unk10 + loader->m_unk08 - fileSize;
        if (loader->m_flagB) {
            loader->m_handle.readRequestCached(path, (void*)loader->m_unk04, 0, 0);
        } else {
            loader->m_handle.readRequest(path, (void*)loader->m_unk04, 0, 0);
        }
        loader->m_unk14 = heap;
        loader->m_flagA = 0;
        loader->m_flagC = 1;
        loader->m_unk18 = (u32)archive;
    }
    return loader->m_unk10;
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

static inline void resolveResource(scResourceLoader* loader, gfArchive* archive, gfArchive* main, int index) {
    if (!loader->m_flagC || !loader->m_flagA) {
        return;
    }
    int nodeSize;
    void* data = main->getData(Data_Type_Misc, index, &nodeSize, 0xFFFE);
    archive->setFileImage(data, nodeSize, (Heaps::HeapType)loader->m_unk14);
}

extern "C" void fn_1_3F04(scResourceLoader* loader, gfArchive* archive, gfArchive* main, int index) {
    if (!loader->m_flagC || !loader->m_flagA) {
        return;
    }
    int nodeSize;
    void* data = main->getData(Data_Type_Misc, index, &nodeSize, 0xFFFE);
    archive->setFileImage(data, nodeSize, (Heaps::HeapType)loader->m_unk14);
}

extern "C" void fn_1_3F84(scResourceLoader* loader, gfArchive* archive, int index) {
    if (!loader->m_flagC || !loader->m_flagA) {
        return;
    }
    gfArchive* tmp = new (Heaps::HeapType(loader->m_unk14)) gfArchive();
    tmp->setFileImage((void*)loader->m_unk10, loader->m_unk0C, (Heaps::HeapType)loader->m_unk14);
    resolveResource(loader, archive, tmp, index);
    delete tmp;
}

// Tells whether the kept loader has read the menu main pack.
extern "C" bool fn_1_3BAC() {
    scResourceLoader* loader = lbl_1_bss_18;
    if (!loader->m_flagC) {
        return false;
    }
    if (loader->m_flagA == 1) {
        return true;
    }
    if (!loader->m_handle.isReady()) {
        return false;
    }
    loader->m_unk0C = CXGetUncompressedSize((void*)loader->m_unk04);
    CXUncompressLZ((void*)loader->m_unk04, (void*)loader->m_unk10);
    DCFlushRange((void*)loader->m_unk10, loader->m_unk0C);
    if (loader->m_unk18 != 0) {
        ((gfArchive*)loader->m_unk18)->setFileImage((void*)loader->m_unk10, loader->m_unk0C, (Heaps::HeapType)loader->m_unk14);
    }
    loader->m_flagA = 1;
    return true;
}

// HYPOTHESIS: the player loader byte 0x5D has a pause bit at 0x04 (bit 26) that the scene sets for every loader.
struct scLoaderPauseFlags {
    u8 m_unk0[0x5D];
    u8 m_unk5D_b7 : 1;
    u8 m_unk5D_b6 : 1;
    u8 m_pause : 1;
    u8 m_unk5D_rest : 5;
};

extern "C" void fn_1_40E0(int pause) {
    for (int i = 0; i < 7; i++) {
        if (g_stLoaderManager->m_loaderPlayers[i] != NULL) {
            static_cast<scLoaderPauseFlags*>(static_cast<void*>(g_stLoaderManager->m_loaderPlayers[i]))->m_pause = pause;
        }
    }
}

// sora_melee: a helper of stLoaderPlayer without a name yet.
// TODO: clean up - name it.
extern "C" bool fn_27_23EB6C(stLoaderPlayer* loader);

extern "C" bool fn_1_385C(bool wait) {
    for (int i = 0; i < 7; i++) {
        if (g_stLoaderManager->m_loaderPlayers[i] != NULL) {
            if (!g_stLoaderManager->m_loaderPlayers[i]->isEmpty()) {
                if (!wait) {
                    if (!g_stLoaderManager->m_loaderPlayers[i]->isLoad()) {
                        return false;
                    }
                } else {
                    if (!fn_27_23EB6C(g_stLoaderManager->m_loaderPlayers[i])) {
                        return false;
                    }
                }
            }
        }
    }
    return true;
}

void scMemoryChange::requestPreloadCharacter(int index, u32 kind, u32 color) {
    gmGlobalModeMelee* melee = g_GameGlobal->m_modeMelee;
    if (kind != melee->m_playersInitData[index].m_characterKind || color != (u8)melee->m_playersInitData[index].m_colorFileNo) {
        melee->m_playersInitData[index].m_state = 0;
        melee->m_playersInitData[index].m_characterKind = kind;
        melee->m_playersInitData[index].m_colorFileNo = color;
        melee->m_playersInitData[index]._0x1D[0] &= ~0x18;
        if (g_stLoaderManager->m_loaderPlayers[index] != NULL) {
            g_stLoaderManager->m_loaderPlayers[index]->requestOnce();
        }
        if (g_stLoaderManager->m_loaderPlayers[index] != NULL) {
            g_stLoaderManager->m_loaderPlayers[index]->m_mode = stLoaderPlayer::Mode_Entry;
        }
        if (g_stLoaderManager->m_loaderPlayers[index] != NULL) {
            fn_27_23BB10(g_stLoaderManager->m_loaderPlayers[index]);
        }
    }
}
