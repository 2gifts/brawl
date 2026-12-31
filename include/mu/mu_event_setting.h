#pragma once

#include <StaticAssert.h>
#include <types.h>

// What the scene gives to the task, and what it keeps of the choice: the event that the cursor is on, the level, the players
// and their pads.
// HYPOTHESIS: the names follow how the menu uses the fields.
struct muEventSetting {
    int m_cursor;               // 0x00 the place of the event in the list
    struct {                    // HYPOTHESIS: the two are a struct of their own (they are copied as a unit)
        int m_level;                // 0x04 the level (0 ... 2; 3: none)
        int m_playerCount;          // 0x08 how many players are in the menu
    };
    int m_pad[2];               // 0x0C the pad of each player (-1: there is none)
    int m_name[2];              // 0x14 the name that each player picked (-1: none)
    int m_eventNo;              // 0x1C the event (the number the game uses for it)
    bool m_unk20;               // 0x20
};
static_assert(sizeof(muEventSetting) == 0x24, "Class is wrong size!");
