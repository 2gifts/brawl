#define MT_VEC2F_MEMBER_COPY // MATCH-ONLY: see mt_vector.h.
#include <so/damage/so_damage_transactor_actor.h>
#include <so/damage/so_damage_util_actor.h>
#include <so/damage/so_damage_module_impl.h>
#include <so/so_value_accesser.h>
#include <so/so_module_accesser.h>
#include <it/item.h>
#include <it/kinetic/it_kinetic_module_impl.h>
#include <so/so_module_hyp.h>
#include <types.h>

// The damage transactor shared by the items: the turn and speed damage questions go to the item itself.
class itDamageTransactorImpl : public soDamageTransactorActor {
public:
    virtual ~itDamageTransactorImpl();
    virtual bool onDamageChangeStatusRequest(int statusKind, soModuleAccesser* moduleAccesser, soDamageLog* damageLog);
    virtual int getDamageStatusKind(soModuleAccesser* moduleAccesser);
    virtual int getDamageValueParam(soModuleAccesser* moduleAccesser);
    virtual int getDamageHeight(soModuleAccesser* moduleAccesser, u8 damageIndex);
    virtual bool isUseTurnDamage(soModuleAccesser* moduleAccesser);
    virtual bool isUseTurn(soModuleAccesser* moduleAccesser);
    virtual bool isApplyTurnDamage(soModuleAccesser* moduleAccesser);
    virtual bool isSpeedDamage(soModuleAccesser* moduleAccesser);
    virtual void setupDamageStatusNoReaction(soModuleAccesser* moduleAccesser, const soDamage* damage, soDamageLog* damageLog);
    void damageItem(int statusKind, soModuleAccesser* moduleAccesser, soDamageLog* damageLog, bool notifyItem);
};

static inline BaseItem& getItem(soModuleAccesser* moduleAccesser) {
    return dynamic_cast<BaseItem&>(moduleAccesser->getStageObject());
}

bool itDamageTransactorImpl::onDamageChangeStatusRequest(int statusKind, soModuleAccesser* moduleAccesser, soDamageLog* damageLog) {
    int kind = moduleAccesser->getWorkManageModule().getInt(0x10000016);
    switch (kind) {
    case 2: {
        Vec3f speed(damageLog->m_speed.m_x, damageLog->m_speed.m_y, 0.0f);
        itKineticModuleImpl& kinetic = dynamic_cast<itKineticModuleImpl&>(moduleAccesser->getKineticModule());
        kinetic.clearSpeedAll();
        kinetic.addSpeedDamage(&speed, moduleAccesser);
        break;
    }
    case 3: {
        Vec3f speed;
        speed.m_x = damageLog->m_speed.m_x;
        speed.m_y = 0.0f;
        speed.m_z = 0.0f;
        itKineticModuleImpl& kinetic = dynamic_cast<itKineticModuleImpl&>(moduleAccesser->getKineticModule());
        kinetic.clearSpeedAll();
        kinetic.addSpeedDamage(&speed, moduleAccesser);
        break;
    }
    }
    damageItem(statusKind, moduleAccesser, damageLog, true);
    if (kind != 0 && static_cast<int>(damageLog->m_hitStopFrame) <= 0) {
        Vec2f normal(0.0f, 1.0f);
        getShakeModule(moduleAccesser).req(0, static_cast<int>(soValueAccesser::getConstantFloat(moduleAccesser, 0x7E6, 0)), false, &normal);
    }
    return true;
}

// The hit takes the damage off the item's hit points (work float 0x11000006, if it has any; flag 0x22000002 when they
// run out) and raises the damage flags.
void itDamageTransactorImpl::damageItem(int statusKind, soModuleAccesser* moduleAccesser, soDamageLog* damageLog, bool notifyItem) {
    BaseItem* item = &dynamic_cast<BaseItem&>(moduleAccesser->getStageObject());
    soWorkManageModule& work = moduleAccesser->getWorkManageModule();
    if (item->onPreDamageCheck(statusKind, damageLog)) {
        work.onFlag(0x22000001);
        work.onFlag(0x12000004);
        float hitPoint = work.getFloat(0x11000006);
        if (hitPoint > 0.0f) {
            hitPoint -= damageLog->m_damageAdd;
            if (hitPoint <= 0.001f) {
                work.onFlag(0x22000002);
                hitPoint = 0.0f;
            }
            work.setFloat(hitPoint, 0x11000006);
        }
        item->requestAnimEvent(0);
        if (notifyItem) {
            item->onDamage(statusKind, damageLog);
        }
    }
}

