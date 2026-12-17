#pragma once

#include <types.h>

class soCollisionLog;
class soCollisionAttackModule;
class soDamage;
struct soStatusData;
class soModuleAccesser;

// HYPOTHESIS: common interface of the per-fighter "Transactor" singletons (ftRobotTransactor, ftIkeTransactor, ...).
// The default bodies live in sora_melee; the fighters only override the hooks they need. Slots whose purpose is not
// known yet are named after their vtable index.
class ftTransactor {
public:
    virtual ~ftTransactor() { }
    virtual void init(soModuleAccesser* moduleAccesser);
    virtual void exit(soModuleAccesser* moduleAccesser);
    virtual void processUpdate(soModuleAccesser* moduleAccesser);
    virtual void processCollision(soModuleAccesser* moduleAccesser);
    virtual void processFixPosition(soModuleAccesser* moduleAccesser);
    virtual void notifyEventChangeSituation(int situationKind, int prevSituationKind, soModuleAccesser* moduleAccesser);
    virtual void notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser);
#ifdef FT_KIRBY_COPY_SHIELD_ARGS
    // BYTES: the copy ability module forwards the shield hit (power and positions included) through this slot.
    virtual void unk8(soCollisionAttackModule* attackModule, float power, soCollisionLog* collisionLog, int groupIndex, float posX, float posY, soModuleAccesser* moduleAccesser);
#else
    virtual void unk8(soModuleAccesser* moduleAccesser);
#endif
    virtual bool unk9(soModuleAccesser* moduleAccesser);
    virtual void notifyEventCollisionSearch(soCollisionLog* log, soModuleAccesser* moduleAccesser);
    virtual bool notifyEventCollisionSearchCheck(soModuleAccesser* moduleAccesser);
    virtual bool activeArticle(class soArticle* article, soModuleAccesser* moduleAccesser);
    virtual bool shootArticle(class soArticle* article, soModuleAccesser* moduleAccesser);
#ifdef FT_KIRBY_COPY_EJECT_ARGS
    // BYTES: article eject forwards the two ints and the article pointer, then the owner's module accesser.
    virtual void unk14(int articleId, int event, int* article, soModuleAccesser* moduleAccesser);
#else
    virtual void unk14(soModuleAccesser* moduleAccesser);
#endif
#ifdef FT_KIRBY_COPY_ATTACK_POWER
    // BYTES: the hit power arrives in f1 and is forwarded with the log.
    virtual void notifyEventCollisionAttackFighter(float power, soCollisionLog* log, soModuleAccesser* moduleAccesser);
#else
    virtual void notifyEventCollisionAttackFighter(soCollisionLog* log, soModuleAccesser* moduleAccesser);
#endif
    virtual bool notifyEventCollisionAttackCheck(u32 flags, soModuleAccesser* moduleAccesser);
    virtual void notifyEventOnDamage(soDamage* damage, bool isDamage, soModuleAccesser* moduleAccesser);
};
