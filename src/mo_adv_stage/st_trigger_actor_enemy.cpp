#define ST_ENEMY_ID_FULL_SIGNED
#define ST_ADVENTURE2_IMPL
#include <em/em_manager.h>
#include <gm/gm_global.h>
#include <gm/gm_global_record.h>
#include <mt/mt_prng.h>
#include <gr/gr_gimmick_motion_path.h>
#include <sq/sq_adventure.h>
#include <sora_adv_stage/st_trigger_actor_data.h>
#include <st/st_enemy_id_manager.h>
#include <st/st_trigger.h>
#include <types.h>

inline int stActTriggerEnemyPop::searchBlankSlot(stActTriggerEnemyPopData* data) {
    if (g_stEnemyIdManager != NULL && g_stEnemyIdManager->isFull()) {
        srReportLessRelease("The enemy id table is full.\n");
        return -1;
    }
    for (int i = 0; i < data->m_slotNum; i++) {
        if (m_slots[i].m_isUsed == 0) {
            return i;
        }
    }
    return -1;
}

void stActTriggerEnemyPop::updateEnd() {
    for (u32 i = 0; i < m_data->m_slotNum; i++) {
        stActTriggerEnemyPopSlot* slot = &m_slots[i];
        if (slot->m_state == 5) {
            if (emManager::getInstance()->isEnemyExist(slot->m_enemyId)) {
                emManager::getInstance()->removeEnemy(slot->m_enemyId);
                if (m_data->m_unk69 == 1) {
                    m_createdNum--;
                }
            }
            slot->m_state = 0;
        }
    }
    if (m_effectSlot >= 0) {
        setCreateEnemyEffect(&m_slots[m_effectSlot]);
        m_effectSlot = -1;
    }
}

bool stActTriggerEnemyPop::isEnemyCreate() {
    for (int i = 0; i < m_data->m_slotNum; i++) {
        if (m_slots[i].m_state == 3) {
            return true;
        }
    }
    return false;
}

bool stActTriggerEnemyPop::isEnemyCreateBlank(u16 id) {
    if (m_data->m_trigger.m_triggerId != id) {
        return false;
    }
    return searchBlankSlot(m_data) >= 0;
}

int stActTriggerEnemyPop::enemyCreateMessage(u16 id, int param) {
    if (m_data->m_trigger.m_triggerId != id) {
        return -1;
    }
    int slot = searchBlankSlot(m_data);
    if (slot >= 0) {
        return createEnemy(slot, param);
    }
    return -1;
}

stActTriggerEnemyPop::~stActTriggerEnemyPop() {
    if (m_motionPath != NULL) {
        m_motionPath->exit();
    }
    if (m_slots != NULL) {
        delete[] m_slots;
    }
    m_slots = NULL;
}

void stActTriggerEnemyPop::userProc() {
    stActTriggerEnemyPopData* data = m_data;
    if (randf() < data->m_probability) {
        gmAdvData* adv = g_GameGlobal->m_advData;
        int base = adv->m_difficultyLevel;
        int level = base - adv->unk4916;
        int floor = base - 5;
        if (level < floor) {
            level = floor;
        }
        if (level < 0) {
            level = 0;
        }
        if (level > 14) {
            level = 14;
        }
        if ((u8)level >= data->m_unk65 - 1) {
            if (unkB0) {
                int slot = searchBlankSlot(data);
                if (slot >= 0) {
                    m_slots[slot].m_isUsed = true;
                    m_slots[slot].m_state = 1;
                    unkB0 = false;
                    m_createdNum++;
                    unkA8 = 0.0f;
                }
            }
        }
    }
}
