#pragma once

#include <StaticAssert.h>
#include <so/collision/so_collision_attack_part.h>
#include <so/damage/so_damage.h>
#include <so/damage/so_damage_attacker_info.h>
#include <so/damage/so_damage_no_reaction_module.h>
#include <so/so_array.h>
#include <so/event/so_event_presenter.h>
#include <so/status/so_status_event_presenter.h>
#include <so/collision/so_collision_hit_event_presenter.h>
#include <so/anim/so_anim_cmd_event_presenter.h>
#include <so/so_null.h>
#include <types.h>

class StageObject;
class soModuleAccesser;
// The type information of the sora_enemy damage unit (emitted in reverse class definition order) shows the original
// definition order: soDamageModule, then soDamageTransactor, soDamageTransactorNull and soDamageEffector, then
// soDamageModuleImpl; soDamageEventObserver is complete only after the enemy modules, so its presenter is not
// included here (a unit that needs it includes so/damage/so_damage_event_presenter.h).
class soDamageEventObserver;
class soDamageEffector;
class soDamageTransactor;

// SO_DAMAGE_MODULE_PRIVATE_NULL_BASE (opt-in): the original type information of soDamageModule lists only soNullable
// (the sora_enemy damage unit's copy); a private soNull keeps the layout and leaves it out of the base list, as for the
// effector (SO_DAMAGE_EFFECTOR_PRIVATE_NULL_BASE).
#ifdef SO_DAMAGE_MODULE_PRIVATE_NULL_BASE
class soDamageModule : private soNull, public soNullable {
#else
class soDamageModule : SO_NULL_BASE_ACCESS soNull, public soNullable {
#endif
public:
#if defined(SO_NULL_UNIT) || defined(YK_DAMAGE_NULL_TRANSACTOR_MODULE)
    soDamageModule(bool isNull = false) : soNullable(isNull) { }
#endif
    virtual ~soDamageModule() { }
    virtual void activate(float damage) = 0;
    virtual void deactivate() = 0;
    virtual void sleep(bool) = 0;
    virtual void update() = 0;
    virtual void initDamage(float damage) = 0;
    virtual void initInfo() = 0;
    virtual void setInfo() = 0;
    virtual void storeDamage(soDamage* damage, float addedDamage) = 0;
    virtual bool check(bool) = 0;
    virtual float getDamageLr(float posX, float lr, soCollisionAttackModule* attackModule, const soCollisionAttackData* attackData, int index, bool isAbsolute) = 0;
    virtual bool setForceDamage(const StageObject* stageObject, const Vec3f* pos, u32 collisionIndex, u32 damageIndex, bool getAbsolute, bool initInfo) = 0;
    virtual bool setForceDamage(StageObject* stageObject, int nodeId, u32 collisionIndex, u32 damageIndex, bool getAbsolute, bool initInfo) = 0;
    virtual bool setForceDamage(StageObject* stageObject, const char* nodeName, u32 collisionIndex, u32 damageIndex, bool getAbsolute, bool initInfo) = 0;
    virtual void addDamage(float damage, u32 damageIndex) = 0;
    virtual float getDamage(u32 damageIndex) = 0;
    virtual float getReaction(u32 damageIndex) = 0;
    virtual float getPowerMax(u32 damageIndex) = 0;
    virtual bool checkNoReaction(const void*) = 0;
    virtual void setNoReactionModeStatus(int mode, float, float) = 0;
    virtual void setNoReactionMode2nd(float, float, int mode) = 0;
    virtual void resetNoReactionModeStatus() = 0;
    virtual void setNoReactionMode(int mode) = 0;
    virtual void resetNoReactionMode() = 0;
    virtual void setNoReactionModeAlways(bool) = 0;
    virtual void setNoReactionModePerfect(bool) = 0;
    virtual bool isNoReactionModePerfect() = 0;
    virtual void toTurnDamage() = 0;
    virtual void leaveTurnDamage() = 0;
    virtual soDamageLog* getDamageLog() = 0;
    virtual void clearDamageLog() = 0;
    virtual void getAttackerInfo(soDamageAttackerInfo* attackerInfo) = 0;
    virtual soDamageAttackerInfo* getAttackerInfo() = 0;
#ifdef FT_FIGHTER_FIELDS
    virtual void restoreAttackerInfo(const soDamageAttackerInfo* attackerInfo) = 0; // HYPOTHESIS: const, see Fighter::changeSucceedCore
#else
    virtual void restoreAttackerInfo(soDamageAttackerInfo* attackerInfo) = 0;
#endif
    virtual void clearAttackerInfo() = 0;
    virtual soDamageEffector* getEffector() = 0;
    virtual soDamageTransactor* getTransactor() = 0;
    virtual bool isReaction() = 0;
    virtual bool isCatchCut() = 0;
    virtual float getCaptureDamage() = 0;
    virtual bool isCaptureCut() = 0;
    virtual bool isCaptureCut(void*) = 0;
    virtual void setDamageMul(float damageMul) = 0;
    virtual void setReactionMul(float reactionMul) = 0;
    virtual void setReactionMul2nd(float reactionMul2nd) = 0;
    virtual void setDamageLock(bool) = 0;
    virtual bool isDamageLock() = 0;
    virtual void heal(float healAmount, u32 damageIndex) = 0;
    virtual void updateAttackerInfo() = 0;
};
static_assert(sizeof(soDamageModule) == 12, "Class is wrong size!");

#include <so/damage/so_damage_transactor_actor.h>
#ifndef SO_NULL_UNIT // so_null.cpp includes it in its own order
#include <so/damage/so_damage_transactor_null.h>
#endif
#include <so/damage/so_damage_effector_impl.h>

class soDamageModuleImpl : public soDamageModule, public soCollisionHitEventObserver, public soStatusEventObserver, public soEventPresenter<soDamageEventObserver>, public soAnimCmdEventObserver {

public:
    soModuleAccesser* m_moduleAccesser;
    soArray<soDamage>* m_damageArray;
    soDamageNoReactionModule m_noReactionModule;
    soDamageAttackerInfo m_attackerInfo;
    soDamageEffector* m_effector;
    soDamageTransactor* m_transactor;
    float m_damageMul;
    float m_reactionMul;
    float m_reactionMul2nd;
    char _160[8];
    bool m_isDamageLock;
    u8 m_sleep;
    char _pad[2];

