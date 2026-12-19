#define WN_WEAPON_BUILDER
#define WN_KINETIC_GENERIC_BUILDER
#include <wn/dedede/wn_dedede_follower_kinetic_transactor.h>
#include <math.h>
#include <mt/mt_vector.h>
#include <ft/ft_kinetic_energy.h>
#include <so/ground/so_ground_module_impl.h>
#include <so/kinetic/so_kinetic_module_impl.h>
#include <so/posture/so_posture_module_simple.h>
#include <so/situation/so_situation_module_impl.h>
#include <so/so_kinetic_utility.h>
#include <so/so_module_accesser.h>
#include <so/so_value_accesser.h>
#include <so/work/so_work_manage_module_impl.h>
#include <wn/wn_kinetic_energy_gravity.h>
#include <wn/wn_kinetic_transactor.h>

// The kinetic transactor of Dedede's followers (Waddle Dee, Waddle Doo, Gordo): its own unit between the star and the
// follower's parameter accesser (its jump tables and float literals start a new block of each section).

// HYPOTHESIS: the unit's out-of-line vector sum (unnamed in the map): writes a + b to out.
inline void addVec2(const Vec2f* a, const Vec2f* b, Vec2f* out) __attribute__((never_inline));
inline void addVec2(const Vec2f* a, const Vec2f* b, Vec2f* out) {
    out->m_x = a->m_x + b->m_x;
    out->m_y = a->m_y + b->m_y;
}

static inline Vec2f addVec2f(const Vec2f& a, const Vec2f& b) {
    Vec2f sum;
    addVec2(&a, &b, &sum);
    return sum;
}

// HYPOTHESIS: the ground movement energy takes the movement of the ground under it as a speed and a turn; the followers
// never turn with the ground, so the turn they hand over is always zero (the original still adds it).
static inline void addOutsideMovement(soKineticEnergyGroundMovement* ground, const Vec2f& speed, float rotation) {
    addVec2(&ground->m_outsideSpeed, &speed, &ground->m_outsideSpeed);
    ground->m_rotation += rotation;
}

// The followers take no speed of their own from the mediator.
void wnDededeFollowerKineticTransactor::addSpeed(void* speed, wnDededeFollowerKineticPools* pools, soModuleAccesser* moduleAccesser) { }

