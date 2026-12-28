#pragma once

// soDamageModuleActor (sora_melee so_damage_module_actor.o), the soDamageModuleImpl of fighters and articles that keeps
// its own damage log. From its constructor, its virtual table and the log accessors. Not for units that include
// ft/builder/ft_dol_types.h, which declares an opaque soDamageModuleActor.

#include <StaticAssert.h>
#include <so/damage/so_damage.h>
#include <so/damage/so_damage_module_impl.h>
#include <types.h>

class soDamageModuleActor : public soDamageModuleImpl {
public:
    // HYPOTHESIS: two (attack attribute, reaction multiplier) pairs; getReactionMul scales the reaction of hits with that
    // attribute. The constructor stores 0x18 (Attribute_Flinchless) into both attribute words.
    u32 m_reactionMulAttribute0;  // 0xAC
    float m_reactionMul0;         // 0xB0
    u32 m_reactionMulAttribute1;  // 0xB4
    float m_reactionMul1;         // 0xB8
    soDamageLog m_damageLog; // 0xBC

    soDamageModuleActor(soModuleAccesser* moduleAccesser, soArray<soDamage>* damageArray, void* effector, void* transactor, soEventObserverRegistrationDesc* registrationDesc);
    void toDamageFlyRollStatus(float angle, float speed);

    virtual ~soDamageModuleActor();
    virtual void activate(float damage);
    virtual soDamageLog* getDamageLog();
    virtual void clearDamageLog();
    virtual bool isCheckGroundDamage();
    virtual float getReactionMul(const soCollisionAttackData* attackData, u32 damageIndex, int hitIndex) const;
    // The overrides the virtual table holds besides those above (so_damage_module_actor.cpp defines them under their
    // linker names until they are written as members).
    virtual bool isCatchCut();
    virtual float getCaptureDamage();
    virtual bool isCaptureCut();
    virtual bool isCaptureCut(void*);
    virtual bool preProcessCheckDamage();
    virtual bool onDamage(u32 damageIndex);
    virtual bool onGroundDamage(u32 damageIndex);
    virtual float getReactionSub(soCollisionAttackData* attackData, u32 damageIndex, int hitIndex);
    virtual float getWeightReactionMul(soCollisionAttackData* attackData);
    virtual float getDamageMul();
};
static_assert(sizeof(soDamageModuleActor) == 0x104, "Class is wrong size!");
