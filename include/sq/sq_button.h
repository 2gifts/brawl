#pragma once

#include <StaticAssert.h>
#include <gf/gf_scene.h>
#include <types.h>

class sqButton : public gfSequence {
public:
    s32 unk8;
    s32 m_nextState;  // 0xC the state to go to after the memory change
    u8 m_memoryLayout; // 0x10

    static sqButton* create();
    sqButton(const char* name) : gfSequence(name), unk8(0) { }
    virtual void start();
    virtual void setNext();
    virtual void exit();
};
static_assert(sizeof(sqButton) == 0x14, "Class is wrong size!");
