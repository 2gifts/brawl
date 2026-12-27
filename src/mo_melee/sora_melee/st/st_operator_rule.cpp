#include <ft/ft_manager.h>
#include <gf/gf_application.h>
#include <gf/gf_pad_system.h>
#include <gf/gf_rumble.h>
#include <gm/gm_global.h>
#include <gm/gm_global_corps.h>
#include <if/if_center.h>
#include <if/if_mngr.h>
#include <ip/ip_switch.h>
#include <mu/wifi/mu_wifi_interface.h>
#include <revolution/OS.h>
#include <snd/snd_system.h>
#include <st/operator/st_operator_controller.h>
#include <st/operator/st_operator_network.h>
#include <st/operator/st_operator_rule.h>
#include <st/st_event_rule.h>
#include <st/st_global_utility.h>
#include <string.h>
#include <types.h>

extern u8 lbl_27_bss_59D8; // HYPOTHESIS: set while the match shows its network errors (st_operator_info.cpp)

// The state of the replay saving before it starts.
#pragma explicit_zero_data on
static stOperatorRule::SaveReplayStatus s_saveReplayInit = stOperatorRule::SaveReplay_Init;
#pragma explicit_zero_data reset

stOperatorRule::stOperatorRule() : stOperator("StOperatorRule") {
    m_operatorBgm = NULL;
    m_operatorNetwork = NULL;
    m_operatorController = NULL;
    unk54 = NULL;
    m_isGameSet = false;
    unk75 = false;
    m_unk76 = false;
    // BYTES: a const pointer variable (it shows in the registers).
    sndSystem* const system = g_sndSystem;
    unkAC = system->unk6E8 = (u16)(system->unk6E8 + 1);
    m_corpsCount = 0xFF439EB2;
    m_saveReplayStatus = s_saveReplayInit;
    m_saveReplayLine = 0;
    m_unkBD = false;
    m_unkBE = false;
    for (int i = 0; i < 7; i++) {
        m_operatorFighterRebirths[i] = NULL;
    }
}

stOperatorRule::~stOperatorRule() { }

void stOperatorRule::processBegin() { }

bool stOperatorRule::isEnd() {
    return false;
}

void stOperatorRule::startOperator() {
    if (unk54) {
        unk54->notifyEventStartGame();
    }
}

bool stOperatorRule::isSuddenDeath() {
    return false;
}

void stOperatorRule::calcScore() { }

void stOperatorRule::notifyEventKnockout(u32) { }

bool stOperatorRule::notifyEventDead(int entryId, u32 playerIndex, int) {
    return true;
}

void stOperatorRule::notifyEventBeat(u32 playerIndex1, u32 playerIndex2) {
    if (m_condition->m_meleeInitData.m_0x3_2 && g_IfMngr) {
        if (m_condition->m_meleeInitData.m_isTeams == true &&
            (u8)m_condition->m_playersInitData[playerIndex1].m_teamNo ==
                (u8)m_condition->m_playersInitData[playerIndex2].m_teamNo) {
            g_IfMngr->m_ifPlayers[m_condition->m_playersInitData[playerIndex1].m_playerId]->setScoreVary(-1);
            g_IfMngr->m_ifPlayers[m_condition->m_playersInitData[playerIndex2].m_playerId]->setScoreVary(-1);
            return;
        } else {
            g_IfMngr->m_ifPlayers[m_condition->m_playersInitData[playerIndex1].m_playerId]->setScoreVary(1);
        }
        g_IfMngr->m_ifPlayers[m_condition->m_playersInitData[playerIndex2].m_playerId]->setScoreVary(-1);
    }
}

void stOperatorRule::notifyEventStartStage() {
    unk78 = 0;
    memset(unk7C, 0, sizeof(unk7C));
    memset(unk8C, 0, sizeof(unk8C));
    checkDispCorps();
    if (unk54) {
        unk54->notifyEventStartStage();
    }
}

void stOperatorRule::notifyEventSetupCorps() { }

void stOperatorRule::nortifyNetworkOtherNodeExit() { }

void stOperatorRule::notifyEventYoshiEgg(int num) {
    if (unk54) {
        unk54->notifyEventYoshiEgg(num);
    }
}

void stOperatorRule::notifyEventPikminBloom() {
    if (unk54) {
        unk54->notifyEventPikminBloom();
    }
}

