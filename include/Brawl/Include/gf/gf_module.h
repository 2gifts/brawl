#pragma once

#include <StaticAssert.h>
#include <gf/gf_file_io_handle.h>
#include <memory.h>
#include <types.h>

// Documentation from Brawllib

class gfModuleHeader : public OSModuleHeader {
public:
    u32 getTextSectionAddr();
};

class gfModule {
public:
    gfModuleHeader* m_header;
    void* m_bssAddr;
    char m_flags;

    static gfModule* create(void* heap, void* buffer, size_t size);
    static gfModule* create(gfModule* module, void* buffer, size_t size);
};

class gfModuleInfo {
public:
    gfModule* m_module;
    int m_buffer;
    int m_size;
    // HYPOTHESIS: the image the module is linked in place on (0 when gfModule::create allocates it).
    gfModule* m_image;
    void* m_heap;
    // HYPOTHESIS: held by value; the manager resets it by assigning a fresh handle.
    gfFileIOHandle m_fileHandle;
    // HYPOTHESIS: how many requests hold the module; destroy unloads it when the last one lets go.
    u8 m_refCount;
    union {
        char m_flags;
        // HYPOTHESIS: names from the request, load and destroy paths.
        struct {
            u8 m_isRequested : 1;
            u8 m_isLinkRequested : 1;
            u8 m_isBufferReady : 1;
            u8 m_isLoaded : 1;
            u8 m_flag08 : 1;
            u8 m_isAllocated : 1;
            u8 m_flagLow : 2;
        };
    };
    char m_moduleName;
    char _30[33];

    gfModuleInfo();
    ~gfModuleInfo();
};
static_assert(sizeof(gfModuleInfo) == 60, "Class is wrong size!");

class gfModuleManager {

public:
    HeapType m_loadHeap;
    void* m_loadHeapAddr;
    gfModuleInfo m_moduleInfos[16];

    struct LoadRequestResult {
        void* _0;
    };

    gfModuleManager() {
        m_loadHeapAddr = NULL;
        for (u32 i = 0; i < 16; i++) {
            m_moduleInfos[i].m_module = NULL;
            m_moduleInfos[i].m_heap = NULL;
            m_moduleInfos[i].m_buffer = 0;
            m_moduleInfos[i].m_fileHandle = gfFileIOHandle();
            m_moduleInfos[i].m_image = NULL;
            m_moduleInfos[i].m_isLinkRequested = false;
            m_moduleInfos[i].m_isRequested = m_moduleInfos[i].m_isBufferReady = m_moduleInfos[i].m_isLoaded =
                m_moduleInfos[i].m_flag08 = false;
            m_moduleInfos[i].m_isAllocated = true;
            m_moduleInfos[i].m_moduleName = 0;
        }
        // HYPOTHESIS: 0xFF = no load heap chosen yet.
        m_loadHeap = static_cast<HeapType>(0xFF);
    }

    static void create();
    void update();
    void setTempolaryLoadHeap(HeapType heapType);
    // HYPOTHESIS: true when the module was found.
    bool destroy(const char* moduleName);
    // HYPOTHESIS: destroy without the result (map name removeModule).
    void removeModule(const char* moduleName);
    void loadModuleRequestOnImage(const char* moduleName, HeapType heapType, gfModuleHeader* moduleHeader, int* nodeSize);
    bool isLoaded(const char* moduleName);
    static void loadModuleRequest(LoadRequestResult*, gfModuleManager*, const char* moduleName, HeapType heapType, bool, bool);

    static gfModuleManager* getInstance();
};
static_assert(sizeof(gfModuleManager) == 968, "Class is wrong size!");

extern gfModuleManager* g_gfModuleManager;
