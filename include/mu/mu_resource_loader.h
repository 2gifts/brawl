#pragma once

#include <StaticAssert.h>
#include <gf/gf_file_io_handle.h>
#include <sr/sr_common.h>
#include <types.h>

class scResourceLoader;
class gfArchive;

// A resource loader of the scene module that reads a pack of files (it starts with a file handle).
class scResourceLoader {
public:
    gfFileIOHandle m_handle;            // 0x00
    u32 m_unk04;
    u32 m_unk08;
    u32 m_unk0C;
    u32 m_unk10;
    u32 m_unk14;
    u32 m_unk18;
    u8 m_flagA : 1;                     // 0x1C
    u8 m_flagB : 1;
    u8 m_flagC : 1;
    u8 m_flagD : 5;
    u8 m_unk1D[3];
    scResourceLoader() {
        m_unk04 = 0;
        m_unk08 = 0;
        m_unk0C = 0;
        m_unk10 = 0;
        m_flagA = 0;
        m_unk18 = 0;
        m_flagB = 0;
        m_unk14 = 0xFF;
        m_flagC = 0;
    }
    ~scResourceLoader() { freeResource(); }
    void* loadResourceFullWork(Heaps::HeapType heap, const char* path, gfArchive* archive, int size);
    bool isLoaded();
    void freeResource();
};