// HYPOTHESIS: the ids of each fighter kind: the menu's character kind, the kind of its stock icon and its figure.
struct stOperatorRuleCharacterKindEntry {
    u8 m_gmKind;
    u8 m_muKind;
    u8 m_stockKind;
    u8 m_figureId;
};

static stOperatorRuleCharacterKindEntry s_characterKinds[] = {
    { Character_Mario, 0x00, 0x00, 0x01 },
    { Character_DonkeyKong, 0x01, 0x01, 0x03 },
    { Character_Link, 0x02, 0x02, 0x05 },
    { Character_Samus, 0x03, 0x03, 0x07 },
    { Character_ZeroSuitSamus, 0x03, 0x17, 0x2F },
    { Character_Yoshi, 0x04, 0x04, 0x09 },
    { Character_Kirby, 0x05, 0x05, 0x0B },
    { Character_Fox, 0x06, 0x06, 0x0D },
    { Character_Pikachu, 0x07, 0x07, 0x0F },
    { Character_Luigi, 0x08, 0x08, 0x11 },
    { Character_CaptainFalcon, 0x09, 0x09, 0x13 },
    { Character_Ness, 0x0A, 0x0A, 0x15 },
    { Character_Bowser, 0x0B, 0x0B, 0x17 },
    { Character_Peach, 0x0C, 0x0C, 0x19 },
    { Character_Zelda, 0x0D, 0x0D, 0x1B },
    { Character_Sheik, 0x0D, 0x0E, 0x1D },
    { Character_IceClimbers, 0x0E, 0x0F, 0x1F },
    { Character_IceClimbers_Popo, 0x0E, 0x0F, 0x1F },
    { Character_IceClimbers_Nana, 0x0E, 0x0F, 0x1F },
    { Character_Marth, 0x1D, 0x10, 0x21 },
    { Character_MrGameAndWatch, 0x1E, 0x11, 0x23 },
    { Character_Falco, 0x0F, 0x12, 0x25 },
    { Character_Ganondorf, 0x10, 0x13, 0x27 },
    { Character_Wario, 0x11, 0x14, 0x29 },
    { Character_MetaKnight, 0x12, 0x15, 0x2B },
    { Character_Pit, 0x13, 0x16, 0x2D },
    { Character_Olimar, 0x14, 0x18, 0x31 },
    { Character_Lucas, 0x15, 0x19, 0x3D },
    { Character_DiddyKong, 0x16, 0x1A, 0x3F },
    { Character_PokeLizardon_Trainer, 0x1B, 0x1B, 0x41 },
    { Character_PokeLizardon_Solo, 0x1B, 0x1C, 0x43 },
    { Character_PokeZenigame_Trainer, 0x1B, 0x1B, 0x41 },
    { Character_PokeZenigame_Solo, 0x1B, 0x1D, 0x45 },
    { Character_PokeFushigisou_Trainer, 0x1B, 0x1B, 0x41 },
    { Character_PokeFushigisou_Solo, 0x1B, 0x1E, 0x47 },
    { Character_KingDedede, 0x17, 0x1F, 0x49 },
    { Character_Lucario, 0x1C, 0x20, 0x4B },
    { Character_Ike, 0x18, 0x21, 0x4D },
    { Character_ROB, 0x19, 0x22, 0x4F },
    { Character_Jigglypuff, 0x1F, 0x23, 0x53 },
    { Character_ToonLink, 0x20, 0x25, 0x55 },
    { Character_Wolf, 0x21, 0x27, 0x57 },
    { Character_Snake, 0x1A, 0x28, 0x59 },
    { Character_Sonic, 0x22, 0x29, 0x5B },
    { Character_GigaBowser, 0x0B, 0x0B, 0x68 },
    { Character_WarioMan, 0x11, 0x14, 0x6F },
    { Character_Alloy_Red, 0x23, 0x3D, 0x00 },
    { Character_Alloy_Blue, 0x23, 0x3D, 0x00 },
    { Character_Alloy_Yellow, 0x23, 0x3D, 0x00 },
    { Character_Alloy_Green, 0x23, 0x3D, 0x00 },
    { Character_MarioD, 0x00, 0x00, 0x01 },
};

