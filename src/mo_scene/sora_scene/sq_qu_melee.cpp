#define GF_SEQUENCE_PURE_VIRTUALS // opt-in: see include/gf/gf_scene.h
#include <gf/gf_application.h>
#include <gm/gm_result_info.h>
#include <gf/gf_scene.h>
#include <gm/gm_global.h>
#include <sq/sq_global.h>
#include <sq/sq_qu_melee.h>
#include <sq/sq_setup.h>
#include <sr/sr_common.h>
#include <types.h>


static u8 s_handicap;

sqQuMelee* sqQuMelee::create() {
    return new (Heaps::GlobalMode) sqQuMelee("sqQuMelee");
}

void sqQuMelee::start() {
    m_state = 0;
    m_savedAppFlag = g_gfApplication->unk110[0] != 0;
    g_GameGlobal->initSelCharData();
    s_handicap = g_GameGlobal->m_setRule->m_handicap;
    g_GameGlobal->m_setRule->m_handicap = 0;
}

void gmMeleeDest(bool isStamina, bool isOnline);
extern "C" void fn_1_3D2D8();
extern "C" void fn_1_24860(void*, int);

// The sequence of the quick melee ("Quick Melee" of the Wi-Fi rules menu): rule, entry, character and stage select,
// the melee itself and the result.
void sqQuMelee::setNext() {
    gfSceneManager* mgr = gfSceneManager::getInstance();

    int repeat = 1;
    while (repeat) {
        repeat = 0;
        switch (m_state) {
        default:
            m_state = 0;
        case 0:
            g_gfApplication->unk110[0] = 0;
            m_state = 1;
            m_nextState = 3;
            m_sceneArg = 0;
            m_memoryLayout = 2;
            repeat = 1;
            break;
        case 1:
            mgr->setNextScene("scMemoryChange", m_memoryLayout);
            m_state = 2;
            break;
        case 2:
            repeat = 1;
            m_state = m_nextState;
            break;
        case 3:
            mgr->setNextScene("scQMSetting", m_sceneArg);
            m_state = 4;
            break;
        case 4:
            switch (mgr->unk1) {
            case 0: m_state = 18; break;
            case 1: m_state = 5; m_sceneArg = 0; break;
            }
            repeat = 1;
            break;
        case 5:
            mgr->setNextScene("scQMEntry", m_sceneArg);
            m_state = 6;
            break;
        case 6:
            switch (mgr->unk1) {
            case 0: m_state = 3; m_sceneArg = 1; break;
            case 1: m_state = 7; break;
            }
            repeat = 1;
            break;
        case 7:
            ((char*)g_GameGlobal->m_selCharData)[3] = ((char*)g_GameGlobal->m_tournamentData)[2];
            ((char*)g_GameGlobal->m_selCharData)[4] = 1;
            ((char*)g_GameGlobal->m_selCharData)[8] = 0;
            m_state = 1;
            m_nextState = 8;
            m_memoryLayout = 13;
            repeat = 1;
            break;
        case 8:
            fn_1_3D2D8();
            mgr->setNextScene("scSelctCharacter", 0);
            m_state = 9;
            break;
        case 9:
            switch (mgr->unk1) {
            case 0:
                m_state = 5;
                m_sceneArg = ((unsigned char*)g_GameGlobal->m_selCharData)[5] + 2;
                break;
            case 1:
                m_state = 10;
                ((char*)g_GameGlobal->m_tournamentData)[2] = ((char*)g_GameGlobal->m_selCharData)[3];
                break;
            }
            repeat = 1;
            break;
        case 10:
            mgr->setNextScene("scSelStage", 0);
            ((char*)g_GameGlobal->m_selCharData)[4] = 1;
            m_state = 11;
            break;
        case 11:
            switch (mgr->unk1) {
            case 0:
                ((char*)g_GameGlobal->m_selCharData)[3] = ((char*)g_GameGlobal->m_tournamentData)[2];
                ((char*)g_GameGlobal->m_selCharData)[4] = 1;
                ((char*)g_GameGlobal->m_selCharData)[8] = 0;
                m_state = 8;
                break;
            case 1:
            case 3: {
                int val = 0;
                if (mgr->unk1 == 3) val = 0x35;
                m_state = 12;
                fn_1_24860(this, val);
                break;
            }
            case 2: break;
            }
            repeat = 1;
            break;
        case 12:
            m_state = 1;
            repeat = 1;
            m_nextState = 13;
            m_memoryLayout = 0;
            break;
        case 13:
            g_gfApplication->unk110[0] = m_savedAppFlag;
            mgr->setNextScene("scMelee", 0);
            m_state = 14;
            break;
        case 14:
            m_state = 15;
            repeat = 1;
            g_gfApplication->unk110[0] = 0;
            break;
        case 15: {
            gmGlobalModeMelee* melee = g_GameGlobal->m_modeMelee;
            gmResultInfo* result = g_GameGlobal->m_resultInfo;
            melee->m_meleeInitData.m_gameMode = 32;
            melee->m_meleeInitData.m_stageKind = 40;
            melee->m_meleeInitData.m_timeLimitFrames = 0;
            melee->m_meleeInitData.m_itemFrequency = 0;
            if (melee->m_meleeInitData.m_gameRule == 1) {
                result->m_stockCount = g_GameGlobal->m_setRule->m_stockCount;
            }
            gmMeleeDest(false, false);
            m_state = 1;
            repeat = 1;
            m_nextState = 16;
            m_memoryLayout = 3;
            break;
        }
        case 16:
            mgr->setNextScene("scVsResult", 0);
            m_state = 17;
            break;
        case 17:
            m_state = 1;
            repeat = 1;
            m_nextState = 5;
            m_sceneArg = 1;
            m_memoryLayout = 2;
            break;
        case 18:
            g_GameGlobal->m_setRule->m_handicap = s_handicap;
            mgr->setNextSequence("sqPrizeCheck", 5);
            m_state = 19;
            break;
        }
    }
}

