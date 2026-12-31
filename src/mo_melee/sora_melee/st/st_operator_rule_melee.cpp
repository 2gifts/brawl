// The rule passes the CPU rank without sign extension (deletePlayer), as the stage loader does.
#define FT_MANAGER_LOADER_ARGS
// The view of the results that the rule writes (m_gameRule is a plain byte there).
#define GM_RESULT_INFO_GAME_RULE_BYTE
// The corps fields at 0x06 and 0x08 that putCorpsPutMember copies.
#define GM_GLOBAL_CORPS_FLAG_BITS
// The task's friend-match bytes (0xFD0-0xFD7) are read by the stock check.
#define MU_WIFI_INTERFACE_TASK_INTERNAL
#include <st/operator/st_operator_rule_melee.h>
#include <st/operator/st_operator_fighter_rebirth.h>
#include <ai/ai_mgr.h>
#include <ft/ft_manager.h>
#include <gf/gf_application.h>
#include <gm/gm_global.h>
#include <math.h>
#include <gm/gm_global_mode_melee.h>
#include <mt/mt_prng.h>
#include <mu/wifi/mu_wifi_interface.h>
#include <nt/network.h>
#include <string.h>
#include <st/loader/st_loader_manager.h>
#include <types.h>

// TODO: the rule processing, result and corps members.

// The start stock of a player as the stock checks count it (no stock limit counts as one).
static inline int getStock(gmPlayerResultInfo* info) {
    s8 stock = info->m_startStockCount;
    if (stock < 0) {
        return 1;
    }
    return stock;
}

#include <gf/gf_file_io_manager.h>
#include <ip/ip_switch.h>
#include <revolution/OS/OSError.h>
#include <snd/snd_system.h>
#include <if/if_mngr.h>
#include <st/stage.h>

// The static callback object registered with the key recorder (class name from the RTTI string).
// HYPOTHESIS: it latches a player removal of the replay (deletePlayer's mode and mask) until processBegin runs it.
struct stOperatorRuleMelee_IKeyRecord_SyncCommandCallback : IKeyRecord_SyncCommandCallback {
    bool m_isRequested; // 0x4
    u8 m_mode;          // 0x5
    u16 m_keepMask;     // 0x6

    virtual int notify_SyncCommand(u8 command, u16 value) {
        if (command != 1 && command != 2) {
            return false;
        }
        m_mode = command;
        m_isRequested = true;
        m_keepMask = value;
        return true;
    }
};
stOperatorRuleMelee_IKeyRecord_SyncCommandCallback lbl_27_bss_59A0;
// HYPOTHESIS: the running rule object (set at stage start, cleared by the constructor and destructor).
// Defined at the end of the file: the functions reach it directly, not through the pooled address of the file's data.
extern void* lbl_27_bss_59A8;

// HYPOTHESIS: the initial value of the two state words (it sits in the data section, zero as it is).
#pragma explicit_zero_data on
s32 s_initialState = 0;
#pragma explicit_zero_data off

// Sets up the rule for the mode of the match (m_meleeInitData.m_gameMode) and registers the callback that replays a player
// removal from the key recorder.
stOperatorRuleMelee::stOperatorRuleMelee(u8 isNetwork) {
    unkD0 = false;
    unkD1 = false;
    unkD2 = false;
    unkD3 = false;
    unkD4 = false;
    unkD5 = false;
    unkD6 = false;
    unkD7 = true;
    unkD8 = false;
    unkD9 = false;
    unkDA = false;
    unkDB = false;
    unkDC = false;
    unkDD = false;
    m_0xDE = false;
    m_isStart = false;
    m_remainingFrameTime = 0;
    m_framesElapsed = 0;
    m_frameCounter = 0;
    unkEC = 0.0f;
    unkF8 = Decision_Timeup;
    unkFC = 0;
    unk100 = Decision_Gameset;
    m_numPlayers = 4;
    unk1B4 = Decision_Gameset;
    unk1DC = NULL;
    unk1E1 = false;
    unk1E4 = 0;
    unk1E8 = 0;
    unk224 = isNetwork;
    unk225 = false;
    unk226 = false;
    unk228 = 12;
    unk22C = 0;
    unk230 = 0;
    unk234 = false;
    unk235 = true;
    unk240.m_tag = s_initialState;
    unk240.m_line = 0;
    unk248 = true;
    unk24C.m_tag = s_initialState;
    unk24C.m_line = 0;
    m_0x258 = false;
    lbl_27_bss_59A8 = NULL;
    if (ipSwitch::getInstance() != NULL) {
        if (ipSwitch::getInstance()->m_keyRecorder != NULL) {
            lbl_27_bss_59A0.m_isRequested = false;
            lbl_27_bss_59A0.m_mode = 0;
            lbl_27_bss_59A0.m_keepMask = 0;
            ipSwitch::getInstance()->m_keyRecorder->addCallBack(reinterpret_cast<ipKeyRecorder::CallBack*>(&lbl_27_bss_59A0));
        }
    }
    m_state = 0;
    for (int i = 0; i < MAX_PLAYERS; i++) {
        m_playersLastDeadSleepFrame[i] = 0;
        m_0x124[i] = 0;
        m_0x140[i] = 0x22B8;
        m_0x15C[i] = 0;
        m_0x178[i] = 0;
        m_playersRankPoint[i] = -12345678;
    }
    unk1B0 = -12345678;
    m_resultInfo = g_GameGlobal->m_resultInfo;
    switch (m_condition->m_meleeInitData.m_gameMode) {
    case 3:
        break;
    case 5:
        unkD7 = false;
    case 4:
        unkD3 = true;
        unkD6 = true;
        break;
    case 7:
        if (m_condition->m_meleeInitData.m_corpsKind == 4) {
            unk100 = Decision_Failure;
            unk1B4 = Decision_Success;
        }
        unkDD = true;
        break;
    case 14:
        unk226 = true;
        break;
    case 24:
        unk226 = true;
        unk225 = true;
        break;
    case 28:
        unk226 = true;
        unk225 = true;
        break;
    case 8:
    case 9:
    case 10:
        unkDB = true;
        unkDD = true;
        break;
    case 16:
    case 18:
        unk226 = true;
        unkDB = true;
        unkDD = true;
        break;
    default:
        break;
    }
    u8 corpsKind = m_condition->m_meleeInitData.m_corpsKind;
    if (corpsKind >= 5 && corpsKind <= 10) {
        m_numPlayers = 7;
        unk1E1 = true;
    }
}

// Removes the key recorder callback that the constructor registered.
stOperatorRuleMelee::~stOperatorRuleMelee() {
    if (ipSwitch::getInstance() != NULL) {
        if (ipSwitch::getInstance()->m_keyRecorder != NULL) {
            lbl_27_bss_59A0.m_isRequested = false;
            lbl_27_bss_59A0.m_mode = 0;
            lbl_27_bss_59A0.m_keepMask = 0;
            ipSwitch::getInstance()->m_keyRecorder->removeCallBack(reinterpret_cast<ipKeyRecorder::CallBack*>(&lbl_27_bss_59A0));
        }
    }
    lbl_27_bss_59A8 = NULL;
}

#include <gm/gm_global_record.h>
#include <if/if_center.h>
#include <st/operator/st_operator_bgm.h>
#include <st/st_event_rule.h>

// The rule functions that still have their placeholder names.
extern "C" {
int fn_27_24A338(stOperatorRuleMelee* rule);
void fn_27_24C498(stOperatorRuleMelee* rule, int kind, int alternate);
int fn_27_24C91C(stOperatorRuleMelee* rule);
void fn_27_24CF90(stOperatorRuleMelee* rule);
void fn_27_24D6A0(stOperatorRuleMelee* rule);
void fn_27_24D9D8(stOperatorRuleMelee* rule);
void fn_27_24DD38(gmResultInfo* result);
}

