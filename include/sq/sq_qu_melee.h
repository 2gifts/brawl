#pragma once

#include <StaticAssert.h>
#include <gf/gf_scene.h>
#include <types.h>

class sqQuMelee : public gfSequence {
public:
    s32 m_state;
    s32 m_nextState;     // 0xC the state to go to after the memory change
    u8 m_memoryLayout;   // 0x10
    s32 m_sceneArg;      // 0x14 the argument of the next scene
    u8 m_savedAppFlag;   // 0x18 the byte of gfApplication that start saved (exit gives it back)

    static sqQuMelee* create();
    sqQuMelee(const char* name) : gfSequence(name), m_state(0) { }
    virtual void start();
    virtual void setNext();
    virtual void exit();
};
static_assert(sizeof(sqQuMelee) == 0x1C, "Class is wrong size!");
