// Squirtle's kinetic transactor (the Withdraw slide).
#define SO_ARRAY_SPLIT_VECTOR_CTOR
#define FT_PARAM_ACCESSER_TYPED_DTOR
#include <ft/builder/ft_dol_array_list.h>
#include <ft/ft_class_info_impl.h>
#include <ft/ft_fighter_builder.h>


#include <ft/poke/ft_poke_zenigame.h>
#include <ft/poke/ft_poke_zenigame_extend_param_accesser.h>
#include <ft/poke/ft_poke_zenigame_transactor.h>
#include <so/article/so_article_mediator.h>
#include <so/so_value_accesser.h>
#include <ft/ft_owner.h>
#include <ft/ft_kinetic_energy.h>
#include <so/so_slow.h>

// ---- the kinetic transactor -----------------------------------------------------------------------------------------
// The transactor is a source file of its own: its functions follow the fighter's static initializer and thunks, and its
// literal pool starts over on an eight byte boundary.
// HYPOTHESIS: the sub names follow the numbering of the other fighters' transactors (the module map is not available here).

// Mode 0x64 is the plain generic setup 6.
inline void changeKineticSubImpl6(const ftKineticModeTag&, void* pools, Vec2f* speed, soModuleAccesser* acc) {
    ftKineticTransactor::changeKineticImpl(6, pools, speed, acc);
}

void ftPokeZenigameKineticTransactor::changeKinetic(int mode, void* pools, soModuleAccesser* acc) {
    if (mode <= 0x63) {
        ftKineticTransactor::changeKinetic(mode, pools, acc);
        return;
    }
    Vec2f speed = ftKineticTransactHelper::preHelpProcess(acc, true, true);
    switch (mode) {
    case 0x64: {
        changeKineticSubImpl6(ftKineticModeTag(), pools, &speed, acc);
        break;
    }
    case 0x65: {
        changeKineticSub(ftKineticModeTag(), pools, &speed, acc);
        break;
    }
    case 0x66: {
        changeKineticSub1(ftKineticModeTag(), pools, &speed, acc);
        break;
    }
    case 0x67: {
        changeKineticSub2(ftKineticModeTag(), pools, &speed, acc);
        break;
    }
    case 0x68: {
        changeKineticSub3(ftKineticModeTag(), pools, &speed, acc);
        break;
    }
    case 0x69: {
        changeKineticSub4(ftKineticModeTag(), pools, &speed, acc);
        break;
    }
    case 0x6a:
        ftKineticTransactor::changeKineticHook(soIntToType<0x6a>(), pools, acc);
        break;
    case 0x6b:
        ftKineticTransactor::changeKineticHook(soIntToType<0x6b>(), pools, acc);
        break;
    case 0x6c:
        ftKineticTransactor::changeKineticHook(soIntToType<0x6c>(), pools, acc);
        break;
    case 0x6d:
        ftKineticTransactor::changeKineticHook(soIntToType<0x6d>(), pools, acc);
        break;
    default:
        return;
    }
    ftKineticTransactor::enableOutsideEnergy(acc);
}

// The Stop energy keeps the summed speed of the entry, the horizontal part scaled.
void ftPokeZenigameKineticTransactor::changeKineticSub(const ftKineticModeTag&, void* pools, Vec2f* prevSpeed, soModuleAccesser* acc) {
    ftKineticTransactor::changeKineticImpl(10, pools, prevSpeed, acc);
    Vec2f speed = acc->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(1));
    ftKineticEnergyStop& stop = dynamic_cast<ftKineticEnergyStop&>(*acc->getKineticModule().getEnergy(3));
    speed.m_x *= soValueAccesser::getConstantFloat(acc, 0xfa7, 0);
    stop.m_speed = speed;
}

void ftPokeZenigameKineticTransactor::changeKineticSub1(const ftKineticModeTag&, void* pools, Vec2f* speed, soModuleAccesser* acc) {
    ftKineticTransactor::changeKineticImpl(6, pools, speed, acc);
    ftKineticEnergyStop& stop = dynamic_cast<ftKineticEnergyStop&>(*acc->getKineticModule().getEnergy(3));
    if (!acc->getWorkManageModule().isFlag(0x22000010)) {
        Vec2f speed = stop.getSpeed();
        float base;
        if (acc->getWorkManageModule().isFlag(0x22000011)) {
            base = soValueAccesser::getConstantFloat(acc, 0xfa9, 0);
        } else {
            base = soValueAccesser::getConstantFloat(acc, 0xfa8, 0);
        }
        speed.m_x = base * acc->getPostureModule().getLr();
        stop.m_speed = speed;
    }
    stop.m_brake = Vec2f(soValueAccesser::getConstantFloat(acc, 0xfad, 0), 0.0f);
}