// HYPOTHESIS: the follower takes outside movement (moving ground, wind, hits) into its ground movement, wind and normal energies.
void wnDededeFollowerKineticTransactor::addSpeedOutside(int type, void* speedData, wnDededeFollowerKineticPools* pools, soModuleAccesser* moduleAccesser) {
    Vec2f* speed = static_cast<Vec2f*>(speedData);
    soParamAccesser* paramAccesser = static_cast<soParamAccesser*>(moduleAccesser->getWorkManageModule().getParamAccesser());
    switch (type) {
    case soKineticEnergy::Outside_Movement_Ground: {
        Vec2f outside;
        outside.m_x = 0.0f;
        outside.m_y = 0.0f;
        switch (moduleAccesser->getSituationModule().getKind()) {
        case Situation_Ground: {
            Vec2f normal = moduleAccesser->getGroundModule().getTouchNormal(8, 0);
            outside = soKineticUtility::projectionNormalFollow(Vec2f(speed->m_x, 0.0f), normal);
            break;
        }
        }
        if (0.0f != outside.m_x || 0.0f != outside.m_y) {
            soKineticEnergyGroundMovement* ground = static_cast<wnDededeFollowerGroundMovementPool&>(*pools).getEnergy(soIntToType<3>());
            addOutsideMovement(ground, outside, 0.0f);
            ground->enable();
        }
        break;
    }
    case soKineticEnergy::Outside_Wind: {
        Vec2f delta;
        delta.m_x = 0.0f;
        delta.m_y = 0.0f;
        Vec2f brake;
        brake.m_x = 0.0f;
        brake.m_y = 0.0f;
        switch (moduleAccesser->getSituationModule().getKind()) {
        case Situation_Ground:
            delta.m_x = speed->m_x;
            brake.m_x = paramAccesser->getParamFloat(moduleAccesser, 0xFAE, 0);
            break;
        case Situation_Air:
        case Situation_Water:
            delta.m_x = speed->m_x;
            delta.m_y += speed->m_y;
            brake.m_x = paramAccesser->getParamFloat(moduleAccesser, 0xFAE, 0);
            break;
        }
        if (0.0f != delta.m_x || 0.0f != delta.m_y) {
            soKineticEnergyWindNormal* wind = pools->getEnergy(soIntToType<4>());
            addVec2(&wind->m_windSpeed, &delta, &wind->m_windSpeed);
            wind->m_responseRetention = paramAccesser->getParamFloat(moduleAccesser, 0xFB5, 0);
            wind->m_brake = brake;
            wind->enable();
        }
        break;
    }
    case soKineticEnergy::Outside_Attack: {
        Vec2f push;
        push.m_x = 0.0f;
        push.m_y = 0.0f;
        switch (moduleAccesser->getSituationModule().getKind()) {
        case Situation_Ground:
            push.m_x = speed->m_x;
            break;
        case Situation_Air:
        case Situation_Water:
            push.m_x = speed->m_x;
            push.m_y = speed->m_y;
            break;
        }
        if (0.0f != push.m_x) {
            soKineticEnergyNormal* normal = static_cast<wnDededeFollowerOutsidePool&>(*pools).getEnergy(soIntToType<2>());
            normal->m_speed = addVec2f(normal->getSpeed(), push);
            normal->m_speedTarget = Vec2f(0.0f, 0.0f);
            if (moduleAccesser->getSituationModule().getKind() == Situation_Air) {
                normal->m_brake = Vec2f(paramAccesser->getParamFloat(moduleAccesser, 0xFAF, 0), 0.0f);
            } else {
                normal->m_brake = Vec2f(paramAccesser->getParamFloat(moduleAccesser, 0xFAE, 0), 0.0f);
            }
            normal->enable();
        }
        if (0.0f != push.m_y) {
            wnKineticEnergyGravity* gravity = static_cast<wnDededeFollowerGravityPool&>(*pools).getEnergy(soIntToType<1>());
            gravity->m_speedY = push.m_y + gravity->getSpeed().m_y;
            if (moduleAccesser->getKineticModule().getEnergy(1)->isEnable()) {
                gravity->m_gravity = -paramAccesser->getParamFloat(moduleAccesser, 0xFB1, 0);
                gravity->m_speedLimit = paramAccesser->getParamFloat(moduleAccesser, 0xFB2, 0);
                gravity->enable();
            }
        }
        break;
    }
    }
}

