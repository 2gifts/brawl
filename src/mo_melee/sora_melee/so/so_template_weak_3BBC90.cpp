#include <ft/builder/ft_dol_array_list.h>
#include <ft/builder/ft_builder_kinetic.h>
#include <so/so_type_list.h>
#include <ft/ft_kinetic_energy.h>
#include <ft/ft_kinetic_energy_controller.h>
#include <so/so_module_accesser.h>
#include <so/so_value_accesser.h>
#include <types.h>

// Sonic's kinetic transactor (the declaration lives in include/ft/sonic/ft_sonic.h, which pulls in the whole fighter builder);
// the updates of the Sonic specific kinetic types 100-117 (HYPOTHESIS: spin dash / Super Sonic), each tagged by its type.
class ftSonicKineticTransactor : public ftKineticTransactor {
public:
    static void changeKineticSpecialSDashCommon(void* pools, Vec2f* speed, soModuleAccesser* acc);
    static void updateEnergySub(ftKineticEnergyGravity* energy, const soIntToType<103>&, soModuleAccesser* acc);
    static void updateEnergySub(ftKineticEnergyGravity* energy, const soIntToType<114>&, soModuleAccesser* acc);
    static void updateEnergySub(ftKineticEnergyController* energy, const soIntToType<108>&, soModuleAccesser* acc);
    static void updateEnergySub(ftKineticEnergyController* energy, const soIntToType<117>&, soModuleAccesser* acc);
    static void updateEnergySub(ftKineticEnergyStop* energy, const soIntToType<100>&, soModuleAccesser* acc);
    static void updateEnergySub(ftKineticEnergyStop* energy, const soIntToType<101>&, soModuleAccesser* acc);
    static void updateEnergySub(ftKineticEnergyStop* energy, const soIntToType<107>&, soModuleAccesser* acc);
    static void updateEnergySub(ftKineticEnergyStop* energy, const soIntToType<115>&, soModuleAccesser* acc);
};

// While work int 0x20000002 is zero the gravity is the constant 0xbcf.
static inline void updateGravityByWork(ftKineticEnergyGravity* energy, soModuleAccesser* acc) {
    if (acc->getWorkManageModule().getInt(0x20000002) == 0) {
        energy->m_gravity = -soValueAccesser::getConstantFloat(acc, 0xbcf, 0);
    }
    if (energy->isEnable() == true && !energy->isSuspend()) {
        energy->updateEnergy(acc);
    }
}

// The spin dash speed (kinetic types 0x6b/0x6c keep theirs): the previous status 0x120 keeps the current x speed, the
// others grow with the charge in work int 0x20000002 (capped by 0x5dc7 unless coming from status 0x124). Work floats
// 0x21000004/0x21000005 take the speed and its 0xfb5 share, capped by 0xfba (HYPOTHESIS: the second cap test reads 0xfbb
// but clamps with 0xfba, as the original does).
void ftSonicKineticTransactor::changeKineticSpecialSDashCommon(void* pools, Vec2f* speed, soModuleAccesser* acc) {
    if (acc->getKineticModule().getKineticType() != 0x6b && acc->getKineticModule().getKineticType() != 0x6c) {
        float dashSpeed;
        if (acc->getStatusModule().getPrevStatusKind(0) == 0x120) {
            double absX = fabs(speed->m_x);
            dashSpeed = absX;
        } else {
            int charge = acc->getWorkManageModule().getInt(0x20000002);
            if (charge < 0) {
                charge = 0;
            } else if (acc->getStatusModule().getPrevStatusKind(0) != 0x124) {
                if (charge > soValueAccesser::getConstantInt(acc, 0x5dc7, 0)) {
                    charge = soValueAccesser::getConstantInt(acc, 0x5dc7, 0);
                }
            }
            dashSpeed = soValueAccesser::getConstantFloat(acc, 0xfb3, 0) + charge * soValueAccesser::getConstantFloat(acc, 0xfb4, 0);
        }
        acc->getWorkManageModule().setFloat(dashSpeed, 0x21000004);
        if (acc->getWorkManageModule().getFloat(0x21000004) > soValueAccesser::getConstantFloat(acc, 0xfba, 0)) {
            acc->getWorkManageModule().setFloat(soValueAccesser::getConstantFloat(acc, 0xfba, 0), 0x21000004);
        }
        acc->getWorkManageModule().setFloat(dashSpeed * soValueAccesser::getConstantFloat(acc, 0xfb5, 0), 0x21000005);
        if (acc->getWorkManageModule().getFloat(0x21000005) > soValueAccesser::getConstantFloat(acc, 0xfbb, 0)) {
            acc->getWorkManageModule().setFloat(soValueAccesser::getConstantFloat(acc, 0xfba, 0), 0x21000005);
        }
    }
}

// The x speed is scaled by the Kirby-relative constant 0xfa2 before the update.
void ftSonicKineticTransactor::updateEnergySub(ftKineticEnergyStop* energy, const soIntToType<100>&, soModuleAccesser* acc) {
    energy->m_speed = Vec2f(energy->getSpeed().m_x * acc->getConstantFloatKirby(0xfa2), energy->getSpeed().m_y);
    if (energy->isEnable() == true && !energy->isSuspend()) {
        energy->updateEnergy(acc);
    }
}

