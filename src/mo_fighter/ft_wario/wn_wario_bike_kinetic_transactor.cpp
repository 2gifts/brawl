#define MT_VEC2F_ASSIGN_NOINLINE
#define MT_VEC2F_COPY_MEMBERWISE
#define MT_VEC2F_LENGTH_NOINLINE
#define MT_VEC2F_LENGTH_INLINE_SQ
#define MT_VEC2F_MUL_NOINLINE
#define WN_WEAPON_BUILDER
#define WN_KINETIC_GENERIC_BUILDER
#include <wn/wario/wn_wario_bike_kinetic_transactor.h>
#include <math.h>
#include <mt/mt_vector.h>
#include <so/kinetic/so_kinetic_module_impl.h>
#include <so/motion/so_motion_module_impl.h>
#include <so/posture/so_posture_module_simple.h>
#include <so/so_module_accesser.h>
#include <so/so_value_accesser.h>
#include <so/work/so_work_manage_module_impl.h>
#include <wn/wn_kinetic_transactor.h>

// The Wario bike kinetic transactor: its own unit after the article (its float literals start a new pool).

void wnWarioBikeKineticTransactor::changeKinetic(
    int kineticType, wnWarioBikeKineticPools* pools, soModuleAccesser* accesser) {
    if (kineticType <= 31) {
        wnKineticTransactor::changeKinetic(kineticType, pools, accesser);
        return;
    }
    switch (kineticType) {
    case 32: {
        wnWarioBikeKineticTransactor transactor = {};
        transactor.changeKineticSub(pools, accesser);
        break;
    }
    case 33: {
        wnWarioBikeKineticTransactor transactor = {};
        transactor.changeKineticSub1(pools, accesser);
        break;
    }
    case 34: {
        wnWarioBikeKineticTransactor transactor = {};
        transactor.changeKineticSub2(pools, accesser);
        break;
    }
    case 35: {
        wnWarioBikeKineticTransactor transactor = {};
        transactor.changeKineticSub3(pools, accesser);
        break;
    }
    case 36: {
        wnWarioBikeKineticTransactor transactor = {};
        transactor.changeKineticSub4(pools, accesser);
        break;
    }
    case 37: {
        wnWarioBikeKineticTransactor transactor = {};
        transactor.changeKineticSub5(pools, accesser);
        break;
    }
    case 38: {
        wnWarioBikeKineticTransactor transactor = {};
        transactor.changeKineticSub6(pools, accesser);
        break;
    }
    case 39: {
        wnWarioBikeKineticTransactor transactor = {};
        transactor.changeKineticSub7(pools, accesser);
        break;
    }
    case 40: {
        wnWarioBikeKineticTransactor transactor = {};
        transactor.changeKineticSub8(pools, accesser);
        break;
    }
    }
}

void wnWarioBikeKineticTransactor::changeKineticSub(
    wnWarioBikeKineticPools* pools, soModuleAccesser* accesser) {
    accesser->getKineticModule().unableEnergyAll();
    soParamAccesser* paramAccesser =
        static_cast<soParamAccesser*>(accesser->getWorkManageModule().getParamAccesser());
    float brake = paramAccesser->getParamFloat(accesser, 4004, 0);
    float target = paramAccesser->getParamFloat(accesser, 4003, 0);
    soKineticEnergyNormal* energy =
        static_cast<wnWarioBikeNormal0Pool&>(*pools).getEnergy(soIntToType<0>());
    energy->m_accel = Vec2f(0.0f, 0.0f);
    energy->m_brake = Vec2f(brake, 0.0f);
    energy->m_speedTarget = Vec2f(target, 0.0f);
    energy->m_speedLimit = Vec2f(target, 0.0f);
    energy->enable();
}

void wnWarioBikeKineticTransactor::changeKineticSub1(
    wnWarioBikeKineticPools* pools, soModuleAccesser* accesser) {
    soKineticModule& kinetic = accesser->getKineticModule();
    Vec2f speed = kinetic.getSumSpeed(soKineticEnergy::AttributeFlag(1));
    kinetic.unableEnergyAll();
    soParamAccesser* paramAccesser =
        static_cast<soParamAccesser*>(accesser->getWorkManageModule().getParamAccesser());
    float brake = paramAccesser->getParamFloat(accesser, 4007, 0);
    float gravityAcceleration = paramAccesser->getParamFloat(accesser, 4009, 0);
    float target = paramAccesser->getParamFloat(accesser, 4006, 0);
    float gravitySpeedLimit = paramAccesser->getParamFloat(accesser, 4010, 0);
    soKineticEnergyNormal* normal =
        static_cast<wnWarioBikeNormal0Pool&>(*pools).getEnergy(soIntToType<0>());
    normal->m_speed = Vec2f(speed.m_x, 0.0f);
    normal->m_accel = Vec2f(0.0f, 0.0f);
    normal->m_brake = Vec2f(brake, 0.0f);
    normal->m_speedTarget = Vec2f(target, 0.0f);
    normal->m_speedLimit = Vec2f(target, 0.0f);
    normal->enable();
    wnKineticEnergyGravity* gravity =
        static_cast<wnWarioBikeGravityPool&>(*pools).getEnergy(soIntToType<1>());
    gravity->m_speedY = speed.m_y;
    gravity->m_gravity = -gravityAcceleration;
    gravity->m_speedLimit = gravitySpeedLimit;
    gravity->enable();
}

