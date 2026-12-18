#define MT_VEC2F_ASSIGN_NOINLINE
#define MT_VEC3F_CTOR_NOINLINE
#include <wn/diddy/wn_diddy_barrel_status_uniq_process.h>
#include <wn/wn_kinetic_energy_gravity.h>
#include <so/so_kinetic_energy_normal.h>
#include <so/so_module_accesser.h>
#include <so/so_value_accesser.h>
#include <so/collision/so_collision_attack_module_impl.h>
#include <so/status/so_status_module_impl.h>
#include <mt/mt_prng.h>

void wnDiddyBarrelStatusUniqProcess::initStatus(soModuleAccesser* moduleAccesser) {
    soParamAccesser* params = (soParamAccesser*)moduleAccesser->getWorkManageModule().getParamAccesser();
    switch (moduleAccesser->getStatusModule().getStatusKind()) {
    case 1:
        moduleAccesser->getWorkManageModule().onFlag(0x22000000);
        moduleAccesser->getWorkManageModule().setInt(params->getParamInt(moduleAccesser, 0x5DC1, 0), 0x20000002);
        break;
    case 2:
        moduleAccesser->getWorkManageModule().setInt(params->getParamInt(moduleAccesser, 0x5DC4, 0), 0x20000000);
        break;
    }
}

// HYPOTHESIS: the native speed stores expand this member setter.
inline void soKineticEnergyNormal::setSpeed(Vec2f* speed) {
    m_speed.m_x = speed->m_x;
    m_speed.m_y = speed->m_y;
}

void wnDiddyBarrelStatusUniqProcess::execStatus(soModuleAccesser* moduleAccesser) {
    soParamAccesser* params = (soParamAccesser*)moduleAccesser->getWorkManageModule().getParamAccesser();
    moduleAccesser->getWorkManageModule().getInt(0x20000000);
    switch (moduleAccesser->getStatusModule().getStatusKind()) {
    case 1: break;
    default: return;
    }

    soKineticEnergyNormal& normal = dynamic_cast<soKineticEnergyNormal&>(*moduleAccesser->getKineticModule().getEnergy(0));
    wnKineticEnergyGravity& gravity = dynamic_cast<wnKineticEnergyGravity&>(*moduleAccesser->getKineticModule().getEnergy(1));
    float lr = moduleAccesser->getPostureModule().getLr();

    moduleAccesser->getWorkManageModule().addInt(-1, 0x20000001);
    int frame = moduleAccesser->getWorkManageModule().getInt(0x20000001);
    if (frame <= 0 || moduleAccesser->getWorkManageModule().isFlag(0x22000000)) {
        float randomAngle = 360.0f * randf();
        moduleAccesser->getWorkManageModule().setFloat(randomAngle, 0x21000001);
        int delay = params->getParamInt(moduleAccesser, 0x5DC2, 0);
        int randomDelay = params->getParamInt(moduleAccesser, 0x5DC3, 0);
        if (randomDelay > 0) {
            randomDelay = params->getParamInt(moduleAccesser, 0x5DC3, 0);
            delay += randi(randomDelay);
        }
        moduleAccesser->getWorkManageModule().setInt(delay, 0x20000001);
        moduleAccesser->getWorkManageModule().offFlag(0x22000000);
    }

    Vec2f speed = moduleAccesser->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(1));
    Vec2f direction = moduleAccesser->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(1));
    direction.normalize();
    float angle = 57.29578f * atan2f(direction.m_x, direction.m_y);
    if (angle < 0.0f) angle = 360.0f + angle;

    float targetAngle = moduleAccesser->getWorkManageModule().getFloat(0x21000001);
    float delta = targetAngle - angle;
    float turnDirection;
    float distance = __fabsf(delta);
    if (delta > 0.0f) {
        if (delta - 180.0f < 0.0f) {
            turnDirection = 1.0f;
        } else {
            turnDirection = -1.0f;
        }
    } else {
        if (distance - 180.0f < 0.0f) {
            turnDirection = -1.0f;
        } else {
            turnDirection = 1.0f;
        }
    }

    float step = distance;
    if (lr >= 0.0f) {
        if (turnDirection > 0.0f) {
            if (distance > params->getParamFloat(moduleAccesser, 0xFA3, 0))
                step = params->getParamFloat(moduleAccesser, 0xFA3, 0);
        } else {
            if (distance > params->getParamFloat(moduleAccesser, 0xFA2, 0))
                step = params->getParamFloat(moduleAccesser, 0xFA2, 0);
        }
    } else {
        if (turnDirection > 0.0f) {
            if (distance > params->getParamFloat(moduleAccesser, 0xFA2, 0))
                step = params->getParamFloat(moduleAccesser, 0xFA2, 0);
        } else {
            if (distance > params->getParamFloat(moduleAccesser, 0xFA3, 0))
                step = params->getParamFloat(moduleAccesser, 0xFA3, 0);
        }
    }
    if (step == distance) moduleAccesser->getWorkManageModule().onFlag(0x22000000);

    step *= turnDirection;
    angle += step;
    if (angle > 360.0f) angle -= 360.0f;

    float magnitude = speed.length();
    if (moduleAccesser->getWorkManageModule().getInt(0x20000002) > 0) {
        moduleAccesser->getWorkManageModule().addInt(-1, 0x20000002);
        float minimum = moduleAccesser->getWorkManageModule().getFloat(0x21000002);
        if (magnitude < minimum) magnitude = moduleAccesser->getWorkManageModule().getFloat(0x21000002);
    }

    Vec2f rotated(0.0f, magnitude);
    rotated.rot(0.01745329238f * (360.0f - angle), &rotated);
    normal.setSpeed(&Vec2f(rotated.m_x, 0.0f));
    gravity.m_speedY = rotated.m_y;

    Vec3f rotation = moduleAccesser->getModelModule().getNodeRotate(3);
    rotation.m_x = angle * lr;
    moduleAccesser->getModelModule().setNodeRotate(3, &rotation);

    float speedMul = params->getParamFloat(moduleAccesser, 0xFA7, 0);
    float speedRatio = magnitude / params->getParamFloat(moduleAccesser, 0xFA6, 0);
    float power = speedRatio * speedMul;
    moduleAccesser->getCollisionAttackModule().setPowerAddStatus(power);
}

void wnDiddyBarrelStatusUniqProcess::execStop(soModuleAccesser* moduleAccesser) {
    Vec2f speed = moduleAccesser->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(1));
    speed.normalize();
    float angle = 57.29578f * atan2f(speed.m_x, speed.m_y);
    Vec3f rotation = moduleAccesser->getModelModule().getNodeRotate(3);
    float lr = moduleAccesser->getPostureModule().getLr();
    rotation.m_x = angle * lr;
    moduleAccesser->getModelModule().setNodeRotate(3, &rotation);
}

void wnDiddyBarrelStatusUniqProcess::exitStatus(soModuleAccesser*, int) { }

wnDiddyBarrelStatusUniqProcess::~wnDiddyBarrelStatusUniqProcess() { }

wnDiddyBarrelStatusUniqProcess g_wnDiddyBarrelStatusUniqProcess;

