#include <gm/gm_global.h>
#include <if/if_adv_mngr.h>
#include <if/if_mngr.h>
#include <if/if_player.h>
#include <ft/ft_manager.h>
#include <gf/gf_camera.h>
#include <snd/snd_system.h>
#include <so/so_external_value_accesser.h>
#include <st/operator/st_operator_info_adventure.h>
#include <types.h>

extern "C" {
extern u32 lbl_27_data_53998[2];
extern const char lbl_27_data_539A0[0x30];
void fn_800E5174(IfPlayer* player, int mode);
}

stOperatorInfoAdventure::stOperatorInfoAdventure() : stOperatorInfo(lbl_27_data_539A0) {
    m_isEnableOperation = false;
    m_isStopRequest = false;
    m_11d = false;
    m_11e = false;
    m_11f = false;
    m_128 = lbl_27_data_53998[0];
    m_12c = 0;
    m_124 = 0;
}

void stOperatorInfoAdventure::startOperator() {
    m_isEnableOperation = true;
    m_128 = lbl_27_data_53998[0];
    m_12c = 0;
    gmAdvData::PadInfo defaultPadInfo;
    gmAdvData::PadInfo padInfo;
    gmAdvData::PadInfo currentPadInfo;
    if (g_GameGlobal->m_advData) {
        padInfo = g_GameGlobal->m_advData->m_padInfo[0];
    } else {
        defaultPadInfo.m_flag.m_isSet = false;
        defaultPadInfo.m_padNo = -1;
        padInfo = defaultPadInfo;
    }
    currentPadInfo = padInfo;
    m_124 = currentPadInfo.m_padNo;
}

// HYPOTHESIS: two (value, flag) pairs filled by the static initializer (same shape as other sora_melee units).
struct stOperatorInfoAdventurePair {
    u32 m_0;
    u32 m_4;
    stOperatorInfoAdventurePair(u32 first, u32 second) : m_0(first), m_4(second) { }
};
static stOperatorInfoAdventurePair g_stOperatorInfoAdventurePairA(0xff, 0);
static stOperatorInfoAdventurePair g_stOperatorInfoAdventurePairB(0xff, 1);

bool stOperatorInfoAdventure::isEnableOperation() {
    return m_isEnableOperation;
}

u32 stOperatorInfoAdventure::getEndType() {
    if (m_11d) {
        return 3;
    }
    return 1;
}

u32 stOperatorInfoAdventure::getErrorLevel() {
    return 0;
}

void stOperatorInfoAdventure::setPlayerCursorStatus(u8 idx, u8 status) {
    // MATCH-ONLY: the index is widened before the float table store.
    int index = idx;
    if (status == 0 && status != m_playersCursorStatus[index] && m_playersNameCursorStatus[index] == 0) {
        if (g_IfAdvMngr) {
            IfPlayer* player = g_IfAdvMngr->m_players[index];
            if (player->m_headCursorMode) {
                fn_800E5174(player, 0);
            }
        }
        m_98[index] = 0.0f;
    }
    m_playersCursorStatus[index] = status;
}

void stOperatorInfoAdventure::setPlayerNameCursorStatus(u8 idx, u8 status) {
    // MATCH-ONLY: the index is widened before the float table store.
    int index = idx;
    if (status == 0 && status != m_playersNameCursorStatus[index] && m_playersCursorStatus[index] == 0) {
        if (g_IfAdvMngr) {
            IfPlayer* player = g_IfAdvMngr->m_players[index];
            if (player->m_headCursorMode) {
                fn_800E5174(player, 0);
            }
        }
        m_98[index] = 0.0f;
    }
    m_playersNameCursorStatus[index] = status;
}

void stOperatorInfoAdventure::setPlayerLoupeStatus(u8 idx, u8 status) {
    // MATCH-ONLY: the index is widened before the table lookups.
    int index = idx;
    if (status == 0 && m_playersLoupeStatus[index] == 1 && g_IfAdvMngr) {
        g_IfAdvMngr->m_players[index]->setLoupeVisible(false);
        g_IfAdvMngr->m_players[index]->unk2B0 = 0;
    }
    m_playersLoupeStatus[index] = status;
}

void stOperatorInfoAdventure::renderDebug() {
    gfTask::renderDebug();
}

void stOperatorInfoAdventure::stopOperatorRequest() {
    m_isStopRequest = true;
}

// TODO: clean up - MATCH-ONLY: the original inlines the (empty) stOperatorInfo destructor into the derived one, which
// then calls ~stOperator directly; the header declares it out of line, so this unit redeclares it inline.
inline stOperatorInfo::~stOperatorInfo() { }

stOperatorInfoAdventure::~stOperatorInfoAdventure() { }