// HYPOTHESIS: the status that doSaveReplay leaves behind at each of the lines it goes on at.
static stOperatorRule::SaveReplayStatus s_saveReplayStop = stOperatorRule::SaveReplay_Run;
static stOperatorRule::SaveReplayStatus s_saveReplayStopSound = stOperatorRule::SaveReplay_Run;
static stOperatorRule::SaveReplayStatus s_saveReplaySelect = stOperatorRule::SaveReplay_Run;
static stOperatorRule::SaveReplayStatus s_saveReplaySave = stOperatorRule::SaveReplay_Run;
static stOperatorRule::SaveReplayStatus s_saveReplayClose = stOperatorRule::SaveReplay_Run;
static stOperatorRule::SaveReplayStatus s_saveReplayNextGame = stOperatorRule::SaveReplay_Run;
static stOperatorRule::SaveReplayStatus s_saveReplayEndMatching = stOperatorRule::SaveReplay_Run;
static stOperatorRule::SaveReplayStatus s_saveReplayEnd = stOperatorRule::SaveReplay_End;

static inline bool isInCharacterKinds(int kind) {
    return kind >= 0 && kind < 0x33;
}

static inline u8 getStockKind(int kind) {
    if (isInCharacterKinds(kind)) {
        return s_characterKinds[kind].m_stockKind;
    }
    return 0x3D;
}

u32 stOperatorRule::exchangeGmCharacterKindToMuCharKind(gmCharacterKind kind) {
    if (isInCharacterKinds(kind)) {
        return s_characterKinds[kind].m_muKind;
    }
    return 0x23;
}

u32 stOperatorRule::exchangeGmCharacterKind2FigureId(gmCharacterKind kind) {
    if (isInCharacterKinds(kind)) {
        return s_characterKinds[kind].m_figureId;
    }
    return 0;
}

void stOperatorRule::updateRealtimeHandi(gmResultInfo* result, float deltaFrame) {
    if (m_condition->m_meleeInitData.m_0x5_5) {
        if (0.0f < deltaFrame) {
            unk78 = 0;
            int highest;
            int lowest;
            int count = 0;
            for (int player = 0; player < 4; player++) {
                if (g_ftManager->isValidEntryId(g_ftManager->getEntryId(player))) {
                    gmPlayerResultInfo* playerResult = &result->m_playersResultInfo[m_condition->m_playersInitData[player].m_playerNo];
                    int score;
                    if (m_condition->m_meleeInitData.m_isStamina) {
                        score = 0;
                    } else if (m_condition->m_meleeInitData.m_gameRule == 2) {
                        score = playerResult->m_coins;
                    } else if (m_condition->m_meleeInitData.m_gameRule == 1) {
                        score = playerResult->m_startStockCount;
                    } else {
                        score = playerResult->m_rankCount;
                    }
                    if (!unk78) {
                        highest = score;
                        lowest = score;
                    } else {
                        highest = highest > score ? highest : score;
                        lowest = lowest < score ? lowest : score;
                    }
                    unk7C[player] = score;
                    unk78 |= 1 << player;
                    count++;
                }
            }
            int difference = highest - lowest;
            float scale = 0.5f * difference;
            float strength;
            if (m_condition->m_meleeInitData.m_gameRule == 0) {
                strength = difference < 5 ? 0.5f : 1.0f;
            } else if (m_condition->m_meleeInitData.m_gameRule == 1) {
                strength = difference < 2 ? 0.5f : 1.0f;
            } else {
                strength = 1.0f;
            }
            strength *= count / 4.0f;
            float step = 0.04f * deltaFrame / 60.0f;
            for (int player = 0; player < 4; player++) {
                if (unk78 & (1 << player)) {
                    float target = scale == 0.0f ? 0.0f : strength * ((unk7C[player] - lowest) / scale - 1.0f);
                    unk9CValues[player] = target;
                    float current = unk8C[player];
                    if (current != target) {
                        if (current < target) {
                            current += step;
                            if (current > target) current = target;
                        } else {
                            current -= step;
                            if (current < target) current = target;
                        }
                        unk8C[player] = current;
                    }
                }
            }
        }
        for (int player = 0; player < 4; player++) {
            if (unk78 & (1 << player)) {
                int entryId = g_ftManager->getEntryId(player);
                if (g_ftManager->isValidEntryId(entryId)) {
                    g_ftManager->getOwner(entryId)->setAutoHandi(unk8C[player]);
                }
            }
        }
    }
}

