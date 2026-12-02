#define WN_EVENT_UNIT_DTOR_INLINE
#define YK_YAKUMONO_PARTS
#define SO_GLOW_MODULE_ATTACK_API
#include <yk/yakumono.h>
#include <gr/gr_yakumono.h>
#include <so/damage/so_damage.h>
#include <so/damage/so_damage_attacker_info.h>
#include <so/situation/so_situation_module_impl.h>
#include <so/team/so_team_module_impl.h>
#include <so/so_heap_module.h>

// MATCH-ONLY: the inline virtuals are defined in reverse of their target order (MWCC emits deferred inlines backwards).
class ykHeapModuleImpl : public soHeapModule {
public:
    ykHeapModuleImpl() : soHeapModule(true) { }
    virtual ~ykHeapModuleImpl() { }
    virtual HeapType getInstanceHeap() const { return Heaps::StageInstance; }
    virtual HeapType getNWModelInstanceHeap() const { return Heaps::StageInstance; }
    virtual HeapType getNWMotionInstanceHeap() const { return Heaps::StageInstance; }
    virtual u32 getSlotNo() const { return 0; }
};
static ykHeapModuleImpl s_heapModule;

Yakumono::~Yakumono() { }

void Yakumono::postInitialize() {
    if (m_data->m_dataGroups != NULL) {
        for (u32 i = 0; i < m_data->m_dataGroupNum; i++) {
            if (m_data->m_dataGroups[i].m_hitDataSimpleSet != NULL) {
                moduleAccesser.getCollisionHitModule().add(m_data->m_dataGroups[i].m_hitDataSimpleSet, m_data->m_dataGroups[i].m_hitGroupIndex);
            } else if (m_data->m_dataGroups[i].m_hitDataSet != NULL) {
                moduleAccesser.getCollisionHitModule().add(m_data->m_dataGroups[i].m_hitDataSet, m_data->m_dataGroups[i].m_hitGroupIndex);
            }
        }
    }
    moduleAccesser.getSituationModule().setKind(SituationKind(2), false);
}

void Yakumono::activate(Vec3f* pos, float lr, float unk) {
    StageObject::activate(pos, lr, unk, false);
    m_collisionPower = 0.0f;
    SituationKind situationKind = moduleAccesser.getSituationModule().getKind();
    float scale = moduleAccesser.getPostureModule().getScale();
    for (u32 i = 1; i < m_data->m_dataGroupNum; i++) {
        moduleAccesser.getCollisionHitModule().activate(pos->m_x, scale, lr, (u32)situationKind, i);
    }
    int multiSituation = -1;
    if (situationKind == 0) {
        multiSituation = 2;
    } else if (situationKind == 2) {
        multiSituation = 0;
    }
    for (u32 i = 0; i < m_data->m_dataGroupNum; i++) {
        moduleAccesser.getCollisionHitModule().setMultiSituation((SituationKind)multiSituation, i);
    }
    m_glowModule.setGlowAttack(8);
}

// HYPOTHESIS: the disable notice is a plain gimmick event; the base keeps its constructor protected.
struct ykDisableEventArgs : soGimmickEventArgs {
    ykDisableEventArgs() : soGimmickEventArgs(Gimmick::Event_Disable, 0) { }
};

void Yakumono::deactivate() {
    ykDisableEventArgs args;
    presentEventGimmick(&args, -1);
    StageObject::deactivate(true);
}

void Yakumono::processFixPosition() {
    m_collisionPower = 0.0f;
}

void Yakumono::processPreCollision() {
    StageObject::processPreCollision();
    if (m_syncAttackPosX == true) {
        int partNum = moduleAccesser.getCollisionAttackModule().getPartSize();
        for (int i = 0; i < partNum; i++) {
            if (moduleAccesser.getCollisionAttackModule().isAttack(i, false) == true) {
                soCollisionAttackModule& attackModule = moduleAccesser.getCollisionAttackModule();
                attackModule.setPosX(i, getAttackPosX(i));
            }
        }
    }
    if (m_syncHitPosX == true) {
        int groupNum = moduleAccesser.getCollisionHitModule().getGroupNum();
        for (int i = 0; i < groupNum; i++) {
            soCollisionHitModule& hitModule = moduleAccesser.getCollisionHitModule();
            hitModule.setPosX(getHitPosX(i), i);
        }
    }
}

void Yakumono::renderDebug() { }

void Yakumono::updateNodeSRT() { }

float Yakumono::getAttackPosX(int index) {
    return moduleAccesser.getPostureModule().getPos().m_x;
}

float Yakumono::getHitPosX(int index) {
    return moduleAccesser.getPostureModule().getPos().m_x;
}

void Yakumono::onDamage(int index, soDamage* damage, soDamageAttackerInfo* attackerInfo) {
    if (!damage->m_attackData.m_noTransaction) {
        m_ground->onDamage(index, damage, attackerInfo);
    }
}

void Yakumono::clearAttackerInfo() {
    moduleAccesser.getDamageModule().clearAttackerInfo();
}

void Yakumono::setAttack(int index, int groupIndex, soCollisionAttackData* attackData) {
    moduleAccesser.getCollisionAttackModule().set(index, groupIndex, attackData);
}

