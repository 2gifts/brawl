#define FT_MODULE_BUILDER
#define SO_NULLABLE_INLINE_CTOR
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
#define WN_ARTICLE_ANIMCMD_INT
#define FT_REL_LINK_EXTERN
#include <new>
#include <wn/wn_module_accesser_builder.h>
#include <so/so_module_accesser.h>
#include <so/status/so_status_module_impl.h>
#include <so/work/so_work_manage_module_impl.h>
#include <so/stageobject.h>
#include <so/ground/so_ground_util.h>

// The thunder jolt 2 article (sora_melee wn_pikachu_thunder_jolt2): only its vtable shape and the members the status process
// reads are described here, the thunks of its virtual table are weak code of this range. The bodies stay in the article unit;
// the builder's module storage is not reconstructed.
struct wnPikachuThunderJolt2Param {
    u8 unk0[0x10];
    s32 unk10;
};
class wnPikachuThunderJolt2ModuleAccesserBuildConfig { };
template <>
class wnWeaponBuilder<wnPikachuThunderJolt2ModuleAccesserBuildConfig> : public Weapon {
public:
    wnWeaponBuilder() : Weapon(0, 0, 0, 0, 0, 0, 0) { }
    virtual ~wnWeaponBuilder() { }
    virtual void deactivateDescendantForce() { }
};

class wnPikachuThunderJolt2 : public wnWeaponBuilder<wnPikachuThunderJolt2ModuleAccesserBuildConfig> {
public:
    u8 m_storage[0x1FB8 - sizeof(Weapon)];
    const wnPikachuThunderJolt2Param* m_param; // +0x1FB8
    u8 m_storage2[0x1FC4 - 0x1FBC];
    wnPikachuThunderJolt2() { }
    void setPosition(Vec3f* pos, const Vec2f* normal, bool, float);
    virtual ~wnPikachuThunderJolt2() { }
    virtual void notifyEventCollisionAttack(float power, const soCollisionLog* collisionLog, soModuleAccesser* moduleAccesser) {
        Weapon::notifyEventCollisionAttack(power, collisionLog, moduleAccesser);
    }
};

// MATCH-ONLY: instantiates the article vtable and its thunks.
wnPikachuThunderJolt2* so_template_weak_328704_matchJolt(wnPikachuThunderJolt2* jolt) {
    return new (jolt) wnPikachuThunderJolt2;
}

class wnPikachuThunderJolt2StatusUniqProcessRegular : public soStatusUniqProcess {
public:
    virtual ~wnPikachuThunderJolt2StatusUniqProcessRegular();
    virtual void initStatus(soModuleAccesser* moduleAccesser);
    virtual void execMapCorrection(soModuleAccesser* moduleAccesser);
};

void wnPikachuThunderJolt2StatusUniqProcessRegular::initStatus(soModuleAccesser* moduleAccesser) {
    soWorkManageModule& work = moduleAccesser->getWorkManageModule();
    wnPikachuThunderJolt2& jolt = dynamic_cast<wnPikachuThunderJolt2&>(moduleAccesser->getStageObject());
    work.setFlag(false, 0x12000003);
    work.setInt(jolt.m_param->unk10, 0x10000005);
}

static inline void getNormal(soGroundModule& ground, Vec2f& out) { out = ground.getTouchNormal(static_cast<grCollStatus::TouchMask>(0xFF), 0); }
void wnPikachuThunderJolt2StatusUniqProcessRegular::execMapCorrection(soModuleAccesser* moduleAccesser) {
    bool isFree;
    wnPikachuThunderJolt2* jolt = &dynamic_cast<wnPikachuThunderJolt2&>(*moduleAccesser->m_stageObject);
    soWorkManageModule& work = moduleAccesser->getWorkManageModule();
    if (work.isFlag(0x12000003)) {
        soGroundModule& ground = moduleAccesser->getGroundModule();
        bool isTouch = ground.isTouch(static_cast<grCollStatus::TouchMask>(0xFF), 0);
        Vec3f pos;
        Vec2f normal;
        if (isTouch) {
            pos = ground.getCorrectPos(0);
            getNormal(ground, normal);
        }
        if (isTouch) {
            jolt->setPosition(&pos, &normal, true, 0.0f);
            isFree = false;
            jolt->updateNodeSRT();
            goto done;
        }
    }
    isFree = true;
done:
    work.setFlag(isFree, 0x12000003);
    soGroundModule& ground = moduleAccesser->getGroundModule();
    Vec2f center;
    center = ground.getCenterPos(0);
    Vec3f checkPos(center.m_x, center.m_y, ground.getZ());
    if (soGroundUtil::checkDeadArea(&checkPos, 0.0f, 0.0f) != -1) {
        dynamic_cast<Weapon&>(*moduleAccesser->m_stageObject).deactivate(false);
    }
}
