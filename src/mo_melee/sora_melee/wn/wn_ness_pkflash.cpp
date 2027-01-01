#define WN_ANIMCMD_RESET_MODE_BOX // BYTES: word-aligned reset-mode temporaries (frame size of the anim cmd sub builder)
#define WN_ANIMCMD_STACK_PTR // BYTES: the interpreter stacks stay in a saved register across getManageId (ft_builder_animcmd.h)
#define WN_ANIMCMD_PRESENTER_LOCAL_STORE
#define WN_PARAM_CUSTOMIZE_INLINE_DTOR // BYTES: the builder destructors expand the empty param customize module destructor
#define WN_PARAM_ACCESSER_INLINE_DTOR // BYTES: the empty soParamAccesser base destructor is inlined in sora_melee
#define WN_EVENT_UNIT_DTOR_INLINE // BYTES: the inside event builder destructor expands the event unit destructors
#define SO_EVENT_OBSERVER_MANAGE_S16 // the observer registration keeps the manage id as the s16 the article returns (so_event_presenter.h)
#define WN_KINETIC_MEDIATOR_INLINE_DTOR // the kinetic builder destructor this unit owns expands the empty mediator destructor
#define MT_VEC3F_IMPLICIT_ASSIGN // BYTES: this unit copies Vec3f as an aggregate (word moves), see mt_vector.h
#define SO_CONTROLLER_LINK_REF_INLINE_DTOR // BYTES: the builder destructors expand the empty link-reference controller destructor
#define WN_KINETIC_GRAVITY_INLINE_DTOR // the article destructor expands the empty gravity energy destructor
#define FT_MODULE_BUILDER
#define WN_MARIO_FIREBALL_UNIT // the sora_melee article unit mode shared with the Mario fireball (builders out of line)
#define WN_ZELDA_LIGHTING_BOW_UNIT // the member layout and constructor of the module builder of this unit mode
#define WN_NESS_PKFLASH_UNIT // the article unit mode of this source (the real module builder)
#define WN_WEAPON_BUILDER
#define WN_ANIMCMD_SUB_BUILDER_LATE // BYTES: the animation command sub builder constructor comes after the module builders
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_STATUS_NO_TAIL
#define SO_OTHER_ANIM_CTOR // BYTES: the sora_melee motion builder constructs and destroys its other-animation slot
#define WN_TRANSITION_CTOR_INLINE
#define WN_ARTICLE_ANIMCMD_INT // BYTES: the builder vtable takes Weapon's int-index notifyEventAnimCmd thunk, as in the original
#define FT_REL_LINK_EXTERN
#define SO_NULLABLE_INLINE_CTOR
#include <math.h>
#include <wn/wn_module_accesser_builder.h>
#include <wn/ness/wn_ness_pkflash.h>
#include <wn/wn_class_info_impl.h>
#include <wn/wn_activate_desc.h>
#include <wn/wn_kinetic_energy_normal.h>
#include <so/so_module_accesser.h>
#include <so/link/so_link_module_impl.h>
#include <so/status/so_status_module_impl.h>
#include <so/work/so_work_manage_module_impl.h>
#include <memory.h>

// BYTES: the empty base destructors that sora_melee always expands (they have no out-of-line copy there).
inline soTeam::~soTeam() { }
inline soSound3dGeneratorAccesserImpl::~soSound3dGeneratorAccesserImpl() { }
inline soResourceIdAccesser::~soResourceIdAccesser() { }

// Registers the Ness PK Flash article class (kind 102) in the class info table during static initialization.
wnClassInfoImpl<102, wnNessPKFlash, wnNessPKFlashData> g_wnNessPKFlashClassInfo;

extern soStatusUniqProcess g_wnNessPKFlashStatusUniqProcessMove;
extern soStatusUniqProcess g_wnNessPKFlashStatusUniqProcessBang;

// BYTES: compiled while inlining is off (the big module builder destructors stay calls); the article builder destructor then
// expands this one, so those destructors come right after it.
#pragma dont_inline on
inline soModuleAccesserBuilder<wnNessPKFlashModuleAccesserBuildConfig>::~soModuleAccesserBuilder() { }
#pragma dont_inline reset

wnNessPKFlash::wnNessPKFlash(s32 articleId, const wnArticleBuildInfo& info, const wnNessPKFlashData* data) :
    wnWeaponBuilder<wnNessPKFlashModuleAccesserBuildConfig>(
        "NessPKFlash", articleId, info,
        wnModuleAccesserBuildData(102, data, info.getHeapModule()->getInstanceHeap(),
            info.getHeapModule()->getNWModelInstanceHeap(), info.getHeapModule()->getNWMotionInstanceHeap(),
            static_cast<u8>(data->m_resGroupNo), -1, &m_paramAccesser, 0, 0, 0, 0, 0, 0, 0)),
    m_param(data->m_param), m_paramAccesser(data->m_param), m_energyGravity() {
#pragma push
#pragma opt_dead_assignments off
    soStatusUniqProcess* uniqProcs[4];
    uniqProcs[1] = NULL;
    uniqProcs[3] = NULL;
    uniqProcs[0] = &g_wnNessPKFlashStatusUniqProcessMove;
    uniqProcs[2] = &g_wnNessPKFlashStatusUniqProcessBang;
    m_moduleAccesser->getStatusModule().addRangeUniqProc(uniqProcs, 4);
    m_moduleAccesser->getKineticModule().addEnergy(&m_energyGravity, 2, soKineticEnergy::AttributeFlag(1), -1);
    Weapon::deactivate(false);
}
#pragma pop

