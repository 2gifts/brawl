#pragma once

#include <StaticAssert.h>
#include <gf/gf_scene.h>
#include <types.h>

class sqHomerun : public gfSequence {
public:
    u32 m_state;          // a switch on the unsigned value
    s32 m_nextState;      // 0xC the state to go to after the memory change
    u8 m_memoryLayout;    // 0x10
    u8 m_savedAppFlag;    // 0x11 the byte of gfApplication that start saved (the sequence gives it back)
    u8 m_restartFlag;     // 0x12 set when the result screen asked to try again
    u8 m_isSingle;       // 0x13 only one player takes part
    u8 m_isCombi;        // 0x14 HYPOTHESIS: several players throw together (copied to the melee data)
    s32 m_turn;           // 0x18 HYPOTHESIS: the index of the player (team) that has the turn
    s32 m_playerCount;    // 0x1C the number of players that take part
    s32 m_round;          // 0x20 HYPOTHESIS: the round (second pass of the same players)

    static sqHomerun* create();
    sqHomerun(const char* name) : gfSequence(name), m_state(0) { }
    virtual void start();
    virtual void setNext();
    virtual void exit();
    // HYPOTHESIS: sets up the melee data of the next turn (virtual slot 4; the vtable of the original has it).
    virtual void setupRound();
};
static_assert(sizeof(sqHomerun) == 0x24, "Class is wrong size!");
