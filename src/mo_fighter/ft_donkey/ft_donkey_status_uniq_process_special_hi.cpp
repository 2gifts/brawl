// Donkey Kong's up special (Spinning Kong): the spin moves under the controller energy, with separate ground and air
// tunings from the fighter's extend parameters.
#define MT_VEC3F_CTOR_NOINLINE // BYTES: the original calls the weak Vec3f constructor (emitted after initStatus)
#define MT_VEC2F_ASSIGN_NOINLINE // BYTES: the original assigns the energy vectors through the out-of-line Vec2f::operator=
#include <types.h>

class soModuleAccesser;

#include <so/status/so_status_uniq_process.h>

// BYTES: defined ahead of the other headers, as ftDonkeyStatusUniqProcessSpecialS.
class ftDonkeyStatusUniqProcessSpecialHi : public soStatusUniqProcess {
public:
    // BYTES: the original emits the constructor after the static initializer.
    ftDonkeyStatusUniqProcessSpecialHi() { }
    virtual ~ftDonkeyStatusUniqProcessSpecialHi() { }
    virtual void initStatus(soModuleAccesser* moduleAccesser);
    virtual void execStatus(soModuleAccesser* moduleAccesser);
    virtual void execFixPos(soModuleAccesser* moduleAccesser);
    virtual void exitStatus(soModuleAccesser* moduleAccesser, int);
};

#include <ft/ft_common_data_accesser.h>
#include <ft/ft_kinetic_energy.h>
#include <ft/ft_kinetic_energy_controller.h>
#include <so/damage/so_damage_module_impl.h>
#include <so/so_module_accesser.h>
#include <so/so_value_accesser.h>
#include <so/status/so_status_module_impl.h>
#include <mt/mt_vector.h>

// The extend parameters of the up special (extendParam[2] of Donkey's fighter data), as floats:
//   [1] vertical launch speed in the air, [2] gravity multiplier (of common constant 3023),
//   [3] horizontal speed limit on the ground, [4] horizontal speed limit in the air,
//   [5] controller acceleration multiplier on the ground, [6] controller acceleration multiplier in the air.
// HYPOTHESIS: the meanings follow from the energies they are written to; [0] is not read here.

void ftDonkeyStatusUniqProcessSpecialHi::initStatus(soModuleAccesser* moduleAccesser) {
    soSituationModule* situation = moduleAccesser->m_enumerationStart->m_situationModule;
    soKineticModule* kinetic = moduleAccesser->m_enumerationStart->m_kineticModule;
    const float* param = static_cast<const float*>(g_ftCommonDataAccesser.getData(Fighter_Donkey)->extendParam[2]);
    Vec2f sumSpeed = kinetic->getSumSpeed(soKineticEnergy::AttributeFlag(1));
    kinetic->changeKinetic(50, moduleAccesser);
    ftKineticEnergyController& controller = dynamic_cast<ftKineticEnergyController&>(*kinetic->getEnergy(2));
    ftKineticEnergyGravity& gravity = dynamic_cast<ftKineticEnergyGravity&>(*kinetic->getEnergy(1));
    if (situation->getKind() == 0) {
        controller.resetEnergy(5, Vec2f(0.0f, 0.0f), Vec3f(0.0f, 0.0f, 0.0f), moduleAccesser);
        controller.m_accelMul = param[5];
        controller.m_speedTarget = Vec2f(param[3], 0.0f);
        controller.m_speedLimit = Vec2f(param[3], 0.0f);
    } else {
        controller.resetEnergy(0, Vec2f(0.0f, 0.0f), Vec3f(0.0f, 0.0f, 0.0f), moduleAccesser);
        controller.m_accelMul = param[6];
        controller.m_speedTarget = Vec2f(param[4], 0.0f);
        controller.m_speedLimit = Vec2f(param[4], 0.0f);
        gravity.resetEnergy(0, Vec2f(0.0f, param[1]), Vec3f(0.0f, 0.0f, 0.0f), moduleAccesser);
        gravity.m_speedY = param[1];
        gravity.m_gravity = param[2] * -soValueAccesser::getConstantFloat(moduleAccesser, 3023, 0);
        gravity.enable();
    }
    controller.m_speed = Vec2f(sumSpeed.m_x, 0.0f);
    controller.m_unk40 = 0.0f;
    controller.enable();
}

void ftDonkeyStatusUniqProcessSpecialHi::execStatus(soModuleAccesser* moduleAccesser) { }

// Every frame the spin switches between the ground and the air tuning by whether Donkey stands on the floor; flag
// 0x22000011 (set by the animation) drops the gravity multiplier.
void ftDonkeyStatusUniqProcessSpecialHi::execFixPos(soModuleAccesser* moduleAccesser) {
    soWorkManageModule* work = moduleAccesser->m_enumerationStart->m_workManageModule;
    soKineticModule* kinetic = moduleAccesser->m_enumerationStart->m_kineticModule;
    soGroundModule* ground = moduleAccesser->m_enumerationStart->m_groundModule;
    ftKineticEnergyController& controller = dynamic_cast<ftKineticEnergyController&>(*kinetic->getEnergy(2));
    ftKineticEnergyGravity& gravity = dynamic_cast<ftKineticEnergyGravity&>(*kinetic->getEnergy(1));
    const float* param = static_cast<const float*>(g_ftCommonDataAccesser.getData(Fighter_Donkey)->extendParam[2]);
    if (work->isFlag(0x22000011)) {
        gravity.m_gravity = -soValueAccesser::getConstantFloat(moduleAccesser, 3023, 0);
    } else {
        gravity.m_gravity = param[2] * -soValueAccesser::getConstantFloat(moduleAccesser, 3023, 0);
    }
    Vec2f sumSpeed = kinetic->getSumSpeed(soKineticEnergy::AttributeFlag(1));
    if (ground->isTouch(8, 0)) {
        controller.resetEnergy(5, Vec2f(0.0f, 0.0f), Vec3f(0.0f, 0.0f, 0.0f), moduleAccesser);
        controller.m_accelMul = param[5];
        controller.m_speedTarget = Vec2f(param[3], 0.0f);
        controller.m_speedLimit = Vec2f(param[3], 0.0f);
        gravity.disable();
    } else {
        controller.resetEnergy(0, Vec2f(0.0f, 0.0f), Vec3f(0.0f, 0.0f, 0.0f), moduleAccesser);
        controller.m_accelMul = param[6];
        controller.m_speedTarget = Vec2f(param[4], 0.0f);
        controller.m_speedLimit = Vec2f(param[4], 0.0f);
        gravity.enable();
    }
    controller.m_speed = Vec2f(sumSpeed.m_x, 0.0f);
    controller.m_unk40 = 0.0f;
}

void ftDonkeyStatusUniqProcessSpecialHi::exitStatus(soModuleAccesser* moduleAccesser, int) {
    moduleAccesser->getDamageModule().setNoReactionModeStatus(-1.0f, -1.0f, 0);
}

ftDonkeyStatusUniqProcessSpecialHi g_ftDonkeyStatusUniqProcessSpecialHi;
