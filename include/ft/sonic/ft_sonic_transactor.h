#pragma once

#include <ft/kirby/ft_kirby_copy_ability_process.h>
#include <types.h>

class soArticle;
class soModuleAccesser;
class soCollisionLog;

// Sonic's per-fighter helper singleton (the code is in sora_melee; its vtable and RTTI name ftKirbyCopyAbilityProcess as
// the base): Kirby's copy ball article and its effect visibility, and the spin hooks.
class ftSonicTransactor : public ftKirbyCopyAbilityProcess {
public:
    ftSonicTransactor();
    virtual ~ftSonicTransactor();
    virtual void processCollision(soModuleAccesser* moduleAccesser);
    virtual void notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser);
    virtual void notifyEventCollisionSearch(soCollisionLog* collisionLog, soModuleAccesser* moduleAccesser);
    virtual bool activeArticle(soArticle* article, soModuleAccesser* acc);
    // Local declaration of the REL singleton-holder entry point.
    static ftSonicTransactor* getInstance();
};