void wnDededeFollowerKineticTransactor::changeKinetic(int mode, wnDededeFollowerKineticPools* pools, soModuleAccesser* moduleAccesser) {
    if (mode <= 0x1F) {
        wnKineticTransactor::changeKinetic(mode, pools, moduleAccesser);
        return;
    }
    switch (mode) {
    case 0x20: {
        wnDededeFollowerKineticTransactor empty = {};
        empty.changeKineticSub(pools, moduleAccesser);
        break;
    }
    case 0x21: {
        wnDededeFollowerKineticTransactor empty = {};
        empty.changeKineticSub1(pools, moduleAccesser);
        break;
    }
    case 0x22: {
        wnDededeFollowerKineticTransactor empty = {};
        empty.changeKineticSub2(pools, moduleAccesser);
        break;
    }
    case 0x23: {
        wnDededeFollowerKineticTransactor empty = {};
        empty.changeKineticSub3(pools, moduleAccesser);
        break;
    }
    case 0x24: {
        wnDededeFollowerKineticTransactor empty = {};
        empty.changeKineticSub4(pools, moduleAccesser);
        break;
    }
    case 0x25: {
        wnDededeFollowerKineticTransactor empty = {};
        empty.changeKineticSub5(pools, moduleAccesser);
        break;
    }
    case 0x26: {
        wnDededeFollowerKineticTransactor empty = {};
        empty.changeKineticSub6(pools, moduleAccesser);
        break;
    }
    case 0x27: {
        wnDededeFollowerKineticTransactor empty = {};
        empty.changeKineticSub7(pools, moduleAccesser);
        break;
    }
    case 0x28: {
        wnDededeFollowerKineticTransactor empty = {};
        break;
    }
    case 0x29: {
        wnDededeFollowerKineticTransactor empty = {};
        empty.changeKineticSub8(pools, moduleAccesser);
        break;
    }
    case 0x2a: {
        wnDededeFollowerKineticTransactor empty = {};
        moduleAccesser->getKineticModule().unableEnergyAll();
        break;
    }
    case 0x2b: {
        wnDededeFollowerKineticTransactor empty = {};
        empty.changeKineticSub9(pools, moduleAccesser);
        break;
    }
    case 0x2c: {
        wnDededeFollowerKineticTransactor empty = {};
        empty.changeKineticSub10(pools, moduleAccesser);
        break;
    }
    case 0x2d: {
        wnDededeFollowerKineticTransactor empty = {};
        empty.changeKineticSub11(pools, moduleAccesser);
        break;
    }
    case 0x2e: {
        wnDededeFollowerKineticTransactor empty = {};
        empty.changeKineticSub12(pools, moduleAccesser);
        break;
    }
    case 0x2f: {
        wnDededeFollowerKineticTransactor empty = {};
        empty.changeKineticSub13(pools, moduleAccesser);
        break;
    }
    case 0x30: {
        wnDededeFollowerKineticTransactor empty = {};
        empty.changeKineticSub14(pools, moduleAccesser);
        break;
    }
    }
}

// HYPOTHESIS: launches along the angle (work float 0x21000005, scaled to radians) at the speed in work float 0x21000006.
void wnDededeFollowerKineticTransactor::changeKineticSub(wnDededeFollowerKineticPools* pools, soModuleAccesser* moduleAccesser) {
    moduleAccesser->getKineticModule().unableEnergyAll();
    soParamAccesser* paramAccesser = static_cast<soParamAccesser*>(moduleAccesser->getWorkManageModule().getParamAccesser());
    float angle = 0.017453292f * moduleAccesser->getWorkManageModule().getFloat(0x21000005);
    float launchSpeed = moduleAccesser->getWorkManageModule().getFloat(0x21000006);
    float lr = moduleAccesser->getPostureModule().getLr();
    soKineticEnergyNormal* normal = static_cast<wnDededeFollowerNormalPool&>(*pools).getEnergy(soIntToType<0>());
    normal->m_speed = Vec2f(lr * (launchSpeed * (float)cos(angle)), 0.0f);
    normal->m_speedTarget = Vec2f(paramAccesser->getParamFloat(moduleAccesser, 0xFB0, 0), 0.0f);
    normal->m_brake = Vec2f(paramAccesser->getParamFloat(moduleAccesser, 0xFAF, 0), 0.0f);
    normal->enable();
    wnKineticEnergyGravity* gravity = static_cast<wnDededeFollowerGravityPool&>(*pools).getEnergy(soIntToType<1>());
    gravity->m_speedY = launchSpeed * (float)sin(angle);
    gravity->m_gravity = -paramAccesser->getParamFloat(moduleAccesser, 0xFB1, 0);
    gravity->m_speedLimit = paramAccesser->getParamFloat(moduleAccesser, 0xFB2, 0);
    gravity->enable();
}