void stOperatorRule::checkDispCorps() {
    IfCenter::CorpsEntry entries[36];

    if (m_condition->m_meleeInitData.m_corpsKind == Corps_Simple) {
        gmGlobalCorps* corps = g_GameGlobal->m_corps;
        if (corps->m_isAllStarList == 1) {
            IfCenter::CorpsEntry* entry = entries;
            int start = corps->m_figureCount;
            int end = start + (u8)corps->m_remainingFightersToBeat;
            int count = 0;
            gmPlayerCorpsInitData* player = corps->m_playersInitData + start;
            for (int i = start; i < end; ++i, ++player) {
                if (player->m_stockCount != 0) {
                    entry->m_kind = getStockKind(player->m_characterKind);
                    ++count;
                    entry->m_costume = player->m_costumeId;
                    ++entry;
                }
            }
            if (m_corpsCount != count) {
                m_corpsCount = count;
                if (g_IfMngr) {
                    g_IfMngr->dispCorps(entries, count);
                }
            }
        }
    }
}

bool stOperatorRule::canSaveReplay() {
    return !unk75;
}

void stOperatorRule::startSaveReplay() {
    m_saveReplayStatus = s_saveReplayInit;
    m_saveReplayLine = 0;
    m_isSaveReplayEnd = false;
}

// The replay can be saved when the recorder holds the whole match and it is at most about three minutes long.
static inline bool isReplaySavable() {
    bool hasRecorder, isComplete, isSavable;
    hasRecorder = isComplete = isSavable = false;
    if (ipSwitch::getInstance() && ipSwitch::getInstance()->m_keyRecorder) {
        hasRecorder = true;
    }
    if (hasRecorder && !ipSwitch::getInstance()->m_keyRecorder->m_overflow) {
        isComplete = true;
    }
    if (isComplete && ipSwitch::getInstance()->m_keyRecorder->m_buffer->frames <= 11160) {
        isSavable = true;
    }
    return isSavable;
}

static inline void setVisibleReplaySave(bool visible, int controller, bool enabled) {
    static_cast<IfCenter*>(g_IfMngr->m_ifCenter)->setVisibleReplaySave(visible, controller, enabled, g_IfMngr->unkA8);
}

// HYPOTHESIS: doSaveReplay is a coroutine like muRecorder::processDefault: it goes on at the source line it left at
// (the values are the original's line numbers), and it also keeps whether it runs or has ended.
enum SaveReplayLine {
    Line_Start = 0,
    Line_Stop = 628,         // stops the players' controllers
    Line_StopSound = 652,    // stops the rumble and the sounds
    Line_Select = 707,       // waits for the players: save the replay or go on
    Line_Save = 716,         // waits until the replay is saved
    Line_Close = 741,        // two frames without the window
    Line_NextGame = 755,     // Wifi: waits until everyone is ready for the next match
    Line_EndMatching = 770,  // Wifi: waits until the match is closed
    Line_End = 784
};

