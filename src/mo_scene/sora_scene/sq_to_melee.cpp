#define GF_SEQUENCE_PURE_VIRTUALS // opt-in: see include/gf/gf_scene.h
#include <gf/gf_scene.h>
#include <sq/sq_to_melee.h>
#include <sr/sr_common.h>
#include <types.h>
#include <gf/gf_application.h>
#include <gm/gm_global.h>
#include <gm/gm_result_info.h>
#include <sc/sc_sel_stage.h>
#include <sq/sq_global.h>
#include <sq/sq_setup.h>
#include <string.h>

// The two bss objects of the unit.
// HYPOTHESIS: s_selectFlag is set when the select screen ended with its second exit (mgr->unk1 == 3); it is also
// stored in the tournament data (+0x50A) and read again by fn_1_23270 (stage 0x35 instead of the chosen one).
static u8 s_selectFlag;
static scSelStage* s_selStage; // the stage select scene, found by start
sqToMelee* sqToMelee::create() {
    return new (Heaps::GlobalMode) sqToMelee("sqToMelee");
}

void sqToMelee::start() {
    m_state = 0;
    m_savedAppFlag = g_gfApplication->unk110Value != 0;
    g_GameGlobal->initSelCharData();
    scSelStage* scene = static_cast<scSelStage*>(gfSceneManager::getInstance()->searchScene("scSelStage"));
    s_selStage = scene;
    scene->unk3B0 = 0;
    memset(scene->unk3B8, 0, sizeof(scene->unk3B8));
    scene->unk440 = 0;
    scene->unk438 = 0;
    g_GameGlobal->m_tournamentData->unk509 = 0;
}


void gmMeleeDest(bool isStamina, bool isOnline);
extern "C" void fn_1_23270(void*);

// The sequence of the tournament (and of the other team melee variants): rule, entry, stage select and the melee itself.
void sqToMelee::setNext() {
    gfSceneManager* mgr = gfSceneManager::getInstance();
    int repeat = 1;
    while (repeat) {
        repeat = 0;
        switch (m_state) {
        default:
            m_state = 0;
        case 0:
            g_gfApplication->unk110Value = 0;
            m_state = 1;
            repeat = 1;
            m_nextState = 3;
            m_sceneArg = 0;
            m_memoryLayout = 13;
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
            mgr->setNextScene("scTourRule", m_sceneArg);
            m_state = 4;
            break;
        case 4:
            switch (mgr->unk1) {
            case 0: m_state = 19; break;
            case 1: m_state = 5; break;
            case 2: m_state = 7; break;
            }
            repeat = 1;
            break;
        case 5:
            mgr->setNextScene("scSelStage", 0);
            *((unsigned char*)g_GameGlobal->m_selCharData + 4) = 3;
            s_selStage->unk448 = 1;
            s_selStage->m_mode = 0;
            m_state = 6;
            break;
        case 6:
            switch (mgr->unk1) {
            case 0:
                m_state = 3;
                m_sceneArg = 1;
                break;
            case 1:
            case 3: {
                int flag = mgr->unk1 == 3;
                s_selectFlag = flag;
                *((unsigned char*)g_GameGlobal->m_tournamentData + 0x50a) = flag;
                m_state = 3;
                m_sceneArg = 2;
                break;
            }
            }
            repeat = 1;
            break;
        case 7:
            m_state = 8;
            repeat = 1;
            m_sceneArg = 0;
            break;
        case 8:
            mgr->setNextScene("scTourEntry", m_sceneArg);
            m_state = 9;
            break;
        case 9:
            switch (mgr->unk1) {
            case 0:
                switch (*((unsigned char*)g_GameGlobal->m_tournamentData + 5)) {
                case 0:
                    m_state = 10;
                    s_selStage->m_mode = 1;
                    break;
                case 1: {
                    unsigned char* p = (unsigned char*)g_GameGlobal->m_selCharData;
                    int missing = 0;
                    if (p[0xb9] == 0) missing = 1;
                    else if (p[0x115] == 0) missing = 1;
                    else if (p[0x171] == 0) missing = 1;
                    else if (p[0x1cd] == 0) missing = 1;
                    if (missing == 0) {
                        m_state = 10;
                        s_selStage->m_mode = 1;
                    } else {
                        m_state = 10;
                        s_selStage->m_mode = 0;
                    }
                    break;
                }
                case 2:
                    m_state = 13;
                    s_selStage->m_mode = 0;
                    break;
                }
                break;
            case 2:
                m_state = 3;
                m_sceneArg = 3;
                break;
            case 1:
                m_state = 3;
                m_sceneArg = 2;
                break;
            case 3:
                m_state = 19;
                break;
            }
            repeat = 1;
            break;
        case 10:
            repeat = 1;
            m_state = 11;
            break;
        case 11:
            mgr->setNextScene("scSelStage", 0);
            *((unsigned char*)g_GameGlobal->m_selCharData + 4) = 3;
            s_selStage->unk448 = 0;
            m_state = 12;
            break;
        case 12:
            switch (mgr->unk1) {
            case 0:
                *(short*)((char*)g_GameGlobal->m_selStageData + 0x22) = 1;
            case 1:
            case 3: {
                int flag = mgr->unk1 == 3;
                s_selectFlag = flag;
                *((unsigned char*)g_GameGlobal->m_tournamentData + 0x50a) = flag;
                m_state = 13;
                break;
            }
            }
            repeat = 1;
            break;
        case 13:
            fn_1_23270(this);
            m_state = 1;
            repeat = 1;
            m_nextState = 14;
            m_memoryLayout = 0;
            break;
        case 14:
            g_gfApplication->unk110Value = m_savedAppFlag;
            mgr->setNextScene("scMelee", 0);
            m_state = 15;
            break;
        case 15:
            repeat = 1;
            g_gfApplication->unk110Value = 0;
            m_state = 16;
            break;
        case 16: {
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
            m_nextState = 17;
            m_memoryLayout = 3;
            break;
        }
        case 17:
            mgr->setNextScene("scVsResult", 0);
            m_state = 18;
            break;
        case 18:
            m_state = 1;
            repeat = 1;
            m_nextState = 8;
            m_sceneArg = 1;
            m_memoryLayout = 13;
            break;
        case 19:
            g_gfApplication->unk110Value = m_savedAppFlag;
            mgr->setNextSequence("sqPrizeCheck", 4);
            s_selStage->unk448 = 1;
            s_selStage->m_mode = 0;
            s_selStage->setSelector(-1, 0xF0);
            m_state = 20;
            break;
        }
    }
}