// HYPOTHESIS: bounces off with the current speed reversed and damped (0xFB3), rising by 0xFB4 on top of it.
void wnDededeFollowerKineticTransactor::changeKineticSub1(wnDededeFollowerKineticPools* pools, soModuleAccesser* moduleAccesser) {
    Vec2f speed = moduleAccesser->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(1));
    moduleAccesser->getKineticModule().unableEnergyAll();
    soParamAccesser* paramAccesser = static_cast<soParamAccesser*>(moduleAccesser->getWorkManageModule().getParamAccesser());
    soKineticEnergyNormal* normal = static_cast<wnDededeFollowerNormalPool&>(*pools).getEnergy(soIntToType<0>());
    normal->m_speed = Vec2f(-speed.m_x * paramAccesser->getParamFloat(moduleAccesser, 0xFB3, 0), 0.0f);
    normal->m_speedTarget = Vec2f(paramAccesser->getParamFloat(moduleAccesser, 0xFB0, 0), 0.0f);
    normal->m_brake = Vec2f(paramAccesser->getParamFloat(moduleAccesser, 0xFAF, 0), 0.0f);
    normal->enable();
    wnKineticEnergyGravity* gravity = static_cast<wnDededeFollowerGravityPool&>(*pools).getEnergy(soIntToType<1>());
    gravity->m_speedY = speed.m_y + paramAccesser->getParamFloat(moduleAccesser, 0xFB4, 0);
    gravity->m_gravity = -paramAccesser->getParamFloat(moduleAccesser, 0xFB1, 0);
    gravity->m_speedLimit = paramAccesser->getParamFloat(moduleAccesser, 0xFB2, 0);
    gravity->enable();
}

// HYPOTHESIS: keeps the horizontal speed it had, but never less than the 0xFA9 limit (towards the facing side).
void wnDededeFollowerKineticTransactor::changeKineticSub2(wnDededeFollowerKineticPools* pools, soModuleAccesser* moduleAccesser) {
    Vec2f speed = addVec2f(moduleAccesser->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(1)),
                           moduleAccesser->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(2)));
    moduleAccesser->getKineticModule().unableEnergyAll();
    soParamAccesser* paramAccesser = static_cast<soParamAccesser*>(moduleAccesser->getWorkManageModule().getParamAccesser());
    float lr = moduleAccesser->getPostureModule().getLr();
    float limit = lr * paramAccesser->getParamFloat(moduleAccesser, 0xFA9, 0);
    if (limit < 0.0f) {
        if (speed.m_x < limit) {
            limit = speed.m_x;
        }
    } else {
        if (speed.m_x > limit) {
            limit = speed.m_x;
        }
    }
    soKineticEnergyNormal* normal = static_cast<wnDededeFollowerNormalPool&>(*pools).getEnergy(soIntToType<0>());
    normal->m_speed = Vec2f(limit, 0.0f);
    normal->m_speedTarget = Vec2f(paramAccesser->getParamFloat(moduleAccesser, 0xFA9, 0), 0.0f);
    normal->m_brake = Vec2f(paramAccesser->getParamFloat(moduleAccesser, 0xFAE, 0), 0.0f);
    normal->enable();
}

// HYPOTHESIS: stops dead and brakes by 0xFAE.
void wnDededeFollowerKineticTransactor::changeKineticSub3(wnDededeFollowerKineticPools* pools, soModuleAccesser* moduleAccesser) {
    moduleAccesser->getKineticModule().unableEnergyAll();
    soParamAccesser* paramAccesser = static_cast<soParamAccesser*>(moduleAccesser->getWorkManageModule().getParamAccesser());
    soKineticEnergyNormal* normal = static_cast<wnDededeFollowerNormalPool&>(*pools).getEnergy(soIntToType<0>());
    normal->m_speed = Vec2f(0.0f, 0.0f);
    normal->m_speedTarget = Vec2f(0.0f, 0.0f);
    normal->m_brake = Vec2f(paramAccesser->getParamFloat(moduleAccesser, 0xFAE, 0), 0.0f);
    normal->enable();
}

// HYPOTHESIS: keeps its horizontal speed and brakes by 0xFAE.
void wnDededeFollowerKineticTransactor::changeKineticSub4(wnDededeFollowerKineticPools* pools, soModuleAccesser* moduleAccesser) {
    Vec2f speed = addVec2f(moduleAccesser->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(1)),
                           moduleAccesser->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(2)));
    moduleAccesser->getKineticModule().unableEnergyAll();
    soParamAccesser* paramAccesser = static_cast<soParamAccesser*>(moduleAccesser->getWorkManageModule().getParamAccesser());
    soKineticEnergyNormal* normal = static_cast<wnDededeFollowerNormalPool&>(*pools).getEnergy(soIntToType<0>());
    normal->m_speed = Vec2f(speed.m_x, 0.0f);
    normal->m_speedTarget = Vec2f(0.0f, 0.0f);
    normal->m_brake = Vec2f(paramAccesser->getParamFloat(moduleAccesser, 0xFAE, 0), 0.0f);
    normal->enable();
}

