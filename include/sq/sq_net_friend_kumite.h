#pragma once

#include <StaticAssert.h>
#include <gf/gf_scene.h>
#include <types.h>

class sqNetFriendKumite : public gfSequence {
public:
    s32 unk8; // the state of the step machine of setNext
    s32 m_afterState; // HYPOTHESIS: the state that follows the scene that setNext has started
    u8 m_memoryLayout; // HYPOTHESIS: the memory layout that the next scene is started with
    u8 pad11[3];

    static sqNetFriendKumite* create();
    sqNetFriendKumite(const char* name) : gfSequence(name), unk8(0) { }
    virtual void start();
    virtual void setNext();
    virtual void exit();
};
static_assert(sizeof(sqNetFriendKumite) == 0x14, "Class is wrong size!");
