#include <ft/ft_manager.h>
#include <gm/gm_global.h>
#include <st/loader/st_loader_player.h>
#include <st/operator/st_operator_fighter_change.h>
#include <types.h>

stOperatorFighterChange::stOperatorFighterChange() : stOperator("stOperatorFighterChange") { }

stOperatorFighterChange::~stOperatorFighterChange() { }

// Every game frame, the loaders whose fighter has left the match let the next one in (HYPOTHESIS), as long as the rule
// is not stock or the player has stock left.
void stOperatorFighterChange::processBegin() {
    if (g_GameGlobal->isJustGameFrame() && !isPause() && !isExit() && m_isStart) {
        for (int i = 0; i < 7; i++) {
            if (m_loaderPlayers[i] != NULL && m_loaderPlayers[i]->isEmpty() != true && m_loaderPlayers[i]->isLoad() &&
                m_loaderPlayers[i]->isEntity() != true) {
                if (m_condition->m_meleeInitData.m_gameRule != 1 || m_condition->m_playersInitData[i].m_stockCount != 0) {
                    if (!g_ftManager->unk6b) {
                        m_loaderPlayers[i]->entryEntity();
                    }
                }
            }
        }
    }
}