// One step of the "save the replay?" window after the match; true once it is done.
bool stOperatorRule::doSaveReplay() {
    if (g_gfApplication->m_pauseState & 0x10) {
        return false;
    }
    switch (m_saveReplayLine) {
    case Line_Start:
        m_saveReplayStatus = s_saveReplayStop;
        m_saveReplayLine = Line_Stop;
    case Line_Stop:
        g_gfApplication->setPause(1, 1);
        stGetLocalControllerMask(&m_saveReplayPad, &m_saveReplayPadMask);
        if (m_operatorNetwork) {
            static_cast<stOperatorNetwork*>(m_operatorNetwork)->stopControllerAsync(1);
        }
        lbl_27_bss_59D8 = 0;
        if (m_operatorController) {
            static_cast<stOperatorController*>(m_operatorController)->stopController();
        }
        m_saveReplayStatus = s_saveReplayStopSound;
        m_saveReplayLine = Line_StopSound;
        break;

    case Line_StopSound:
        g_gfPadSystem->m_gfRumble->lbStopRumbleAll();
        g_gfPadSystem->m_gfRumble->HSD_PadRumblePauseAll();
        g_gfPadSystem->stopMotorAllForce();
        g_sndSystem->allStopSE(0, false);
        m_saveReplayTimer = 600;
    case Line_Select:
    select:
        setVisibleReplaySave(true, m_saveReplayPad, isReplaySavable());
        if (stGetPadTriggerReplaySave(m_saveReplayPadMask)) {
            if (isReplaySavable()) {
                g_sndSystem->playSE(snd_se_system_cancel, 0x10000, 0, 0, -1);
                setVisibleReplaySave(false, 0, true);
                goto save;
            }
            g_sndSystem->playSE(snd_se_system_Beep, 0x10000, 0, 0, -1);
        }
        if (stGetPadTriggerReturn(m_saveReplayPadMask)) {
            g_sndSystem->playSE(snd_se_system_fixed, 0x10000, 0, 0, -1);
            setVisibleReplaySave(false, 0, true);
            goto close;
        }
        if (g_muWifiInterfaceTask == NULL && stGetPadTriggerRetry(m_saveReplayPadMask)) {
            g_sndSystem->playSE(SND_SE_SYSTEM_FIXED_L, 0x10000, 0, 0, -1);
            setVisibleReplaySave(false, 0, true);
            m_unkBD = true;
            goto close;
        }
        if (g_muWifiInterfaceTask != NULL && !m_unkBE) {
            if (m_saveReplayTimer <= 300 && m_saveReplayTimer % 60 == 0) {
                g_sndSystem->playSE(snd_se_common_Countdown, -1, 0, 0, -1);
            }
            if (--m_saveReplayTimer <= 0) {
                g_sndSystem->playSE(snd_se_system_fixed, 0x10000, 0, 0, -1);
                setVisibleReplaySave(false, 0, true);
                goto close;
            }
        }
        m_saveReplayStatus = s_saveReplaySelect;
        m_saveReplayLine = Line_Select;
        break;

    save:
        g_IfMngr->saveReplay();
    waitSave:
        m_saveReplayStatus = s_saveReplaySave;
        m_saveReplayLine = Line_Save;
        break;
    case Line_Save: {
        int result;
        if (!g_IfMngr->isSaveReplayFinished(&result)) {
            if (g_muWifiInterfaceTask != NULL && !m_unkBE) {
                if (m_saveReplayTimer <= 300 && m_saveReplayTimer % 60 == 0) {
                    g_sndSystem->playSE(snd_se_common_Countdown, -1, 0, 0, -1);
                }
                if (--m_saveReplayTimer <= 0) {
                    g_muWifiInterfaceTask->setContinueNextGame(false);
                    m_unkBE = true;
                }
            }
            goto waitSave;
        }
        goto select;
    }

    close:
        m_saveReplayTimer = 2;
        goto checkClose;
    waitClose:
        m_saveReplayTimer--;
        m_saveReplayStatus = s_saveReplayClose;
        m_saveReplayLine = Line_Close;
        break;
    case Line_Close:
    checkClose:
        if (m_saveReplayTimer > 0) {
            goto waitClose;
        }
        if (g_muWifiInterfaceTask != NULL) {
            if (!m_unkBE) {
                g_muWifiInterfaceTask->setContinueNextGame(true);
                m_saveReplayTimer = 600;
            waitNextGame:
                m_saveReplayStatus = s_saveReplayNextGame;
                m_saveReplayLine = Line_NextGame;
                break;
    case Line_NextGame:
                m_saveReplayTimer--;
                if (!g_muWifiInterfaceTask->isReadyNextGame() && m_saveReplayTimer > 0) {
                    goto waitNextGame;
                }
                if (g_muWifiInterfaceTask->isReadyNextGame()) {
                    goto end;
                }
                OSReport("stOperatorRule: isReadyNextGame(true) time out!!!\n");
                g_muWifiInterfaceTask->setContinueNextGame(false);
                m_unkBE = true;
            }
            m_saveReplayTimer = 600;
        waitEndMatching:
            m_saveReplayStatus = s_saveReplayEndMatching;
            m_saveReplayLine = Line_EndMatching;
            break;
    case Line_EndMatching:
            m_saveReplayTimer--;
            if (!g_muWifiInterfaceTask->isEndMatchingEnd() && m_saveReplayTimer > 0) {
                goto waitEndMatching;
            }
            if (!g_muWifiInterfaceTask->isEndMatchingEnd()) {
                OSReport("stOperatorRule: isReadyNextGame(false) time out!!!\n");
            }
        }
    end:
        m_isSaveReplayEnd = true;
        m_saveReplayStatus = s_saveReplayEnd;
        m_saveReplayLine = Line_End;
        break;
    }
    return m_isSaveReplayEnd;
}