// Runs the match: the clock, the score and the displays, then the ways it can be decided (an event rule, the rule of a
// subclass, the stocks, the time or the corps). A decided match writes its records, shows the decision and ends after a
// short wait (and the replay save).
void stOperatorRuleMelee::processBegin() {
    if (m_isPause == true) {
        return;
    }
    if (m_isExit == true) {
        return;
    }
    switch (m_state) {
    case 1:
        if (g_Stage != NULL) {
            g_Stage->setFrameRuleTime(m_remainingFrameTime != 0 ? m_remainingFrameTime - unkEC : 0.0f);
        }
        if (unk224) {
            fn_27_24CF90(this);
        }
        if (unk75 && lbl_27_bss_59A0.m_isRequested) {
            lbl_27_bss_59A0.m_isRequested = false;
            deletePlayer(lbl_27_bss_59A0.m_mode, lbl_27_bss_59A0.m_keepMask);
        }
        updateFrameCounter();
        calcScore();
        updateInfo();
        updateExtraInfo();
        updateRealtimeHandi(m_resultInfo, g_gfApplication->m_pauseState != 0 ? 0.0f : g_GameGlobal->getGameFrameDelta());
        if (m_isStart && unk54 != NULL && unk54->chechEventRule()) {
            m_decisionKind = static_cast<DecisionKind>(unk54->unkC);
            m_resultInfo->m_decisionKind = unk54->unk8;
        } else {
            if (!unkD5) {
                return;
            }
            if (checkExtraRule()) {
                decisionExtraRule();
            } else if (fn_27_24A338(this)) {
                m_decisionKind = unk100;
                if (m_condition->m_meleeInitData.m_corpsKind == 0) {
                    if (m_condition->m_meleeInitData.m_gameMode == 7) {
                        m_resultInfo->m_decisionKind = unk100 == Decision_Success ? gmResultInfo::Decision_Complete : gmResultInfo::Decision_Failure;
                    } else if (!m_resultInfo->m_isTeams) {
                        m_resultInfo->m_decisionKind = gmResultInfo::Decision_Win;
                    } else {
                        m_resultInfo->m_decisionKind = gmResultInfo::Decision_Team_Win;
                    }
                } else {
                    m_resultInfo->m_decisionKind = gmResultInfo::Decision_Failure;
                }
            } else {
                bool isTimeup = unkD0 && m_remainingFrameTime - unkEC <= 0.0f;
                if (isTimeup) {
                    if (m_condition->m_meleeInitData.m_gameMode == 7 && unk228 == 1) {
                        unkF8 = Decision_Success;
                    }
                    m_decisionKind = unkF8;
                    m_resultInfo->m_decisionKind = gmResultInfo::Decision_Timeup;
                } else if (fn_27_24C91C(this)) {
                    m_decisionKind = unk1B4;
                    m_resultInfo->m_decisionKind = gmResultInfo::Decision_Complete;
                } else {
                    fn_27_24D6A0(this);
                    fn_27_24D9D8(this);
                    return;
                }
            }
        }
        unkD5 = false;
        calcHighScore();
        if (unkD6) {
            m_condition->m_meleeInitData.m_timeLimitFrames = m_frameCounter;
            for (int i = 0; i < m_numPlayers; i++) {
                int entryId = g_ftManager->getEntryId(i);
                if (g_ftManager->isValidEntryId(entryId) && m_condition->m_playersInitData[i].m_state == 0) {
                    ftOwner* owner = g_ftManager->getOwner(entryId);
                    m_condition->m_playersInitData[i].m_startDamage = owner->getDamage();
                    m_condition->m_playersInitData[i].m_stockCount = owner->getStockCount();
                }
            }
        }
        if (m_condition->m_meleeInitData.m_gameMode == 7) {
            unk234 = unk228 == m_resultInfo->m_decisionKind;
            if (m_condition->m_meleeInitData.m_event == 0x16) {
                unk230 = 0;
                // MATCH-ONLY: a one-element array counter; the original runs this loop in an inlined function.
                int i[1];
                for (i[0] = 0; i[0] < m_numPlayers; i[0]++) {
                    gmPlayerResultInfo* info = &m_resultInfo->m_playersResultInfo[i[0]];
                    if (info->m_state == 0) {
                        unk230 += info->m_koCount;
                    }
                }
                if (unk230 == 0) {
                    unk234 = false;
                    m_decisionKind = Decision_Failure;
                }
            }
            if (unk234) {
                u32 mode = (m_condition->m_meleeInitData.m_event & 0x80) ? 1 : 0;
                u32 level = m_condition->m_meleeInitData.m_level;
                u8 event = m_condition->m_meleeInitData.m_event;
                gmGlobalRecord* data = g_GameGlobal->getGlobalRecordGameDatap();
                gmGlobalRecord::EventHiScoreData* records = &data->m_eventHiScoreData[mode];
                u32 rank = level + 1;
                if (records->m_scores[level][event & 0x7F].m_clearLevel < rank) {
                    records->m_scores[level][event & 0x7F].m_clearLevel = rank;
                }
                switch (unk22C) {
                case 1:
                    unk230 = static_cast<int>(m_frameCounter) < 215999 ? m_frameCounter : 215999;
                    if (records->m_scores[level][event & 0x7F].m_score == 0 || records->m_scores[level][event & 0x7F].m_score > unk230) {
                        records->m_scores[level][event & 0x7F].m_score = unk230;
                        m_0x258 = true;
                    }
                    break;
                case 2: {
                    unk230 = 0;
                    int i[1]; // MATCH-ONLY: as above
                    for (i[0] = 0; i[0] < m_numPlayers; i[0]++) {
                        gmPlayerResultInfo* info = &m_resultInfo->m_playersResultInfo[i[0]];
                        if (info->m_state == 0) {
                            unk230 += info->m_koCount;
                        }
                    }
                    unk230 = unk230 < 99999999 ? unk230 : 99999999;
                    if (records->m_scores[level][event & 0x7F].m_score == 0 || records->m_scores[level][event & 0x7F].m_score < unk230) {
                        records->m_scores[level][event & 0x7F].m_score = unk230;
                        m_0x258 = true;
                    }
                    break;
                }
                case 3: {
                    unk230 = 0;
                    int i[1]; // MATCH-ONLY: as above
                    for (i[0] = 0; i[0] < m_numPlayers; i[0]++) {
                        gmPlayerResultInfo* info = &m_resultInfo->m_playersResultInfo[i[0]];
                        if (info->m_state == 1) {
                            unk230 += info->m_startDamage;
                        }
                    }
                    unk230 = unk230 < 99999999 ? unk230 : 99999999;
                    if (records->m_scores[level][event & 0x7F].m_score == 0 || records->m_scores[level][event & 0x7F].m_score < unk230) {
                        records->m_scores[level][event & 0x7F].m_score = unk230;
                        m_0x258 = true;
                    }
                    break;
                }
                }
            }
            m_resultInfo->m_decisionKind = unk234 ? gmResultInfo::Decision_Event_Success : gmResultInfo::Decision_Event_Failure;
        }
        g_ftManager->gameSet();
        fn_27_24C498(this, m_decisionKind, m_0x258);
        fn_27_24DD38(m_resultInfo);
        networkWriteRanking();
        if (m_operatorBgm != NULL) {
            static_cast<stOperatorBgm*>(m_operatorBgm)->requestStop();
        }
        m_state = 2;
        m_isGameSet = true;
        unk2C_b1 = false;
        break;
    case 2:
        if (unkFC < m_condition->m_meleeInitData.m_0x10) {
            unkFC++;
            if (m_0xDE && unkFC == 72) {
                g_sndSystem->playSE(snd_se_common_Get_Sesl, -1, 0, 0, -1);
            }
        } else if (g_IfMngr == NULL || static_cast<IfCenter*>(g_IfMngr->m_ifCenter)->m_state == 0) {
            if (unkDB && canSaveReplay()) {
                startSaveReplay();
                doSaveReplay();
                m_state = 3;
            } else {
                m_state = 5;
                unk2C_b1 = true;
            }
        }
        break;
    case 3:
        if (doSaveReplay()) {
            m_state = 5;
            unk2C_b1 = true;
        }
        break;
    }
}

bool stOperatorRuleMelee::isEnd() {
    return m_state == 5;
}

extern "C" void fn_27_24AC3C(stOperatorRuleMelee* rule);

// HYPOTHESIS: a coin match of game mode 7 counts the stocks too.
static inline bool isMode7CoinRule(const gmMeleeInitData& initData) {
    return initData.m_gameRule == Game_Rule_Coin && initData.m_gameMode == 7;
}

// Takes the running rule, the time limit and the stock rules from the melee setup when the stage starts.
void stOperatorRuleMelee::notifyEventStartStage() {
    stOperatorRule::notifyEventStartStage();
    fn_27_24AC3C(this);
    lbl_27_bss_59A8 = this;
    if (unk22C == 1 && m_condition->m_meleeInitData.m_timeLimitFrames == 0) {
        unkD3 = true;
    }
    // BYTES: the stamina flag is an unsigned bit in the original; the store normalizes it to a bool.
    unkD2 = static_cast<u8>(m_condition->m_meleeInitData.m_isStamina);
    unkD1 = (unkD2 || m_condition->m_meleeInitData.m_gameRule == Game_Rule_Stock) || isMode7CoinRule(m_condition->m_meleeInitData);
    unkDC = m_condition->m_meleeInitData.m_gameRule == Game_Rule_Stock ||
            (m_condition->m_meleeInitData.m_gameRule == Game_Rule_Coin && m_condition->m_meleeInitData.m_gameMode == 7);
    int timeLimit = m_condition->m_meleeInitData.m_timeLimitFrames;
    if (timeLimit) {
        if (unkD3) {
            if (unkD6) {
                m_frameCounter = timeLimit;
            }
        } else {
            m_remainingFrameTime = timeLimit;
            unkD0 = true;
            unkF0 = 302;
        }
    }
    unk2C_b1 = false;
    m_state = 1;
}

// The time step of the clock is 60 over the application's frame rate. HYPOTHESIS: unkD5 is set unless bit 0x08 of the
// melee setup's byte 7 is.
void stOperatorRuleMelee::startOperator() {
    stOperatorRule::startOperator();
    m_isStart = true;
    unkF4 = 60.0f / g_gfApplication->m_frameRate;
    // BYTES: the bit is an unsigned bit in the original (tested with cntlzw, not flipped as a bool).
    unkD5 = static_cast<u8>(m_condition->m_meleeInitData.m_0x7_3) == 0;
}

// Once the game is set, the KOs are no longer recorded.
void stOperatorRuleMelee::notifyEventKnockout(u32 playerIndex) {
    if (!m_isGameSet && (int)playerIndex < m_numPlayers) {
        m_0x124[playerIndex] = m_framesElapsed;
        m_playersLastDeadSleepFrame[playerIndex] = 0;
    }
}

// Records when the player fell (the sleep frame before the rebirth; a stamina player keeps the frame of the KO), lets the
// event rule know, and returns whether the player comes back. A beaten corps member is counted and taken off the list.
bool stOperatorRuleMelee::notifyEventDead(int entryId, u32 playerIndex, int reason) {
    if (m_isGameSet) {
        return false;
    }
    if ((int)playerIndex < m_numPlayers) {
        ftManager* manager = g_ftManager;
        int playerNo = manager->getPlayerNo(manager->getScoreEntryId(entryId));
        u32* sleepFrame;
        if (!m_condition->m_playersInitData[playerNo].m_isStamina) {
            m_playersLastDeadSleepFrame[playerNo] = m_framesElapsed;
            sleepFrame = &m_playersLastDeadSleepFrame[playerNo];
        } else {
            int frame = m_0x124[playerNo];
            m_playersLastDeadSleepFrame[playerNo] = frame ? frame : m_framesElapsed;
            sleepFrame = &m_playersLastDeadSleepFrame[playerNo];
        }
        // HYPOTHESIS: the address of the frame is a fourth argument that the format does not print (it is in r6 at the call).
        OSReport("stOperatorRuleMelee::notifyEventDead _nSleepFrame[%d] = %d\n", playerNo, *sleepFrame, sleepFrame);
        // HYPOTHESIS: kinds from 0x2E on are not fighters of their own and share the reason 0x2D.
        if (m_condition->m_playersInitData[playerIndex].m_characterKind < 0x2E) {
            m_0x140[playerIndex] = reason;
        } else {
            m_0x140[playerIndex] = 0x2D;
        }
    }
    if (unk54 != NULL) {
        unk54->notifyEventDead(entryId, playerIndex);
    }
    bool rebirth;
    if (unkD2) {
        rebirth = false;
    } else if (unkDC) {
        if (!g_ftManager->isValidEntryId(entryId)) {
            rebirth = false;
        } else {
            rebirth = g_ftManager->getOwner(entryId)->getStockCount() != 0;
        }
    } else {
        rebirth = true;
    }
    if (!rebirth && unkD4 && unk1B8 <= (int)playerIndex) {
        if (unk1C4 < 99999999) {
            unk1C4++;
        }
        unk1CC--;
        unk1EC[playerIndex] = 1;
        if (unk54 != NULL && unk208[playerIndex] >= 0) {
            unk54->notifyEventDeadCorpsMember(unk208[playerIndex]);
        }
        if (unk1DC->m_isAllStarList == 1) {
            if (unk208[playerIndex] >= 0) {
                unk1DC->m_playersInitData[unk208[playerIndex]].m_stockCount = 0;
                unk208[playerIndex] = -1;
            }
            checkDispCorps();
        }
    }
    return rebirth;
}

// Logs the KO in both players' results (the last 100 of each), then the common bookkeeping.
void stOperatorRuleMelee::notifyEventBeat(u32 playerIndex1, u32 playerIndex2) {
    if (!m_isGameSet) {
        gmPlayerResultInfo* winner = &m_resultInfo->m_playersResultInfo[m_condition->m_playersInitData[playerIndex1].m_playerNo];
        gmPlayerResultInfo* loser = &m_resultInfo->m_playersResultInfo[m_condition->m_playersInitData[playerIndex2].m_playerNo];
        int koIndex = m_0x15C[playerIndex1]++ % 100;
        winner->m_koTargets[koIndex] = loser->m_characterKind;
        winner->m_koCauses[koIndex] = loser->_3[0];
        int deadIndex = m_0x178[playerIndex2]++ % 100;
        loser->m_deadTargets[deadIndex] = winner->m_characterKind;
        loser->m_deadCauses[deadIndex] = winner->_3[0];
        stOperatorRule::notifyEventBeat(playerIndex1, playerIndex2);
    }
}

