#define GM_SET_RULE_WHOLE_BYTE
#define SC_MELEE_FULL // opt-in: see include/st/loader/st_loader_player.h
#define GF_SEQUENCE_PURE_VIRTUALS // opt-in: see include/gf/gf_scene.h
#include <gf/gf_application.h>
#include <gf/gf_scene.h>
#include <gm/gm_common.h>
#include <gm/gm_set_rule.h>
#include <gm/gm_global.h>
#include <mu/wifi/mu_wifi_interface.h>
#include <nt/nt_etc_upload_eval.h>
#include <revolution/OS/OSError.h>
#include <sc/sc_memory_change.h>
#include <sq/sq_net_any_team_melee.h>
#include <sq/sq_setup.h>
#include <sr/sr_common.h>
#include <types.h>
#include <sq/sq_global.h>

sqNetAnyTeamMelee* sqNetAnyTeamMelee::create() {
    return new (Heaps::GlobalMode) sqNetAnyTeamMelee("sqNetAnyTeamMelee");
}

void sqNetAnyTeamMelee::start() {
    m_state = 0;
    m_afterState = 0;
    m_savedOnline = g_gfApplication->unk110[0] != 0;
    g_GameGlobal->initSelCharData();
}

// State 14 changes the memory layout. State 15 resumes at the saved destination.
void sqNetAnyTeamMelee::setNext() {
    gfSceneManager* mgr = gfSceneManager::getInstance();
    int again = 1;
    while (again) {
        again = 0;
        switch (m_state) {
        case 0: {
            g_gfApplication->unk110[0] = 0;
            gmRuleBackupForNet();
            gmSetRule* rule = sqGetSetRule(g_GameGlobal);
            rule->m_ruleByte = 0;
            rule->m_timeMinutes = 2;
            rule->m_handicap = 0;
            rule->m_damageRatio = 10;
            rule->m_stockTimeMinutes = 0;
            rule->m_isTeamAttack = false;
            rule->m_allowPause = false;
            rule->m_showScoreDisplay = false;
            rule->m_showDamageGauge = 1;
            m_state = 14;
            m_afterState = 1;
            m_memoryLayout = 13;
            again = 1;
            break;
        }
        case 1: {
            fn_1_3D2D8();
            mgr->setNextScene("scSelctCharacter", 0);
            sqGetSelCharData(g_GameGlobal)->_5[3] = 0;
            sqGetSelCharData(g_GameGlobal)->m_selCharType = 17;
            gmSelCharData* selChar = sqGetSelCharData(g_GameGlobal);
            selChar->_0[0] = gmGetMenuDecisionPad() + 1;
            m_state = 2;
            break;
        }
        case 2:
            switch (mgr->unk1) {
            default: case 0: m_afterState = 16; break;
            case 2: m_afterState = 17; break;
            case 1: m_afterState = 3; break;
            }
            again = 1;
            m_state = 14;
            if (m_afterState == 3) {
                m_memoryLayout = 13;
            } else {
                m_memoryLayout = 2;
            }
            break;
        case 3:
            mgr->setNextScene("scSelStage", 1);
            sqGetSelCharData(g_GameGlobal)->m_selCharType = 17;
            m_state = 4;
            break;
        case 4:
            switch (mgr->unk1) {
            default: case 0: m_state = 16; break;
            case 2: m_state = 17; break;
            case 1: case 3: m_state = 5; break;
            }
            again = 1;
            break;
        case 5:
            setPracticeStart();
            m_state = 14;
            again = 1;
            m_memoryLayout = 8;
            m_afterState = 6;
            break;
        case 6:
            mgr->setNextScene("scMelee", 0);
            m_state = 7;
            break;
        case 7:
            switch (mgr->unk1) {
            default: case 2: m_state = 8; break;
            case 3: m_afterState = 16; break;
            case 4: m_afterState = 17; break;
            case 5: m_afterState = 16; break;
            case 6: m_afterState = 17; break;
            }
            again = 1;
            if (m_state != 8) {
                m_state = 14;
                m_memoryLayout = 2;
            }
            break;
        case 8:
            if (g_muWifiInterfaceTask == 0) {
                m_state = 17;
                again = 1;
            } else {
                setMeleeStart();
                m_state = 14;
                again = 1;
                m_afterState = 9;
                m_memoryLayout = 0;
            }
            break;
        case 9:
            mgr->setNextScene("scMelee", 0);
            m_state = 10;
            break;
        case 10:
            switch (mgr->unk1) {
            default: case 2: m_state = 11; break;
            case 3: m_afterState = 16; break;
            case 4: m_afterState = 17; break;
            case 5: m_afterState = 16; break;
            case 6: m_afterState = 17; break;
            }
            again = 1;
            if (m_state != 11) {
                m_state = 14;
                m_memoryLayout = 2;
            }
            break;
        case 11: {
            gmGlobalModeMelee* mode = sqGetModeMelee(g_GameGlobal);
            gmResultInfo* result = sqGetResultInfo(g_GameGlobal);
            mode->m_meleeInitData.m_gameMode = 0x20;
            mode->m_meleeInitData.m_stageKind = 0x28;
            mode->m_meleeInitData.m_timeLimitFrames = 0;
            mode->m_meleeInitData.m_itemFrequency = 0;
            if (mode->m_meleeInitData.m_gameRule == Game_Rule_Stock) {
                result->m_stockCount = sqGetSetRule(g_GameGlobal)->m_stockCount;
            }
            gmMeleeDest(false, true);
            gmAddOnlineAnybodyTimeCount((u32)result->m_framesElapsed / 60);
            m_state = 14;
            again = 1;
            m_afterState = 12;
            m_memoryLayout = 3;
            break;
        }
        case 12:
            mgr->setNextScene("scVsResult", 0);
            m_state = 13;
            break;
        case 13:
            nteUpdateEvaluator::dropInstance();
            switch (mgr->unk1) {
            default: case 2:
                m_afterState = 16;
                m_state = 14;
                m_memoryLayout = 2;
                break;
            case 1:
                m_afterState = 1;
                m_state = 14;
                m_memoryLayout = 13;
                break;
            }
            again = 1;
            break;
        case 16:
            fn_800CCEC4(g_muWifiInterfaceTask, 0);
            nteUpdateEvaluator::dropInstance();
            mgr->setNextSequence("sqMenuMain", 0x1D);
            g_gfApplication->unk110[0] = m_savedOnline;
            m_state = 0x12;
            gmRuleResetForNet();
            break;
        case 17:
            fn_1_3D450();
            nteUpdateEvaluator::dropInstance();
            mgr->setNextSequence("sqMenuMain", 0x23);
            g_gfApplication->unk110[0] = m_savedOnline;
            m_state = 0x12;
            gmRuleResetForNet();
            break;
        case 14:
            mgr->setNextScene("scMemoryChange", m_memoryLayout);
            m_state = 15;
            break;
        case 15:
            again = 1;
            m_state = m_afterState;
            break;
        default:
            mgr->setNextSequence("sqDebugDefault", 0);
            m_state = 0;
            break;
        }
    }
}

