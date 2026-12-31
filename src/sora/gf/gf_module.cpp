#include <types.h>
#include <gf/gf_module.h>
#include <cstring>
#include <gf/gf_heap_manager.h>
#include <gf/gf_memory_pool.h>
#include <revolution/BASE/PPCArch.h>
#include <revolution/OS/OSError.h>
#include <revolution/OS/OSLink.h>

struct OSImportInfo {
    u32 id;
    u32 offset;
};

extern "C" void OSLinkFixed(gfModuleHeader* header, void* bss);

gfModuleManager* g_gfModuleManager;

// Returns the address of the first executable section (.text): the section table holds absolute addresses once the
// module is linked (it then lies above the header), offsets from the header before that.
u32 gfModuleHeader::getTextSectionAddr() {
    u32 secOffset;
    u32 addr = 0;
    u32 offset = sectionInfoOffset;
    u32* section;
    bool linked = false;
    u32 num = numSections;
    if (reinterpret_cast<u32>(this) < offset) {
        linked = true;
        section = reinterpret_cast<u32*>(offset);
    } else {
        section = reinterpret_cast<u32*>(reinterpret_cast<u8*>(this) + offset);
    }
    for (u32 i = 0; i < num; i++) {
        secOffset = section[0];
        if (secOffset & 1) {
            addr = secOffset & ~1;
            if (!linked) {
                addr += reinterpret_cast<u32>(this);
            }
            break;
        }
        section += 2;
    }
    return addr;
}

gfModule* gfModule::create(void* heap, void* buffer, size_t size) {
    u32 bufSize = static_cast<gfModuleHeader*>(buffer)->bssSize + static_cast<gfModuleHeader*>(buffer)->commandOffset + 0x40;
    gfModule* module = static_cast<gfModule*>(gfMemoryPool::alloc(heap, bufSize + 0x8C, 0x20));
    if (module == NULL) {
        reinterpret_cast<gfMemoryPool*>(heap)->dump();
        OSReport("gfModule::create Error : Can't Alloc Heap Buffer %08x %08x %08x\n", bufSize + 0x8C, bufSize, size);
        PPCHalt();
    }
    gfModuleHeader* src = static_cast<gfModuleHeader*>(buffer);
    void* bss;
    u32 fixSize = src->commandOffset;
    u32 impSize = src->impSize;
    u32 impOffset = src->impOffset;
    gfModuleHeader* header = reinterpret_cast<gfModuleHeader*>(((u32)module + sizeof(gfModule) + 0x1F) & ~0x1F);
    bss = reinterpret_cast<void*>(((u32)header + fixSize + 0x1F) & ~0x1F);
    memcpy(header, src, fixSize);
    s32 diff = (u32)src - (u32)header;
    header->relOffset = diff + src->relOffset;
    header->impOffset = diff + src->impOffset;
    OSImportInfo* imp = reinterpret_cast<OSImportInfo*>((u32)src + src->impOffset);
    for (OSImportInfo* end = reinterpret_cast<OSImportInfo*>((u32)imp + impSize); imp < end; imp++) {
        imp->offset += diff;
    }
    OSReport("\x1B[34m <<gfModule>> create Instance (adr:0x%08x  size: 0x%08x text:0x%08x) \x1B[00m \n", header, bufSize + 0x8C, header->getTextSectionAddr());
    if (module != NULL) {
        module->m_flags &= ~0xC0;
        module->m_header = header;
        module->m_bssAddr = bss;
        OSLinkFixed(header, bss);
    }
    header->impOffset = (u32)header + impOffset;
    imp = reinterpret_cast<OSImportInfo*>(header->impOffset);
    for (OSImportInfo* end = reinterpret_cast<OSImportInfo*>((u32)imp + impSize); imp < end; imp++) {
        imp->offset += (u32)header;
    }
    return module;
}