void sqToMelee::exit() { }

extern "C" void fn_80055760(u16 stageKind, u8 subStageKind); // gmSetStageExSetting

// Sets up the match of the tournament from the select screens: the stage (the one that was chosen, or stage 0x35 after
// the second exit of the stage select), the items of the menu settings, and the players that take part.
extern "C" void fn_1_23270(void*) {
    gmGlobalModeMelee* mode = sqGetModeMelee(g_GameGlobal);
    gmSelCharData* selChar = sqGetSelCharData(g_GameGlobal);
    gmSelStageData* selStage = g_GameGlobal->m_selStageData;
    gmGlobalRecord::MenuData* menu = g_GameGlobal->getGlobalRecordMenuDatap();
    gmInitGlobalModeMelee(mode);
    mode->gmSetRuleToGlobalModeMelee();
    // BYTES: gmSelStageData declares the stage as a bit field of an enum, the original reads a halfword.
    u16 stageKind = s_selectFlag == 0 ? *reinterpret_cast<u16*>(reinterpret_cast<u8*>(selStage) + 0x22) : 0x35;
    mode->m_meleeInitData.m_stageKind = stageKind;
    fn_80055760(stageKind, selStage->m_subStageKind);
    mode->m_meleeInitData.m_gameMode = 1;
    mode->m_meleeInitData.m_isTeams = reinterpret_cast<bool&>(selChar->unk33);
    gmItSwitch* items = gmGetItemSwitchData_NormalStage__Fi(mode->m_meleeInitData.m_stageKind);
    mode->m_meleeInitData.m_itSwitch.m_item.m_mask = items->m_item.m_mask;
    mode->m_meleeInitData.m_itSwitch.m_pokemon.m_mask = items->m_pokemon.m_mask;
    mode->m_meleeInitData.m_itSwitch.m_assist.m_mask = items->m_assist.m_mask;
    mode->m_meleeInitData.m_itSwitch.m_item.m_mask &= menu->m_itemSwitch.m_mask;
    mode->m_meleeInitData.m_itemFrequency = menu->m_itemFrequency;
    mode->m_meleeInitData.m_numPlayers = 0;
    for (int i = 0; i < 4; i++) {
        if (selChar->m_playersInitData[i].m_state != 3) {
            int kind = selChar->m_playersInitData[i].m_characterKind;
            int costume = static_cast<u8>(selChar->m_playersInitData[i].m_colorFileNo);
            mode->m_playersInitData[i].m_state = selChar->m_playersInitData[i].m_state;
            mode->m_playersInitData[i].m_characterKind = kind;
            mode->m_playersInitData[i].m_teamNo = selChar->m_playersInitData[i].m_teamNo;
            mode->m_playersInitData[i].m_colorNo = costume;
            mode->m_playersInitData[i].m_colorFileNo = sqGetColorFileNo(kind, costume);
            mode->m_playersInitData[i].m_playerId = i;
            mode->m_playersInitData[i].m_startPointIdx = mode->m_meleeInitData.m_numPlayers;
            mode->m_playersInitData[i].m_startDamage = selChar->m_playersInitData[i].m_handicap;
            if (mode->m_meleeInitData.m_gameRule == 1) {
                mode->m_playersInitData[i].m_stockCount = g_GameGlobal->m_setRule->m_stockCount;
            }
            mode->m_meleeInitData.m_numPlayers++;
        }
    }
    fn_8010F960(mode->m_meleeInitData.m_stageKind, &mode->m_meleeInitData.m_subStageKind, &mode->m_meleeInitData.unk54, 0);
}
