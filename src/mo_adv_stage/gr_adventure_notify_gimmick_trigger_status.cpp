#define ST_TRIGGER_DATA_BYTE_VIEW // BYTES: the valid flag is read as the whole byte (as gr_yakumono_punch_slider)
#include <memory.h>
#include <sora_adv_stage/gr_adventure_gimmick_id.h>
#include <sora_adv_stage/gr_adventure_notify_gimmick_trigger_status.h>

// HYPOTHESIS: two stTrigger callback-list setters (sora_melee) shaped like stTrigger::setValidCallback but for the
// lists at +0x24 and +0x28 of the trigger.

void grAdventureNotifyGimmickTriggerStatus::createGimmickStatusTrigger(grAdventureNotifyGimmickTriggerStatus* owner, stTrigger* trigger, stTriggerData* data, int index, int flag) {
    m_triggers[index] = new (Heaps::StageInstance) stActTriggerGimmickStatus(owner, index, data->m_flags != 0, flag);
    if (index == 1) {
        trigger->setValidEdgeCallback(m_triggers[index]);
    } else {
        trigger->setUnValidEdgeCallback(m_triggers[index]);
    }
}

void grAdventureNotifyGimmickTriggerStatus::setGimmickStatus(const int* status) {
    m_status = *status;
    updateStatus();
}

void grAdventureNotifyGimmickTriggerStatus::updateStatus() { }