// Like create, but the module is built in place on memory the caller owns (nothing is allocated).
gfModule* gfModule::create(gfModule* module, void* buffer, size_t size) {
    if (module == NULL) {
        PPCHalt();
    }
    gfModuleHeader* src = static_cast<gfModuleHeader*>(buffer);
    void* bss;
    u32 impSize;
    u32 impOffset;
    gfModuleHeader* header = reinterpret_cast<gfModuleHeader*>(((u32)module + sizeof(gfModule) + 0x1F) & ~0x1F);
    impSize = src->impSize;
    impOffset = src->impOffset;
    bss = reinterpret_cast<void*>(((u32)header + src->commandOffset + 0x1F) & ~0x1F);
    memcpy(header, src, src->commandOffset);
    s32 diff = (u32)src - (u32)header;
    header->relOffset = diff + src->relOffset;
    header->impOffset = diff + src->impOffset;
    OSImportInfo* imp = reinterpret_cast<OSImportInfo*>((u32)src + src->impOffset);
    OSImportInfo* end = reinterpret_cast<OSImportInfo*>((u32)imp + impSize);
    for (; imp < end; imp++) {
        imp->offset += diff;
    }
    // HYPOTHESIS: the argument of a report like the one in create; the report itself is compiled out here.
    header->getTextSectionAddr();
    if (module != NULL) {
        module->m_header = header;
        module->m_flags &= ~0xC0;
        module->m_bssAddr = bss;
        OSLinkFixed(header, bss);
    }
    header->impOffset = (u32)header + impOffset;
    imp = reinterpret_cast<OSImportInfo*>(header->impOffset);
    end = reinterpret_cast<OSImportInfo*>((u32)imp + impSize);
    for (; imp < end; imp++) {
        imp->offset += (u32)header;
    }
    return module;
}

void gfModuleManager::create() {
    if (g_gfModuleManager == NULL) {
        g_gfModuleManager = new (Heaps::SystemFW) gfModuleManager;
    }
}

gfModuleInfo::gfModuleInfo() { }

gfModuleInfo::~gfModuleInfo() { }

void gfModuleManager::setTempolaryLoadHeap(HeapType heapType) {
    m_loadHeapAddr = gfHeapManager::getHeap(heapType);
    m_loadHeap = heapType;
}

// Finishes the pending requests: once a module file is read it is kept, and linked at once when the request asked
// for that (its prolog runs and the file buffer is given back).
void gfModuleManager::update() {
    gfModuleInfo* info = m_moduleInfos;
    for (int i = 0; i < 16; i++, info++) {
        if (info->m_isRequested && !info->m_isLoaded && info->m_fileHandle.isReady() &&
            info->m_fileHandle.getReturnStatus() == 0) {
            info->m_isBufferReady = true;
            info->m_buffer = reinterpret_cast<int>(info->m_fileHandle.getBuffer());
            info->m_size = info->m_fileHandle.getSize();
            if (info->m_isLinkRequested) {
                void* buffer = reinterpret_cast<void*>(info->m_buffer);
                if (info->m_image == NULL) {
                    info->m_module = gfModule::create(info->m_heap, buffer, info->m_size);
                    info->m_isAllocated = true;
                } else {
                    info->m_module = gfModule::create(info->m_image, buffer, info->m_size);
                    info->m_isAllocated = false;
                }
                gfModule* module = info->m_module;
                if (!((u8)module->m_flags >> 7 & 1)) {
                    module->m_flags |= 0x80;
                    reinterpret_cast<void (*)()>(module->m_header->prologOffset)();
                }
                gfHeapManager::free(reinterpret_cast<void*>(info->m_buffer));
                info->m_buffer = 0;
            }
            info->m_fileHandle.release();
            info->m_isLoaded = true;
        }
    }
}