void sqQuMelee::exit() {
    g_gfApplication->unk110[0] = m_savedAppFlag;
}

extern "C" void fn_80055760(u16 stageKind, u8 subStageKind); // gmSetStageExSetting

// Sets up the match of the quick brawl from the select screens: the rule of the rule settings, the stage (the given
// one, or the chosen one), the items of the menu settings, and the players that take part.
extern "C" void fn_1_24860(void*, int stageKind) {
    gmGlobalModeMelee* mode = sqGetModeMelee(g_GameGlobal);
    gmSelCharData* selChar = sqGetSelCharData(g_GameGlobal);
    gmSelStageData* selStage = g_GameGlobal->m_selStageData;
    gmGlobalRecord::MenuData* menu = g_GameGlobal->getGlobalRecordMenuDatap();
    gmInitGlobalModeMelee(mode);
    mode->gmSetRuleToGlobalModeMelee();
    mode->m_meleeInitData.m_gameMode = 0;
    mode->m_meleeInitData.m_gameRule = g_GameGlobal->m_setRule->m_rule;
    if (stageKind == 0) {
        // BYTES: gmSelStageData declares the stage as a bit field of an enum, the original reads a halfword.
        stageKind = *reinterpret_cast<u16*>(reinterpret_cast<u8*>(selStage) + 0x22);
    }
    mode->m_meleeInitData.m_stageKind = stageKind;
    fn_80055760(stageKind, selStage->m_subStageKind);
    gmItSwitch* items = gmGetItemSwitchData_NormalStage__Fi(mode->m_meleeInitData.m_stageKind);
    mode->m_meleeInitData.m_itSwitch.m_item.m_mask = items->m_item.m_mask;
    mode->m_meleeInitData.m_itSwitch.m_pokemon.m_mask = items->m_pokemon.m_mask;
    mode->m_meleeInitData.m_itSwitch.m_assist.m_mask = items->m_assist.m_mask;
    mode->m_meleeInitData.m_itSwitch.m_item.m_mask &= menu->m_itemSwitch.m_mask;
    mode->m_meleeInitData.m_itemFrequency = menu->m_itemFrequency;
    mode->m_meleeInitData.m_numPlayers = 0;
    for (int i = 0; i < 4; i++) {
        if (selChar->m_playersInitData[i].m_state != 3) {
            mode->m_playersInitData[i].m_characterKind = selChar->m_playersInitData[i].m_characterKind;
            mode->m_playersInitData[i].m_state = selChar->m_playersInitData[i].m_state;
            mode->m_playersInitData[i].m_teamNo = selChar->m_playersInitData[i].m_teamNo;
            mode->m_playersInitData[i].m_colorFileNo = sqGetColorFileNo(mode->m_playersInitData[i].m_characterKind, (u8)selChar->m_playersInitData[i].m_colorFileNo);
            mode->m_playersInitData[i].m_colorNo = selChar->m_playersInitData[i].m_colorFileNo;
            mode->m_playersInitData[i].m_nameIndex = selChar->m_playersInitData[i].m_nameIndex;
            mode->m_playersInitData[i].m_controllerNo = selChar->m_playersInitData[i].m_controllerNo;
            mode->m_playersInitData[i].m_playerId = i;
            mode->m_playersInitData[i].m_startPointIdx = mode->m_meleeInitData.m_numPlayers;
            mode->m_playersInitData[i].m_stockCount = -1;
            mode->m_playersInitData[i].m_startDamage = 0;
            if (mode->m_meleeInitData.m_gameRule == 1) {
                mode->m_playersInitData[i].m_stockCount = g_GameGlobal->m_setRule->m_stockCount;
            }
            mode->m_meleeInitData.m_numPlayers++;
        }
    }
    fn_8010F960(mode->m_meleeInitData.m_stageKind, &mode->m_meleeInitData.m_subStageKind, &mode->m_meleeInitData.unk54, 0);
}