void wnWarioBikeKineticTransactor::changeKineticSub2(
    wnWarioBikeKineticPools* pools, soModuleAccesser* accesser) {
    accesser->getKineticModule().unableEnergyAll();
    soParamAccesser* paramAccesser =
        static_cast<soParamAccesser*>(accesser->getWorkManageModule().getParamAccesser());
    float value = paramAccesser->getParamFloat(accesser, 4003, 0);
    soKineticEnergyNormal* energy =
        static_cast<wnWarioBikeNormal0Pool&>(*pools).getEnergy(soIntToType<0>());
    energy->m_accel = Vec2f(0.0f, 0.0f);
    energy->m_brake = Vec2f(0.0f, 0.0f);
    energy->m_speedTarget = Vec2f(value, value);
    energy->m_speedLimit = Vec2f(value, value);
    energy->enable();
}

void wnWarioBikeKineticTransactor::changeKineticSub3(
    wnWarioBikeKineticPools* pools, soModuleAccesser* accesser) {
    accesser->getKineticModule().unableEnergyAll();
    soParamAccesser* paramAccesser =
        static_cast<soParamAccesser*>(accesser->getWorkManageModule().getParamAccesser());
    float value = paramAccesser->getParamFloat(accesser, 4027, 0);
    float limit = paramAccesser->getParamFloat(accesser, 4003, 0);
    soKineticEnergyNormal* energy =
        static_cast<wnWarioBikeNormal0Pool&>(*pools).getEnergy(soIntToType<0>());
    energy->m_accel = Vec2f(-value, 0.0f);
    energy->m_brake = Vec2f(value, 0.0f);
    energy->m_speedTarget = Vec2f(0.0f, 0.0f);
    energy->m_speedLimit = Vec2f(limit, 0.0f);
    energy->enable();
}

void wnWarioBikeKineticTransactor::changeKineticSub4(
    wnWarioBikeKineticPools* pools, soModuleAccesser* accesser) {
    accesser->getKineticModule().unableEnergyAll();
    soParamAccesser* paramAccesser =
        static_cast<soParamAccesser*>(accesser->getWorkManageModule().getParamAccesser());
    float brake = paramAccesser->getParamFloat(accesser, 4028, 0);
    float limit = paramAccesser->getParamFloat(accesser, 4003, 0);
    soKineticEnergyNormal* energy =
        static_cast<wnWarioBikeNormal0Pool&>(*pools).getEnergy(soIntToType<0>());
    energy->m_accel = Vec2f(0.0f, 0.0f);
    energy->m_brake = Vec2f(brake, 0.0f);
    energy->m_speedTarget = Vec2f(0.0f, 0.0f);
    energy->m_speedLimit = Vec2f(limit, 0.0f);
    energy->enable();
}

void wnWarioBikeKineticTransactor::changeKineticSub5(
    wnWarioBikeKineticPools* pools, soModuleAccesser* accesser) {
    soKineticModule& kinetic = accesser->getKineticModule();
    Vec2f speed = kinetic.getSumSpeed(soKineticEnergy::AttributeFlag(1));
    kinetic.unableEnergyAll();
    soParamAccesser* paramAccesser =
        static_cast<soParamAccesser*>(accesser->getWorkManageModule().getParamAccesser());
    float brake = paramAccesser->getParamFloat(accesser, 4029, 0);
    float gravityAcceleration = paramAccesser->getParamFloat(accesser, 4009, 0);
    // The original queries parameter 4008 and discards its result.
    paramAccesser->getParamFloat(accesser, 4008, 0);
    float limit = paramAccesser->getParamFloat(accesser, 4006, 0);
    float gravitySpeedLimit = paramAccesser->getParamFloat(accesser, 4010, 0);
    soKineticEnergyNormal* normal =
        static_cast<wnWarioBikeNormal0Pool&>(*pools).getEnergy(soIntToType<0>());
    normal->m_speed = Vec2f(speed.m_x, 0.0f);
    normal->m_accel = Vec2f(0.0f, 0.0f);
    normal->m_brake = Vec2f(brake, 0.0f);
    normal->m_speedTarget = Vec2f(0.0f, 0.0f);
    normal->m_speedLimit = Vec2f(limit, 0.0f);
    normal->enable();
    wnKineticEnergyGravity* gravity =
        static_cast<wnWarioBikeGravityPool&>(*pools).getEnergy(soIntToType<1>());
    gravity->m_speedY = speed.m_y;
    gravity->m_gravity = -gravityAcceleration;
    gravity->m_speedLimit = gravitySpeedLimit;
    gravity->enable();
}

