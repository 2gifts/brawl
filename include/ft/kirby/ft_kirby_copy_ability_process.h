#pragma once

#include <types.h>

class soModuleAccesser;
class soCollisionLog;
class soCollisionAttackModule;
class soDamage;
struct soStatusData;

// The default hooks are inline: their only copies are the weak ones in ft_mario_transactor.cpp (the first unit that
// needs them), in native order.
// Primary base of the Yoshi and Wario transactors, verified by their RTTI and the
// default functions in its vtable. Only the hooks used here are reconstructed;
// HYPOTHESIS: argument types on the remaining unk slots retain the old interface
// view until their callers are audited. Do not call those slots through this view.
class ftKirbyCopyAbilityProcess {
public:
    virtual ~ftKirbyCopyAbilityProcess() { }
    virtual void init(soModuleAccesser* moduleAccesser) { }
    virtual void exit(soModuleAccesser* moduleAccesser) { }
    virtual void processUpdate(soModuleAccesser* moduleAccesser) { }
    virtual void processCollision(soModuleAccesser* moduleAccesser) { } // slot 4, named from Sonic's override
    virtual void processFixPosition(soModuleAccesser* moduleAccesser) { }
    virtual void notifyEventChangeSituation(int kind, int prevKind, soModuleAccesser* moduleAccesser) { } // slot 6, named from Peach's override
    virtual void notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser) { } // slot 7, named from Sonic's override
    virtual void notifyEventCollisionShield(soCollisionAttackModule* attackModule, float power, soCollisionLog* collisionLog, int groupIndex, float posX, float posY, soModuleAccesser* moduleAccesser) { } // slot 8
    virtual bool notifyEventCollisionShieldCheck(soModuleAccesser* moduleAccesser) { return false; } // slot 9
    virtual void notifyEventCollisionSearch(soCollisionLog* log, soModuleAccesser* moduleAccesser) { }
    virtual bool notifyEventCollisionSearchCheck(soModuleAccesser* moduleAccesser) { return false; } // slot 11, named from the map
    virtual bool activeArticle(class soArticle* article, soModuleAccesser* moduleAccesser) { return false; }
    virtual bool shootArticle(class soArticle* article, soModuleAccesser* moduleAccesser) { return false; }
    // Slots 14-17 are named and typed from ftKirbyCopyAbilityModule's forwarders (they pass these arguments through).
    // Slot 14: the third argument is the ejecting article's module accesser (Snake's override reads its posture through it).
    virtual void notifyArticleEventEject(int articleId, int event, soModuleAccesser* articleAcc, soModuleAccesser* moduleAccesser) { }
    virtual void notifyEventCollisionAttackFighter(float power, soCollisionLog* log, soModuleAccesser* moduleAccesser) { } // slot 15
    virtual bool notifyEventCollisionAttackCheck(u32 flags, soModuleAccesser* moduleAccesser) { return false; } // slot 16
    virtual void notifyEventOnDamage(soDamage* damage, bool reaction, soModuleAccesser* moduleAccesser) { } // slot 17
};