// Puts a log of 100 entries that was written round (n entries, the oldest at n % 100) in order.
extern "C" void fn_27_249E78(stOperatorRuleMelee* rule, s32 n, u8* buf) {
    s32 j;
    s32 i;
    s32 k;
    u8 tmp[100];

    if (n >= 100) {
        k = n % 100;
        for (i = k, j = 0; i < 100; ++j, ++i) {
            tmp[j] = buf[i];
        }
        for (i = 0; i < k; ++i, ++j) {
            tmp[j] = buf[i];
        }
        for (i = 0; i < 100; ++i) {
            buf[i] = tmp[i];
        }
    }
}

void stOperatorRuleMelee::updateExtraInfo() { }

bool stOperatorRuleMelee::checkExtraRule() {
    return false;
}

void stOperatorRuleMelee::decisionExtraRule() { }

// The frame counters advance by whole frames of the accumulated time step (paused games and HYPOTHESIS: the network
// stall flags at +0x75 and the application's +0xEC word stop them); they saturate at six hours.
void stOperatorRuleMelee::updateFrameCounter() {
    if (unk75 && (g_gfApplication->m_pauseState & 4)) {
        return;
    }
    if (!m_isStart) {
        return;
    }
    if (!m_condition->m_meleeInitData.m_0x4_0 && g_gfApplication->m_pauseState != 0) {
        return;
    }
    unkEC += unkF4;
    float whole = floor(unkEC);
    unkEC -= whole;
    int frames = whole;
    if (frames != 0) {
        if (m_remainingFrameTime > frames) {
            m_remainingFrameTime -= frames;
        } else {
            m_remainingFrameTime = 0;
        }
        m_framesElapsed += frames;
        m_framesElapsed = m_framesElapsed < 21599999 ? m_framesElapsed : 21599999;
        if (unkD7) {
            m_frameCounter += frames;
            m_frameCounter = m_frameCounter < 21599999 ? m_frameCounter : 21599999;
        }
    }
}

// HYPOTHESIS: an out-of-line float floor (the rule's float rounding helpers, as a math header's inline would be).
extern "C" float fn_27_24A314(double x) {
    return floor(x);
}

// HYPOTHESIS: the stock check of the frame; true when the match is over. In game mode 7 (with no corps) it is decided
// against the CPU players: the players' stocks are all gone (a failure), or the CPU players' are (a success). Otherwise
// it is over once one player or team is left with stocks (a network match waits for the other side), and outside the
// stock rules once fewer players have stocks than are in.
extern "C" int fn_27_24A338(stOperatorRuleMelee* rule) {
    if (!rule->unkD1) {
        return false;
    }
    gmGlobalModeMelee* condition = rule->m_condition;
    if (!condition->m_meleeInitData.m_corpsKind) {
        u32 gameMode = condition->m_meleeInitData.m_gameMode;
        if (gameMode == 7) {
            int numPlayers = rule->m_numPlayers;
            int stocks = 0;
            int noStock = 0;
            for (int i = 0; i < numPlayers; i++) {
                gmPlayerResultInfo* info = &rule->m_resultInfo->m_playersResultInfo[i];
                if (info->m_state == 0) {
                    stocks += getStock(info);
                    if (info->m_startStockCount == 0) {
                        noStock++;
                    }
                }
            }
            if (stocks == 0) {
                rule->unk100 = stOperatorRule::Decision_Failure;
                return true;
            }
            if (!condition->m_meleeInitData.m_isTeams) {
                if (!rule->unkD8) {
                    int cpuStocks = 0;
                    for (int i = 0; i < numPlayers; i++) {
                        gmPlayerResultInfo* info = &rule->m_resultInfo->m_playersResultInfo[i];
                        if (info->m_state == 1) {
                            cpuStocks += getStock(info);
                        }
                    }
                    if (cpuStocks <= 0) {
                        rule->unk100 = stOperatorRule::Decision_Success;
                        return true;
                    }
                }
            } else {
                if (rule->unkDA && noStock) {
                    rule->unk100 = stOperatorRule::Decision_Failure;
                    return true;
                }
                int numTeams;
                int teamStocks[3];
                int teamMembers[3];
                rule->getTeamTotalStock(&numTeams, teamStocks, teamMembers);
                if (teamStocks[0] == 0 || (rule->unkD9 && teamStocks[0] < teamMembers[0])) {
                    rule->unk100 = stOperatorRule::Decision_Failure;
                    return true;
                }
                if (!rule->unkD8 && teamStocks[1] <= 0 && teamStocks[2] <= 0) {
                    rule->unk100 = stOperatorRule::Decision_Success;
                    return true;
                }
            }
            return false;
        }
        if (gameMode == 2) {
            int stocks = 0;
            for (int i = 0; i < rule->m_numPlayers; i++) {
                gmPlayerResultInfo* info = &rule->m_resultInfo->m_playersResultInfo[i];
                if (info->m_state == 0) {
                    stocks += getStock(info);
                }
            }
            if (stocks == 0) {
                return true;
            }
        }
        if (rule->unk226 && !rule->unk225) {
            if (!condition->m_meleeInitData.m_isTeams) {
                if (g_muWifiInterfaceTask && static_cast<int>(g_muWifiInterfaceTask->unkFD5) <= 1) {
                    return false;
                }
            } else {
                int numTeams;
                rule->getExistTeam(&numTeams);
                if (numTeams <= 1) {
                    return false;
                }
            }
        }
        if (!condition->m_meleeInitData.m_isTeams) {
            int withStock = 0;
            for (int i = 0; i < rule->m_numPlayers; i++) {
                gmPlayerResultInfo* info = &rule->m_resultInfo->m_playersResultInfo[i];
                if (info->m_state != 3 && info->m_startStockCount != 0) {
                    withStock++;
                }
            }
            return withStock <= 1;
        }
        int numTeams;
        int teamStocks[3];
        int teamMembers[3];
        rule->getTeamTotalStock(&numTeams, teamStocks, teamMembers);
        return numTeams <= 1;
    }
    int players = 0;
    int stocks = 0;
    for (int i = 0; i < rule->m_numPlayers; i++) {
        gmPlayerResultInfo* info = &rule->m_resultInfo->m_playersResultInfo[i];
        if (info->m_state == 0) {
            players++;
            stocks += getStock(info);
        }
    }
    if (static_cast<u32>(condition->m_meleeInitData.m_gameMode) == 7) {
        if (stocks == 0) {
            rule->unk100 = stOperatorRule::Decision_Failure;
            return true;
        }
    } else {
        return stocks < players;
    }
    return false;
}

// A tie in the time-type modes goes to sudden death (not in corps matches).
bool stOperatorRuleMelee::isSuddenDeath() {
    switch (m_condition->m_meleeInitData.m_gameMode) {
    case 0:
    case 1:
    case 0xe:
    case 0x17:
    case 0x18:
    case 0x1c:
        if (m_condition->m_meleeInitData.m_corpsKind == 0) {
            if (m_resultInfo->m_isTeams == false) {
                return m_resultInfo->m_numWinners > 1;
            }
            return m_resultInfo->m_unk10 > 1;
        }
        break;
    }
    return false;
}

void stOperatorRuleMelee::calcScore() {
    setNormalResultInfo();
}

// HYPOTHESIS: the high score record of the solo modes 2 and 4: the time in seconds, the damage given (by both players when
// the second one is in) and the time in frames.
void stOperatorRuleMelee::calcHighScore() {
    u32 mode = m_condition->m_meleeInitData.m_gameMode;
    if (mode == 4 || mode == 2) {
        gmResultInfo* info = m_resultInfo;
        u32 frames = m_remainingFrameTime;
        u32 damage = info->m_playersResultInfo[0].m_giveDamage;
        if (info->m_playersResultInfo[1].m_state == 0) {
            damage += info->m_playersResultInfo[1].m_giveDamage;
        }
        info->m_playersResultInfo[0].m_unk240 = (int)frames / 60;
        info->m_playersResultInfo[0].m_unk244 = damage;
        info->m_playersResultInfo[0].m_unk248 = 0;
        info->m_playersResultInfo[0].m_unk24C = m_remainingFrameTime;
    }
}

// Updates the match displays: the time left with the count-down of the last five seconds (or the time that passed), the
// KOs of a corps match, and the coins or the stocks of the players.
void stOperatorRuleMelee::updateInfo() {
    static u32 countDownSe[5] = {
        snd_se_narration_one, snd_se_narration_two, snd_se_narration_three, snd_se_narration_four, snd_se_narration_five,
    };

    if (unkD0) {
        if (m_condition->m_meleeInitData.m_0x2_7 && g_IfMngr != NULL) {
            static_cast<IfCenter*>(g_IfMngr->m_ifCenter)->updateTimeFast(m_remainingFrameTime);
        }
        if (unkF0 > m_remainingFrameTime) {
            u32 second = unkF0 / 60;
            if (unkF0 > 60) {
                unkF0 -= 60;
            } else {
                unkF0 = 0;
            }
            if (second != 0 && second < 6) {
                u32 se = countDownSe[second - 1];
                g_sndSystem->playSE(static_cast<SndID>(se), unkAC, 0, 0, -1);
                u8 vision[5] = { 6, 5, 4, 3, 2 };
                g_Stage->setVision(vision[second - 1]);
                if (se == snd_se_narration_five && isSuddenDeath()) {
                    g_sndSystem->playSE(snd_se_Audience_Doyomeki_s, -1, 0, 0, -1);
                }
            }
        }
    } else if (unkD3) {
        if (m_condition->m_meleeInitData.m_0x2_7 && g_IfMngr != NULL) {
            static_cast<IfCenter*>(g_IfMngr->m_ifCenter)->updateTimeFast(m_frameCounter);
        }
    }
    if (unkD4 && ((unk1DC->m_flags >> 6) & 1) && g_IfMngr != NULL) {
        int kills = unk1C8 != 0 ? unk1C8 - unk1C4 : unk1C4;
        if (unk1B0 != kills) {
            g_IfMngr->dispKumiteKills(kills);
        }
    }
    if (!unkD2) {
        if (m_resultInfo->m_gameRule == 2) {
            for (int i = 0; i < m_numPlayers; i++) {
                gmPlayerInitData* player = &m_condition->m_playersInitData[i];
                gmPlayerResultInfo* info = &m_resultInfo->m_playersResultInfo[player->m_playerNo];
                if (info->m_state != 3) {
                    int coins = info->m_coins;
                    if (coins != m_playersRankPoint[i]) {
                        m_playersRankPoint[i] = coins;
                        if (g_IfMngr != NULL) {
                            g_IfMngr->m_ifPlayers[player->m_playerId]->updateStockCoin(coins);
                        }
                    }
                }
            }
        } else if (m_resultInfo->m_gameRule == 1) {
            for (int i = 0; i < m_numPlayers; i++) {
                gmPlayerInitData* player = &m_condition->m_playersInitData[i];
                gmPlayerResultInfo* info = &m_resultInfo->m_playersResultInfo[player->m_playerNo];
                if (info->m_state != 3 && g_IfMngr != NULL) {
                    IfPlayer* ifPlayer = g_IfMngr->m_ifPlayers[player->m_playerId];
                    int stock = info->m_startStockCount < 0 ? 0 : info->m_startStockCount;
                    if (ifPlayer->m_stockCount != stock) {
                        ifPlayer->updateStockCoin(stock);
                    }
                }
            }
        } else if (m_condition->m_meleeInitData.m_scoreDisplay) {
            for (int i = 0; i < m_numPlayers; i++) {
                gmPlayerInitData* player = &m_condition->m_playersInitData[i];
                gmPlayerResultInfo* info = &m_resultInfo->m_playersResultInfo[player->m_playerNo];
                if (info->m_state != 3) {
                    int point = info->m_rankCount;
                    if (point != m_playersRankPoint[i]) {
                        m_playersRankPoint[i] = point;
                        if (g_IfMngr != NULL) {
                            g_IfMngr->m_ifPlayers[player->m_playerId]->updateStockCoin(point);
                        }
                    }
                }
            }
        }
    }
}