void wnWarioBikeKineticTransactor::changeKineticSub6(
    wnWarioBikeKineticPools* pools, soModuleAccesser* accesser) {
    soKineticModule& kinetic = accesser->getKineticModule();
    Vec2f speed = kinetic.getSumSpeed(soKineticEnergy::AttributeFlag(1));
    kinetic.unableEnergyAll();
    soParamAccesser* paramAccesser =
        static_cast<soParamAccesser*>(accesser->getWorkManageModule().getParamAccesser());
    float brake = paramAccesser->getParamFloat(accesser, 4028, 0);
    float target = paramAccesser->getParamFloat(accesser, 4003, 0);
    soKineticEnergyNormal* normal =
        static_cast<wnWarioBikeNormal0Pool&>(*pools).getEnergy(soIntToType<0>());
    normal->m_speed = Vec2f(speed.m_x, 0.0f);
    normal->m_accel = Vec2f(0.0f, 0.0f);
    normal->m_brake = Vec2f(brake, 0.0f);
    normal->m_speedTarget = Vec2f(target, 0.0f);
    normal->m_speedLimit = Vec2f(target, 0.0f);
    normal->enable();
}

void wnWarioBikeKineticTransactor::changeKineticSub7(
    wnWarioBikeKineticPools* pools, soModuleAccesser* accesser) {
    soKineticModule& kinetic = accesser->getKineticModule();
    Vec2f speed = kinetic.getSumSpeed(soKineticEnergy::AttributeFlag(1));
    kinetic.unableEnergyAll();
    soParamAccesser* paramAccesser =
        static_cast<soParamAccesser*>(accesser->getWorkManageModule().getParamAccesser());
    float brake = paramAccesser->getParamFloat(accesser, 4029, 0);
    float gravityAcceleration = paramAccesser->getParamFloat(accesser, 4009, 0);
    float target = paramAccesser->getParamFloat(accesser, 4006, 0);
    float gravitySpeedLimit = paramAccesser->getParamFloat(accesser, 4010, 0);
    soKineticEnergyNormal* normal =
        static_cast<wnWarioBikeNormal0Pool&>(*pools).getEnergy(soIntToType<0>());
    normal->m_speed = Vec2f(speed.m_x, 0.0f);
    normal->m_accel = Vec2f(0.0f, 0.0f);
    normal->m_brake = Vec2f(brake, 0.0f);
    normal->m_speedTarget = Vec2f(target, 0.0f);
    normal->m_speedLimit = Vec2f(target, 0.0f);
    normal->enable();
    wnKineticEnergyGravity* gravity =
        static_cast<wnWarioBikeGravityPool&>(*pools).getEnergy(soIntToType<1>());
    gravity->m_speedY = speed.m_y;
    gravity->m_gravity = -gravityAcceleration;
    gravity->m_speedLimit = gravitySpeedLimit;
    gravity->enable();
}

void wnWarioBikeKineticTransactor::changeKineticSub8(
    wnWarioBikeKineticPools* pools, soModuleAccesser* accesser) {
    soKineticModule& kinetic = accesser->getKineticModule();
    Vec2f speed = kinetic.getSumSpeed(soKineticEnergy::AttributeFlag(1));
    kinetic.unableEnergyAll();
    soParamAccesser* paramAccesser =
        static_cast<soParamAccesser*>(accesser->getWorkManageModule().getParamAccesser());
    float brake = paramAccesser->getParamFloat(accesser, 4029, 0);
    float gravityAcceleration = paramAccesser->getParamFloat(accesser, 4009, 0);
    float limit = paramAccesser->getParamFloat(accesser, 4006, 0);
    float gravitySpeedLimit = paramAccesser->getParamFloat(accesser, 4010, 0);
    soKineticEnergyNormal* normal =
        static_cast<wnWarioBikeNormal0Pool&>(*pools).getEnergy(soIntToType<0>());
    normal->m_speed = Vec2f(speed.m_x, 0.0f);
    normal->m_accel = Vec2f(0.0f, 0.0f);
    normal->m_brake = Vec2f(brake, 0.0f);
    normal->m_speedTarget = Vec2f(0.0f, 0.0f);
    normal->m_speedLimit = Vec2f(limit, 0.0f);
    normal->enable();
    wnKineticEnergyGravity* gravity =
        static_cast<wnWarioBikeGravityPool&>(*pools).getEnergy(soIntToType<1>());
    gravity->m_speedY = speed.m_y;
    gravity->m_gravity = -gravityAcceleration;
    gravity->m_speedLimit = gravitySpeedLimit;
    gravity->enable();
}