// HYPOTHESIS: keeps both components of the speed (gravity takes the vertical one).
void wnDededeFollowerKineticTransactor::changeKineticSub5(wnDededeFollowerKineticPools* pools, soModuleAccesser* moduleAccesser) {
    Vec2f speed = addVec2f(moduleAccesser->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(1)),
                           moduleAccesser->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(2)));
    moduleAccesser->getKineticModule().unableEnergyAll();
    soParamAccesser* paramAccesser = static_cast<soParamAccesser*>(moduleAccesser->getWorkManageModule().getParamAccesser());
    soKineticEnergyNormal* normal = static_cast<wnDededeFollowerNormalPool&>(*pools).getEnergy(soIntToType<0>());
    normal->m_speed = Vec2f(speed.m_x, 0.0f);
    normal->m_speedTarget = Vec2f(paramAccesser->getParamFloat(moduleAccesser, 0xFB0, 0), 0.0f);
    normal->m_brake = Vec2f(paramAccesser->getParamFloat(moduleAccesser, 0xFAF, 0), 0.0f);
    normal->enable();
    wnKineticEnergyGravity* gravity = static_cast<wnDededeFollowerGravityPool&>(*pools).getEnergy(soIntToType<1>());
    gravity->m_speedY = speed.m_y;
    gravity->m_gravity = -paramAccesser->getParamFloat(moduleAccesser, 0xFB1, 0);
    gravity->m_speedLimit = paramAccesser->getParamFloat(moduleAccesser, 0xFB2, 0);
    gravity->enable();
}

// HYPOTHESIS: adds a push of 0xFAC (towards the facing side) to the horizontal speed and launches upwards at 0xFAD.
void wnDededeFollowerKineticTransactor::changeKineticSub6(wnDededeFollowerKineticPools* pools, soModuleAccesser* moduleAccesser) {
    Vec2f speed = addVec2f(moduleAccesser->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(1)),
                           moduleAccesser->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(2)));
    moduleAccesser->getKineticModule().unableEnergyAll();
    soParamAccesser* paramAccesser = static_cast<soParamAccesser*>(moduleAccesser->getWorkManageModule().getParamAccesser());
    float lr = moduleAccesser->getPostureModule().getLr();
    float pushX = lr * paramAccesser->getParamFloat(moduleAccesser, 0xFAC, 0);
    pushX += speed.m_x;
    soKineticEnergyNormal* normal = static_cast<wnDededeFollowerNormalPool&>(*pools).getEnergy(soIntToType<0>());
    normal->m_speed = Vec2f(pushX, 0.0f);
    normal->m_speedTarget = Vec2f(paramAccesser->getParamFloat(moduleAccesser, 0xFB0, 0), 0.0f);
    normal->m_brake = Vec2f(paramAccesser->getParamFloat(moduleAccesser, 0xFAF, 0), 0.0f);
    normal->enable();
    wnKineticEnergyGravity* gravity = static_cast<wnDededeFollowerGravityPool&>(*pools).getEnergy(soIntToType<1>());
    gravity->m_speedY = paramAccesser->getParamFloat(moduleAccesser, 0xFAD, 0);
    gravity->m_gravity = -paramAccesser->getParamFloat(moduleAccesser, 0xFB1, 0);
    gravity->m_speedLimit = -paramAccesser->getParamFloat(moduleAccesser, 0xFB2, 0);
    gravity->enable();
}