template class wnExtendParamAccesser<3999, 12, 23999, 0, 0, 0>;

#define WN_ZELDA_BUILDER_DTOR_EARLY // the destructor is defined above
#define WN_ZELDA_LIGHTING_BOW_BUILDER_CONFIG wnNessPKFlashModuleAccesserBuildConfig
#include <wn/zelda/wn_zelda_lighting_bow_builder_ctor.h>

template <>
wnAnimCmdModuleSubBuilder<wnNessPKFlashModuleAccesserBuildConfig::AnimCmdModuleSubBuildConfig>::wnAnimCmdModuleSubBuilder(
    soModuleAccesser* acc, const soModuleAccesserBuildData& bd) :
    m_unit0(acc, bd.getAnimCmdData(0, 0), bd.getAnimCmdData(0, 1), bd.getAnimCmdData(0, 2)),
    m_unit1(acc, bd.getAnimCmdData(1, 0), bd.getAnimCmdData(1, 1), bd.getAnimCmdData(1, 2)),
    m_unit2(acc, bd.getAnimCmdData(2, 0), bd.getAnimCmdData(2, 1), bd.getAnimCmdData(2, 2)),
    m_unit3(acc, bd.getAnimCmdData(3, 0), bd.getAnimCmdData(3, 1), bd.getAnimCmdData(3, 2)),
    m_unit4(acc),
    m_unit5(acc, bd.getAnimCmdData(5, 0), bd.getAnimCmdData(5, 1), bd.getAnimCmdData(5, 2)) { }

void wnNessPKFlash::activate(int founderTaskId, int team, const Vec3f* pos, float lr) {
    wnActivateDesc desc;
    desc.founderTaskId = founderTaskId;
    desc.resourceId = 0xFFFF;
    desc.unk8 = 0xFFFF;
    desc.unkC = 0xFFFF;
    desc.unk10 = -1;
    desc.unk14 = -1;
    desc.unk18 = 0;
    desc.unk1C = 0;
    desc.pos = *pos;
    desc.lr = lr;
    desc.team = team;
    desc.life = 0;
    desc.unk38 = 2;
    desc.unk3C = 0x80;
    desc.unk40 = 0;
    desc.unk44 = 0x35f;
    desc.unk48 = 0;
    desc.flagsHigh = 1;
    desc.flagsMidHigh = 0;
    desc.flagsMidLow = 1;
    desc.flagsLow = 0;
    desc.unk4DHigh = 0;
    Weapon::activate(&desc);
    m_moduleAccesser->getStatusModule().changeStatusForce(0, m_moduleAccesser);
    m_moduleAccesser->getLinkModule().setAttribute(3, static_cast<soLinkConnection::Attribute>(4), true);
    soWorkManageModule& work = m_moduleAccesser->getWorkManageModule();
    soKineticModule& kinetic = m_moduleAccesser->getKineticModule();
    wnKineticEnergyNormal& normal = dynamic_cast<wnKineticEnergyNormal&>(*kinetic.getEnergy(0));
    wnKineticEnergyGravity& gravity = dynamic_cast<wnKineticEnergyGravity&>(*kinetic.getEnergy(2));
    float angle = 1.5707964f + 0.017453292f * m_param->m_launchAngle * lr;
    soEffectModule& effect = m_moduleAccesser->getEffectModule();
    work.setInt(effect.reqFollow(static_cast<EfID>(0xB0009), 0, &Vec3f(0.0f, 0.0f, 0.0f), &Vec3f(0.0f, 0.0f, 0.0f), 1.0f,
                                 false, 0, 0, -1),
                0x20000000);
    Vec2f speed;
    speed.m_x = -m_param->m_launchSpeed * cosf(angle);
    speed.m_y = m_param->m_launchSpeed * sinf(angle);
    normal.m_speed = Vec2f(speed.m_x, 0.0f);
    normal.m_accel = Vec2f(0.0f, 0.0f);
    normal.m_brake = Vec2f(0.0f, 0.0f);
    normal.m_speedLimit = Vec2f(m_param->m_speedLimitX, 0.0f);
    normal.m_speedTarget = Vec2f(m_param->m_speedLimitX, 0.0f);
    normal.enable();
    gravity.m_speedY = speed.m_y;
    gravity.m_gravity = -m_param->m_gravity;
    gravity.m_speedLimit = m_param->m_speedLimitY;
    gravity.enable();
}

void wnNessPKFlash::onDeactivate() {
    if (m_moduleAccesser->getLinkModule().isLink(3) == true) {
        m_moduleAccesser->getLinkModule().setAttribute(3, static_cast<soLinkConnection::Attribute>(4), false);
    }
}

void wnNessPKFlash::shoot() {
    m_moduleAccesser->getStatusModule().changeStatusForce(1, m_moduleAccesser);
}
