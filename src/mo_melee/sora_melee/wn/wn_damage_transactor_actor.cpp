#define MT_VEC2F_LENGTH_SQ_CONST
#define WN_DAMAGE_ACTOR_INTERFACE
#include <wn/wn_damage_transactor_actor.h>
#include <so/damage/so_damage_util_actor.h>
#include <so/damage/so_damage_transactor_log.h>
#include <so/damage/so_damage_speed.h>
#include <so/so_module_accesser.h>
#include <so/so_value_accesser.h>
#include <types.h>

// A hit with no reaction and no power is ignored. A hit without a transaction only pushes the article.
bool wnDamageTransactorActor::onDamage(soModuleAccesser* moduleAccesser, const soDamage* damage, soDamageLog* damageLog) {
    float reaction = damage->m_reaction;
    if (0.0f == reaction && damage->m_powerMax <= 0.0f) {
        return false;
    }
    if (damage->m_attackData.m_noTransaction == 1) {
        setupSpeedDamage(moduleAccesser, damage, damageLog);
        return false;
    }
    setupDamageStatusNormal(moduleAccesser, damage, damageLog, -1);
    return true;
}

// The article version of the damage status: no attribute statuses, a ground hit only keeps the article's own direction
// and the stop frames are applied after the status request.
void wnDamageTransactorActor::setupDamageStatusNormal(soModuleAccesser* moduleAccesser, const soDamage* damage, soDamageLog* damageLog, int unk) {
    int level;
    float hitStopMul;
    float reaction;
    float constMul;
    bool doHitStop = false;
    int height;
    bool isDamageAir = true;
    int hitStopFrame;
    float frameReaction;
    Vec2f speed;
    float speedMul;
    float angle;
    int situation;
    float damageLr;
    int statusKind;
    Vec2f groundNormal;
    moduleAccesser->getSituationModule().getKind();
    getDamageStatusKind(moduleAccesser);
    moduleAccesser->getPostureModule().getLr();
    constMul = soValueAccesser::getConstantFloat(moduleAccesser, 2010, 0);
    situation = moduleAccesser->getSituationModule().getKind();
    reaction = damage->m_reaction;
    frameReaction = reaction * soValueAccesser::getConstantFloat(moduleAccesser, 2002, 0);
    level = soDamageUtilActor::getDamageLevel(moduleAccesser, frameReaction);
    Vec2f attackSpeed = damage->m_speed;
    angle = soDamageUtilActor::getDamageAngle(moduleAccesser, reaction, damage->m_attackData.m_vector, &attackSpeed, damage->m_lr);
    soDamageUtilActor::checkDamageMeteor(moduleAccesser, damage->m_attackData.m_vector);
    damageLr = damage->m_lr;
    speedMul = reaction * constMul;
    height = getDamageHeight(moduleAccesser, damage->m_collisionLog.m_damageIndex);
    float cosAngle = cos(angle);
    speed.m_x = -damageLr * (speedMul * cosAngle);
    speed.m_y = speedMul * (float)sin(angle);
    if (situation == 0) {
        if (0.0f == angle && level > 2) {
            level = 2;
        }
        groundNormal = moduleAccesser->getGroundModule().getTouchNormal(8, 0);
        float groundAngle = vec2Angle(groundNormal, speed);
        if (groundAngle < 1.5707964f) {
            if (level == 3) {
                statusKind = 4;
            } else {
                statusKind = 7;
            }
        } else if (level == 3) {
            statusKind = 4;
            if (groundAngle > 1.5707964f + soValueAccesser::getConstantFloat(moduleAccesser, 2013, 0)) {
                speed.m_y *= -soValueAccesser::getConstantFloat(moduleAccesser, 2014, 0);
            }
        } else {
            statusKind = 8;
            isDamageAir = false;
        }
    } else {
        if (level == 3) {
            statusKind = 4;
        } else {
            statusKind = 7;
        }
    }
    if (statusKind == 4) {
        statusKind = soDamageUtilActor::getDamageFlyStatus(moduleAccesser, damage->m_damage, angle);
    }
    hitStopFrame = soDamageUtilActor::getDamageHitStopFrame(moduleAccesser, const_cast<soDamage*>(damage), 1.0f, false);
    hitStopMul = getHitStopMul(moduleAccesser);
    if (1.0f != hitStopMul) {
        hitStopFrame = (int)((float)hitStopFrame * hitStopMul);
    }
    if (hitStopFrame > 0) {
        doHitStop = true;
    }
    if (situation == 2) {
        if (onCompositionDamageSpeed(moduleAccesser, damage, &speed, level)) {
            statusKind = 0;
        }
    }
    if (statusKind != 0) {
        setDamageLogMain(damageLog, reaction, level, height, speed, angle, damageLr, frameReaction, hitStopFrame, Vec2f(0.0f, 1.0f), false, damage, isDamageAir, false);
        if (isUseTurn(moduleAccesser)) {
            moduleAccesser->getPostureModule().setLr(damageLr);
        }
        onDamageChangeStatusRequest(statusKind, moduleAccesser, damageLog);
    }
    moduleAccesser->getSituationModule().getKind();
    if (doHitStop == true) {
        moduleAccesser->getStopModule().setHitStopFrame(hitStopFrame, true);
    }
}

void wnDamageTransactorActor::setupDamageStatusTurn(soModuleAccesser* moduleAccesser, const soDamage* damage, soDamageLog* damageLog) { }

void wnDamageTransactorActor::setupSpeedDamage(soModuleAccesser* moduleAccesser, const soDamage* damage, soDamageLog* damageLog) {
    Vec2f speed;
    float angle = getSpeedDamageAngle(moduleAccesser, damage, damage->m_speed);
    speed.m_x = -damage->m_lr * (float)cos(angle);
    speed.m_y = sin(angle);
    float mul = damage->m_reaction * soValueAccesser::getConstantFloat(moduleAccesser, 2010, 0);
    soKineticEnergy::AttributeFlag attr(soKineticEnergy::ATTRIBUTE_MASK_DAMAGE);
    speed.m_x *= mul;
    speed.m_y *= mul;
    Vec2f sum = moduleAccesser->getKineticModule().getSumSpeed(attr);
    if (dot2(sum, speed) >= 0.0f) {
        speed = speed - sum;
    }
    Vec3f speed3(speed.m_x, speed.m_y, 0.0f);
    moduleAccesser->getKineticModule().addSpeedOutside(soKineticEnergy::Outside_Attack, &speed3);
}

void wnDamageTransactorActor::setupDamageStatusNoReaction(soModuleAccesser* moduleAccesser, const soDamage* damage, soDamageLog* damageLog) { }

void wnDamageTransactorActor::setupDamageFlyRollStatus(float angle, float speed, soModuleAccesser* moduleAccesser, soDamageLog* damageLog) { }
