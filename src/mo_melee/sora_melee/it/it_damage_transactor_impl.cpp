#define MT_VEC2F_MEMBER_COPY // MATCH-ONLY: see mt_vector.h.
#include <so/damage/so_damage_transactor_actor.h>
#include <so/damage/so_damage_util_actor.h>
#include <so/damage/so_damage_module_impl.h>
#include <so/so_value_accesser.h>
#include <so/so_module_accesser.h>
#include <it/item.h>
#include <types.h>

// TODO: onDamageChangeStatusRequest.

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
// TODO(wave10): 68%. The original keeps this/accesser/damage/log/hit stop in r26-r30 in that order and the facing in f31, the frame in f30; the flag bit stores group differently.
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
    damageLog->m_isSituationGround = false;
    damageLog->m_isDamageAir = false;
    damageLog->m_unk26 = false;
    damageLog->m_isCollisionAbsolute = damage->m_collisionLog.m_isAbsolute;
    damageLog->m_isMeteor = false;
    damageLog->m_isAttackDirect = damage->m_attackData.m_isDirect;
    damageLog->m_isVector365 = damage->m_attackData.m_vector == 365;
    damageLog->m_reaction = damage->m_reaction;
    damageLog->m_level = soDamage::Level_FlyRoll;
    damageLog->m_height = height;
    damageLog->m_speed.m_x = speed.m_x;
    damageLog->m_speed.m_y = speed.m_y;
    damageLog->m_angle = 0.0f;
    damageLog->m_lr = lr;
    damageLog->m_frame = frame;
    damageLog->m_hitStopFrame = hitStopFrame;
    damageLog->m_attribute = (soCollisionAttackData::Attribute)damage->m_attackData.m_attribute;
    damageLog->m_damageAdd = damage->m_damageAdd;
    damageLog->m_attackerTeamNo = damage->m_collisionLog.m_teamNo;
    damageLog->m_hitStopDelay = damage->m_attackData.m_hitStopDelay;
    damageLog->m_groundTouchNormal.m_x = groundNormalCopy.m_x;
    damageLog->m_groundTouchNormal.m_y = groundNormalCopy.m_y;
    damageLog->m_attackerTaskId = damage->m_collisionLog.m_taskId;
    damageLog->m_attackerTeamOwnerId = damage->m_attackerTeamOwnerId;
    damageLog->m_attackerTaskCategory = damage->m_collisionLog.m_taskCategory;
    damageItem(getDamageStatusKind(moduleAccesser), moduleAccesser, damageLog, false);
}

itDamageTransactorImpl::~itDamageTransactorImpl() { }

#include <so/so_value_accesser.h>
// TODO: clean up, give variables real names
namespace jj_2B32A8 {
extern "C" {
extern const char __RTTI__19itKineticModuleImpl[];
extern const char __RTTI__15soKineticModule[];
extern const float lbl_27_rodata_5EA8;
extern const float lbl_27_rodata_5EAC;
void* __dynamic_cast(void*, int, const void*, const void*, int);
void damageItem__22itDamageTransactorImplFiP16soModuleAccesserP11soDamageLogb(void*, void*, void*, void*, int);
}
class Obj64 { public:
virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3(); virtual int query(int);
};
class Obj7C { public:
virtual void slot0();
virtual void slot1();
virtual void slot2();
virtual void slot3();
virtual void slot4();
virtual void slot5();
virtual void slot6();
virtual void slot7();
virtual void slot8();
virtual void slot9();
virtual void slot10();
virtual void slot11();
virtual void slot12();
virtual void slot13();
virtual void slot14();
virtual void slot15();
virtual void slot16();
virtual void slot17();
virtual void slot18();
virtual void slot19();
virtual void slot20();
virtual void slot21();
virtual void slot22();
virtual void slot23();
virtual void slot24();
virtual void slot25();
virtual void slot26();
virtual void slot27();
virtual void slot28();
virtual void slot29();
virtual void slot30();
virtual void slot31();
virtual void slot32();
virtual void slot33();
virtual void slot34();
virtual void slot35();
virtual void slot36();
virtual void slot37();
virtual void slot38();
virtual void slot39();
virtual void slot40();
virtual void slot41();
virtual void slot42();
virtual void slot43();
virtual void slot44();
virtual void slot45();
virtual void slot46();
virtual void slot47(float*, void*);
};
class Obj4C { public:
virtual void slot0(); virtual void slot1(); virtual void apply(int,int,int,float*);
};
struct LocalVec3f { float x,y,z; LocalVec3f() {} LocalVec3f(float a, float b, float c) : x(a), y(b), z(c) {} };
struct LocalVec2f { float x,y; };
struct Arg27Data { char pad[12]; float x,y; };
inline void applyEffect(Obj4C* obj, void* arg2, float* value) {
    float constant = soValueAccesser::getConstantFloat((soModuleAccesser*)arg2, 0x7E6, 0);
    obj->apply(0, (int)constant, 0, value);
}
extern "C" int fn_27_2B32A8(void* arg0, void* arg1, void* arg2, Arg27Data* arg3) {
char* self = (char*)arg2;
Obj64* queryObj = *(Obj64**)(*(char**)(self + 0xD8) + 0x64);
int result = queryObj->query(0x10000016);
switch (result) {
case 2: {
LocalVec3f position(arg3->x, arg3->y, lbl_27_rodata_5EA8);
Obj7C* obj = (Obj7C*)__dynamic_cast(*(void**)(*(char**)(self + 0xD8) + 0x7C), 0, __RTTI__19itKineticModuleImpl, __RTTI__15soKineticModule, 1);
obj->slot9(); obj->slot47(&position.x, arg2); break;
}
case 3: {
LocalVec3f position;
position.x = arg3->x; position.y = lbl_27_rodata_5EA8; position.z = lbl_27_rodata_5EA8;
Obj7C* obj = (Obj7C*)__dynamic_cast(*(void**)(*(char**)(self + 0xD8) + 0x7C), 0, __RTTI__19itKineticModuleImpl, __RTTI__15soKineticModule, 1);
obj->slot9(); obj->slot47(&position.x, arg2); break;
}
}
damageItem__22itDamageTransactorImplFiP16soModuleAccesserP11soDamageLogb(arg0,arg1,arg2,arg3,1);
if (result != 0 && *(int*)((char*)arg3 + 0x20) <= 0) {
LocalVec2f value;
value.x = lbl_27_rodata_5EA8; value.y = lbl_27_rodata_5EAC;
applyEffect(*(Obj4C**)(*(char**)(self + 0xD8) + 0x4C), arg2, &value.x);
}
return 1;
}
}


// HYPOTHESIS: the shared instance (itDamageTransactorImpl::getInstance) is this file-level object.
static itDamageTransactorImpl s_instance;
