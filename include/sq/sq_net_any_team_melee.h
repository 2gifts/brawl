#pragma once

#include <StaticAssert.h>
#include <gf/gf_scene.h>
#include <types.h>

class sqNetAnyTeamMelee : public gfSequence {
public:
    s32 m_state;
    s32 m_afterState;
    u8 m_savedOnline;
    u8 m_memoryLayout;
    u8 unk12[2];

    static sqNetAnyTeamMelee* create();
    sqNetAnyTeamMelee(const char* name) : gfSequence(name), m_state(0) { }
    virtual void start();
    virtual void setNext();
    virtual void exit();
    void setPracticeStart();
    void setMeleeStart();
};
static_assert(sizeof(sqNetAnyTeamMelee) == 0x14, "Class is wrong size!");