int itDamageTransactorImpl::getDamageStatusKind(soModuleAccesser* moduleAccesser) {
    return 0;
}

int itDamageTransactorImpl::getDamageValueParam(soModuleAccesser* moduleAccesser) {
    return 0;
}

int itDamageTransactorImpl::getDamageHeight(soModuleAccesser* moduleAccesser, u8 damageIndex) {
    return moduleAccesser->getCollisionHitModule().getPartHeight(damageIndex, 0);
}

bool itDamageTransactorImpl::isUseTurnDamage(soModuleAccesser* moduleAccesser) {
    return getItem(moduleAccesser).isUseTurnDamage();
}

bool itDamageTransactorImpl::isUseTurn(soModuleAccesser* moduleAccesser) {
    return getItem(moduleAccesser).isUseTurnDamage();
}

bool itDamageTransactorImpl::isApplyTurnDamage(soModuleAccesser* moduleAccesser) {
    return true;
}

bool itDamageTransactorImpl::isSpeedDamage(soModuleAccesser* moduleAccesser) {
    return getItem(moduleAccesser).isUseSpeedDamage();
}


// An item hit without reaction: the effect level, the stop frames, then a fake status log of its own kind (flat
// ground normal, no direction) goes to damageItem without telling the item.
void itDamageTransactorImpl::setupDamageStatusNoReaction(soModuleAccesser* moduleAccesser, const soDamage* damage, soDamageLog* damageLog) {
    float lr;
    float frame = damage->m_reaction * soValueAccesser::getConstantFloat(moduleAccesser, 2002, 0);
    int level = soDamageUtilActor::getDamageLevel(moduleAccesser, frame);
    moduleAccesser->getDamageModule().getEffector()->reqUniqEffect(moduleAccesser, level, const_cast<soCollisionAttackData*>(&damage->m_attackData));
    int hitStopFrame = soDamageUtilActor::calcHitStopFrame(moduleAccesser, damage->m_powerMax, 1.0f, damage->m_reaction, const_cast<soCollisionAttackData*>(&damage->m_attackData), 0);
    if (hitStopFrame > 0) {
        moduleAccesser->getStopModule().setHitStopFrame(hitStopFrame, true);
    }
    if (moduleAccesser->getSituationModule().getKind() == 0) {
        moduleAccesser->getDamageModule().clearAttackerInfo();
    }
    lr = damage->m_lr;
    Vec2f speed;
    Vec2f groundNormalCopy;
    Vec2f groundNormal;
    groundNormal.m_x = 0.0f;
    groundNormal.m_y = 1.0f;
    Vec2f::copy(groundNormalCopy, groundNormal);
    speed.m_x = 0.0f;
    speed.m_y = 0.0f;
    int height = getDamageHeight(moduleAccesser, damage->m_collisionLog.m_damageIndex);
    damageLog->m_reaction = damage->m_reaction;
    damageLog->m_level = soDamage::Level_FlyRoll;
    damageLog->m_height = height;
    damageLog->m_speed.m_x = speed.m_x;
    damageLog->m_speed.m_y = speed.m_y;
    damageLog->m_angle = 0.0f;
    damageLog->m_lr = lr;
    damageLog->m_frame = frame;
    damageLog->m_hitStopFrame = hitStopFrame;
    damageLog->m_groundTouchNormal = groundNormalCopy;
    damageLog->m_isSituationGround = false;
    damageLog->m_damageAdd = damage->m_damageAdd;
    damageLog->m_attackerTaskId = damage->m_collisionLog.m_taskId;
    damageLog->m_attackerTeamOwnerId = damage->m_attackerTeamOwnerId;
    damageLog->m_attackerTaskCategory = damage->m_collisionLog.m_taskCategory;
    damageLog->m_attackerTeamNo = damage->m_collisionLog.m_teamNo;
    damageLog->m_attribute = (soCollisionAttackData::Attribute)damage->m_attackData.m_attribute;
    damageLog->m_hitStopDelay = damage->m_attackData.m_hitStopDelay;
    damageLog->m_isDamageAir = false;
    damageLog->m_unk26 = false;
    damageLog->m_isCollisionAbsolute = damage->m_collisionLog.m_isAbsolute;
    damageLog->m_isMeteor = false;
    damageLog->m_isAttackDirect = damage->m_attackData.m_isDirect;
    damageLog->m_isVector365 = damage->m_attackData.m_vector == 365;
    damageItem(getDamageStatusKind(moduleAccesser), moduleAccesser, damageLog, false);
}

itDamageTransactorImpl::~itDamageTransactorImpl() { }

itDamageTransactorImpl g_itDamageTransactorImpl;