// HYPOTHESIS: inline lookups of the request path (no copies are emitted): the slot holding a module and the first
// free slot, -1 when there is none.
static inline int findModuleInfo(gfModuleManager* manager, gfModuleInfo* infos, const char* moduleName) {
    const char* name = &manager->m_moduleInfos[0].m_moduleName;
    gfModuleInfo* info = infos;
    for (int i = 0; i < 16; i++, info++, name += sizeof(gfModuleInfo)) {
        if (info->m_isBufferReady && strcmp(name, moduleName) == 0) {
            return i;
        }
    }
    return -1;
}

static inline int findFreeModuleInfo(gfModuleInfo* infos) {
    gfModuleInfo* info = infos;
    for (int i = 0; i < 16; info++, i++) {
        if (!info->m_isBufferReady) {
            return i;
        }
    }
    return -1;
}

// The slot of a module. A module that has none yet gets the first free slot, set up for a new request.
static inline gfModuleInfo* entryModuleInfo(gfModuleManager* manager, gfModuleInfo* infos, const char* moduleName) {
    gfModuleInfo* info;
    int index = findModuleInfo(manager, infos, moduleName);
    if (index != -1) {
        info = &manager->m_moduleInfos[index];
    } else {
        info = &manager->m_moduleInfos[findFreeModuleInfo(infos)];
        info->m_module = NULL;
        info->m_heap = NULL;
        info->m_buffer = 0;
        info->m_fileHandle = gfFileIOHandle();
        info->m_isLinkRequested = false;
        info->m_isRequested = info->m_isBufferReady = info->m_isLoaded = info->m_flag08 = false;
        info->m_isAllocated = true;
        info->m_moduleName = 0;
        info->m_image = NULL;
        info->m_heap = NULL;
        info->m_isRequested = true;
        info->m_isBufferReady = true;
        info->m_refCount = 0;
        strncpy(&info->m_moduleName, moduleName, 0x1F);
    }
    return info;
}

// HYPOTHESIS: both request functions reach entryModuleInfo through one more inline level. Only then are the lookup's
// loop variables numbered after the slot pointer, which is the register order of loadModuleRequest.
static inline gfModuleInfo* requestModuleInfo(gfModuleManager* manager, const char* moduleName) {
    gfModuleInfo* infos = manager->m_moduleInfos;
    return entryModuleInfo(manager, infos, moduleName);
}

// Finds the slot of a module (or takes a free one) and starts reading "dvd:/module/<name>" for the first request.
void gfModuleManager::loadModuleRequest(LoadRequestResult* result, gfModuleManager* manager, const char* moduleName,
                                        HeapType heapType, bool link, bool cached) {
    void* heap = gfHeapManager::getHeap(heapType);
    gfModuleInfo* info = requestModuleInfo(manager, moduleName);
    if (++info->m_refCount == 1) {
        char path[0x40];
        strcpy(path, "dvd:/module/");
        strncat(path, moduleName, 0x20);
        info->m_heap = heap;
        info->m_isLinkRequested = link;
        if (cached) {
            info->m_fileHandle.readRequestCached(path, manager->m_loadHeap, 0, 0);
        } else {
            info->m_fileHandle.readRequest(path, manager->m_loadHeap, 0, 0);
        }
    }
    result->_0 = info;
}

