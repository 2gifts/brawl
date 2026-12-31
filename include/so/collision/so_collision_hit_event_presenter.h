#pragma once

#include <StaticAssert.h>
#include <types.h>
#include <so/event/so_event_presenter.h>
#include <so/collision/so_collision_log.h>
#include <so/collision/so_collision_attack_part.h>

class soModuleAccesser;
class soCollisionAttackModule;

class soCollisionHitEventObserver : public soEventObserver<soCollisionHitEventObserver> {
public:
    soCollisionHitEventObserver(short unitID) : soEventObserver<soCollisionHitEventObserver>(unitID) {};
    // (manageId, p2) constructor added by agent/damage
    soCollisionHitEventObserver(short manageId, s8 p2) : soEventObserver<soCollisionHitEventObserver>(0x0) { initialize(manageId, p2); }

#if defined(FT_MODULE_BUILDER) || defined(SO_EVENT_OBSERVER_ALL_INLINE)
    virtual void addObserver(short param1, s8 param2) { addObserverSub(param1, this, param2); } // BYTES: the owning unit's weak copy; the #else units call the sora_melee instance
#else
    virtual void addObserver(short param1, s8 param2);
#endif
#if defined(FT_MODULE_BUILDER) || defined(SO_EVENT_OBSERVER_ALL_INLINE)
    virtual void notifyEventCollisionHit(float power, soCollisionAttackData*, u32 index, int, soModuleAccesser* moduleAccesser, const soCollisionLog*) { }
#else
    virtual void notifyEventCollisionHit(float power, soCollisionAttackData*, u32 index, int, soModuleAccesser* moduleAccesser, const soCollisionLog*);
#endif
    // The floats come after the group index: the overrides' prologues save r4, r5, r6, f1, f2, r7, r8 in that order.
    virtual void notifyEventCollisionHit2nd(soCollisionAttackModule*, const soCollisionLog*, u32 groupIndex, float posX, float collisionLr, soModuleAccesser* moduleAccesser, bool) { }
#if defined(WN_WEAPON_BUILDER) || defined(SO_EVENT_OBSERVER_ALL_INLINE) // inline in the article RELs (weak copies)
    virtual void notifyEventChangeCollisionHit(int index, soModuleAccesser* moduleAccesser) { }
#else
    virtual void notifyEventChangeCollisionHit(int index, soModuleAccesser* moduleAccesser);
#endif
};
static_assert(sizeof(soCollisionHitEventObserver) == 12, "Class is wrong size!");
