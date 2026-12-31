#include <snd/snd_id.h>
#include <st_tbreak/st_tbreak.h>

grTargetBreak* grTargetBreak::create(int mdlIndex, const char* tgtNodeName, const char* taskName) {
    grTargetBreak* ground = new (Heaps::StageInstance) grTargetBreak(taskName);
    if (ground != NULL) {
        ground->setMdlIndex(mdlIndex);
        ground->m_heapType = Heaps::StageInstance;
        ground->makeCalcuCallback(1, Heaps::StageInstance);
        ground->setCalcuCallbackRoot(7);
    }
    return ground;
}

grTargetBreak::~grTargetBreak() { }

void grTargetBreak::thisIsTarget() {
    createSoundWork(1, 1);
    setSoundEffectSlot(this, 0, snd_se_Target_Break, Vec2f(0.0f, 0.0f));
}

void grTargetBreak::targetBroken() {
    startGimmickSE(0);
}

// HYPOTHESIS: the hit is only written down for the stage: the attacker is unknown, the damage, the side and the
// hit position are kept, and the hit flag is set.
// MATCH-ONLY: __restrict lets the compiler read the hit before it writes the first result.
void grTargetBreak::onDamage(int index, soDamage* __restrict damage, soDamageAttackerInfo* attackerInfo) {
    m_hitPointInfo->m_lastPlayerHit = -1;
    m_hitPointInfo->m_lastDamageTaken = damage->m_damageAdd;
    m_hitPointInfo->m_lastSide = damage->m_lr;
    m_hitPointInfo->m_hitPos = damage->m_pos;
    m_hitPointInfo->m_lastSpeed = damage->m_speed;
    m_isHit = true;
}
