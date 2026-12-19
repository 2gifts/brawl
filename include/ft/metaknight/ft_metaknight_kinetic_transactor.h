#pragma once

#include <ft/ft_kinetic_energy.h>
#include <so/so_module_accesser.h>

#include <so/so_type_list.h>

template <int Mode, typename Energy> struct ftMetaknightEnergyModeUpdate;

class ftMetaknightKineticTransactor {
    template <int Mode, typename Energy>
    static void updateMode(Energy* energy, soModuleAccesser* acc) {
        ftMetaknightEnergyModeUpdate<Mode, Energy>::update(energy, soIntToType<Mode>(), acc);
    }

public:
    static void changeKinetic(int mode, void* pools, soModuleAccesser* moduleAccesser);
    static void updateEnergySub(ftKineticEnergyGravity*, bool*, soModuleAccesser*);
    static void updateEnergySub1(ftKineticEnergyController*, bool*, soModuleAccesser*);
    static void updateEnergySub2(ftKineticEnergyController*, bool*, soModuleAccesser*);
    static void updateEnergySub3(ftKineticEnergyMotion*, bool*, soModuleAccesser*);
    static void updateEnergySub4(ftKineticEnergyController*, bool*, soModuleAccesser*);
    static void updateEnergySub5(ftKineticEnergyMotion*, bool*, soModuleAccesser*);

    // MATCH-ONLY: updateMode retains the native dead result slots.
    template <typename Energy>
    static void updateEnergy(Energy* energy, soModuleAccesser* moduleAccesser) {
        if (moduleAccesser->getKineticModule().getKineticType() <= 0x63) {
            if (energy->isEnable() != true) {
                return;
            }
            if (energy->isSuspend()) {
                return;
            }
            energy->updateEnergy(moduleAccesser);
            return;
        }
        switch (moduleAccesser->getKineticModule().getKineticType()) {
        case 0x64: {
            updateMode<0x64>(energy, moduleAccesser);
            break;
        }
        case 0x65: {
            updateMode<0x65>(energy, moduleAccesser);
            break;
        }
        case 0x66: {
            updateMode<0x66>(energy, moduleAccesser);
            break;
        }
        case 0x67: {
            updateMode<0x67>(energy, moduleAccesser);
            break;
        }
        case 0x68: {
            updateMode<0x68>(energy, moduleAccesser);
            break;
        }
        case 0x69: {
            updateMode<0x69>(energy, moduleAccesser);
            break;
        }
        case 0x6a: {
            updateMode<0x6a>(energy, moduleAccesser);
            break;
        }
        case 0x6b: {
            updateMode<0x6b>(energy, moduleAccesser);
            break;
        }
        }
    }
};

template <int Mode, typename Energy>
struct ftMetaknightEnergyModeUpdate {
    static void update(Energy* energy, const soIntToType<Mode>&, soModuleAccesser* moduleAccesser) {
        energy->updateEnergy(moduleAccesser);
    }
};

#define FT_METAKNIGHT_KINETIC_SPECIAL(E, Mode, Fn)                                       \
    template <>                                                                          \
    struct ftMetaknightEnergyModeUpdate<Mode, E> {                                       \
        static void update(E* energy, const soIntToType<Mode>&, soModuleAccesser* acc) { \
            bool handled = false;                                                        \
            ftMetaknightKineticTransactor::Fn(energy, &handled, acc);                    \
        }                                                                                \
    }
FT_METAKNIGHT_KINETIC_SPECIAL(ftKineticEnergyGravity, 0x65, updateEnergySub);
FT_METAKNIGHT_KINETIC_SPECIAL(ftKineticEnergyController, 0x64, updateEnergySub1);
FT_METAKNIGHT_KINETIC_SPECIAL(ftKineticEnergyController, 0x65, updateEnergySub2);
FT_METAKNIGHT_KINETIC_SPECIAL(ftKineticEnergyMotion, 0x68, updateEnergySub3);
FT_METAKNIGHT_KINETIC_SPECIAL(ftKineticEnergyController, 0x6a, updateEnergySub4);

template <> struct ftMetaknightEnergyModeUpdate<0x6b, ftKineticEnergyMotion> {
    static void update(ftKineticEnergyMotion* energy, const soIntToType<0x6b>& tag, soModuleAccesser* acc) {
        ftMetaknightKineticTransactor::updateEnergySub5(energy, (bool*)&tag, acc);
    }
};
