#pragma once

#include <StaticAssert.h>
#include <gf/gf_scene.h>
#include <types.h>

class sqTargetBreak : public gfSequence {
public:
    s32 m_state;
    s32 m_nextState;      // 0xC the state to go to after the memory change
    u8 m_memoryLayout;    // 0x10
    char _pad11[3];
    s32 m_sceneArg;       // 0x14 HYPOTHESIS: the level / menu layout that start read from the scene manager
    u8 m_savedAppFlag;    // 0x18 the byte of gfApplication that start saved (the sequence gives it back)
    u8 m_restartFlag;     // 0x19 set when the result screen asked to try the level again
    u8 unk1A[0x2];
    s32 m_savedPad;       // 0x1C

    static sqTargetBreak* create();
    sqTargetBreak(const char* name) : gfSequence(name), m_state(0), m_savedPad(0) { }
    virtual void start();
    virtual void setNext();
    virtual void exit();
};
static_assert(sizeof(sqTargetBreak) == 0x20, "Class is wrong size!");
