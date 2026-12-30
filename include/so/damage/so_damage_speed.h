#pragma once

#include <so/damage/so_damage.h>
#include <so/damage/so_damage_util_actor.h>
#include <so/so_module_accesser.h>

// Helpers shared by the two setupSpeedDamage versions (soDamageTransactorActor and wnDamageTransactorActor).
static inline float dot2(const Vec2f& a, const Vec2f& b) { return a.m_x * b.m_x + a.m_y * b.m_y; }
static inline float getSpeedDamageAngle(soModuleAccesser* moduleAccesser, const soDamage* damage, Vec2f attackSpeed) {
    return soDamageUtilActor::getDamageAngle(moduleAccesser, damage->m_reaction, damage->m_attackData.m_vector, &attackSpeed, damage->m_lr);
}