// HYPOTHESIS: the same as Sub6 with the 0xFA0/0xFA1 launch parameters.
void wnDededeFollowerKineticTransactor::changeKineticSub7(wnDededeFollowerKineticPools* pools, soModuleAccesser* moduleAccesser) {
    Vec2f speed = addVec2f(moduleAccesser->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(1)),
                           moduleAccesser->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(2)));
    moduleAccesser->getKineticModule().unableEnergyAll();
    soParamAccesser* paramAccesser = static_cast<soParamAccesser*>(moduleAccesser->getWorkManageModule().getParamAccesser());
    float lr = moduleAccesser->getPostureModule().getLr();
    float pushX = lr * paramAccesser->getParamFloat(moduleAccesser, 0xFA0, 0);
    pushX += speed.m_x;
    soKineticEnergyNormal* normal = static_cast<wnDededeFollowerNormalPool&>(*pools).getEnergy(soIntToType<0>());
    normal->m_speed = Vec2f(pushX, 0.0f);
    normal->m_speedTarget = Vec2f(paramAccesser->getParamFloat(moduleAccesser, 0xFB0, 0), 0.0f);
    normal->m_brake = Vec2f(paramAccesser->getParamFloat(moduleAccesser, 0xFAF, 0), 0.0f);
    normal->enable();
    wnKineticEnergyGravity* gravity = static_cast<wnDededeFollowerGravityPool&>(*pools).getEnergy(soIntToType<1>());
    gravity->m_speedY = paramAccesser->getParamFloat(moduleAccesser, 0xFA1, 0);
    gravity->m_gravity = -paramAccesser->getParamFloat(moduleAccesser, 0xFB1, 0);
    gravity->m_speedLimit = -paramAccesser->getParamFloat(moduleAccesser, 0xFB2, 0);
    gravity->enable();
}

// HYPOTHESIS: launches the second normal energy (work floats 0x21000002/3 are its horizontal and the gravity energy's vertical speed).
void wnDededeFollowerKineticTransactor::changeKineticSub8(wnDededeFollowerKineticPools* pools, soModuleAccesser* moduleAccesser) {
    moduleAccesser->getKineticModule().unableEnergyAll();
    soParamAccesser* paramAccesser = static_cast<soParamAccesser*>(moduleAccesser->getWorkManageModule().getParamAccesser());
    Vec2f launchSpeed;
    launchSpeed.m_x = moduleAccesser->getWorkManageModule().getFloat(0x21000002);
    launchSpeed.m_y = moduleAccesser->getWorkManageModule().getFloat(0x21000003);
    soKineticEnergyNormal* normal = static_cast<wnDededeFollowerOutsidePool&>(*pools).getEnergy(soIntToType<2>());
    normal->m_speed = Vec2f(launchSpeed.m_x, 0.0f);
    normal->m_brake = Vec2f(paramAccesser->getParamFloat(moduleAccesser, 0xFAF, 0), 0.0f);
    normal->enable();
    wnKineticEnergyGravity* gravity = static_cast<wnDededeFollowerGravityPool&>(*pools).getEnergy(soIntToType<1>());
    gravity->m_speedY = launchSpeed.m_y;
    gravity->m_gravity = -paramAccesser->getParamFloat(moduleAccesser, 0xFB1, 0);
    gravity->m_speedLimit = -paramAccesser->getParamFloat(moduleAccesser, 0xFB2, 0);
    gravity->enable();
}

// HYPOTHESIS: falls straight down from rest.
void wnDededeFollowerKineticTransactor::changeKineticSub9(wnDededeFollowerKineticPools* pools, soModuleAccesser* moduleAccesser) {
    moduleAccesser->getKineticModule().unableEnergyAll();
    soParamAccesser* paramAccesser = static_cast<soParamAccesser*>(moduleAccesser->getWorkManageModule().getParamAccesser());
    wnKineticEnergyGravity* gravity = static_cast<wnDededeFollowerGravityPool&>(*pools).getEnergy(soIntToType<1>());
    gravity->m_speedY = 0.0f;
    gravity->m_gravity = -paramAccesser->getParamFloat(moduleAccesser, 0xFB1, 0);
    gravity->m_speedLimit = -paramAccesser->getParamFloat(moduleAccesser, 0xFB2, 0);
    gravity->enable();
}