    // NOTE: shadows the BrawlHeaders copy to declare the constructor (agent/damage)
    soDamageModuleImpl(soModuleAccesser* moduleAccesser, soArray<soDamage>* damageArray, soDamageEffector* effector, soDamageTransactor* transactor, soEventObserverRegistrationDesc* registrationDesc);

    bool setGroundDamage(u32 touchKind, soCollisionAttackData* attackData);
    float calcReaction(soCollisionAttackData* attackData, float damageReaction, float power, float weightMul, float attackReactionMul, u32 damageIndex, int hitIndex);

    virtual ~soDamageModuleImpl();
    virtual void activate(float damage);
    virtual void deactivate();
    virtual void sleep(bool);
    virtual void update();
    virtual void initDamage(float damage);
    virtual void initInfo();
    virtual void setInfo();
    virtual void storeDamage(soDamage* damage, float addedDamage);
    virtual bool check(bool);
    virtual float getDamageLr(float posX, float lr, soCollisionAttackModule* attackModule, const soCollisionAttackData* attackData, int index, bool isAbsolute);
    virtual bool setForceDamage(const StageObject* stageObject, const Vec3f* pos, u32 collisionIndex, u32 damageIndex, bool getAbsolute, bool initInfo);
    virtual bool setForceDamage(StageObject* stageObject, int nodeId, u32 collisionIndex, u32 damageIndex, bool getAbsolute, bool initInfo);
    virtual bool setForceDamage(StageObject* stageObject, const char* nodeName, u32 collisionIndex, u32 damageIndex, bool getAbsolute, bool initInfo);
    virtual void addDamage(float damage, u32 damageIndex);
    virtual float getDamage(u32 damageIndex);
    virtual float getReaction(u32 damageIndex);
    virtual float getPowerMax(u32 damageIndex);
    virtual bool checkNoReaction(const void*);
    virtual void setNoReactionModeStatus(int mode, float, float);
    virtual void setNoReactionMode2nd(float, float, int mode);
    virtual void resetNoReactionModeStatus();
    virtual void setNoReactionMode(int mode);
    virtual void resetNoReactionMode();
    virtual void setNoReactionModeAlways(bool);
    virtual void setNoReactionModePerfect(bool);
    virtual bool isNoReactionModePerfect();
    virtual void toTurnDamage();
    virtual void leaveTurnDamage();
    virtual soDamageLog* getDamageLog();
    virtual void clearDamageLog();
    virtual void getAttackerInfo(soDamageAttackerInfo* attackerInfo);
    virtual soDamageAttackerInfo* getAttackerInfo();
    virtual void restoreAttackerInfo(soDamageAttackerInfo* attackerInfo);
    virtual void clearAttackerInfo();
    virtual soDamageEffector* getEffector();
    virtual soDamageTransactor* getTransactor();
    virtual bool isReaction();
    virtual bool isCatchCut();
    virtual float getCaptureDamage();
    virtual bool isCaptureCut();
    virtual bool isCaptureCut(void*);
    virtual void setDamageMul(float damageMul);
    virtual void setReactionMul(float reactionMul);
    virtual void setReactionMul2nd(float reactionMul2nd);
    virtual void setDamageLock(bool);
    virtual bool isDamageLock();
    virtual void heal(float healAmount, u32 damageIndex);
    virtual void updateAttackerInfo();

    // TODO: Check parameters
    virtual void reqDamageShake();
    virtual bool preProcessCheckDamage();
    virtual bool onDamage(u32 damageIndex);
    virtual bool isCheckGroundDamage();
    virtual bool onGroundDamage(u32 damageIndex);
    virtual float getReactionSub(soCollisionAttackData* attackData, u32 damageIndex, int hitIndex);
    virtual float getReactionMul(const soCollisionAttackData* attackData, u32 damageIndex, int hitIndex) const;
    virtual float getWeightReactionMul(soCollisionAttackData* attackData);
    virtual float getDamageMul();
    virtual void reqDamageEffect();

    virtual bool isObserv(char unk1);
    virtual bool notifyEventAnimCmd(acAnimCmd* acmd, soModuleAccesser* moduleAccesser, int unk3);
    virtual void notifyEventCollisionHit(float power, soCollisionAttackData*, u32 index, int, soModuleAccesser* moduleAccesser, const soCollisionLog*);
    virtual void notifyEventCollisionHit2nd(soCollisionAttackModule*, const soCollisionLog*, u32 groupIndex, float posX, float collisionLr, soModuleAccesser* moduleAccesser, bool);
    virtual void notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser);
};
static_assert(sizeof(soDamageModuleImpl) == 172, "Class is wrong size!");