// Sets up the results from the melee setup: the mode, rule, teams, time and stage, and clears the results of the
// players and teams. HYPOTHESIS: the last two tie-break values of each player and team are a random number and the
// reverse of the player's place, so ties end in a random order.
extern "C" void fn_27_24AC3C(stOperatorRuleMelee* rule) {
    rule->m_resultInfo->m_gameMode = rule->m_condition->m_meleeInitData.m_gameMode;
    rule->m_resultInfo->m_gameRule = rule->m_condition->m_meleeInitData.m_gameRule;
    rule->m_resultInfo->m_isTeams = rule->m_condition->m_meleeInitData.m_isTeams;
    rule->m_resultInfo->m_suicidePenalty = rule->m_condition->m_meleeInitData.m_suicideScoreMultiplier;
    // BYTES: the frames are divided as unsigned.
    rule->m_resultInfo->m_timeOrCoins = static_cast<u32>(rule->m_condition->m_meleeInitData.m_timeLimitFrames) / 3600;
    rule->m_resultInfo->m_unk1374 = rule->m_condition->m_meleeInitData.m_level;
    rule->m_resultInfo->m_isTournament = rule->m_condition->m_meleeInitData.m_0x5a_5;
    rule->m_resultInfo->m_stageKind = rule->m_condition->m_meleeInitData.m_stageKind;
    rule->m_resultInfo->m_decisionKind = gmResultInfo::Decision_NoContest;
    // HYPOTHESIS: two words of the first player that the clear keeps.
    u32 keep0 = rule->m_resultInfo->m_playersResultInfo[0].m_unk238;
    u32 keep1 = rule->m_resultInfo->m_playersResultInfo[0].m_unk23C;
    memset(rule->m_resultInfo->m_playersResultInfo, 0, sizeof(rule->m_resultInfo->m_playersResultInfo));
    memset(rule->m_resultInfo->m_teamResultInfo, 0, sizeof(rule->m_resultInfo->m_teamResultInfo));
    rule->m_resultInfo->m_playersResultInfo[0].m_unk238 = keep0;
    rule->m_resultInfo->m_playersResultInfo[0].m_unk23C = keep1;
    for (int i = 0; i < rule->m_numPlayers; i++) {
        int playerNo = rule->m_condition->m_playersInitData[i].m_playerNo;
        rule->m_resultInfo->m_playersResultInfo[playerNo].m_unk25C.m_values[8] = randi(0xFFFFFF);
        rule->m_resultInfo->m_playersResultInfo[playerNo].m_unk25C.m_values[9] = 7 - i;
    }
    for (int i = 0; i < 3; i++) {
        rule->m_resultInfo->m_teamResultInfo[i].m_unk4.m_values[8] = randi(0xFFFFFF);
        rule->m_resultInfo->m_teamResultInfo[i].m_unk4.m_values[9] = 7 - i;
    }
}

#include <ft/ft_owner.h>

extern "C" {
float fn_27_24A314(double x); // floor
float fn_27_24BF80(double x); // ceil
}

