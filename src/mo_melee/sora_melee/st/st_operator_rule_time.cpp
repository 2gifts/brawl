// BYTES: calcScore stores the game rule with a byte store.
#define GM_RESULT_INFO_GAME_RULE_BYTE
#include <ft/ft_manager.h>
#include <gm/gm_global.h>
#include <if/if_center.h>
#include <if/if_mngr.h>
#include <st/operator/st_operator_bgm.h>
#include <st/operator/st_operator_rule_time.h>
#include <st/stage.h>
#include <types.h>
#include <string.h>
#include <gm/gm_set_rule.h>
#include <ft/ft_owner.h>


stOperatorRuleTime::stOperatorRuleTime() {
    m_state = 0;
    unkCC = 0.0f;
}

stOperatorRuleTime::~stOperatorRuleTime() { }

void stOperatorRuleTime::processBegin() {
    if (m_isPause == true) {
        return;
    }
    if (m_isExit == true) {
        return;
    }
    unkCC -= g_GameGlobal->getGameFrameDelta();
    if (unkCC < 0.0f) {
        unkCC = 0.0f;
    }
    if (g_Stage) {
        g_Stage->setFrameRuleTime(unkCC);
    }
    switch (m_state) {
    case 3:
        break;
    case 1:
        static_cast<IfCenter*>(g_IfMngr->m_ifCenter)->updateTimeFast(static_cast<u32>(unkCC));
        if (unkCC == 0.0f) {
            static_cast<IfCenter*>(g_IfMngr->m_ifCenter)->setCenterState(4);
            if (m_operatorBgm) {
                static_cast<stOperatorBgm*>(m_operatorBgm)->requestStop();
            }
            m_state = 2;
            calcScore();
            g_ftManager->gameSet();
            m_isGameSet = true;
            unk2C_b1 = false;
        }
        break;
    case 2:
        if (static_cast<IfCenter*>(g_IfMngr->m_ifCenter)->m_state == 0) {
            m_state = 5;
            unk2C_b1 = true;
        }
        break;
    }
}

bool stOperatorRuleTime::isEnd() {
    return m_state == 5;
}

void stOperatorRuleTime::startOperator() {
    m_state = 1;
    u32 timeLimit = g_GameGlobal->m_modeMelee->m_meleeInitData.m_timeLimitFrames;
    if (timeLimit != 0) {
        unkCC = timeLimit;
    } else {
        m_state = 3;
    }
}

bool stOperatorRuleTime::isSuddenDeath() {
    gmResultInfo* result = g_GameGlobal->m_resultInfo;
    if (result == NULL) {
        return false;
    } else {
        return result->m_numWinners > 1;
    }
}

// BYTES: both lookups use the same inline getter to keep the result in r28.
static inline gmResultInfo* getMatchResult() {
    return g_GameGlobal->m_resultInfo;
}

// The result of a time match: every player scores the KOs of the others minus the falls, and each self-destruct (taken
// out of the falls) costs a point; a player's rank counts the players with a higher score. The players ranked first
// are the winners.
void stOperatorRuleTime::calcScore() {
    int scores[4];
    u8 ranks[4];
    // BUG: the original clears only the first four bytes of the scores (memset(scores, 0, sizeof(scores)) compiles to a
    // 16-byte clear and does not match); harmless, every entry used is written below.
    memset(scores, 0, 4);
    memset(ranks, 0, 4);
    gmResultInfo* result = getMatchResult();
    if (result == NULL) {
        return;
    }
    int i;
    result->m_suicidePenalty = -1;
    int koCounts[4];
    int deadCounts[4];
    u32 suicideCounts[4];
    for (i = 0; i < 4; i++) {
        if (m_condition->m_playersInitData[i].m_state != 3) {
            ftOwner* owner = g_ftManager->getOwner(g_ftManager->getEntryId(i));
            koCounts[i] = 0;
            deadCounts[i] = owner->getDeadCount();
            // HYPOTHESIS: the count is a halfword (gmPlayerResultInfo::m_suicideCount).
            suicideCounts[i] = static_cast<u16>(owner->getSuicideCount());
            for (int j = 0; j < 4; j++) {
                if (m_condition->m_playersInitData[j].m_state != 3 && i != j) {
                    koCounts[i] += owner->getBeatCount(j);
                }
            }
            deadCounts[i] -= suicideCounts[i];
            scores[i] = koCounts[i] - deadCounts[i] + result->m_suicidePenalty * suicideCounts[i];
        }
    }
    for (i = 0; i < 4; i++) {
        if (m_condition->m_playersInitData[i].m_state != 3) {
            int score = scores[i];
            for (int j = 0; j < 4; j++) {
                if (m_condition->m_playersInitData[j].m_state != 3 && i != j && score < scores[j]) {
                    ranks[i]++;
                }
            }
        }
    }
    result = getMatchResult();
    if (result == NULL) {
        return;
    }
    result->m_gameRule = static_cast<GameRule>(m_condition->m_meleeInitData.m_gameRule);
    result->m_timeOrCoins = static_cast<u32>(m_condition->m_meleeInitData.m_timeLimitFrames) / 3600.0f;
    result->m_stockCount = static_cast<s8>(g_GameGlobal->m_setRule->m_stockCount);
    result->m_decisionKind = gmResultInfo::Decision_Timeup;
    result->m_numWinners = 0;
    for (i = 0; i != 4; i++) {
        gmPlayerInitData* initData = &m_condition->m_playersInitData[i];
        u8 playerNo = initData->m_playerNo;
        gmPlayerResultInfo* info = &result->m_playersResultInfo[playerNo];
        if (info == NULL) {
            return;
        }
        if (initData->m_state == 3) {
            info->m_state = 3;
        } else {
            info->m_state = initData->m_state;
            ftManager* manager = g_ftManager;
            info->m_characterKind = manager->getFighterGmKind(manager->getEntryId(i));
            info->m_rank = ranks[i];
            info->m_koCount = koCounts[i];
            info->m_deadCount = deadCounts[i];
            info->m_suicideCount = suicideCounts[i];
            // HYPOTHESIS: m_unk13 starts the list of the winning players.
            switch (static_cast<GameRule>(m_condition->m_meleeInitData.m_gameRule)) {
            case Game_Rule_Time:
                if (ranks[i] == 0) {
                    (&result->m_unk13)[result->m_numWinners] = playerNo;
                    result->m_numWinners++;
                }
                break;
            }
        }
    }
    switch (static_cast<GameRule>(m_condition->m_meleeInitData.m_gameRule)) {
    case Game_Rule_Stock:
        for (i = 0; i < 4; i++) {
            gmPlayerInitData* initData = &m_condition->m_playersInitData[i];
            int playerNo = initData->m_playerNo;
            gmPlayerResultInfo* info = &result->m_playersResultInfo[playerNo];
            if (info == NULL) {
                return;
            }
            if (initData->m_state != 3 && info->m_rank == 0 && playerNo != (&result->m_unk13)[result->m_numWinners]) {
                info->m_rank++;
            }
        }
    }
}
