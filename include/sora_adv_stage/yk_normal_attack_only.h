#pragma once

#include <yk/yk_normal.h>

// HYPOTHESIS: the hit object of the attacking grounds has an attack module and a damage module but no hit module; the
// original names it ykNormal (RSBE01.lst: ykNormal<soCollisionAttackModuleBuildConfig<...>, soCollisionHitModuleBuildConfigNull>).
// Same definition as the one gr_adventure_move_attack_ground.cpp keeps locally.
struct soCollisionHitModuleBuildConfigNull { }; // HYPOTHESIS: source spelling of the null configuration.

template <class TAttackConfig>
class ykNormal<TAttackConfig, soCollisionHitModuleBuildConfigNull> : public Yakumono {
    struct DamageBuilder {
        u32 unk0; // HYPOTHESIS: unused word before the damage module
        ykDamageModuleImpl m_damageModule;

        DamageBuilder(soModuleAccesser* moduleAccesser, void* unk, soEventObserverRegistrationDesc* registrationDesc)
            : m_damageModule(moduleAccesser, getNullDamages(), unk, getNullTransactor(), registrationDesc) { }

        static soArrayNull<soDamage>* getNullDamages() {
            static soArrayNull<soDamage> sNull;
            return &sNull;
        }
        static soDamageTransactor* getNullTransactor() {
            static soDamageTransactorNull sNull;
            return &sNull;
        }
    };

    TAttackConfig m_attackConfig;
    u32 unk51C; // HYPOTHESIS: unused word before the damage builder
    DamageBuilder m_damageBuilder;

public:
    ykNormal(ykInitInfo* info)
        : Yakumono(info, "ykNormal", &m_attackConfig.m_attackModule, lbl_27_bss_398, &m_damageBuilder.m_damageModule,
                   lbl_27_bss_598, lbl_27_bss_444),
          m_attackConfig(&moduleAccesser, ykGetTaskId(this), (gfTask::Category)(u8)m_taskCategory,
                         ykGetObserverRegistrationDesc()),
          m_damageBuilder(&moduleAccesser, lbl_27_bss_5FF4, ykGetObserverRegistrationDesc()) {
        postInitialize();
        activate(info->m_pos, -1.0f, 0.0f);
    }
    virtual ~ykNormal() { }
};
