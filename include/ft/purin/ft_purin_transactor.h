#pragma once

#include <ft/kirby/ft_kirby_copy_ability_process.h>
#include <types.h>

class soModuleAccesser;

// Jigglypuff's per-fighter helper (the code is in sora_melee; its vtable and RTTI name ftKirbyCopyAbilityProcess as the
// base): the Rollout hit and damage reactions of the special N statuses (Kirby's copy included, through the copy-ability
// status ids). The three handlers override the base's slots 15-17, so the hit handler takes the power like the base's.
class ftPurinTransactor : public ftKirbyCopyAbilityProcess {
public:
    ftPurinTransactor();
    virtual ~ftPurinTransactor();
    virtual void notifyEventCollisionAttackFighter(float power, soCollisionLog* log, soModuleAccesser* moduleAccesser);
    virtual bool notifyEventCollisionAttackCheck(u32 flags, soModuleAccesser* moduleAccesser);
    virtual void notifyEventOnDamage(soDamage* damage, bool isDamage, soModuleAccesser* moduleAccesser);
};
static_assert(sizeof(ftPurinTransactor) == 4, "Transactor singleton layout is wrong!");