void Yakumono::setAttackSize(int index, float size) {
    moduleAccesser.getCollisionAttackModule().setSize(index, size);
}

void Yakumono::setAttackTargetCategory(int index, soCollision::CategoryMask categoryMask) {
    moduleAccesser.getCollisionAttackModule().setTargetCategory(index, categoryMask);
}

void Yakumono::clearAttackAll() {
    moduleAccesser.getCollisionAttackModule().clearAll();
}

void Yakumono::clearAttack(int index) {
    moduleAccesser.getCollisionAttackModule().clear(index);
}

void Yakumono::setSleepAttackAll(bool sleep) {
    moduleAccesser.getCollisionAttackModule().sleep(sleep);
}

void Yakumono::setSleepHitAll(bool sleep) {
    moduleAccesser.getCollisionHitModule().sleep(sleep);
    moduleAccesser.getDamageModule().sleep(sleep);
}

void Yakumono::setHitStatus(u32 partIndex, int status, u32 groupIndex) {
    moduleAccesser.getCollisionHitModule().setStatus(partIndex, status, groupIndex);
}

void Yakumono::setGlobalOffset(u8 offset, u32 groupIndex) {
    moduleAccesser.getCollisionHitModule().setGlobalOffset(offset, groupIndex);
}

void Yakumono::setOffset(Vec3f* offsetPos, int index) {
    moduleAccesser.getCollisionAttackModule().setOffset(index, offsetPos);
}

void Yakumono::setCollisionHitOpponentCategory(int unk1, bool unk2) {
    for (int i = 0; i < m_data->m_dataGroupNum; i++) {
        moduleAccesser.getCollisionHitModule().setOpponentCategory(unk1, unk2, i);
    }
}

void Yakumono::setCollisionHitSelfCatagory(soCollision::Category category) {
    for (int i = 0; i < m_data->m_dataGroupNum; i++) {
        moduleAccesser.getCollisionHitModule().setSelfCategory(category, i);
    }
}

void Yakumono::setPos(Vec3f* pos) {
    moduleAccesser.getPostureModule().setPos(pos);
}

void Yakumono::setScale(float scale) {
    moduleAccesser.getPostureModule().setScale(scale);
}

void Yakumono::setLr(float lr) {
    moduleAccesser.getPostureModule().setLr(lr);
}

float Yakumono::getDamage() {
    return moduleAccesser.getDamageModule().getDamage(0);
}

void Yakumono::setTeamOwnerId(int teamOwnerId) {
    moduleAccesser.getTeamModule().setTeamOwnerId(teamOwnerId);
}

void Yakumono::setTeam(int teamId) {
    moduleAccesser.getTeamModule().setTeam(teamId, true);
}

int Yakumono::getTeam() {
    return moduleAccesser.getTeamModule().getTeam()->getNo();
}

void Yakumono::setAreaShape(int index, float* unk2, float* unk3) {
    moduleAccesser.getAreaModule().setAreaShape(index, (Vec2f*)unk2, (Vec2f*)unk3);
}

void Yakumono::setAreaSleep(u32 sleep) {
    if (sleep == 1) {
        moduleAccesser.getAreaModule().setWhole(0);
    } else {
        moduleAccesser.getAreaModule().setWhole(1);
    }
}

void Yakumono::setAreaEnable(u32 enable, int index, int unk) {
    if (enable == 1) {
        moduleAccesser.getAreaModule().enableArea(index, true, unk);
    } else {
        moduleAccesser.getAreaModule().enableArea(index, false, unk);
    }
}

int Yakumono::getAreaID(int index) {
    return moduleAccesser.getAreaModule().getAreaId(index);
}

int Yakumono::getEventManageID() {
    return m_eventManageModule.getManageId();
}

void Yakumono::presentEventGimmick(soGimmickEventArgs* eventInfo, int sendID) { }

void Yakumono::notifyEventCollisionAttack(float power, const soCollisionLog* collisionLog, soModuleAccesser* moduleAccesser) {
    if (m_collisionPower < power) {
        m_collisionLog = *collisionLog;
        m_collisionPower = power;
    }
    m_ground->onInflictEach(const_cast<soCollisionLog*>(collisionLog), power);
}

bool Yakumono::notifyEventCollisionAttackCheck(u32 flags) {
    m_ground->onInflict(&m_collisionLog, flags, m_collisionPower);
    m_collisionPower = 0.0f;
    return false;
}

void Yakumono::setSituationKind(int situationKind) {
    moduleAccesser.getSituationModule().setKind((SituationKind)situationKind, true);
    if (situationKind == 7) {
        for (u32 i = 0; i < m_data->m_dataGroupNum; i++) {
            moduleAccesser.getCollisionHitModule().initMultiSituation(i);
        }
    }
}

void Yakumono::initHitPosXWork(int unk1, int unk2) { }

void Yakumono::initAttackPosXWork(int unk1, int unk2) { }

int Yakumono::soGetSubKind() {
    return -1;
}

soKind Yakumono::soGetKind() {
    return StageObject_Yakumono;
}

void Yakumono::updatePosture(bool) { }
