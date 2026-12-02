#define ST_ENEMY_ID_FULL_SIGNED
#define ST_ADVENTURE2_IMPL
#include <em/em_manager.h>
#include <gm/gm_global.h>
#include <gm/gm_global_record.h>
#include <mt/mt_prng.h>
#include <gr/gr_gimmick_motion_path.h>
#include <sq/sq_adventure.h>
#include <st/st_enemy_id_manager.h>
#include <st/st_trigger.h>
#include <types.h>

// One enemy slot of the pop trigger.
// HYPOTHESIS: names; the offsets are from the pop trigger's functions.
struct stActTriggerEnemyPopSlot {
    bool m_isUsed; // 0x0
    char _1[7];
    s32 m_enemyId; // 0x8
    u32 m_state;   // 0xC, 5: the enemy has been removed
    char _10[0xC];
};
static_assert(sizeof(stActTriggerEnemyPopSlot) == 0x1C, "Class is wrong size!");

// HYPOTHESIS: the data record of the trigger (BrawlCrate enemy pop node), only the fields the functions use.
struct stActTriggerEnemyPopData {
    char _0[0x48];
    float m_probability; // 0x48
    char _4C[0x19];
    u8 m_unk65;          // 0x65
    u8 m_slotNum;        // 0x66
    char _67[2];
    u8 m_unk69;          // 0x69
    char _6A[0x12];
    u16 m_unk7C;         // 0x7C
    char _7E[6];
};
static_assert(sizeof(stActTriggerEnemyPopData) == 0x84, "Class is wrong size!");

class stActTriggerEnemyPop : public stTriggerCB {
public:
    u32 unk8;
    char _spacerC[0x84];
    stActTriggerEnemyPopData* m_data;   // 0x90
    stActTriggerEnemyPopSlot* m_slots;  // 0x94
    grGimmickMotionPath* m_motionPath;  // 0x98
    u32 unk9C;
    char _spacerA0[8];
    float unkA8;
    s32 m_createdNum;                   // 0xAC
    u8 unkB0;
    u8 unkB1;
    u8 unkB2;
    s32 m_effectSlot;                   // 0xB4

    virtual ~stActTriggerEnemyPop();
    virtual void userProc();
    virtual void updateEnd();
    void deleteEnemyClipping();
    int createEnemy(int slot, int param);
    void updateCallBack();
    bool isEnemyCreateBlank(u16 id);
    int enemyCreateMessage(u16 id, int param);
    bool isEnemyCreate();
    void setCreateEnemyEffect(stActTriggerEnemyPopSlot* slot);

    inline int searchBlankSlot(stActTriggerEnemyPopData* data);
};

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
    if (m_data->m_unk7C != id) {
        return false;
    }
    return searchBlankSlot(m_data) >= 0;
}

int stActTriggerEnemyPop::enemyCreateMessage(u16 id, int param) {
    if (m_data->m_unk7C != id) {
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