// setNormalResultInfo: fills in the result of the match. First the setup, the counts and the log of every player, then
// the KOs, the points and the ranks of the players and of the teams.
void stOperatorRuleMelee::setNormalResultInfo() {
    m_resultInfo->m_framesElapsed = m_framesElapsed;
    m_resultInfo->_0x1379[7] = 0;
    for (int i = 0; i < MAX_PLAYERS; i++) {
        m_resultInfo->m_playersResultInfo[i].m_state = 3;
        m_resultInfo->m_playersResultInfo[i].m_rank = 0;
    }
    memset(m_resultInfo->m_teamResultInfo, 0, sizeof(m_resultInfo->m_teamResultInfo));

    for (int i = 0; i < m_numPlayers; i++) {
        int entryId = g_ftManager->getEntryId(i);
        if (g_ftManager->isValidEntryId(entryId)) {
            gmPlayerInitData* player = &m_condition->m_playersInitData[i];
            gmPlayerResultInfo* info = &m_resultInfo->m_playersResultInfo[player->m_playerNo];
            ftOwner* owner = g_ftManager->getOwner(entryId);
            info->m_state = player->m_state;
            info->m_characterKind = g_ftManager->getResultFighterGmKind(entryId);
            info->m_colorFileIdx = player->m_colorFileNo;
            info->_3[0] = player->m_colorNo;
            info->m_controllerNo = player->m_padNo;
            info->m_unk5 = player->m_nameIndex;
            info->m_teamNo = player->m_teamNo;
            info->m_unk7_7 = player->m_0x1B_7;
            info->m_unk7_6 = player->m_0x1B_6;
            info->m_isStamina = player->m_isStamina;
            info->m_hitPointMax = owner->getHitPoint();
            int damage = owner->getTotalDamage();
            damage = damage > 0xFFFF ? 0xFFFF : damage;
            info->m_startDamage = damage < 0 ? 0 : damage;
            info->m_hasController = player->m_0x3E_7;

            float (*round)(double);
            if (info->m_isStamina) {
                if (m_playersLastDeadSleepFrame[i] == 0 && m_0x124[i] != 0 && m_framesElapsed - m_0x124[i] > 120) {
                    m_playersLastDeadSleepFrame[i] = m_0x124[i];
                }
                info->m_startStockCount = m_playersLastDeadSleepFrame[i] == 0;
                round = fn_27_24BF80;
            } else {
                info->m_startStockCount = owner->getStockCount();
                round = fn_27_24A314;
            }
            info->m_rankCount = 0;
            info->m_unk254 = m_playersLastDeadSleepFrame[i];
            info->m_koCount = 0;
            info->m_deadCount = owner->getDeadCount();
            info->m_suicideCount = owner->getSuicideCount();
            for (int j = 0; j < m_numPlayers; j++) {
                if (m_condition->m_playersInitData[j].m_state != 3) {
                    info->m_playerBeatCounts[m_condition->m_playersInitData[j].m_playerNo] = owner->getBeatCount(j);
                }
            }
            info->m_coins = owner->getCoin();
            info->m_pickupCoins = owner->getPickupCoin();
            info->m_lostCoins = owner->getLostCoin();
            info->m_unk1C4 = m_0x15C[i];
            info->m_unk1C8 = m_0x178[i];
            info->m_giveDamage = round(owner->getLog().m_logDataAccesser.getFloat(2, 0));
            info->m_takeDamage = round(owner->getLog().m_logDataAccesser.getFloat(0, 0));
            info->m_recoverDamage = owner->getLog().m_logDataAccesser.getInt(0, 0);
            info->m_maxDamage = round(owner->getLog().m_logDataAccesser.getFloat(1, 0));
            info->m_blowDistance = owner->getLog().m_logDataAccesser.getFloat(0xF, 0);
            info->m_unk1E0 = owner->getLog().m_logDataAccesser.getInt(0x28, 0);
            info->m_unk1E4 = owner->getLog().m_logDataAccesser.getInt(0x27, 0);
            if (owner->getLog().m_logDataAccesser.getInt(0x29, 0) != 0) {
                info->m_unk1E8 = owner->getLog().m_logDataAccesser.getInt(0x29, 0);
            }
            int fall = owner->getLog().m_logDataAccesser.getInt(0xC, 0);
            info->m_totalFall = fall;
            if (fall == 0) {
                info->m_totalBeat = 0;
                info->m_unk1EC = 0;
            } else {
                int beat = owner->getLog().m_logDataAccesser.getInt(0xD, 0);
                info->m_totalBeat = beat;
                info->m_unk1EC = beat * 100 / fall;
            }
            info->m_unk1F4 = owner->getLog().m_logDataAccesser.getInt(0xE, 0);
            info->m_unk1F0 = fall - owner->getLog().m_logDataAccesser.getInt(0xE, 0);
            info->m_unk1F8 = owner->getLog().m_logDataAccesser.getInt(0x19, 0);
            info->m_unk1FC = owner->getLog().m_logDataAccesser.getInt(0x1A, 0);
            info->m_unk200 = owner->getLog().m_logDataAccesser.getInt(0x1B, 0);
            info->m_unk204 = owner->getLog().m_logDataAccesser.getInt(0x1C, 0);
            info->m_unk208 = owner->getLog().m_logDataAccesser.getInt(0x1D, 0);
            info->m_unk20C = owner->getLog().m_logDataAccesser.getInt(0x1E, 0);
            info->m_damageSpeedMax = owner->getLog().m_logDataAccesser.getFloat(0x10, 0);
            info->m_attackSpeedMax = owner->getLog().m_logDataAccesser.getFloat(0x11, 0);
            info->m_unk218 = owner->getLog().m_logDataAccesser.getInt(0x20, 0);
            info->m_unk21C = owner->getLog().m_logDataAccesser.getInt(0x3A, 0);
            info->m_unk220 = owner->getLog().m_logDataAccesser.getInt(0x15, 0);
            info->m_unk224 = owner->getLog().m_logDataAccesser.getInt(6, 0);
            info->m_makeDropCoin = owner->getGenerateCoin();
            info->m_unk22C = owner->getLog().m_logDataAccesser.getInt(0x1F, 0);
            info->m_unk230 = owner->getLog().m_logDataAccesser.getInt(0x18, 0);
            info->m_walkDistance = owner->getLog().m_logDataAccesser.getFloat(0xC, 0);
            info->m_jumpDistance = owner->getLog().m_logDataAccesser.getFloat(0xD, 0);
            info->m_fallDistance = owner->getLog().m_logDataAccesser.getFloat(0xE, 0);
            info->m_swimDistance = owner->getLog().m_logDataAccesser.getFloat(0x14, 0);
            info->m_swimFall = owner->getLog().m_logDataAccesser.getInt(0x17, 0);
            info->m_fallButtocks = owner->getLog().m_logDataAccesser.getInt(0x16, 0);
            info->m_unk25C.m_values[0] = info->m_coins;
            info->m_unk25C.m_values[3] = info->m_giveDamage;
            info->m_unk25C.m_values[4] = info->m_takeDamage;
            info->m_unk25C.m_values[5] = 0;
            info->m_unk25C.m_values[6] = info->m_unk22C;
            info->m_unk25C.m_values[7] = owner->getLog().m_logDataAccesser.getFloat(0xD, 0);
            if (info->m_isStamina) {
                if (info->m_takeDamage > info->m_recoverDamage) {
                    info->m_takeDamage -= info->m_recoverDamage;
                    u32 takeDamage = player->m_hitPointMax < info->m_takeDamage ? player->m_hitPointMax : info->m_takeDamage;
                    info->m_takeDamage = takeDamage + info->m_recoverDamage;
                }
                info->m_maxDamage = player->m_hitPointMax < info->m_maxDamage ? player->m_hitPointMax : info->m_maxDamage;
            }
        }
    }

    if (!m_resultInfo->m_isTeams) {
        for (int i = 0; i < m_numPlayers; i++) {
            gmPlayerResultInfo* info = &m_resultInfo->m_playersResultInfo[i];
            if (info->m_state != 3) {
                for (int j = 0; j < m_numPlayers; j++) {
                    if (m_resultInfo->m_playersResultInfo[j].m_state != 3) {
                        int count = info->m_playerBeatCounts[j];
                        if (i != j) {
                            info->m_koCount += count;
                        } else {
                            info->m_deadCount += count;
                            info->m_suicideCount += count;
                        }
                    }
                }
                info->m_unk25C.m_values[1] = info->m_koCount;
                info->m_unk25C.m_values[2] = info->m_suicideCount;
            }
        }
    } else {
        for (int i = 0; i < m_numPlayers; i++) {
            gmPlayerResultInfo* info = &m_resultInfo->m_playersResultInfo[i];
            if (info->m_state != 3) {
                for (int j = 0; j < m_numPlayers; j++) {
                    if (m_resultInfo->m_playersResultInfo[j].m_state != 3) {
                        int count = info->m_playerBeatCounts[j];
                        if (info->m_teamNo != m_resultInfo->m_playersResultInfo[j].m_teamNo) {
                            info->m_koCount += count;
                        } else {
                            info->m_deadCount += count;
                            info->m_suicideCount += count;
                        }
                    }
                }
                info->m_unk25C.m_values[1] = info->m_koCount;
                info->m_unk25C.m_values[2] = info->m_suicideCount;
            }
        }
    }

    for (int i = 0; i < m_numPlayers; i++) {
        gmPlayerResultInfo* info = &m_resultInfo->m_playersResultInfo[i];
        if (info->m_state != 3) {
            if (info->m_isStamina) {
                if (info->m_unk254 != 0) {
                    info->m_rankCount = info->m_unk254 / 60 - 0xFFFFFF;
                } else {
                    info->m_rankCount = info->m_hitPointMax;
                }
            } else if (m_resultInfo->m_gameRule == 2) {
                info->m_rankCount = info->m_coins;
            } else if (m_resultInfo->m_gameRule == 1) {
                if (info->m_startStockCount != 0) {
                    info->m_rankCount = info->m_startStockCount;
                } else {
                    info->m_rankCount = info->m_unk254 / 60 - 0xFFFFFF;
                }
            } else {
                int point = info->m_suicideCount * (m_resultInfo->m_suicidePenalty + 1) - info->m_deadCount;
                info->m_rankCount = point + info->m_koCount;
            }
            info->m_rankCount = info->m_rankCount < 0xFFFFFF ? info->m_rankCount : 0xFFFFFF;
        }
    }

    int maxRank = 0;
    for (int i = 0; i < m_numPlayers; i++) {
        if (m_resultInfo->m_playersResultInfo[i].m_state != 3) {
            for (int j = 0; j < m_numPlayers; j++) {
                if (m_resultInfo->m_playersResultInfo[j].m_state != 3 && i != j) {
                    if (m_resultInfo->m_playersResultInfo[i].m_rankCount < m_resultInfo->m_playersResultInfo[j].m_rankCount) {
                        m_resultInfo->m_playersResultInfo[i].m_rank++;
                    }
                }
            }
            maxRank = maxRank < m_resultInfo->m_playersResultInfo[i].m_rank ? m_resultInfo->m_playersResultInfo[i].m_rank : maxRank;
        }
    }
    m_resultInfo->m_unk11 = maxRank;

    int numWinners = 0;
    for (int i = 0; i < m_numPlayers; i++) {
        if (m_resultInfo->m_playersResultInfo[i].m_state != 3 && m_resultInfo->m_playersResultInfo[i].m_rank == 0) {
            (&m_resultInfo->m_unk13)[numWinners++] = i;
        }
    }
    m_resultInfo->m_numWinners = numWinners;

    for (int i = 0; i < m_numPlayers; i++) {
        if (m_resultInfo->m_playersResultInfo[i].m_state != 3) {
            m_resultInfo->m_playersResultInfo[i].m_unkF = m_resultInfo->m_playersResultInfo[i].m_rank;
            for (int j = 0; j < m_numPlayers; j++) {
                if (m_resultInfo->m_playersResultInfo[j].m_state != 3 && i != j) {
                    if (m_resultInfo->m_playersResultInfo[i].m_rank == m_resultInfo->m_playersResultInfo[j].m_rank) {
                        if (m_resultInfo->m_playersResultInfo[i].m_unk25C < m_resultInfo->m_playersResultInfo[j].m_unk25C.m_values) {
                            m_resultInfo->m_playersResultInfo[i].m_unkF++;
                        }
                    }
                }
            }
        }
    }

    int last = -1;
    gmResultInfo* result = m_resultInfo;
    for (int i = 0; i < 4; i++) {
        gmPlayerResultInfo* info = &result->m_playersResultInfo[i];
        if (info->m_state != 3) {
            if (last < 0) {
                last = i;
            } else if (info->m_unkF > result->m_playersResultInfo[last].m_unkF) {
                last = i;
            }
        }
    }
    result->m_unk20 = last;

    for (int i = 0; i < m_numPlayers; i++) {
        if (m_resultInfo->m_playersResultInfo[i].m_state != 3) {
            u8 team = m_resultInfo->m_playersResultInfo[i].m_teamNo;
            if (m_resultInfo->m_playersResultInfo[i].m_isStamina || m_resultInfo->m_gameRule == 1) {
                if (m_resultInfo->m_playersResultInfo[i].m_rankCount < 0) {
                    if (m_resultInfo->m_teamResultInfo[team].m_unk0 == 0) {
                        m_resultInfo->m_teamResultInfo[team].m_unk0 = m_resultInfo->m_playersResultInfo[i].m_rankCount;
                    } else if (m_resultInfo->m_teamResultInfo[team].m_unk0 < 0) {
                        if (m_resultInfo->m_teamResultInfo[team].m_unk0 < m_resultInfo->m_playersResultInfo[i].m_rankCount) {
                            m_resultInfo->m_teamResultInfo[team].m_unk0 = m_resultInfo->m_playersResultInfo[i].m_rankCount;
                        }
                    }
                } else {
                    if (m_resultInfo->m_teamResultInfo[team].m_unk0 < 0) {
                        m_resultInfo->m_teamResultInfo[team].m_unk0 = m_resultInfo->m_playersResultInfo[i].m_rankCount;
                    } else {
                        m_resultInfo->m_teamResultInfo[team].m_unk0 += m_resultInfo->m_playersResultInfo[i].m_rankCount;
                    }
                }
            } else {
                m_resultInfo->m_teamResultInfo[team].m_unk0 += m_resultInfo->m_playersResultInfo[i].m_rankCount;
            }
            // The original adds the value of the player's index eight times instead of all eight values once.
            for (int j = 0; j < 8; j++) {
                m_resultInfo->m_teamResultInfo[team].m_unk4.m_values[i] += m_resultInfo->m_playersResultInfo[i].m_unk25C.m_values[i];
            }
            m_resultInfo->m_teamResultInfo[team].m_isPlaying = 1;
        }
    }

    int maxTeamRank = 0;
    for (int i = 0; i < 3; i++) {
        if (m_resultInfo->m_teamResultInfo[i].m_isPlaying) {
            for (int j = 0; j < 3; j++) {
                if (i != j && m_resultInfo->m_teamResultInfo[j].m_isPlaying) {
                    if (m_resultInfo->m_teamResultInfo[i].m_unk0 < m_resultInfo->m_teamResultInfo[j].m_unk0) {
                        m_resultInfo->m_teamResultInfo[i].m_rank++;
                    }
                }
            }
            maxTeamRank = maxTeamRank < m_resultInfo->m_teamResultInfo[i].m_rank ? m_resultInfo->m_teamResultInfo[i].m_rank : maxTeamRank;
        }
    }
    m_resultInfo->m_unk12 = maxTeamRank;

    int numWinnerTeams = 0;
    for (int i = 0; i < 3; i++) {
        if (m_resultInfo->m_teamResultInfo[i].m_isPlaying && m_resultInfo->m_teamResultInfo[i].m_rank == 0) {
            (&m_resultInfo->m_unk1A)[numWinnerTeams++] = i;
        }
    }
    m_resultInfo->m_unk10 = numWinnerTeams;

    for (int i = 0; i < 3; i++) {
        if (m_resultInfo->m_teamResultInfo[i].m_isPlaying) {
            m_resultInfo->m_teamResultInfo[i].m_unk2D = m_resultInfo->m_teamResultInfo[i].m_rank;
            for (int j = 0; j < 3; j++) {
                if (m_resultInfo->m_teamResultInfo[j].m_isPlaying && i != j) {
                    if (m_resultInfo->m_teamResultInfo[i].m_rank == m_resultInfo->m_teamResultInfo[j].m_rank) {
                        if (m_resultInfo->m_teamResultInfo[i].m_unk4 < m_resultInfo->m_teamResultInfo[j].m_unk4.m_values) {
                            m_resultInfo->m_teamResultInfo[i].m_unk2D++;
                        }
                    }
                }
            }
        }
    }
}

// HYPOTHESIS: the float ceil next to fn_27_24A314.
extern "C" float fn_27_24BF80(double x) {
    return ceil(x);
}

// Before a sudden death (scMelee): the players and teams tied for first get their second rank as their rank.
extern "C" void fn_27_24BFA4(gmResultInfo* result) {
    if (result->m_numWinners > 1) {
        for (int i = 0; i < MAX_PLAYERS; i++) {
            if (result->m_playersResultInfo[i].m_state != 3 && result->m_playersResultInfo[i].m_rank == 0) {
                result->m_playersResultInfo[i].m_rank = result->m_playersResultInfo[i].m_unkF;
            }
        }
    }
    if (result->m_unk10 > 1) {
        for (int i = 0; i < 3; i++) {
            if (result->m_teamResultInfo[i].m_isPlaying && result->m_teamResultInfo[i].m_rank == 0) {
                result->m_teamResultInfo[i].m_rank = result->m_teamResultInfo[i].m_unk2D;
            }
        }
    }
}

