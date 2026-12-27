#include <revolution/OS/OSError.h>
#include <so/glow/so_glow_module.h>
#include <types.h>

soGlowModuleImpl::soGlowModuleImpl(soModuleAccesser* moduleAccesser) { }

soGlowModuleImpl::~soGlowModuleImpl() { }

void soGlowModuleImpl::clear() {
    m_isGlow = false;
    m_glowAttack = 12;
    m_glowDefense = 8;
    m_glowEffect = 0.0f;
    m_glowDamageMin = 0.0f;
    m_glowDamageMax = 0.0f;
    m_glowAttackMax = 999;
}

void soGlowModuleImpl::setGlowAttack(int attack) {
    m_glowAttack = attack;
    m_isGlow = true;
}

void soGlowModuleImpl::setGlowDefense(int defense) {
    m_glowDefense = defense;
    m_isGlow = true;
}

float soGlowModuleImpl::modifyPower(float power, soCollisionAttackData* attackData, soGlowModule* attacker) {
    int attack = attacker->getGlowAttack(attackData);
    if (attack > attacker->getGlowAttackMax()) {
        attack = attacker->getGlowAttackMax();
    }
    return calcPower(power, attackData, attack);
}

// The damage is scaled by 1 + (attack - defense) / 100 * effect and kept inside [min, max] (the limits only apply when
// the scaling crosses them).
float soGlowModuleImpl::calcPower(float power, soCollisionAttackData* attackData, int attack) {
    int diff = attack - getGlowDefense(attackData);
    if (diff == 0) {
        return power;
    }
    float result = power * (1.0f + (diff / 100.0f) * m_glowEffect);
    if (result <= 0.0f && power > 0.0f) {
        result = m_glowDamageMin;
    }
    if (result > m_glowDamageMax && power < m_glowDamageMax) {
        result = m_glowDamageMax;
    }
    return result;
}

int soGlowModuleImpl::getGlowDefense(soCollisionAttackData* attackData) {
    return getGlowDefense();
}

int soGlowModuleImpl::getGlowDefense() {
    return m_glowDefense;
}

void soGlowModuleImpl::debugPrint() {
    OSReport("glow dmg_min:%f dmg_max:%f dmg_eff:%f \n", m_glowDamageMin, m_glowDamageMax, m_glowEffect);
    OSReport("glow attack:%d attack_max:%d defense:%d \n", m_glowAttack, m_glowAttackMax, m_glowDefense);
}
