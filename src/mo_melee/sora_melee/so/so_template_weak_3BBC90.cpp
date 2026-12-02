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
    static void updateEnergySub(ftKineticEnergyGravity* energy, const soIntToType<103>&, soModuleAccesser* acc);
    static void updateEnergySub(ftKineticEnergyGravity* energy, const soIntToType<114>&, soModuleAccesser* acc);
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

void ftSonicKineticTransactor::updateEnergySub(ftKineticEnergyGravity* energy, const soIntToType<103>&, soModuleAccesser* acc) {
    updateGravityByWork(energy, acc);
}

void ftSonicKineticTransactor::updateEnergySub(ftKineticEnergyGravity* energy, const soIntToType<114>&, soModuleAccesser* acc) {
    updateGravityByWork(energy, acc);
}
