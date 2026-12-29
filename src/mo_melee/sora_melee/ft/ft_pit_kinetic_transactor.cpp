// BYTES: this unit is scheduled (the controller update below orders its prologue and epilogue that way).
#pragma scheduling on
// BYTES: speed optimisation from the top of the unit, so the header vector constructors and assignment are inlined.
#pragma optimize_for_size off
#include <ft/builder/ft_builder_kinetic.h>
#include <ft/ft_kinetic_energy.h>
#include <ft/ft_kinetic_energy_controller.h>
#include <so/so_module_accesser.h>
#include <so/so_kinetic_utility.h>
#include <so/so_value_accesser.h>

// Pit's kinetic transactor (the declaration of include/ft/pit/ft_pit.h pulls in the whole fighter builder).
class ftPitKineticTransactor : public ftKineticTransactor {
public:
    static void changeKinetic(int mode, void* pools, soModuleAccesser* acc);
    template <int Mode>
    static void changeKineticHook(const soIntToType<Mode>&, void*, soModuleAccesser*) { }
    template <typename E>
    static void updateEnergy(E* energy, soModuleAccesser* acc);
};

// Modes 0x66 and 0x67 as inline helpers that take the carried speed by reference.
static inline void setupMode66(soModuleAccesser* acc, void* pools, Vec2f& speed) {
    ftKineticTransactor::changeKineticImpl(0, pools, &speed, acc);
    ftKineticEnergyController& controller = dynamic_cast<ftKineticEnergyController&>(*acc->getKineticModule().getEnergy(2));
    Vec2f controllerSpeed = controller.getSpeed();
    controllerSpeed.m_x *= soValueAccesser::getConstantFloat(acc, 0xfa9, 0);
    controller.m_speed = controllerSpeed;
    ftKineticEnergyGravity& gravity = dynamic_cast<ftKineticEnergyGravity&>(*acc->getKineticModule().getEnergy(1));
    Vec2f gravitySpeed = gravity.getSpeed();
    gravitySpeed.m_y *= soValueAccesser::getConstantFloat(acc, 0xfaa, 0);
    gravity.m_speedY = gravitySpeed.m_y;
}
static inline void setupMode67(soModuleAccesser* acc, void* pools, Vec2f& speed) {
    soKineticUtility::resetEnableEnergy(1, acc, 0, &Vec2f(0.0f, speed.m_y), &Vec3f(0.0f, 0.0f, 0.0f));
    soKineticUtility::resetEnableEnergy(2, acc, 0xb, &Vec2f(0.0f, 0.0f), &Vec3f(0.0f, 0.0f, 0.0f));
    soKineticUtility::resetEnableEnergy(3, acc, 6, &Vec2f(speed.m_x, 0.0f), &Vec3f(0.0f, 0.0f, 0.0f));
    acc->getKineticModule().getEnergy(4)->enable();
    ftKineticEnergyGravity& gravity = dynamic_cast<ftKineticEnergyGravity&>(*acc->getKineticModule().getEnergy(1));
    gravity.m_fallSpeedMax = soValueAccesser::getConstantFloat(acc, 0xfb1, 0);
    ftKineticEnergyController& controller = dynamic_cast<ftKineticEnergyController&>(*acc->getKineticModule().getEnergy(2));
    controller.m_accelMul = soValueAccesser::getConstantFloat(acc, 0xfab, 0);
    controller.m_unk40 = 0.0f;
    controller.m_speedTarget = Vec2f(soValueAccesser::getConstantFloat(acc, 0xfac, 0), soValueAccesser::getConstantFloat(acc, 0xfaf, 0));
    controller.m_brake = Vec2f(soValueAccesser::getConstantFloat(acc, 0xfad, 0), soValueAccesser::getConstantFloat(acc, 0xfb0, 0));
    controller.m_unk44 = soValueAccesser::getConstantFloat(acc, 0xfae, 0);
    controller.m_unk48 = 0.0f;
}
// Pit's own kinetic modes 0x64..0x6d; the lower modes go to the common transactor. 0x64..0x66 start from the common
// ground setup and retune the controller; 0x67 is the airborne setup with its own controller limits.
// HYPOTHESIS: which special moves use which mode; 0x68..0x6d only enable the outside energies.
// BYTES: this function is speed-optimized (inlined vector temporaries, no register save helpers) while the unit's
// controller update below is built for size.
#pragma push
#pragma optimization_level 4
#pragma optimize_for_size off
void ftPitKineticTransactor::changeKinetic(int mode, void* pools, soModuleAccesser* acc) {
    if (mode <= 0x63) {
        ftKineticTransactor::changeKinetic(mode, pools, acc);
        return;
    }
    Vec2f speed = ftKineticTransactHelper::preHelpProcess(acc, true, true);
    switch (mode) {
    case 0x64: {
        changeKineticImpl(0, pools, &speed, acc);
        ftKineticEnergyController& controller = dynamic_cast<ftKineticEnergyController&>(*acc->getKineticModule().getEnergy(2));
        float mul = acc->getConstantFloatKirby(0xfa0);
        float base = soValueAccesser::getConstantFloat(acc, 0xbd5, 0);
        controller.m_speedTarget = Vec2f(base * mul, -1.0f);
        break;
    }
    case 0x65: {
        changeKineticImpl(0, pools, &speed, acc);
        ftKineticEnergyController& controller = dynamic_cast<ftKineticEnergyController&>(*acc->getKineticModule().getEnergy(2));
        float mul = soValueAccesser::getConstantFloat(acc, 0xfa7, 0);
        float base = soValueAccesser::getConstantFloat(acc, 0xbd5, 0);
        controller.m_speedTarget = Vec2f(base * mul, -1.0f);
        break;
    }
    case 0x66: {
        setupMode66(acc, pools, speed);
        break;
    }
    case 0x67: {
        setupMode67(acc, pools, speed);
        break;
    }
    case 0x68:
        changeKineticHook(soIntToType<0x68>(), pools, acc);
        break;
    case 0x69:
        changeKineticHook(soIntToType<0x69>(), pools, acc);
        break;
    case 0x6a:
        changeKineticHook(soIntToType<0x6a>(), pools, acc);
        break;
    case 0x6b:
        changeKineticHook(soIntToType<0x6b>(), pools, acc);
        break;
    case 0x6c:
        changeKineticHook(soIntToType<0x6c>(), pools, acc);
        break;
    case 0x6d:
        changeKineticHook(soIntToType<0x6d>(), pools, acc);
        break;
    default:
        return;
    }
    enableOutsideEnergy(acc);
}
#pragma pop

// In mode 0x67 a flick of the stick cancels the controller's limits on that axis.
// HYPOTHESIS: m_unk40 and m_unk48 are the horizontal and vertical limits.
template <>
void ftPitKineticTransactor::updateEnergy<ftKineticEnergyController>(ftKineticEnergyController* energy, soModuleAccesser* acc) {
    switch (acc->getKineticModule().getKineticType()) {
    case 0x67: {
        float x = acc->getControllerModule().getFlickX() == 0 ? soValueAccesser::getConstantFloat(acc, 0xfb2, 0) : 0.0f;
        float y = acc->getControllerModule().getFlickY() == 0 ? soValueAccesser::getConstantFloat(acc, 0xfb2, 0) : 0.0f;
        energy->m_unk40 = x;
        energy->m_unk48 = y;
        break;
    }
    }
    energy->updateEnergy(acc);
}
