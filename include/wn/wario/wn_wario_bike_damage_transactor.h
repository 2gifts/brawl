#pragma once

#include <ut/ut_uncopyable.h>
#include <so/damage/so_damage_transactor_actor.h>

// WN_WARIO_BIKE_DAMAGE_INLINE_TAIL (opt-in, defined by wn_wario_bike_damage_transactor.cpp): every override except the two
// that send link events is an inline member. MWCC emits the weak copies in reverse declaration order, after the two
// out-of-line functions and the soDamageTransactor inline copies, and the destructor (declared first) comes out last, as in
// the original unit. Other includers see plain declarations.
#ifdef WN_WARIO_BIKE_DAMAGE_INLINE_TAIL
#define WN_WARIO_BIKE_INLINE(body) { body }
#define WN_WARIO_BIKE_DAMAGE_INLINE_TAIL_ACTIVE
#define WN_WARIO_BIKE_UNCOPYABLE , public utUnCopyable
#else
#define WN_WARIO_BIKE_INLINE(body) ;
#define WN_WARIO_BIKE_UNCOPYABLE
#endif

// HYPOTHESIS: the original RTTI lists utUnCopyable among the bases (empty base, no size change).
class wnWarioBikeDamageTransactorImpl : public soDamageTransactorActor WN_WARIO_BIKE_UNCOPYABLE {
public:
    virtual ~wnWarioBikeDamageTransactorImpl() WN_WARIO_BIKE_INLINE()

    virtual int getDamageValueParam(soModuleAccesser* moduleAccesser) WN_WARIO_BIKE_INLINE(return 0;)
    virtual bool onDamageChangeStatusRequest(int statusKind, soModuleAccesser* moduleAccesser, soDamageLog* damageLog) WN_WARIO_BIKE_INLINE(return true;)
    virtual int getDamageStatusKind(soModuleAccesser* moduleAccesser) WN_WARIO_BIKE_INLINE(return 0;)
    virtual bool isUseTurnDamage(soModuleAccesser* moduleAccesser) WN_WARIO_BIKE_INLINE(return true;)
    virtual bool isUseTurn(soModuleAccesser* moduleAccesser) WN_WARIO_BIKE_INLINE(return true;)
    virtual bool isApplyTurnDamage(soModuleAccesser* moduleAccesser) WN_WARIO_BIKE_INLINE(return true;)
    virtual int getDamageHeight(soModuleAccesser* moduleAccesser, u8 damageIndex) WN_WARIO_BIKE_INLINE(return 0;)
    virtual float getHitStopMul(soModuleAccesser* moduleAccesser) WN_WARIO_BIKE_INLINE(return 1.0f;)
    virtual bool isSlip(soModuleAccesser* moduleAccesser, float slipChance) WN_WARIO_BIKE_INLINE(return false;)
    virtual bool isSleepStatus(soModuleAccesser* moduleAccesser) WN_WARIO_BIKE_INLINE(return false;)
    virtual bool isParalyzeDamage(soModuleAccesser* moduleAccesser) WN_WARIO_BIKE_INLINE(return false;)
    virtual void addSleepTime(soModuleAccesser* moduleAccesser, const soDamage* damage, soDamageLog* damageLog) WN_WARIO_BIKE_INLINE()
    virtual void onFlowerDamage(soModuleAccesser* moduleAccesser, const soDamage* damage) WN_WARIO_BIKE_INLINE()
    virtual void onParalyzeDamage(soModuleAccesser* moduleAccesser, const soDamage* damage, soDamageLog* damageLog) WN_WARIO_BIKE_INLINE()
    virtual void setFlagDownDamage3(soModuleAccesser* moduleAccesser, bool flag) WN_WARIO_BIKE_INLINE()
    virtual bool isCheckGroundDamage(soModuleAccesser* moduleAccesser) WN_WARIO_BIKE_INLINE(return false;)
    virtual void onGroundDamageAfter(soModuleAccesser* moduleAccesser) WN_WARIO_BIKE_INLINE()
    virtual bool onCompositionDamageSpeed(soModuleAccesser* moduleAccesser, const soDamage* damage, Vec2f* speed, int level) WN_WARIO_BIKE_INLINE(return false;)
    virtual void setupDamageStatusNormal(soModuleAccesser* moduleAccesser, const soDamage* damage, soDamageLog* damageLog, int unk) WN_WARIO_BIKE_INLINE()
    virtual void setupDamageStatusTurn(soModuleAccesser* moduleAccesser, const soDamage* damage, soDamageLog* damageLog);
    virtual void setupSpeedDamage(soModuleAccesser* moduleAccesser, const soDamage* damage, soDamageLog* damageLog) WN_WARIO_BIKE_INLINE()
    virtual void setupDamageStatusNoReaction(soModuleAccesser* moduleAccesser, const soDamage* damage, soDamageLog* damageLog);
    virtual void setupDamageFlyRollStatus(float angle, float speed, soModuleAccesser* moduleAccesser, soDamageLog* damageLog) WN_WARIO_BIKE_INLINE()
    virtual float getReactionSub(soModuleAccesser* moduleAccesser) WN_WARIO_BIKE_INLINE(return 0.0f;)
    virtual float getReactionMul(soModuleAccesser* moduleAccesser) WN_WARIO_BIKE_INLINE(return 1.0f;)
    virtual float getDamageMul(soModuleAccesser* moduleAccesser) WN_WARIO_BIKE_INLINE(return 1.0f;)
    virtual void checkCheer(float reaction, float angle, soModuleAccesser* moduleAccesser, soDamageLog* damageLog) WN_WARIO_BIKE_INLINE()
    virtual float getDamageForReaction(float damage, soModuleAccesser* moduleAccesser) WN_WARIO_BIKE_INLINE(return damage;)
    virtual bool isBindStatus(soModuleAccesser* moduleAccesser) WN_WARIO_BIKE_INLINE(return false;)
    virtual bool isBuryStatus(soModuleAccesser* moduleAccesser) WN_WARIO_BIKE_INLINE(return false;)
    virtual bool isSpeedDamage(soModuleAccesser* moduleAccesser) WN_WARIO_BIKE_INLINE(return true;)
    virtual bool checkNoReaction(soModuleAccesser* moduleAccesser, const soDamage* damage) WN_WARIO_BIKE_INLINE(return true;)
};
#undef WN_WARIO_BIKE_INLINE
#undef WN_WARIO_BIKE_UNCOPYABLE
static_assert(sizeof(wnWarioBikeDamageTransactorImpl) == 4, "Class is wrong size!");

// The article builder passes the instance that wn_wario_bike_damage_transactor.cpp defines.
extern wnWarioBikeDamageTransactorImpl s_warioBikeDamageTransactor;
template <typename T> class soSingletonHolder;
template <> class soSingletonHolder<wnWarioBikeDamageTransactorImpl> {
public:
    static wnWarioBikeDamageTransactorImpl* getInstance() { return &s_warioBikeDamageTransactor; }
};
