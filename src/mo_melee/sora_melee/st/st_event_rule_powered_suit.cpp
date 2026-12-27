#include <ft/ft_manager.h>
#include <gm/gm_global.h>
#include <st/st_event_rule.h>
#include <types.h>

// What the coroutine hands out: the initial value, then one for every place it waits at.
#pragma explicit_zero_data on
static u32 s_yieldStart = 0;
#pragma explicit_zero_data reset
static u32 s_yield1 = 1;
static u32 s_yield2 = 1;
static u32 s_yield3 = 1;

stEventRulePoweredSuit::stEventRulePoweredSuit() : stEventRule(1) {
    unk10 = s_yieldStart;
    unk14 = 0;
}

stEventRulePoweredSuit::~stEventRulePoweredSuit() { }

// A coroutine, called every frame: it waits until a human player's fighter is number 1 (HYPOTHESIS: Zero Suit Samus),
// then decides the event 60 frames later. unk14 is the __LINE__ of the original source that it goes on at.
bool stEventRulePoweredSuit::chechEventRule() {
    switch (unk14) {
    case 0:
        unk10 = s_yield1;
        unk14 = 42;
    case 69:
    case 42:
        for (int i = 0; i < 4; i++) {
            if (g_GameGlobal->m_modeMelee->m_playersInitData[i].m_state == 0) {
                int entryId = g_ftManager->getEntryId(i);
                if (g_ftManager->isValidEntryId(entryId)) {
                    if ((u8)g_ftManager->getCurrentFighterNo(entryId) == 1) {
                        goto found;
                    }
                }
            }
        }
        unk10 = s_yield2;
        unk14 = 69;
        goto yield;
    found:
        unk18 = 60;
    case 78:
        while (unk18 >= 0) {
            unk18--;
            unk10 = s_yield3;
            unk14 = 78;
            goto yield;
        }
        unk8 = 7;
        unkC = 4;
        return true;
    }
yield:
    return false;
}