// HYPOTHESIS: keeps the horizontal speed, but at least the 0xFB6 limit towards the facing side.
void wnDededeFollowerKineticTransactor::changeKineticSub10(wnDededeFollowerKineticPools* pools, soModuleAccesser* moduleAccesser) {
    Vec2f speed = addVec2f(moduleAccesser->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(1)),
                           moduleAccesser->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(2)));
    moduleAccesser->getKineticModule().unableEnergyAll();
    soParamAccesser* paramAccesser = static_cast<soParamAccesser*>(moduleAccesser->getWorkManageModule().getParamAccesser());
    float lr = moduleAccesser->getPostureModule().getLr();
    float limit = lr * paramAccesser->getParamFloat(moduleAccesser, 0xFB6, 0);
    if (limit < 0.0f) {
        if (speed.m_x < limit) {
            limit = speed.m_x;
        }
    } else {
        if (speed.m_x > limit) {
            limit = speed.m_x;
        }
    }
    soKineticEnergyNormal* normal = static_cast<wnDededeFollowerNormalPool&>(*pools).getEnergy(soIntToType<0>());
    normal->m_speed = Vec2f(limit, 0.0f);
    normal->m_speedTarget = Vec2f(paramAccesser->getParamFloat(moduleAccesser, 0xFB6, 0), 0.0f);
    normal->m_brake = Vec2f(paramAccesser->getParamFloat(moduleAccesser, 0xFAE, 0), 0.0f);
    normal->enable();
}

// HYPOTHESIS: the same with the 0xFB7 limit, braking by 0xFAF, then launching upwards at 0xFAD.
void wnDededeFollowerKineticTransactor::changeKineticSub11(wnDededeFollowerKineticPools* pools, soModuleAccesser* moduleAccesser) {
    Vec2f speed = addVec2f(moduleAccesser->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(1)),
                           moduleAccesser->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(2)));
    moduleAccesser->getKineticModule().unableEnergyAll();
    soParamAccesser* paramAccesser = static_cast<soParamAccesser*>(moduleAccesser->getWorkManageModule().getParamAccesser());
    float lr = moduleAccesser->getPostureModule().getLr();
    float limit = lr * paramAccesser->getParamFloat(moduleAccesser, 0xFB7, 0);
    if (limit < 0.0f) {
        if (speed.m_x < limit) {
            limit = speed.m_x;
        }
    } else {
        if (speed.m_x > limit) {
            limit = speed.m_x;
        }
    }
    soKineticEnergyNormal* normal = static_cast<wnDededeFollowerNormalPool&>(*pools).getEnergy(soIntToType<0>());
    normal->m_speed = Vec2f(limit, 0.0f);
    normal->m_speedTarget = Vec2f(paramAccesser->getParamFloat(moduleAccesser, 0xFB7, 0), 0.0f);
    normal->m_brake = Vec2f(paramAccesser->getParamFloat(moduleAccesser, 0xFAF, 0), 0.0f);
    normal->enable();
    wnKineticEnergyGravity* gravity = static_cast<wnDededeFollowerGravityPool&>(*pools).getEnergy(soIntToType<1>());
    gravity->m_speedY = paramAccesser->getParamFloat(moduleAccesser, 0xFAD, 0);
    gravity->m_gravity = -paramAccesser->getParamFloat(moduleAccesser, 0xFB1, 0);
    gravity->m_speedLimit = -paramAccesser->getParamFloat(moduleAccesser, 0xFB2, 0);
    gravity->enable();
}

