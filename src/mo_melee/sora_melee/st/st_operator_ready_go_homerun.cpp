#include <ft/ft_manager.h>
#include <gm/gm_global.h>
#include <if/if_center.h>
#include <if/if_mngr.h>
#include <snd/snd_id.h>
#include <snd/snd_system.h>
#include <st/operator/st_operator_bgm.h>
#include <st/operator/st_operator_ready_go_homerun.h>
#include <types.h>

stOperatorReadyGoHomerun::stOperatorReadyGoHomerun() : stOperatorReadyGo(true) { }

stOperatorReadyGoHomerun::~stOperatorReadyGoHomerun() { }

static inline void dispReady() {
    IfCenter* center = static_cast<IfCenter*>(g_IfMngr->m_ifCenter);
    center->unk168 = -1;
    center->unk16C = 0;
    center->m_updateRate = 1.0f;
    center->setCenterState(1);
    g_sndSystem->playSE((SndID)0x1FDA, -1, 0, 0, -1);
}

// Announces the team (versus only), shows "Ready", then starts the BGM and lets the two players go.
void stOperatorReadyGoHomerun::processBegin() {
    if (m_isPause != true && m_isExit != true) {
        float delta = g_GameGlobal->getGameFrameDelta();
        unk48 += delta;
        switch (m_state) {
        case 1:
            if (unk74 == 0 || reinterpret_cast<stOperatorBgm*>(unk74)->isReady()) {
                unk48 = 0.0f;
                if (m_condition->m_meleeInitData.m_isHomerunSingle) {
                    dispReady();
                    m_state = 3;
                } else if (m_condition->m_meleeInitData.m_isHomerunCombi) {
                    dispReady();
                    m_state = 3;
                } else {
                    int team = m_condition->m_meleeInitData.m_homerunTeamA;
                    int round = m_condition->m_meleeInitData.m_homerunTeamB;
                    g_IfMngr->dispHomerunStart(team, round + 1);
                    g_sndSystem->playSE((SndID)(team + 0x1FE8), -1, 0, 0, -1);
                    m_state = 2;
                }
            }
            break;
        case 2:
            if (g_IfMngr->isFinishedHomerunStartAnim()) {
                dispReady();
                m_state = 3;
                unk48 = 0.0f;
            }
            break;
        case 3:
            unk4C -= delta;
            if (unk48 >= 62.0f) {
                reinterpret_cast<stOperatorBgm*>(unk74)->requestPlay();
                if (m_loaders[0] != NULL) {
                    m_loaders[0]->unlockEntity();
                }
                if (m_loaders[1] != NULL) {
                    m_loaders[1]->unlockEntity();
                }
                g_ftManager->readyGo();
                g_sndSystem->playSE((SndID)0x1FDB, -1, 0, 0, -1);
                unk48 = 0.0f;
                unk54_b7 = true;
                m_state = 4;
                unk4C = 0.0f;
            }
            break;
        case 4:
            if (static_cast<IfCenter*>(g_IfMngr->m_ifCenter)->m_state == 0) {
                m_state = 5;
            }
            break;
        case 5:
            break;
        }
    }
}
