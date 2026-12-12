#define ST_HELPER_STAR_WARP_FORCE
#include <gf/gf_pad_system.h>
#include <gm/gm_global.h>
#include <gm/gm_global_record.h>
#include <st/loader/st_loader_player.h>
#include <st/stage.h>
#include <st/operator/st_operator_fighter_rebirth_adventure.h>
#include <types.h>

stOperatorFighterRebirthAdventure::stOperatorFighterRebirthAdventure() :
    unk54(0), unk5C(0), unk60(0), unk64(0) {
    m_state = 0;
    m_rebirthFrames = 0.0f;
    unk58 = 60;
}

stOperatorFighterRebirthAdventure::~stOperatorFighterRebirthAdventure() { }

void stOperatorFighterRebirthAdventure::startOperator() {
    m_state = 1;
    m_rebirthCounter = m_rebirthFrames;
}

void stOperatorFighterRebirthAdventure::resetRebirth() {
    u8 stateIndex = m_state + 0xFF;
    if (stateIndex <= 1) {
        gmPlayerInitData* initData = static_cast<stLoaderPlayer*>(unk50)->getWatchPlayerInitData();
        initData->m_characterKind = unk64;
    }
    m_state = 0;
}

// The adventure modes in which the helper (2P) does not star-warp in (the same inline as stAdventure2's).
static inline bool isSpecialRestartMode() {
    gmAdvData* adv = g_GameGlobal->m_advData;
    if (adv != NULL) {
        if (!(adv->m_mode != 1 && adv->m_mode != 2 && adv->m_mode != 3)) {
            return true;
        }
    }
    return false;
}

// 2P presses Start to star-warp in as the helper; the button is armed again 60 frames after a warp.
void stOperatorFighterRebirthAdventure::fighterRebirth2POnStartButton() {
    gmAdvData::PadInfo defaultPadInfo;
    gmAdvData::PadInfo padInfo;
    gmAdvData::PadInfo currentPadInfo;
    if (g_GameGlobal->m_advData) {
        padInfo = g_GameGlobal->m_advData->m_padInfo[1];
    } else {
        defaultPadInfo.m_flag.m_isSet = false;
        defaultPadInfo.m_padNo = -1;
        padInfo = defaultPadInfo;
    }
    currentPadInfo = padInfo;
    if (currentPadInfo.m_padNo != -1 && g_GameGlobal->m_advData->unk606_7 == 1) {
        gfPadStatus status;
        g_gfPadSystem->getGamePadStatus(currentPadInfo.m_padNo, &status);
        if (unk54) {
            if (status.m_buttonsPressedThisFrame.bits & gfPadButtons::Start) {
                if (!isSpecialRestartMode() && !g_GameGlobal->m_advData->m_flags.m_unk0 &&
                    static_cast<stLoaderPlayer*>(unk50)->m_playerId == 1 && g_Stage != NULL &&
                    g_Stage->helperStarWarp(true) == true) {
                    unk54 = false;
                }
            }
        } else {
            unk5C++;
            if (unk5C >= 60) {
                unk5C = 0;
                unk54 = true;
            }
        }
    }
}