// Like loadModuleRequest, but the module image is already in memory: the first request links it at once and runs its
// prolog.
void gfModuleManager::loadModuleRequestOnImage(const char* moduleName, HeapType heapType, gfModuleHeader* moduleHeader,
                                               int* nodeSize) {
    void* heap = gfHeapManager::getHeap(heapType);
    gfModuleInfo* info = requestModuleInfo(this, moduleName);
    if (++info->m_refCount == 1) {
        // HYPOTHESIS: the path is built as in loadModuleRequest but nothing reads it here.
        char path[0x40];
        strcpy(path, "dvd:/module/");
        strncat(path, moduleName, 0x20);
        info->m_heap = heap;
        info->m_isLinkRequested = true;
        info->m_isBufferReady = true;
        info->m_buffer = reinterpret_cast<int>(moduleHeader);
        info->m_size = reinterpret_cast<int>(nodeSize);
        info->m_isLoaded = true;
        if (info->m_image == NULL) {
            info->m_module = gfModule::create(info->m_heap, moduleHeader, info->m_size);
            info->m_isAllocated = true;
        } else {
            info->m_module = gfModule::create(info->m_image, moduleHeader, info->m_size);
            info->m_isAllocated = false;
        }
        gfModule* module = info->m_module;
        if (!((u8)module->m_flags >> 7 & 1)) {
            module->m_flags |= 0x80;
            reinterpret_cast<void (*)()>(module->m_header->prologOffset)();
        }
        info->m_buffer = 0;
    }
}

bool gfModuleManager::isLoaded(const char* moduleName) {
    gfModuleInfo* info = m_moduleInfos;
    bool loaded = false;

    for (u32 i = 0; i < 16; i++, info++) {
        if (strcmp(&info->m_moduleName, moduleName) == 0) {
            loaded = (m_moduleInfos[i].m_flags >> 4) & 1;
            break;
        }
    }
    return loaded;
}

bool gfModuleManager::destroy(const char* moduleName) {
    bool result = false;
    gfModuleInfo* info = m_moduleInfos;
    for (u32 i = 0; i < 16; i++, info++) {
        if (strncmp(&info->m_moduleName, moduleName, 0x1F) == 0) {
            if (info->m_refCount > 1) {
                info->m_refCount--;
            } else {
                info->m_isBufferReady = false;
                gfModule* module = info->m_module;
                if (module != NULL) {
                    if (!((module->m_flags >> 6) & 1)) {
                        module->m_flags |= 0x40;
                        reinterpret_cast<void (*)()>(module->m_header->epilogOffset)();
                    }
                    if (info->m_isAllocated) {
                        module = info->m_module;
                        if (module != NULL) {
                            OSUnlink(module->m_header);
                            delete module;
                        }
                    }
                    info->m_module = NULL;
                }
                info->m_module = NULL;
                info->m_heap = NULL;
                info->m_buffer = 0;
                info->m_fileHandle = gfFileIOHandle();
                info->m_image = NULL;
                info->m_isLinkRequested = false;
                info->m_isRequested = info->m_isBufferReady = info->m_isLoaded = info->m_flag08 = false;
                info->m_isAllocated = true;
                info->m_moduleName = 0;
                info->m_refCount = 0;
            }
            result = true;
            break;
        }
    }
    return result;
}

void gfModuleManager::removeModule(const char* moduleName) {
    gfModuleInfo* info = m_moduleInfos;
    for (u32 i = 0; i < 16; i++, info++) {
        if (strncmp(&info->m_moduleName, moduleName, 0x1F) == 0) {
            if (info->m_refCount > 1) {
                info->m_refCount--;
            } else {
                info->m_isBufferReady = false;
                gfModule* module = info->m_module;
                if (module != NULL) {
                    if (!((module->m_flags >> 6) & 1)) {
                        module->m_flags |= 0x40;
                        reinterpret_cast<void (*)()>(module->m_header->epilogOffset)();
                    }
                    if (info->m_isAllocated) {
                        module = info->m_module;
                        if (module != NULL) {
                            OSUnlink(module->m_header);
                            delete module;
                        }
                    }
                    info->m_module = NULL;
                }
                info->m_module = NULL;
                info->m_heap = NULL;
                info->m_buffer = 0;
                info->m_fileHandle = gfFileIOHandle();
                info->m_image = NULL;
                info->m_isLinkRequested = false;
                info->m_isRequested = info->m_isBufferReady = info->m_isLoaded = info->m_flag08 = false;
                info->m_isAllocated = true;
                info->m_moduleName = 0;
                info->m_refCount = 0;
            }
            break;
        }
    }
}
