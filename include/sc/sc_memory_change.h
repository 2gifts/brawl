#pragma once

#include <StaticAssert.h>
#include <gf/gf_scene.h>
#include <types.h>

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
    // HYPOTHESIS: the parameter types (the character kind and the color file number).
    static void requestPreloadCharacter(int index, u32 kind, u32 color);
    virtual void start();
    virtual s32 process();
    virtual s32 exit();
};
static_assert(sizeof(scMemoryChange) == 0x3C, "Class is wrong size!");
