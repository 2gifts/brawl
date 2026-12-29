#pragma once

// Helpers shared by the damage transactors (soDamageTransactorActor and the article actor's wnDamageTransactorActor).
// The includer defines MT_VEC2F_LENGTH_SQ_CONST before any header: the angle helper takes const vectors.
#include <so/damage/so_damage.h>
#include <nw4r/math/math_arithmetic.h>
#include <types.h>

// Angle between two 2D vectors in radians (acos of the clamped normalized dot product).
// HYPOTHESIS: inline helper in the original (the same code appears in soDamageModuleImpl).
static inline float vec2Angle(const Vec2f& a, const Vec2f& b) {
    float angle;
    float lengthProduct = a.lengthSq() * b.lengthSq();
    if (0.0f == lengthProduct) {
        angle = 0.0f;
    } else {
        float dot = a.m_x * b.m_x + a.m_y * b.m_y;
        float c = dot * rsqrtf(lengthProduct);
        float hi = 1.0f;
        float lo = -1.0f;
        lo = nw4r::math::FSelect(c - lo, c, lo);
        lo = nw4r::math::FSelect(lo - hi, hi, lo);
        angle = acos(lo);
    }
    return angle;
}

// Writes the hit into the damage log. The ground normal is passed by value (the original copies it before the stores).
static inline void setDamageLogMain(soDamageLog* damageLog, float reaction, int level, int height, const Vec2f& speed, float angle, float damageLr, float frameReaction, int hitStopFrame, Vec2f groundNormal, bool isGround, const soDamage* damage, bool isDamageAir, bool isMeteor) {
    damageLog->m_reaction = reaction;
    damageLog->m_level = (soDamage::Level)level;
    damageLog->m_height = height;
    damageLog->m_speed = speed;
    damageLog->m_angle = angle;
    damageLog->m_lr = damageLr;
    damageLog->m_frame = frameReaction;
    damageLog->m_hitStopFrame = hitStopFrame;
    damageLog->m_groundTouchNormal = groundNormal;
    damageLog->m_isSituationGround = isGround;
    damageLog->m_damageAdd = damage->m_damageAdd;
    damageLog->m_attackerTaskId = damage->m_collisionLog.m_taskId;
    damageLog->m_isDamageAir = isDamageAir;
    damageLog->m_unk26 = false;
    damageLog->m_attackerTeamOwnerId = damage->m_attackerTeamOwnerId;
    *((u8*)damageLog + 0x44) = *((u8*)damage + 0x32); // MATCH-ONLY: byte copy of the task category bitfield
    damageLog->m_attackerTeamNo = damage->m_collisionLog.m_teamNo;
    damageLog->m_attribute = (soCollisionAttackData::Attribute)damage->m_attackData.m_attribute;
    damageLog->m_isCollisionAbsolute = damage->m_collisionLog.m_isAbsolute;
    damageLog->m_isMeteor = isMeteor;
    damageLog->m_isAttackDirect = damage->m_attackData.m_isDirect;
    damageLog->m_hitStopDelay = damage->m_attackData.m_hitStopDelay;
    damageLog->m_isVector365 = damage->m_attackData.m_vector == 365;
}
