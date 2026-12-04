#pragma once

#include <StaticAssert.h>
#include <gf/gf_scene.h>
#include <types.h>

class sqReplay : public gfSequence {
public:
    s32 m_state;
    s32 m_nextState;    // 0xC the state to go to after the memory change
    u8 m_memoryLayout;  // 0x10
    u8 m_flag;          // 0x11 HYPOTHESIS: set when the sequence has run the replay melee once
    u8 _pad12[2];

    static sqReplay* create();
    sqReplay(const char* name) : gfSequence(name), m_state(0) { }
    virtual void start();
    virtual void setNext();
    virtual void exit();
    void setupKumiteReplay();
    bool checkHomerunVirsusReplay();
};
static_assert(sizeof(sqReplay) == 0x14, "Class is wrong size!");