// Merges the result of a sudden death into the result of the match before it: the sudden death decides the places
// among the players (and teams) that were tied for first, the others move down by the number that took part.
void stOperatorRuleMelee::margeResultInfo(gmResultInfo* normalInfo, gmResultInfo* suddenDeathInfo) {
    u8 decisionKind = suddenDeathInfo->m_decisionKind;
    if (decisionKind == 9 || decisionKind == 10) {
        normalInfo->m_decisionKind = decisionKind;
    }
    if (normalInfo->m_unk11 == 0) {
        normalInfo->m_unk20 = suddenDeathInfo->m_unk20;
    }
    if (suddenDeathInfo->m_numWinners > 1) {
        for (int i = 0; i < MAX_PLAYERS; i++) {
            if (suddenDeathInfo->m_playersResultInfo[i].m_state != 3) {
                suddenDeathInfo->m_playersResultInfo[i].m_rank =
                    normalInfo->m_playersResultInfo[i].m_rank + suddenDeathInfo->m_playersResultInfo[i].m_unkF;
            }
        }
    }
    if (suddenDeathInfo->m_unk10 > 1) {
        for (int i = 0; i < 3; i++) {
            if (suddenDeathInfo->m_teamResultInfo[i].m_isPlaying) {
                suddenDeathInfo->m_teamResultInfo[i].m_rank =
                    normalInfo->m_teamResultInfo[i].m_rank + suddenDeathInfo->m_teamResultInfo[i].m_unk2D;
            }
        }
    }
    int numPlayers = 0;
    for (int i = 0; i < MAX_PLAYERS; i++) {
        if (suddenDeathInfo->m_playersResultInfo[i].m_state != 3) {
            numPlayers++;
        }
    }
    if (!normalInfo->m_isTeams && normalInfo->m_numWinners > 1) {
        for (int i = 0; i < MAX_PLAYERS; i++) {
            if (normalInfo->m_playersResultInfo[i].m_state != 3 && normalInfo->m_playersResultInfo[i].m_rank == 0) {
                if (suddenDeathInfo->m_playersResultInfo[i].m_state == 3) {
                    normalInfo->m_playersResultInfo[i].m_rank += numPlayers;
                    normalInfo->m_playersResultInfo[i].m_unkF += numPlayers;
                } else {
                    normalInfo->m_playersResultInfo[i].m_rank = suddenDeathInfo->m_playersResultInfo[i].m_rank;
                    normalInfo->m_playersResultInfo[i].m_unkF = suddenDeathInfo->m_playersResultInfo[i].m_unkF;
                }
            }
        }
    }
    int numTeams = 0;
    for (int i = 0; i < 3; i++) {
        if (suddenDeathInfo->m_teamResultInfo[i].m_isPlaying) {
            numTeams++;
        }
    }
    if (normalInfo->m_unk10 > 1) {
        for (int i = 0; i < 3; i++) {
            if (normalInfo->m_teamResultInfo[i].m_isPlaying && normalInfo->m_teamResultInfo[i].m_rank == 0) {
                if (suddenDeathInfo->m_teamResultInfo[i].m_isPlaying) {
                    normalInfo->m_teamResultInfo[i].m_rank = suddenDeathInfo->m_teamResultInfo[i].m_rank;
                    normalInfo->m_teamResultInfo[i].m_unk2D = suddenDeathInfo->m_teamResultInfo[i].m_unk2D;
                } else {
                    normalInfo->m_teamResultInfo[i].m_rank += numTeams;
                    normalInfo->m_teamResultInfo[i].m_unk2D += numTeams;
                }
            }
        }
    }
    OSReport("stOperatorRuleMelee::margeResultInfo( pNormalInfo:%p , pSuddenDeathInfo:%p )\n", normalInfo, suddenDeathInfo);
}

// Shows and sounds the decision of the match (the kind is the decision): the center message, the vision of the stage
// and a sound, and the announcer's call while unkDD is set. HYPOTHESIS: alternate plays the shared sounds instead.
extern "C" void fn_27_24C498(stOperatorRuleMelee* rule, int kind, int alternate) {
    sndSystem* system;
    int sound = 0;
    int voice = 0;
    switch (kind) {
    case 0:
        if (g_IfMngr) {
            static_cast<IfCenter*>(g_IfMngr->m_ifCenter)->setCenterState(4);
        }
        g_Stage->setVision(9);
        sound = 0x1fdc;
        break;
    case 1:
        if (g_IfMngr) {
            static_cast<IfCenter*>(g_IfMngr->m_ifCenter)->setCenterState(7);
        }
        g_Stage->setVision(12);
        sound = 0x1fd9;
        voice = 30;
        break;
    case 2:
        if (g_IfMngr) {
            static_cast<IfCenter*>(g_IfMngr->m_ifCenter)->setCenterState(5);
        }
        g_Stage->setVision(10);
        sound = 0x1fd7;
        voice = 30;
        break;
    case 3:
        g_Stage->setVision(11);
        if (g_IfMngr) {
            static_cast<IfCenter*>(g_IfMngr->m_ifCenter)->setCenterState(8);
        }
        sound = 0x1fd8;
        voice = 32;
        break;
    case 4:
        g_Stage->setVision(19);
        if (g_IfMngr) {
            static_cast<IfCenter*>(g_IfMngr->m_ifCenter)->setCenterState(9);
        }
        sound = 0x1fd6;
        voice = 30;
        break;
    case 5:
        break;
    }
    if (sound != 0) {
        g_sndSystem->stopGroup(rule->unkAC, 0);
        system = g_sndSystem;
        int id = 0x1fd2;
        if (!alternate) {
            id = sound;
        }
        system->playSE(static_cast<SndID>(id), -1, 0, 0, -1);
    }
    if (rule->unkDD && voice != 0) {
        system = g_sndSystem;
        int id = 0x1a;
        if (!alternate) {
            id = voice;
        }
        system->playSE(static_cast<SndID>(id), -1, 0, 0, -1);
    }
}

// The corps rule (HYPOTHESIS: corps kind 4) is set up from the global corps data.
void stOperatorRuleMelee::notifyEventSetupCorps() {
    if (m_condition->m_meleeInitData.m_corpsKind == 4) {
        initCorpsRule(g_GameGlobal->m_corps);
    }
}

extern "C" void fn_27_24CA7C(stOperatorRuleMelee* rule, bool putAll);

// Sets up a corps match: the entries from unk1B8 on belong to the corps, unk1D0 of its members are out at a time (four at
// most when they come in turns), and the place in the list starts at the first member (an all-star list resumes at the
// figures shown so far). The entries start free, and the first members are put at once if the corps asks for it.
void stOperatorRuleMelee::initCorpsRule(gmGlobalCorps* corps) {
    // BYTES: the byte counts are compared as int (signed compares in the original).
    int players = 1;
    int first;
    unk1DC = corps;
    unkD4 = true;
    switch (corps->m_isAllStarList) {
    case 0:
        if (static_cast<int>(corps->_0) >= 1) {
            players = corps->_0;
        }
        unk1B8 = players;
        unk1C4 = 0;
        unk1C8 = static_cast<u8>(unk1DC->m_numFightersInCurrentStage);
        unk1CC = 0;
        unk1D0 = static_cast<int>(unk1DC->_1) >= 1 ? static_cast<int>(unk1DC->_1) : 1;
        unk1D4 = 0;
        unk1D8 = unk1DC->m_numFightersToBeat;
        unk1E0 = true;
        break;
    case 1: {
        if (static_cast<int>(corps->_0) >= 1) {
            players = corps->_0;
        }
        unk1B8 = players;
        unk1C4 = 0;
        unk1C8 = static_cast<u8>(unk1DC->m_numFightersInCurrentStage);
        unk1CC = 0;
        unk1D0 = static_cast<int>(unk1DC->_1) >= 1 ? static_cast<int>(unk1DC->_1) : 1;
        gmGlobalCorps* allStar = unk1DC;
        first = allStar->m_figureCount;
        unk1D4 = first;
        unk1D8 = first + static_cast<u8>(allStar->m_numFightersInCurrentStage);
        unk1E0 = !m_condition->m_meleeInitData.m_0x7_2;
        break;
    }
    case 2:
        if (static_cast<int>(corps->_0) >= 1) {
            players = corps->_0;
        }
        unk1B8 = players;
        unk1C4 = 0;
        unk1C8 = static_cast<u8>(unk1DC->m_numFightersInCurrentStage);
        unk1CC = 0;
        unk1D0 = static_cast<int>(unk1DC->_1) >= 1 ? static_cast<int>(unk1DC->_1) : 1;
        unk1D4 = 0;
        unk1D8 = unk1DC->m_numFightersToBeat;
        unk1E0 = true;
        break;
    }
    int sum = unk1B8 + unk1D0;
    int end = MAX_PLAYERS;
    if (sum <= MAX_PLAYERS) {
        end = sum;
    }
    unk1BC = end;
    if (unk1DC->m_isAllStarList == 2) {
        unk1C0 = unk1B8 + 1;
    } else {
        int out = 4;
        if (end <= 4) {
            out = end;
        }
        unk1C0 = out;
    }
    for (int i = 0; i < MAX_PLAYERS; i++) {
        unk1EC[i] = 9999;
        unk208[i] = -1;
    }
    if (unk1DC->m_flag5_7) {
        fn_27_24CA7C(this, true);
    }
}

extern "C" void fn_27_23E34C(stLoaderPlayer* loader);

// HYPOTHESIS: the corps check of the frame. True once the corps members to beat (unk1C8, 0 for no limit) are beaten.
// Otherwise it puts the next members and counts the frames since a member of an entry was beaten (unk1EC); ten frames
// after the time in m_0x140, the fighter of the entry is taken out (state 3), or handed to fn_27_23E34C for the kinds
// from 0x2E to 0x31.
extern "C" int fn_27_24C91C(stOperatorRuleMelee* rule) {
    if (!rule->unkD4 || g_gfApplication->m_pauseState != 0) {
        return false;
    }
    if (rule->unk1C8 != 0 && rule->unk1C8 <= rule->unk1C4) {
        return true;
    }
    fn_27_24CA7C(rule, false);
    for (int i = rule->unk1B8; i < MAX_PLAYERS; i++) {
        int frames = rule->unk1EC[i];
        if (frames != 0 && frames < 99999) {
            rule->unk1EC[i] = frames + 1;
            if (rule->unk1E1 && rule->unk1EC[i] == rule->m_0x140[i] + 10) {
                stLoaderPlayer* loader = g_stLoaderManager->m_loaderPlayers[i];
                if (loader != NULL) {
                    gmPlayerInitData* initData = loader->getWatchPlayerInitData();
                    if (initData->m_characterKind < 0x2E || initData->m_characterKind > 0x31) {
                        if (initData->m_state != 3) {
                            initData->m_state = 3;
                            rule->m_0x140[i] += rule->unk1EC[i] + 60;
                        }
                    } else {
                        fn_27_23E34C(loader);
                    }
                }
            }
        }
    }
    return false;
}

// TODO: clean up, give variables real names
// BYTES: the call of putCorpsPutMember passes the entry without the sign extension that its s8 parameter would need,
// so the rule is called through a view with an int parameter.
namespace jj_24CA7C {
struct MainObj_base { char pad[0x3c]; };

class MainObj : public MainObj_base {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual int v46(unsigned char* a, unsigned char* b);
    virtual int v47(unsigned char a, unsigned char b, void** c, int* d, unsigned char* e);
    virtual void v48(void* a, unsigned char b, unsigned char c, int d, int e);

    char pad_40[0x94];
    unsigned char m_d4;
    char pad_d5[0xF7];
    int m_1cc;
    int m_1d0;
    int m_1d4;
    char pad_1d8[8];
    unsigned char m_1e0;
    char pad_1e1[0xb];
    int m_1ec[7];
    int m_208[1];
};

struct OtherObj_base { char pad[0x3c]; };

class OtherObj : public OtherObj_base {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
};

extern "C" void fn_27_24CA7C(MainObj* self, int arg2) {
    if (self->m_d4 == 0) return;
    if (self->m_1e0 == 0) return;

    void* obj;
    int index;
    unsigned char byteA;
    unsigned char byte9;
    unsigned char byte8;

    while (self->m_1e0 != 0 && self->m_1cc < self->m_1d0) {
        if (!self->v46(&byteA, &byte9)) break;
        if (!self->v47(byteA, byte9, &obj, &index, &byte8)) break;
        self->v48(obj, byteA, byte9, index, arg2);
        self->m_208[index] = self->m_1d4;
        self->m_1ec[index] = 0;
        self->m_1cc++;
        self->m_1d4++;
        if (byte8 != 0) {
            reinterpret_cast<OtherObj*>(obj)->v24();
        }
        if (arg2 == 0) break;
    }
}
}

