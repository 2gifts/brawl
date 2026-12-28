#pragma once

#include <wn/wn_damage_transactor_actor.h>


class wnDededeFollowerDamageTransactorImpl : public wnDamageTransactorActor {
public:
    // BYTES: the module initializer calls the constructor out of line.
    wnDededeFollowerDamageTransactorImpl() __attribute__((never_inline)) { }
    virtual ~wnDededeFollowerDamageTransactorImpl() __attribute__((never_inline)) { }
    // HYPOTHESIS: the native return register is pointer-sized; its pointed-to parameter type is unresolved.
    virtual int getDamageValueParam(soModuleAccesser*);
    virtual bool onDamageChangeStatusRequest(int, soModuleAccesser*, soDamageLog*);
    virtual int getDamageStatusKind(soModuleAccesser*);
    virtual bool isUseTurnDamage(soModuleAccesser*);
    virtual bool isUseTurn(soModuleAccesser*);
    virtual bool isApplyTurnDamage(soModuleAccesser*);
    virtual int getDamageHeight(soModuleAccesser*, u8);
    virtual float getHitStopMul(soModuleAccesser*);
    virtual bool isSlip(soModuleAccesser*, float);
    virtual bool isSleepStatus(soModuleAccesser*);
    virtual bool isParalyzeDamage(soModuleAccesser*);
    virtual void addSleepTime(soModuleAccesser*, const soDamage*, soDamageLog*);
    virtual void onFlowerDamage(soModuleAccesser*, const soDamage*);
    virtual void onParalyzeDamage(soModuleAccesser*, const soDamage*, soDamageLog*);
    virtual void setFlagDownDamage3(soModuleAccesser*, bool);
    virtual bool isCheckGroundDamage(soModuleAccesser*);
    virtual void onGroundDamageAfter(soModuleAccesser*);
    virtual bool onCompositionDamageSpeed(soModuleAccesser*, const soDamage*, Vec2f*, int);
    // The follower's own slot ahead of the damage-stop callback (name from the link map).
    // HYPOTHESIS: the parameter list; the body only returns false.
    virtual bool onHealDamage(soModuleAccesser*) { return false; }
    virtual float getReactionSub(soModuleAccesser*) { return 0.0f; }
    virtual float getReactionMul(soModuleAccesser*) { return 1.0f; }
    virtual float getDamageMul(soModuleAccesser*) { return 1.0f; }
    virtual void onLeaveDamageStop(soModuleAccesser*);
};
static_assert(sizeof(wnDededeFollowerDamageTransactorImpl) == 4, "Follower damage transactor size");

extern wnDededeFollowerDamageTransactorImpl g_wnDededeFollowerDamageTransactorImpl;
