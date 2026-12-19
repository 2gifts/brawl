#define MT_VEC3F_CTOR_NOINLINE
#include <ft/builder/ft_dol_array_list.h>
#include <ft/wario/ft_wario_man_builder.h>
#include <ft/ft_kinetic_energy.h>
#include <so/so_kinetic_utility.h>
#include <so/so_module_accesser.h>

// Wario-Man's kinetic modes 0x64..0x68 (its own unit after ft_wario_man, as the other fighters' transactors).
// Standard modes use the common fighter dispatcher. Every custom request runs preprocessing; only the five
// recognized modes re-enable outside energy (as ftWarioKineticTransactor).
void ftWarioManKineticTransactor::changeKinetic(int mode, void* pools, soModuleAccesser* acc) {
    if (mode <= 0x63) {
        ftKineticTransactor::changeKinetic(mode, pools, acc);
        return;
    }
    Vec2f speed = ftKineticTransactHelper::preHelpProcess(acc, true, true);
    switch (mode) {
    case 0x64: {
        bool result = false;
        changeKineticSub(&result, pools, &speed, acc);
        break;
    }
    case 0x65: ftKineticTransactor::changeKineticHook(soIntToType<0x65>(), pools, acc); break;
    case 0x66: ftKineticTransactor::changeKineticHook(soIntToType<0x66>(), pools, acc); break;
    case 0x67: ftKineticTransactor::changeKineticHook(soIntToType<0x67>(), pools, acc); break;
    case 0x68: ftKineticTransactor::changeKineticHook(soIntToType<0x68>(), pools, acc); break;
    default:
        return;
    }
    ftKineticTransactor::enableOutsideEnergy(acc);
}

// Mode 0x64 keeps the vertical speed in Gravity and the horizontal speed in Stop, enables Damage, and installs
// the bike rider's gravity tuning (as Wario's).
void ftWarioManKineticTransactor::changeKineticSub(bool*, void*, Vec2f* speed, soModuleAccesser* acc) {
    Vec2f initialSpeed = *speed;
    Vec2f gravitySpeed;
    float verticalSpeed = initialSpeed.m_y;
    gravitySpeed.m_x = 0.0f;
    gravitySpeed.m_y = verticalSpeed;
    soKineticUtility::resetEnableEnergy(1, acc, 0, &gravitySpeed, &Vec3f(0.0f, 0.0f, 0.0f));
    Vec2f stopSpeed;
    stopSpeed.m_x = initialSpeed.m_x;
    stopSpeed.m_y = 0.0f;
    soKineticUtility::resetEnableEnergy(3, acc, 6, &stopSpeed, &Vec3f(0.0f, 0.0f, 0.0f));
    acc->getKineticModule().getEnergy(4)->enable();
    ftWarioMan& fighter = dynamic_cast<ftWarioMan&>(acc->getStageObject());
    ftWarioBikeRiderParam* param = fighter.getExtendParam()->bikeRider;
    ftKineticEnergyGravity& gravity = dynamic_cast<ftKineticEnergyGravity&>(
        *acc->getKineticModule().getEnergy(1));
    gravity.m_gravity = -param->gravity;
    gravity.unk1C = param->unk4;
}
