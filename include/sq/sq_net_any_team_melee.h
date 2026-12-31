#pragma once

#include <StaticAssert.h>
#include <gf/gf_scene.h>
#include <types.h>

class sqNetAnyTeamMelee : public gfSequence {
public:
    s32 unk8;            // the state of the step machine of setNext
    s32 m_afterState;    // HYPOTHESIS: the state that follows the scene that setNext has started
    u8 unk10;            // the "online" flag of the application, saved by start
    u8 m_memoryLayout;   // HYPOTHESIS: the memory layout that the next scene is started with
    u8 unk12[0x2];

    static sqNetAnyTeamMelee* create();
    sqNetAnyTeamMelee(const char* name) : gfSequence(name), unk8(0) { }
    virtual void start();
    virtual void setNext();
    virtual void exit();
    void setPracticeStart();
    void setMeleeStart();
};
static_assert(sizeof(sqNetAnyTeamMelee) == 0x14, "Class is wrong size!");