// Gives the fighter and costume of the next corps member: a corps list shares the fighter of the corps and has a costume
// for each member, an all-star list has both for each entry. At the end of the list it stops putting members.
bool stOperatorRuleMelee::getNextCorpsPutMemberCharaKind(u8* characterKind, u8* colorNo) {
    if (unk1D4 < unk1D8) {
        if (unk1DC->m_isAllStarList == 0) {
            *characterKind = unk1DC->m_characterKind;
            *colorNo = unk1DC->m_costumeIds[unk1D4];
        } else {
            *characterKind = unk1DC->m_playersInitData[unk1D4].m_characterKind;
            *colorNo = unk1DC->m_playersInitData[unk1D4].m_costumeId;
        }
        return true;
    }
    unk1E0 = false;
    return false;
}

// Finds an entry for the next corps member: an entry whose member is out. In a match with several members at a time it
// searches from the end, and takes only an entry that holds a kind from 0x2E to 0x31 or a player in state 3.
// The loader is handed back as a word (the signature has u32 pointers).
bool stOperatorRuleMelee::searchCorpsPutMember(u32 characterKind, int unk2, u32* outLoader, u32* outEntry, u8* outFound) {
    int i;
    stLoaderPlayer* loader;
    if (unk1E1) {
        *outLoader = 0;
        if (characterKind < 0x2E) {
            i = unk1C0 - 1;
        } else {
            i = unk1BC - 1;
        }
        while (i >= unk1B8) {
            if (m_0x140[i] < unk1EC[i]) {
                loader = g_stLoaderManager->m_loaderPlayers[i];
                if (loader != NULL) {
                    gmPlayerInitData* initData = loader->getWatchPlayerInitData();
                    if ((initData->m_characterKind >= 0x2E && initData->m_characterKind <= 0x31) || initData->m_state == 3) {
                        *outLoader = reinterpret_cast<u32>(loader);
                        *outEntry = i;
                        *outFound = true;
                        return true;
                    }
                }
            }
            i--;
        }
    } else {
        *outLoader = 0;
        for (i = unk1B8; i < unk1BC; i++) {
            if (m_0x140[i] < unk1EC[i]) {
                loader = g_stLoaderManager->m_loaderPlayers[i];
                if (loader != NULL) {
                    *outLoader = reinterpret_cast<u32>(loader);
                    *outEntry = i;
                    *outFound = true;
                    return true;
                }
            }
        }
    }
    return *outLoader != 0;
}

#include <mu/menu.h>

extern "C" int exchangeGmCharacterKind2MuSelchkind__6muMenuFi(int kind);

// Sets up the entry of the next corps member: the fighter, its colour and the CPU and reactions of the corps (or of the
// entry of an all-star list, with its stocks). A member that does not enter at the start goes to start point 0x1E.
void stOperatorRuleMelee::putCorpsPutMember(stLoaderPlayer* loader, u32 characterKind, u32 colorNo, s8 playerNo, bool unk5) {
    gmPlayerInitData* initData = loader->getWatchPlayerInitData();
    initData->m_characterKind = static_cast<gmCharacterKind>(characterKind);
    initData->m_state = 1;
    initData->m_playerId = playerNo;
    initData->m_teamNo = 1;
    int selchKind = exchangeGmCharacterKind2MuSelchkind__6muMenuFi(characterKind);
    int colorFileNo;
    if (selchKind == 0x28) {
        colorFileNo = 0;
    } else {
        colorFileNo = muMenu::getFighterColorFileNo(selchKind, colorNo);
    }
    initData->m_colorFileNo = colorFileNo;
    initData->m_colorNo = colorNo;
    initData->m_0x1B_7 = true;
    if (unk1DC->m_isAllStarList == 0) {
        u8 cpuType;
        if (unk1DC->m_cpuType != 0) {
            cpuType = unk1DC->m_cpuType;
        } else {
            // HYPOTHESIS: without a CPU type of the corps, the members take turns between types 7 and 0.
            cpuType = 7;
            if (unk1E8++ & 1) {
                cpuType = 0;
            }
        }
        initData->m_cpuType = cpuType;
        initData->m_cpuRank = unk1DC->m_cpuRank;
        initData->m_isNoVoice = unk1DC->m_isNoVoice;
        initData->m_startDamage = unk1DC->unk8;
        initData->m_attackReactionMul = unk1DC->m_attackReactionMul;
        initData->m_damageReactionMul = unk1DC->m_damageReactionMul;
        initData->m_scale = unk1DC->m_scale;
        initData->m_stockCount = 1;
    } else {
        initData->m_isNoVoice = unk1DC->m_isNoVoice;
        gmPlayerCorpsInitData* member = &unk1DC->m_playersInitData[unk1D4];
        // BYTES: the byte that was loaded is stored, not the sign-extended value it is compared as.
        s8 stockCount = member->m_stockCount;
        initData->m_stockCount = stockCount >= 1 ? static_cast<u8>(stockCount) : 1;
        initData->m_cpuType = member->m_cpuType;
        initData->m_cpuRank = member->m_cpuRank;
        initData->m_attackReactionMul = member->m_attackReactionMul;
        initData->m_damageReactionMul = member->m_damageReactionMul;
        initData->m_scale = member->m_scale;
    }
    if (!unk5) {
        initData->m_startPointIdx = 0x1E;
    }
    unk1E4++;
}

// Publishes the remaining time and the sudden death flag of the match in this console's AID info.
static inline void setNetworkMatchInfo(muWifiInterfaceTask* task, int remainingFrameTime, u8 isSuddenDeath) {
    u8 aid = Network::getMyAID();
    if (aid == 0xFF) {
        aid = 4;
    }
    muWifiAIDInfo* info = &task->m_aidInfos[aid];
    info->unk56_b2 = isSuddenDeath;
    info->unk8 = remainingFrameTime;
}

// Takes a player whose console left out of the match: as a CPU player (HYPOTHESIS: unk225) or leaving.
static inline int removeNetworkPlayer(stOperatorRuleMelee* rule, gmPlayerInitData* player, int playerNo) {
    player->m_isRemoved = true;
    if (rule->unk225) {
        int entryId = g_ftManager->getEntryId(playerNo);
        if (entryId != -1) {
            g_ftManager->setFighterOperationType(entryId, 1);
            g_ftManager->setFighterOperationCpuType(entryId, player->m_cpuType);
            g_aiMgr->setCpuRank(playerNo, player->m_cpuRank);
        }
    } else {
        player->m_state = 3;
    }
    return true;
}

// The network check of the frame: a network error ends the network match; otherwise the match info is published, and
// (HYPOTHESIS: unk226) the players of consoles that are gone are taken out and the key recorder is told which stay.
extern "C" void fn_27_24CF90(stOperatorRuleMelee* rule) {
    muWifiInterfaceTask* task = g_muWifiInterfaceTask;
    if (task != NULL) {
        if (task->getNetworkErrorLevel() > 0) {
            rule->unk224 = 0;
            return;
        }
        setNetworkMatchInfo(task, rule->unkD0 ? rule->m_remainingFrameTime : -1, rule->m_unk76);
        if (rule->unk226) {
            int removed = false;
            int keepMask = 0;
            for (int i = 0; i < rule->m_numPlayers; i++) {
                gmPlayerInitData* player = &rule->m_condition->m_playersInitData[i];
                if (player->m_state != 0 || player->m_0x3E_7) {
                    keepMask |= 1 << i;
                } else if (!player->m_isRemoved && !task->getPlayerLive(i)) {
                    removed = removeNetworkPlayer(rule, player, i);
                } else {
                    keepMask |= 1 << i;
                }
            }
            if (removed && ipSwitch::getInstance() && ipSwitch::getInstance()->m_keyRecorder) {
                // BYTES: the command and the mask are passed as a byte and a halfword.
                ipSwitch::getInstance()->m_keyRecorder->setSyncCommand(static_cast<u8>(rule->unk225 ? 1 : 2),
                                                                     static_cast<u16>(keepMask));
            }
        }
    }
}

// Removes the players still in that are not in the mask: as a CPU (mode 1) or leaving (state 3).
void stOperatorRuleMelee::deletePlayer(u32 mode, u32 keepMask) {
    for (int i = 0; i < m_numPlayers; i++) {
        gmPlayerInitData* player = &m_condition->m_playersInitData[i];
        if (player->m_state == 0) {
            if (!player->m_isRemoved && !(keepMask & (1 << i))) {
                player->m_isRemoved = true;
                if (mode == 1) {
                    int entryId = g_ftManager->getEntryId(i);
                    if (entryId != -1) {
                        g_ftManager->setFighterOperationType(entryId, 1);
                        g_ftManager->setFighterOperationCpuType(entryId, player->m_cpuType);
                        g_aiMgr->setCpuRank(i, player->m_cpuRank);
                    }
                } else {
                    player->m_state = 3;
                }
            }
        }
    }
}

// In a network match the second rank of each player's result goes to the Wi-Fi task's ranking bytes.
// HYPOTHESIS: the loop runs over all players although the task keeps four bytes (unkFE3 follows).
void stOperatorRuleMelee::networkWriteRanking() {
    if (unk224) {
        u8* rank = g_muWifiInterfaceTask->unkFDF;
        for (int i = 0; i < m_numPlayers; i++) {
            gmPlayerInitData* player = &m_condition->m_playersInitData[i];
            if (player->m_state != 3) {
                int playerNo = player->m_playerNo;
                if (playerNo >= 0 && playerNo < 4) {
                    rank[i] = m_resultInfo->m_playersResultInfo[playerNo].m_unkF;
                }
            }
        }
    }
}

// The stocks left of the human players with a controller (a negative count counts as one).
int stOperatorRuleMelee::getLocalHumanTotalStock() {
    int total = 0;
    for (int i = 0; i < m_numPlayers; i++) {
        gmPlayerResultInfo* info = &m_resultInfo->m_playersResultInfo[i];
        if (info->m_state == 0 && info->m_hasController) {
            total += getStock(info);
        }
    }
    return total;
}

int stOperatorRuleMelee::getPlayerStock(int playerNo) {
    return getStock(&m_resultInfo->m_playersResultInfo[m_condition->m_playersInitData[playerNo].m_playerNo]);
}

// Per team: the members, and the stocks left of the members still in (and the count of teams with stocks left).
void stOperatorRuleMelee::getTeamTotalStock(int* numTeams, int* teamStocks, int* teamMembers) {
    *numTeams = 0;
    teamStocks[0] = 0;
    teamMembers[0] = 0;
    teamStocks[1] = 0;
    teamMembers[1] = 0;
    teamStocks[2] = 0;
    teamMembers[2] = 0;
    for (int i = 0; i < m_numPlayers; i++) {
        gmPlayerResultInfo* info = &m_resultInfo->m_playersResultInfo[i];
        if (info->m_state != 3) {
            u8 team = info->m_teamNo;
            teamMembers[team]++;
            if (info->m_startStockCount != 0) {
                if (teamStocks[team] == 0) {
                    (*numTeams)++;
                }
                int stock = info->m_startStockCount;
                teamStocks[team] += stock < 1 ? 1 : stock;
            }
        }
    }
}