void ftPokeZenigameKineticTransactor::changeKineticSub2(const ftKineticModeTag&, void* pools, Vec2f* speed, soModuleAccesser* acc) {
    ftKineticTransactor::changeKineticImpl(10, pools, speed, acc);
    ftKineticEnergyStop& stop = dynamic_cast<ftKineticEnergyStop&>(*acc->getKineticModule().getEnergy(3));
    if (!acc->getWorkManageModule().isFlag(0x22000010)) {
        Vec2f speed = stop.getSpeed();
        float base;
        if (acc->getWorkManageModule().isFlag(0x22000011)) {
            base = soValueAccesser::getConstantFloat(acc, 0xfa9, 0);
        } else {
            base = soValueAccesser::getConstantFloat(acc, 0xfa8, 0);
        }
        speed.m_x = base * acc->getPostureModule().getLr();
        stop.m_speed = speed;
    }
}

void ftPokeZenigameKineticTransactor::changeKineticSub3(const ftKineticModeTag&, void* pools, Vec2f* speed, soModuleAccesser* acc) {
    ftKineticTransactor::changeKineticImpl(6, pools, speed, acc);
    if (!acc->getWorkManageModule().isFlag(0x22000010)) {
        ftKineticEnergyStop& stop = dynamic_cast<ftKineticEnergyStop&>(*acc->getKineticModule().getEnergy(3));
        Vec2f speed = stop.getSpeed();
        speed.m_x *= soValueAccesser::getConstantFloat(acc, 0xfbc, 0);
        stop.m_speed = speed;
    }
}

void ftPokeZenigameKineticTransactor::changeKineticSub4(const ftKineticModeTag&, void* pools, Vec2f* speed, soModuleAccesser* acc) {
    ftKineticTransactor::changeKineticImpl(10, pools, speed, acc);
    if (!acc->getWorkManageModule().isFlag(0x22000010)) {
        ftKineticEnergyStop& stop = dynamic_cast<ftKineticEnergyStop&>(*acc->getKineticModule().getEnergy(3));
        Vec2f speed = stop.getSpeed();
        speed.m_x *= soValueAccesser::getConstantFloat(acc, 0xfbd, 0);
        stop.m_speed = speed;
    }
}

// The Withdraw slide (kinetic types 0x66 and 0x67): the shell bounces off a wall, is pushed back up to a minimum speed
// on flat ground and in the air, and accelerates down a slope in proportion to its angle.
template <>
void ftPokeZenigameKineticTransactor::updateEnergy<ftKineticEnergyStop>(ftKineticEnergyStop* energy, soModuleAccesser* acc) {
    if (energy->isEnable()) {
        switch (acc->getKineticModule().getKineticType()) {
        case 0x66:
        case 0x67: {
            Vec2f speed = energy->getSpeed();
            // HYPOTHESIS: touch 6 is the wall in the direction of travel.
            if (acc->getGroundModule().isTouch(6, 0) == true) {
                speed.m_x *= -soValueAccesser::getConstantFloat(acc, 0xfb6, 0);
                energy->m_speed = speed;
            }
            Vec2f target(0.0f, 0.0f);
            Vec2f accel(0.0f, 0.0f);
            // HYPOTHESIS: touch 8 is the floor.
            if (acc->getGroundModule().isTouch(8, 0) == true) {
                Vec2f normal = acc->getGroundModule().getTouchNormal(8, 0);
                int degrees = Vec2f(0.0f, 1.0f).angle(&normal) * 57.29578f;
                if (degrees == 0) {
                    float threshold = soValueAccesser::getConstantFloat(acc, 0xfae, 0);
                    if ((float)__fabs(speed.m_x) < threshold) {
                        accel.m_x = soValueAccesser::getConstantFloat(acc, 0xfb0, 0);
                        if (speed.m_x < 0.0f) {
                            accel.m_x = -accel.m_x;
                        }
                    }
                    target.m_x = threshold;
                } else {
                    float side = normal.m_x < 0.0f ? -1.0f : 1.0f;
                    float rate;
                    if (normal.m_x * speed.m_x < 0.0f) {
                        rate = soValueAccesser::getConstantFloat(acc, 0xfb7, 0);
                    } else {
                        rate = soValueAccesser::getConstantFloat(acc, 0xfb8, 0);
                    }
                    accel.m_x = degrees * (side * rate);
                    target.m_x = soValueAccesser::getConstantFloat(acc, 0xfac, 0);
                }
            } else {
                float threshold = soValueAccesser::getConstantFloat(acc, 0xfaf, 0);
                if ((float)__fabs(speed.m_x) < threshold) {
                    accel.m_x = soValueAccesser::getConstantFloat(acc, 0xfb1, 0);
                    if (speed.m_x < 0.0f) {
                        accel.m_x = -accel.m_x;
                    }
                }
                target.m_x = threshold;
            }
            energy->m_accel = accel;
            energy->m_speedTarget = target;
            break;
        }
        }
    }
    energy->updateEnergy(acc);
}

// The native holder walk calls this one out of line.
#pragma dont_inline on
template <>
void ftPokeZenigameKineticTransactor::updateEnergy<ftKineticEnergyGravity>(ftKineticEnergyGravity* energy, soModuleAccesser* acc) {
    energy->updateEnergy(acc);
}
#pragma dont_inline off