// HYPOTHESIS: stops horizontally and falls from rest, braking by 0xFAF.
void wnDededeFollowerKineticTransactor::changeKineticSub12(wnDededeFollowerKineticPools* pools, soModuleAccesser* moduleAccesser) {
    moduleAccesser->getKineticModule().unableEnergyAll();
    soParamAccesser* paramAccesser = static_cast<soParamAccesser*>(moduleAccesser->getWorkManageModule().getParamAccesser());
    soKineticEnergyNormal* normal = static_cast<wnDededeFollowerNormalPool&>(*pools).getEnergy(soIntToType<0>());
    normal->m_speed = Vec2f(0.0f, 0.0f);
    normal->m_speedTarget = Vec2f(0.0f, 0.0f);
    normal->m_brake = Vec2f(paramAccesser->getParamFloat(moduleAccesser, 0xFAF, 0), 0.0f);
    normal->enable();
    wnKineticEnergyGravity* gravity = static_cast<wnDededeFollowerGravityPool&>(*pools).getEnergy(soIntToType<1>());
    gravity->m_speedY = 0.0f;
    gravity->m_gravity = -paramAccesser->getParamFloat(moduleAccesser, 0xFB1, 0);
    gravity->m_speedLimit = -paramAccesser->getParamFloat(moduleAccesser, 0xFB2, 0);
    gravity->enable();
}

// HYPOTHESIS: like Sub11, keeping the vertical speed instead of launching upwards.
void wnDededeFollowerKineticTransactor::changeKineticSub13(wnDededeFollowerKineticPools* pools, soModuleAccesser* moduleAccesser) {
    Vec2f speed = addVec2f(moduleAccesser->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(1)),
                           moduleAccesser->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(2)));
    moduleAccesser->getKineticModule().unableEnergyAll();
    soParamAccesser* paramAccesser = static_cast<soParamAccesser*>(moduleAccesser->getWorkManageModule().getParamAccesser());
    float lr = moduleAccesser->getPostureModule().getLr();
    float limit = lr * paramAccesser->getParamFloat(moduleAccesser, 0xFB7, 0);
    if (limit < 0.0f) {
        if (speed.m_x < limit) {
            limit = speed.m_x;
        }
    } else {
        if (speed.m_x > limit) {
            limit = speed.m_x;
        }
    }
    soKineticEnergyNormal* normal = static_cast<wnDededeFollowerNormalPool&>(*pools).getEnergy(soIntToType<0>());
    normal->m_speed = Vec2f(limit, 0.0f);
    normal->m_speedTarget = Vec2f(paramAccesser->getParamFloat(moduleAccesser, 0xFB7, 0), 0.0f);
    normal->m_brake = Vec2f(paramAccesser->getParamFloat(moduleAccesser, 0xFAF, 0), 0.0f);
    normal->enable();
    wnKineticEnergyGravity* gravity = static_cast<wnDededeFollowerGravityPool&>(*pools).getEnergy(soIntToType<1>());
    gravity->m_speedY = speed.m_y;
    gravity->m_gravity = -paramAccesser->getParamFloat(moduleAccesser, 0xFB1, 0);
    gravity->m_speedLimit = -paramAccesser->getParamFloat(moduleAccesser, 0xFB2, 0);
    gravity->enable();
}

// HYPOTHESIS: stops horizontally and keeps the vertical speed.
void wnDededeFollowerKineticTransactor::changeKineticSub14(wnDededeFollowerKineticPools* pools, soModuleAccesser* moduleAccesser) {
    Vec2f speed = addVec2f(moduleAccesser->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(1)),
                           moduleAccesser->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(2)));
    moduleAccesser->getKineticModule().unableEnergyAll();
    soParamAccesser* paramAccesser = static_cast<soParamAccesser*>(moduleAccesser->getWorkManageModule().getParamAccesser());
    soKineticEnergyNormal* normal = static_cast<wnDededeFollowerNormalPool&>(*pools).getEnergy(soIntToType<0>());
    normal->m_speed = Vec2f(0.0f, 0.0f);
    normal->m_speedTarget = Vec2f(0.0f, 0.0f);
    normal->m_brake = Vec2f(paramAccesser->getParamFloat(moduleAccesser, 0xFAF, 0), 0.0f);
    normal->enable();
    wnKineticEnergyGravity* gravity = static_cast<wnDededeFollowerGravityPool&>(*pools).getEnergy(soIntToType<1>());
    gravity->m_speedY = speed.m_y;
    gravity->m_gravity = -paramAccesser->getParamFloat(moduleAccesser, 0xFB1, 0);
    gravity->m_speedLimit = -paramAccesser->getParamFloat(moduleAccesser, 0xFB2, 0);
    gravity->enable();
}