void stOperatorRuleMelee::getExistTeam(int* numTeams) {
    *numTeams = 0;
    u32 teams = 0;
    for (int i = 0; i < m_numPlayers; i++) {
        gmPlayerResultInfo* info = &m_resultInfo->m_playersResultInfo[i];
        if (info->m_state != 3) {
            u32 bit = 1 << info->m_teamNo;
            if (!(teams & bit)) {
                teams |= bit;
                (*numTeams)++;
            }
        }
    }
}

// Brings the results to the normal game speed: at another speed the frame counts are doubled and the top speeds halved,
// and above the normal speed a third of that is kept (the counts of a game at 1.5 speed count two thirds). The KO and fall
// logs of the first four players are put in order (fn_27_249E78).
void stOperatorRuleMelee::adjustResultInfo() {
    for (int i = 0; i < m_numPlayers; i++) {
        gmPlayerResultInfo* info = &m_resultInfo->m_playersResultInfo[i];
        if (1.0f != m_condition->m_meleeInitData.m_gameSpeed) {
            info->m_unk1E0 *= 2;
            info->m_unk1E4 *= 2;
            info->m_unk1E8 *= 2;
            info->m_unk218 *= 2;
            info->m_unk21C *= 2;
            info->m_damageSpeedMax *= 0.5f;
            info->m_attackSpeedMax *= 0.5f;
            if (1.0f < m_condition->m_meleeInitData.m_gameSpeed) {
                info->m_unk1E0 /= 3;
                info->m_unk1E4 /= 3;
                info->m_unk1E8 /= 3;
                info->m_unk218 /= 3;
                info->m_unk21C /= 3;
                info->m_damageSpeedMax *= 3.0f;
                info->m_attackSpeedMax *= 3.0f;
            }
            info->m_damageSpeedMaxDisplay = info->m_damageSpeedMax;
            info->m_attackSpeedMaxDisplay = info->m_attackSpeedMax;
        }
        if (i < 4) {
            fn_27_249E78(this, m_0x15C[i], info->m_koTargets);
            fn_27_249E78(this, m_0x15C[i], info->m_koCauses);
            fn_27_249E78(this, m_0x178[i], info->m_deadTargets);
            fn_27_249E78(this, m_0x178[i], info->m_deadCauses);
        }
    }
}

// BYTES: file-scope resume markers form one pool. Indexing m_playersInitData
// keeps the player pointer live across calls without displacing the pool base.
ST_OPERATOR_TAG(0xBFD);
ST_OPERATOR_TAG(0xC0E);
ST_OPERATOR_TAG(0xC41);
ST_OPERATOR_TAG(0xC46);
ST_OPERATOR_TAG(0xC4C);
ST_OPERATOR_TAG(0xC57);

extern "C" void fn_27_24D6A0(stOperatorRuleMelee* self) {
    gmPlayerInitData* entry;
    u32 bit;
    s32 i;

    if (!self->unk235) {
        return;
    }
    switch (self->m_unk76) {
    case 0:
        break;
    default:
        return;
    }
    switch (self->unk240.m_line) {
    case 0:
        ST_OPERATOR_SAVE(self->unk240, 0xBFD);
    case 0xBFD:
        switch (self->m_condition->m_meleeInitData.m_gameMode) {
        case 0:
        case 1:
        case 14:
        case 23:
        case 24:
        case 28:
        case 33: {
            u8 enabled = 0;
            if (self->unkDC && !self->m_condition->m_meleeInitData.m_isStamina) {
                enabled = 1;
            }
            self->unk235 = enabled;
            break;
        }
        default:
            self->unk235 = 0;
            break;
        }
        ST_OPERATOR_SAVE(self->unk240, 0xC0E);
        return;
    case 0xC0E:
        self->unk238 = 0;
    case 0xC57:
    scan:
        for (i = 0; i < 4; i++) {
            entry = &self->m_condition->m_playersInitData[i];
            if (entry->m_state != 3) {
                if (self->m_resultInfo->m_playersResultInfo[entry->m_playerNo].m_startStockCount == 0) {
                    bit = 1 << i;
                    if (!(self->unk238 & bit)) {
                        self->unk238 |= bit;
                        if (entry->m_state == 0) {
                            g_sndSystem->playSE((SndID)(entry->m_playerId + 0x1fe8), self->unkAC, 0, 0, -1);
                            Stage* stage = g_Stage;
                            u8 vision[4] = { 15, 16, 17, 18 };
                            stage->setVision(vision[entry->m_playerId]);
                        } else {
                            g_sndSystem->playSE((SndID)0x1fec, self->unkAC, 0, 0, -1);
                        }
                        if (self->m_condition->m_meleeInitData.m_stageKind == 0x24) {
                            g_sndSystem->playSE((SndID)0x1d1e, -1, 0, 0, -1);
                        }
                        self->unk23C = 0;
                        goto delay1;
                    }
                } else {
                    goto clear;
                }
            }
            continue;
        inc41:
            self->unk23C++;
            ST_OPERATOR_SAVE(self->unk240, 0xC41);
            return;
        case 0xC41:
        delay1:
            if (self->unk23C < 0x50) {
                goto inc41;
            }
            g_sndSystem->playSE((SndID)0x1fed, self->unkAC, 0, 0, -1);
            ST_OPERATOR_SAVE(self->unk240, 0xC46);
            return;
        case 0xC46:
            self->unk23C = 0;
            goto check4c;
        inc4c:
            self->unk23C++;
            ST_OPERATOR_SAVE(self->unk240, 0xC4C);
            return;
        case 0xC4C:
        check4c:
            if (self->unk23C < 0x50) {
                goto inc4c;
            }
            goto scan;
        clear:
            self->unk238 &= ~(1 << i);
        }
        ST_OPERATOR_SAVE(self->unk240, 0xC57);
        return;
    }
}

ST_OPERATOR_TAG(0xC64);
ST_OPERATOR_TAG(0xC74);
ST_OPERATOR_TAG(0xCEF);

extern "C" void fn_27_24D9D8(stOperatorRuleMelee* self) {
    gmPlayerInitData* player;
    if (!self->unk248 || self->m_unk76) {
        return;
    }
    switch (self->unk24C.m_line) {
    case 0:
        ST_OPERATOR_SAVE(self->unk24C, 0xC64);
        /* fallthrough */
    case 0xC64: {
        gmMeleeInitData& rules = self->m_condition->m_meleeInitData;
        u32 kind = rules.m_gameMode;
        switch (kind) {
        case 0:
        case 1:
        case 14:
        case 23:
        case 24:
        case 28:
        case 33: {
            u8 flag = 0;
            if (rules.m_gameRule == Game_Rule_Stock && rules.m_isTeams == true) {
                flag = 1;
            }
            self->unk248 = flag;
            break;
        }
        default:
            self->unk248 = 0;
            break;
        }
        ST_OPERATOR_SAVE(self->unk24C, 0xC74);
        return;
    }
    case 0xC74:
    case 0xCEF: {
        f32 zero = 0.0f;
        for (s32 i = 0; i < 4; i++) {
            player = &self->m_condition->m_playersInitData[i];
            if (player->m_state == 0) {
                if ((u8)player->m_controllerNo != 0) {
                    if (self->m_resultInfo->m_playersResultInfo[player->m_playerNo].m_startStockCount == 0) {
                        ipPadStatus pad;
                        ipSwitch::getInstance()->getPadStatus(i, pad);
                        if (pad.m_button & 0x10) {
                            // BYTES: read the team as an unsigned byte before comparing it.
                            s32 team = *reinterpret_cast<const u8*>(&player->m_teamNo);
                            s32 mostStocks = 1;
                            gmPlayerInitData* donor = NULL;
                            s32 donorIndex;
                            for (s32 j = 0; j < 4; j++) {
                                if (j != i) {
                                    gmPlayerInitData* candidate = &self->m_condition->m_playersInitData[j];
                                    if ((u8)candidate->m_teamNo == team) {
                                        s8 stockCount = self->m_resultInfo->m_playersResultInfo[candidate->m_playerNo]
                                                            .m_startStockCount;
                                        if (mostStocks < stockCount) {
                                            mostStocks = stockCount;
                                            donor = candidate;
                                            donorIndex = j;
                                        }
                                    }
                                }
                            }
                            if (donor) {
                                g_sndSystem->playSE((SndID)0x1FD1, self->unkAC, 0, 0, -1);
                                int entry = g_ftManager->getEntryId(donorIndex);
                                if (g_ftManager->isValidEntryId(entry)) {
                                    ftOwner* donorOwner = g_ftManager->getOwner(entry);
                                    int stocks = donorOwner->getStockCount();
                                    if (stocks > 1) {
                                        int recipientId = g_ftManager->getEntryId(i);
                                        if (g_ftManager->isValidEntryId(recipientId)) {
                                            ftOwner* recipientOwner = g_ftManager->getOwner(recipientId);
                                            recipientOwner->setStockCount(1);
                                            donorOwner->setStockCount(stocks - 1);
                                            self->m_operatorFighterRebirths[i]->m_rebirthFrames = zero;
                                            self->m_operatorFighterRebirths[i]->startOperator();
                                            if (g_IfMngr != 0) {
                                                g_IfMngr->sharePlayerStock(donor->m_playerId, player->m_playerId);
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        ST_OPERATOR_SAVE(self->unk24C, 0xCEF);
        break;
    }
    }
}

// Picks the winners shown after the match (scMelee): the last player and team in with a zero second rank, and the
// winning player, which in a team match is the member of the winning team with the lowest second rank.
extern "C" void fn_27_24DD38(gmResultInfo* result) {
    u8 selected = 0;
    for (int i = 0; i < 4; i++) {
        if (result->m_playersResultInfo[i].m_state != 3 && result->m_playersResultInfo[i].m_unkF == 0) {
            selected = i;
        }
    }
    result->m_unk1D = selected;
    selected = 0;
    for (int i = 0; i < 3; i++) {
        if (result->m_teamResultInfo[i].m_isPlaying && result->m_teamResultInfo[i].m_unk2D == 0) {
            selected = i;
        }
    }
    result->m_winningTeam = selected;
    if (result->m_isTeams == 1) {
        u8 team;
        int candidate;
        for (int i = 0; i < 4; i++) {
            if (result->m_playersResultInfo[i].m_state == 3) {
                continue;
            }
            team = result->m_winningTeam;
            if (team == result->m_playersResultInfo[i].m_teamNo) {
                candidate = i;
                for (int j = 0; j < 4; j++) {
                    if (result->m_playersResultInfo[j].m_state != 3 && team == result->m_playersResultInfo[j].m_teamNo &&
                        i != j && result->m_playersResultInfo[i].m_unkF > result->m_playersResultInfo[j].m_unkF) {
                        candidate = -1;
                        break;
                    }
                }
                if (candidate >= 0) {
                    result->m_winningPlayer = candidate;
                    return;
                }
            }
        }
    } else {
        result->m_winningPlayer = result->m_unk1D;
    }
}

void* lbl_27_bss_59A8;
