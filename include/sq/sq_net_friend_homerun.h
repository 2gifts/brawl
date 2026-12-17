#pragma once

#include <StaticAssert.h>
#include <gf/gf_scene.h>
#include <types.h>

class sqNetFriendHomerun : public gfSequence {
public:
    s32 unk8;            // the state of the step machine of setNext
    s32 m_afterState;    // HYPOTHESIS: the state that follows the scene that setNext has started
    u8 m_memoryLayout;   // HYPOTHESIS: the memory layout that the next scene is started with
    u8 unk11;
    u8 unk12;
    u8 pad13;
    s32 unk14;
    s32 unk18;
    s32 unk1C;

    static sqNetFriendHomerun* create();
    sqNetFriendHomerun(const char* name) : gfSequence(name), unk8(0) { }
    virtual void start();
    virtual void setNext();
    virtual void exit();
};
static_assert(sizeof(sqNetFriendHomerun) == 0x20, "Class is wrong size!");