void sqNetAnyTeamMelee::exit() { }

// Sets up the stage where the first player trains while the others are looked for.
void sqNetAnyTeamMelee::setPracticeStart() {
    int i;
    gmGlobalRecord::MenuData* record;
    gmGlobalModeMelee* mode;
    gmSelCharData* selChar;
    mode = sqGetModeMelee(g_GameGlobal);
    selChar = sqGetSelCharData(g_GameGlobal);
    record = g_GameGlobal->getGlobalRecordMenuDatap();
    gmInitGlobalModeMelee(mode);
    mode->m_meleeInitData.m_gameMode = Game_Mode_Net_Team_Practice;
    mode->m_meleeInitData.m_stageKind = Stages::OnlineTraining;
    mode->m_meleeInitData.m_gameRule = Game_Rule_Time;
    mode->m_meleeInitData.m_timeLimitFrames = 0;
    mode->m_meleeInitData.m_isTeams = false;
    mode->m_meleeInitData.m_damageRatio = 1.0f;
    mode->m_meleeInitData.m_itSwitch.m_item.m_mask = 0;
    mode->m_meleeInitData.m_itSwitch.m_pokemon.m_mask = 0;
    mode->m_meleeInitData.m_itSwitch.m_assist.m_mask = 0;
    mode->m_meleeInitData.m_itemFrequency = 0;
    for (i = 0; i < 7; i++) {
        mode->m_playersInitData[i].m_characterKind = selChar->m_playersInitData[i].m_characterKind;
        mode->m_playersInitData[i].m_state = i == 0 ? selChar->m_playersInitData[i].m_state : 3;
        mode->m_playersInitData[i].m_teamNo = selChar->m_playersInitData[i].m_teamNo;
        mode->m_playersInitData[i].m_colorFileNo = sqGetColorFileNo(mode->m_playersInitData[i].m_characterKind, (u8)selChar->m_playersInitData[i].m_colorFileNo);
        mode->m_playersInitData[i].m_colorNo = selChar->m_playersInitData[i].m_colorFileNo;
        mode->m_playersInitData[i].m_nameIndex = selChar->m_playersInitData[i].m_nameIndex;
        mode->m_playersInitData[i].m_controllerNo = selChar->m_playersInitData[i].m_controllerNo;
        mode->m_playersInitData[i].m_playerId = i;
        mode->m_playersInitData[i].m_stockCount = -1;
        if (mode->m_playersInitData[i].m_state == 3) {
            sqSetLoaderActive(i, false);
        } else {
            sqSetLoaderActive(i, true);
        }
    }
    mode->m_meleeInitData.m_numPlayers = 4;
    // The items are the ones of a team battle.
    bool isTeams = mode->m_meleeInitData.m_isTeams;
    mode->m_meleeInitData.m_isTeams = true;
    gmItSwitch* stageItems = gmGetItemSwitchData_NormalStage__Fi(mode->m_meleeInitData.m_stageKind);
    gmItSwitch items;
    items.m_pokemon.m_mask = stageItems->m_pokemon.m_mask;
    items.m_assist.m_mask = stageItems->m_assist.m_mask;
    items.m_item.m_mask = stageItems->m_item.m_mask & record->m_itemSwitch.m_mask;
    fn_800D88E0(g_muWifiInterfaceTask, &items, (s8)record->m_itemFrequency);
    fn_800D88E0(g_muWifiInterfaceTask, &items, (s8)record->m_itemFrequency);
    mode->m_meleeInitData.m_isTeams = isTeams;
    fn_8010F960(mode->m_meleeInitData.m_stageKind, &mode->m_meleeInitData.m_subStageKind, &mode->m_meleeInitData.unk54, 0);
}

