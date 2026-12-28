#define FT_METAKNIGHT_COMMON_UPDATE_CALL
#include <ft/builder/ft_builder_kinetic.h>
#include <ft/ft_kind.h>
#include <so/so_module_accesser.h>
#include <so/work/so_work_manage_module_impl.h>
#include <ft/metaknight/ft_metaknight_kinetic_transactor.h>
#include <ft/peach/ft_peach_kinetic_transactor.h>
#include <ft/sonic/ft_sonic_kinetic_transactor.h>
#include <types.h>

// HYPOTHESIS: names follow the other fighters' kinetic transactors; only changeKinetic is declared here.
class ftKirbyKineticTransactor : public ftKineticTransactor {
public:
    static void changeKinetic(int mode, void* pools, soModuleAccesser* acc);
    template <typename E>
    static void updateEnergy(E* energy, soModuleAccesser* acc) {
        ftKineticTransactor::updateEnergy(energy, acc);
    }
};
template <> void ftKirbyKineticTransactor::updateEnergy<ftKineticEnergyGravity>(ftKineticEnergyGravity* energy, soModuleAccesser* acc);
template <> void ftKirbyKineticTransactor::updateEnergy<ftKineticEnergyController>(ftKineticEnergyController* energy, soModuleAccesser* acc);
template <> void ftKirbyKineticTransactor::updateEnergy<ftKineticEnergyStop>(ftKineticEnergyStop* energy, soModuleAccesser* acc);
// The borrowed copy ability's transactor changes the kinetic of the modes from 100 on.
class ftNessKineticTransactor { public: static void changeKinetic(int mode, void* pools, soModuleAccesser* acc); };
class ftZeldaKineticTransactor { public: static void changeKinetic(int mode, void* pools, soModuleAccesser* acc); };
class ftLucasKineticTransactor { public: static void changeKinetic(int mode, void* pools, soModuleAccesser* acc); };
class ftPitKineticTransactor { public: static void changeKinetic(int mode, void* pools, soModuleAccesser* acc); };
// HYPOTHESIS: the binary names it with the accesser first, but it passes the same three arguments on.
class ftPopoKineticTransactor { public: static void changeKinetic(soModuleAccesser* acc, void* pools); };
extern "C" void changeKinetic__23ftPopoKineticTransactorFiPvP16soModuleAccesser(int mode, void* pools, soModuleAccesser* acc);

void ftKirbyKineticTransactor::changeKinetic(int mode, void* pools, soModuleAccesser* acc) {
    if (mode <= 99) {
        ftKineticTransactor::changeKinetic(mode, pools, acc);
        return;
    }
    switch (acc->getWorkManageModule().getInt(0x10000048)) {
    case Fighter_MetaKnight:
        ftMetaknightKineticTransactor::changeKinetic(mode, pools, acc);
        break;
    case Fighter_Sonic:
        ftSonicKineticTransactor::changeKinetic(mode, pools, acc);
        break;
    case Fighter_Peach:
        ftPeachKineticTransactor::changeKinetic(mode, pools, acc);
        break;
    case Fighter_Popo:
        changeKinetic__23ftPopoKineticTransactorFiPvP16soModuleAccesser(mode, pools, acc);
        break;
    case Fighter_Lucas:
        ftLucasKineticTransactor::changeKinetic(mode, pools, acc);
        break;
    case Fighter_Ness:
        ftNessKineticTransactor::changeKinetic(mode, pools, acc);
        break;
    case Fighter_Zelda:
        ftZeldaKineticTransactor::changeKinetic(mode, pools, acc);
        break;
    case Fighter_Pit:
        ftPitKineticTransactor::changeKinetic(mode, pools, acc);
        break;
    }
}

// The energies whose update depends on the copied ability; the kinetic types up to 99 are the common ones.
template <>
void ftKirbyKineticTransactor::updateEnergy<ftKineticEnergyGravity>(ftKineticEnergyGravity* energy, soModuleAccesser* acc) {
    if (acc->getKineticModule().getKineticType() <= 99) {
        ftKineticTransactor::updateEnergy(energy, acc);
        return;
    }
    switch (acc->getWorkManageModule().getInt(0x10000048)) {
    case Fighter_MetaKnight:
        ftMetaknightKineticTransactor::updateEnergy(energy, acc);
        break;
    case Fighter_Sonic:
        ftSonicKineticTransactor::updateEnergy(energy, acc);
        break;
    default:
        ftKineticTransactor::updateEnergy(energy, acc);
        break;
    }
}

template <>
void ftKirbyKineticTransactor::updateEnergy<ftKineticEnergyController>(ftKineticEnergyController* energy, soModuleAccesser* acc) {
    if (acc->getKineticModule().getKineticType() <= 99) {
        ftKineticTransactor::updateEnergy(energy, acc);
        return;
    }
    switch (acc->getWorkManageModule().getInt(0x10000048)) {
    case Fighter_MetaKnight:
        ftMetaknightKineticTransactor::updateEnergy(energy, acc);
        break;
    default:
        ftKineticTransactor::updateEnergy(energy, acc);
        break;
    }
}

template <>
void ftKirbyKineticTransactor::updateEnergy<ftKineticEnergyStop>(ftKineticEnergyStop* energy, soModuleAccesser* acc) {
    if (acc->getKineticModule().getKineticType() <= 99) {
        ftKineticTransactor::updateEnergy(energy, acc);
        return;
    }
    switch (acc->getWorkManageModule().getInt(0x10000048)) {
    case Fighter_Sonic:
        ftSonicKineticTransactor::updateEnergy(energy, acc);
        break;
    case Fighter_Peach:
        ftPeachKineticTransactor::updateEnergy(energy, acc);
        break;
    default:
        ftKineticTransactor::updateEnergy(energy, acc);
        break;
    }
}