// Until work int 0x20000002 passes the Kirby-relative count 0x5dc5, the speed loses 0xfb1 of its length (stopping at zero).
void ftSonicKineticTransactor::updateEnergySub(ftKineticEnergyStop* energy, const soIntToType<101>&, soModuleAccesser* acc) {
    soWorkManageModule& work = acc->getWorkManageModule();
    if (work.getInt(0x20000002) <= acc->getConstantIntKirby(0x5dc5)) {
        float speed = energy->getSpeed().length();
        if (speed <= acc->getConstantFloatKirby(0xfb1)) {
            energy->m_speed = Vec2f(0.0f, 0.0f);
        } else {
            speed -= acc->getConstantFloatKirby(0xfb1);
            Vec2f dir = energy->getSpeed();
            dir.normalize();
            dir *= speed;
            energy->m_speed = dir;
        }
    }
    if (energy->isEnable() == true && !energy->isSuspend()) {
        energy->updateEnergy(acc);
    }
}

void ftSonicKineticTransactor::updateEnergySub(ftKineticEnergyGravity* energy, const soIntToType<103>&, soModuleAccesser* acc) {
    updateGravityByWork(energy, acc);
}

// HYPOTHESIS: an inline sign helper; the brake step evaluates the sign as its own call (the sign is converted to float
// before the speed is fetched again, and its temporaries sit below the result's).
static inline float signOf(float x) {
    float sign = x < 0.0f ? -1 : 1;
    return sign;
}

// On the ground (touch mask 8) the acceleration and the speed limit follow the floor normal, scaled by 0xfc6/0xfc7 when
// moving along it and by 0xfc8/0xfc9 against it; the speed then brakes towards zero and the facing follows the speed.
void ftSonicKineticTransactor::updateEnergySub(ftKineticEnergyStop* energy, const soIntToType<107>&, soModuleAccesser* acc) {
    float limit = 0.0f;
    Vec2f accel(0.0f, 0.0f);
    if (acc->getGroundModule().isTouch(8, 0) == true) {
        Vec2f normal = acc->getGroundModule().getTouchNormal(8, 0);
        double absX = fabs(normal.m_x);
        limit = absX;
        accel.m_x = normal.m_x;
        float speedDir = energy->getSpeed().m_x < 0.0f ? -1 : 1;
        float normalDir = normal.m_x < 0.0f ? -1 : 1;
        if (speedDir != normalDir) {
            accel.m_x *= soValueAccesser::getConstantFloat(acc, 0xfc8, 0);
            limit *= -soValueAccesser::getConstantFloat(acc, 0xfc9, 0);
        } else {
            accel.m_x *= soValueAccesser::getConstantFloat(acc, 0xfc6, 0);
            limit *= soValueAccesser::getConstantFloat(acc, 0xfc7, 0);
        }
    }
    energy->m_accel = accel;
    energy->m_speedLimit = Vec2f(limit + energy->m_speedLimit.m_x, -1.0f);
    if (energy->isEnable() == true && !energy->isSuspend()) {
        energy->updateEnergy(acc);
    }
    if ((float)fabs(energy->getSpeed().m_x) <= energy->m_brake.m_x) {
        energy->m_speed = Vec2f(0.0f, 0.0f);
    } else {
        energy->m_speed = Vec2f(energy->getSpeed().m_x - energy->m_brake.m_x * signOf(energy->getSpeed().m_x), 0.0f);
    }
    float speedDir = energy->getSpeed().m_x < 0.0f ? -1 : 1;
    float lrDir = acc->getPostureModule().getLr() < 0.0f ? -1 : 1;
    if (lrDir != speedDir) {
        acc->getPostureModule().reverseLr();
        acc->getPostureModule().updateRotYLr();
    }
    double speed = fabs(energy->getSpeed().m_x);
    acc->getWorkManageModule().setFloat(speed, 0x21000004);
}

// The update runs first; the absolute x speed is then kept in work float 0x21000005.
void ftSonicKineticTransactor::updateEnergySub(ftKineticEnergyController* energy, const soIntToType<108>&, soModuleAccesser* acc) {
    if (energy->isEnable() == true && !energy->isSuspend()) {
        energy->updateEnergy(acc);
    }
    double speed = fabs(energy->getSpeed().m_x);
    acc->getWorkManageModule().setFloat(speed, 0x21000005);
}

void ftSonicKineticTransactor::updateEnergySub(ftKineticEnergyGravity* energy, const soIntToType<114>&, soModuleAccesser* acc) {
    updateGravityByWork(energy, acc);
}

// Work flag 0x22000016 asks (once) for the brake to be scaled by the constant 0xfe4.
void ftSonicKineticTransactor::updateEnergySub(ftKineticEnergyController* energy, const soIntToType<117>&, soModuleAccesser* acc) {
    if (acc->getWorkManageModule().isFlag(0x22000016) == true) {
        acc->getWorkManageModule().offFlag(0x22000016);
        energy->m_brake = energy->m_brake * soValueAccesser::getConstantFloat(acc, 0xfe4, 0);
    }
    if (energy->isEnable() == true && !energy->isSuspend()) {
        energy->updateEnergy(acc);
    }
}

// The speed heads for the position in work floats 0x21000004/0x21000005, spread over work int 0x20000003 frames
// (at least one); the energy is not updated here.
void ftSonicKineticTransactor::updateEnergySub(ftKineticEnergyStop* energy, const soIntToType<115>&, soModuleAccesser* acc) {
    int frames = acc->getWorkManageModule().getInt(0x20000003);
    if (frames <= 0) {
        frames = 1;
    }
    Vec2f pos(acc->getPostureModule().getPos().m_x, acc->getPostureModule().getPos().m_y);
    Vec2f dir = Vec2f(acc->getWorkManageModule().getFloat(0x21000004), acc->getWorkManageModule().getFloat(0x21000005)) - pos;
    float dist = dir.length();
    if (frames > 1) {
        dir.normalize();
        dir.m_x *= dist / frames;
        dir.m_y *= dist / frames;
    }
    energy->m_speed = dir;
}