// HYPOTHESIS: an inline of the original (the name is not known): the position of an active fighter.
static inline bool getActiveFighterPos(int entryId, Vec3f* pos) {
    Fighter* fighter = g_ftManager->getFighter(entryId, -1);
    if (fighter == NULL) {
        return false;
    }
    if (!g_ftManager->isFighterActivate(entryId, -1)) {
        return false;
    }
    *pos = soExternalValueAccesser::getPos(fighter);
    return true;
}

// HYPOTHESIS: the loupe (off-screen bubble) update of the Subspace HUD and the shared HUD; the name is not known.
void stOperatorInfoAdventure::updatePlayerLoupe(bool active) {
    float zero = 0.0f;
    int numArrows = 0;
    for (int i = 0; i < 7; i++) {
        int player = m_condition->m_playersInitData[i].m_playerId;
        int entryId = g_ftManager->getEntryId(i);
        if (entryId == -1) {
            continue;
        }
        IfAdvMngr* advMngr = g_IfAdvMngr;
        if (advMngr) {
            if (active && m_playersLoupeStatus[player]) {
                if (!advMngr->m_players[player]->m_isLoupeVisible) {
                    advMngr->m_players[player]->setLoupeVisible(true);
                }
                advMngr->m_players[player]->setLoupePos((const nw4r::math::VEC3*)&g_ftManager->getFighterCenterPos(entryId, -1));
                if (g_ftManager->isDispLoupeArrow(entryId, -1)) {
                    Vec3f cameraPos(zero, zero, zero);
                    cameraPos = gfCameraManager::getManager()->m_cameras[0].m_targetPos;
                    Vec3f fighterPos;
                    if (getActiveFighterPos(entryId, &fighterPos)) {
                        int mode = cameraPos.m_x < fighterPos.m_x ? 2 : 1;
                        if (mode != advMngr->m_players[player]->unk2B0) {
                            advMngr->m_players[player]->unk2B0 = mode;
                        }
                    }
                } else if (advMngr->m_players[player]->unk2B0 != 0) {
                    advMngr->m_players[player]->unk2B0 = 0;
                }
            } else {
                if (advMngr->m_players[player]->m_isLoupeVisible == true) {
                    advMngr->m_players[player]->setLoupeVisible(false);
                }
                if (advMngr->m_players[player]->unk2B0 != 0) {
                    advMngr->m_players[player]->unk2B0 = 0;
                }
            }
        }
        IfMngr* mngr = g_IfMngr;
        if (mngr) {
            if (active && m_playersLoupeStatus[player]) {
                mngr->m_ifPlayers[mngr->unk68[player]]->setLoupeVisible(true);
                mngr->m_ifPlayers[mngr->unk68[player]]->setLoupePos((const nw4r::math::VEC3*)&g_ftManager->getFighterCenterPos(entryId, -1));
                if (g_ftManager->isDispLoupeArrow(entryId, -1)) {
                    Vec3f cameraPos(zero, zero, zero);
                    cameraPos = gfCameraManager::getManager()->m_cameras[0].m_targetPos;
                    Vec3f fighterPos;
                    if (getActiveFighterPos(entryId, &fighterPos)) {
                        int mode = cameraPos.m_x < fighterPos.m_x ? 2 : 1;
                        IfPlayer* ifPlayer = mngr->m_ifPlayers[mngr->unk68[player]];
                        if (mode != ifPlayer->unk2B0) {
                            ifPlayer->unk2B0 = mode;
                        }
                    }
                    if (m_condition->m_playersInitData[i].m_state == 0) {
                        numArrows++;
                    }
                } else {
                    IfPlayer* ifPlayer = mngr->m_ifPlayers[mngr->unk68[player]];
                    if (ifPlayer->unk2B0 != 0) {
                        ifPlayer->unk2B0 = 0;
                    }
                }
            } else {
                if (mngr->m_ifPlayers[mngr->unk68[player]]->m_isLoupeVisible == true) {
                    mngr->m_ifPlayers[mngr->unk68[player]]->setLoupeVisible(false);
                }
                IfPlayer* ifPlayer = mngr->m_ifPlayers[mngr->unk68[player]];
                if (ifPlayer->unk2B0 != 0) {
                    ifPlayer->unk2B0 = 0;
                }
            }
        }
    }
    if (g_GameGlobal->m_advData->m_flags.m_unk0 == 1) {
        if (numArrows != 0) {
            if (m_114 < 0) {
                m_114 = g_sndSystem->playSE((SndID)0x11, -1, 0, 0, -1);
            }
        } else if (m_114 >= 0) {
            g_sndSystem->stopSE(m_114, 0);
            m_114 = -1;
        }
    }
}