void wnWarioBikeKineticTransactor::updateEnergy(soKineticEnergyNormal* energy, soModuleAccesser* acc) {
    if (!energy->isEnable() || energy->isSuspend() == true)
        return;
    soWorkManageModule* work = &acc->getWorkManageModule();
    soKineticModule* kinetic = &acc->getKineticModule();
    soPostureModule* posture = &acc->getPostureModule();
    int kineticType = kinetic->getKineticType();
    if (kineticType != 0x28) {
        if (kineticType == 0x26 || kineticType == 0x27) {
            Vec3f move(0.0f, 0.0f, 0.0f);
            if (acc->getMotionModule().isTransMove() == true) {
                acc->getMotionModule().updateTransMoveSpeed();
                move = acc->getMotionModule().getTransMoveSpeed();
                move.m_x = move.m_z * acc->getPostureModule().getLr();
            }
            Vec2f diff = Vec2f(move.m_x, move.m_y) - energy->getSpeed();
            energy->m_accel = diff;
        } else {
            soParamAccesser* param = static_cast<soParamAccesser*>(acc->getWorkManageModule().getParamAccesser());
            bool flag4 = work->isFlag(0x22000004);
            bool flag5 = work->isFlag(0x22000005);
            bool flag6 = work->isFlag(0x22000006);
            bool over = work->getInt(0x20000001) > param->getParamInt(acc, 24000, 0);
            float lr = posture->getLr();
            Vec2f speed = energy->getSpeed();
            float speedLength = speed.length();
            Vec2f accel = energy->m_accel;
            float accelLength = accel.length();
            Vec2f brake = energy->m_brake;
            float brakeLength = brake.length();
            Vec2f limit = energy->m_speedLimit;
            float limitLength = limit.length();
            float minSpeed = 0.0f;
            if (kineticType == 0x20) {
                minSpeed = param->getParamFloat(acc, 0xfa5, 0);
                if (over) {
                    speedLength -= param->getParamFloat(acc, 0xfa4, 0);
                }
            } else if (kineticType == 0x21) {
                minSpeed = param->getParamFloat(acc, 0xfa8, 0);
                if (over) {
                    speedLength -= param->getParamFloat(acc, 0xfa7, 0);
                }
            }
            if (speedLength < minSpeed) {
                speedLength = minSpeed;
            }
            float slope = work->getFloat(0x21000002);
            Vec2f dir(1.0f, 0.0f);
            if (flag4 || flag5 || flag6) {
                dir.rot(0.017453292f * slope, &dir);
                float slopeAccel = 0.0f;
                if (slope > slopeAccel) {
                    slopeAccel = param->getParamFloat(acc, 0xfad, 0);
                } else if (slope < slopeAccel) {
                    slopeAccel = param->getParamFloat(acc, 0xfae, 0);
                }
                slopeAccel *= -slope / 45.0f;
                accelLength += slopeAccel;
            }
            dir.m_x *= lr;
            Vec2f::copy(speed, dir * speedLength);
            Vec2f::copy(accel, dir * accelLength);
            if (kineticType == 0x23 || kineticType != 0x24 || kineticType != 0x25 ||
                work->getInt(0x20000001) > param->getParamInt(acc, 24000, 0)) {
                Vec2f::copy(brake, dir * brakeLength);
                brake.m_x = ABS(brake.m_x);
                brake.m_y = ABS(brake.m_y);
                Vec2f::copy(limit, dir * limitLength);
                limit.m_x = ABS(limit.m_x);
                limit.m_y = ABS(limit.m_y);
            } else {
                brake.m_x = 0.0f;
                brake.m_y = 0.0f;
            }
            energy->m_speed = speed;
            energy->m_accel = accel;
            energy->m_brake = brake;
            energy->m_speedLimit = limit;
        }
    }
    energy->updateEnergy(acc);
}

float wnWarioBikeKineticTransactor::ABS(float value) {
    return __fabsf(value);
}

void wnWarioBikeKineticTransactor::updateEnergy1(
    wnKineticEnergyGravity* energy, soModuleAccesser* accesser) {
    if (!energy->isEnable() || energy->isSuspend() == true)
        return;
    energy->updateEnergy(accesser);
}
