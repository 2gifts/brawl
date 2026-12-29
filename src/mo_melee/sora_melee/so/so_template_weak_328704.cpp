#define WN_PARAM_CUSTOMIZE_INLINE_DTOR // BYTES: the builder destructors expand the empty param customize module destructor
#define WN_PARAM_ACCESSER_INLINE_DTOR // BYTES: the empty soParamAccesser base destructor is inlined in sora_melee
#define WN_ZELDA_BUILDER_CTOR_WEAK // the module accesser builder constructor is a weak symbol of this unit
#define SO_COLLISION_GROUP_ALIGNED // BYTES: the attack builder of this unit places its group array 4-aligned
#define FT_MODULE_BUILDER
#define WN_MARIO_FIREBALL_UNIT // the sora_melee article unit mode shared with the Mario fireball (builders out of line)
#define WN_ZELDA_LIGHTING_BOW_UNIT // the member layout and constructor of the module builder of this unit mode
#define WN_PIKACHU_THUNDER_JOLT2_UNIT // the article unit mode of this source (the real class and its builders)
#define WN_WEAPON_BUILDER
#define WN_WEAPON_BUILDER_DTOR_EXTERN // BYTES: the builder destructor is emitted after the module builders, not with the constructor
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_STATUS_NO_TAIL
#define WN_ARTICLE_ANIMCMD_INT // BYTES: the builder vtable takes Weapon's int-index notifyEventAnimCmd thunk, as in the original
#define FT_REL_LINK_EXTERN
#define SO_NULLABLE_INLINE_CTOR
#include <math.h>
#include <wn/wn_module_accesser_builder.h>
#include <wn/pikachu/wn_pikachu_thunder_jolt2.h>
#include <so/so_module_accesser.h>
#include <so/status/so_status_module_impl.h>
#include <so/work/so_work_manage_module_impl.h>
#include <so/ground/so_ground_util.h>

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