// The colour of the fighters of each team.
static const u8 s_teamColors[] = { 0, 1, 3 };

// Sets up the team battle with the players that were found.
void sqNetAnyTeamMelee::setMeleeStart() {
    muWifiInterfaceTask* task = g_muWifiInterfaceTask;
    gmGlobalModeMelee* mode = sqGetModeMelee(g_GameGlobal);
    gmInitGlobalModeMelee(mode);
    mode->m_meleeInitData.m_gameMode = Game_Mode_Net_Team;
    mode->m_meleeInitData.m_stageKind = getAssignedStageKind__19muWifiInterfaceTaskFPUcPUl(task, &mode->m_meleeInitData.m_subStageKind, &mode->m_meleeInitData.unk54);
    mode->m_meleeInitData.m_gameRule = Game_Rule_Time;
    mode->m_meleeInitData.m_timeLimitFrames = 7200;
    mode->m_meleeInitData.m_isTeams = true;
    mode->m_meleeInitData.m_damageRatio = 1.0f;
    s8 frequency;
    gmItSwitch* items = reinterpret_cast<gmItSwitch*>(g_muWifiInterfaceTask->takeItemSwitch(&frequency));
    mode->m_meleeInitData.m_itSwitch.m_pokemon.m_mask = items->m_pokemon.m_mask;
    mode->m_meleeInitData.m_itSwitch.m_assist.m_mask = items->m_assist.m_mask;
    mode->m_meleeInitData.m_itSwitch.m_item.m_mask = items->m_item.m_mask;
    mode->m_meleeInitData.m_itemFrequency = frequency;
    mode->m_meleeInitData.m_isUseDragoon = g_muWifiInterfaceTask->getAssignedDragoon();
    mode->m_meleeInitData.m_isUseRisetsan = 1;
    gmItSwitch* stageItems = gmGetItemSwitchData_NormalStage__Fi(mode->m_meleeInitData.m_stageKind);
    mode->m_meleeInitData.m_itSwitch.m_pokemon.m_mask &= stageItems->m_pokemon.m_mask;
    mode->m_meleeInitData.m_itSwitch.m_assist.m_mask &= stageItems->m_assist.m_mask;
    mode->m_meleeInitData.m_itSwitch.m_item.m_mask &= stageItems->m_item.m_mask;
    const sqNetMeleeRule* rule = reinterpret_cast<const sqNetMeleeRule*>(task->getAssignedMeleeRule());
    mode->m_meleeInitData.m_figureRareBit = rule->m_figureRareBit;
    mode->m_meleeInitData.m_sealRareBit = rule->m_sealRareBit;
    u8 numPlayers = 0;
    for (int i = 0; i < 7; i++) {
        if (i < 4) {
            u8 state = task->getAssignedPlayerKind(i);
            mode->m_playersInitData[i].m_state = state;
            if (state == 5) {
                OSReport("_player[%d].pKind %d invalid.\n", i, state);
                mode->m_playersInitData[i].m_state = 3;
            } else if (state == 3) {
                OSReport("_player[%d].pKind %d invalid.\n", i, state);
            } else {
                OSReport("_player[%d].pKind %d   infoArea[%d] valid.\n", i, mode->m_playersInitData[i].m_state, fn_800CB8F0(task, i));
                mode->m_playersInitData[i].m_characterKind = fn_800CB4AC(task, i);
                int team = task->getAssignedTeamColor(i);
                int costume = sqGetTeamCostume(mode->m_playersInitData[i].m_characterKind, s_teamColors[team]);
                mode->m_playersInitData[i].m_colorFileNo = sqGetColorFileNo(mode->m_playersInitData[i].m_characterKind, costume);
                mode->m_playersInitData[i].m_colorNo = costume;
                mode->m_playersInitData[i].m_playerId = fn_800CB8F0(task, i);
                mode->m_playersInitData[i].m_startPointIdx = i;
                mode->m_playersInitData[i].m_controllerNo = task->getAssignedPlayerContNum(i);
                mode->m_playersInitData[i].m_stockCount = -1;
                mode->m_playersInitData[i].m_teamNo = team;
                task->getLocalPlayersOnamae(fn_800CB8F0(task, i), mode->m_playersInitData[i].m_name, &mode->m_playersInitData[i].m_nameIndex);
                mode->m_playersInitData[i].m_name[0] = 0;
                numPlayers++;
            }
        } else {
            mode->m_playersInitData[i].m_state = 3;
            mode->m_playersInitData[i].m_startPointIdx = 0;
        }
    }
    mode->m_meleeInitData.m_numPlayers = numPlayers;
    nteUpdateEvaluator::createInstance();
    scMemoryChange::resolveNetworkCharacter();
    fn_1_3D2D8();
}
