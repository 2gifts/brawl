#define SO_BUILDER_HELPERS_WEAK
// BYTES: the parameter accesser interface's empty teardown is a weak copy emitted in this unit's destructor chain
// (after the parameter customization module's), not a definition of its own.
#define WN_PARAM_ACCESSER_INLINE_DTOR
#define SO_PARAM_ACCESSER_DTOR_NEVER_INLINE
#define IP_INPUT_BUTTON_RAW
#define MT_VEC3F_IMPLICIT_ASSIGN // BYTES: this unit copies Vec3f as an aggregate (word moves), see mt_vector.h
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
#define WN_ARTICLE_ANIMCMD_INT
#define FT_REL_LINK_EXTERN
#define MT_VEC3F_CTOR_NOINLINE
#define MT_VEC3F_ASSIGN_NOINLINE
#define MT_VEC2F_ASSIGN_NOINLINE
// BYTES: link order. MWCC emits the weak vtables (and with them their inline virtual functions) in reverse order of the
// class definitions; these headers come first, in the order the original defines the classes (as in wn_ness_pk_fire).
#define SO_PARAM_CUSTOMIZE_IMPL_LATE
#define SO_KINETIC_MEDIATOR_NULL_UPDATE_REVERSED
#define SO_ARTICLE_LOG_HELPER_LATE
#include <ip/ip_null.h>
#include <so/kinetic/so_kinetic_energy.h>
#include <wn/wn_kinetic_energy_normal.h>
#include <so/team/so_team.h>
#include <so/resource/so_resource_id_accesser.h>
#include <so/team/so_team_impl.h>
#include <so/kinetic/so_kinetic_mediator_null.h>
#include <so/article/so_article_mediator_null.h>
#include <so/param/so_param_customize_module_impl.h>
#include <wn/wn_module_accesser_builder.h>
#include <wn/captain/wn_captain_blue_falcon.h>
#include <wn/wn_activate_desc.h>
#include <so/so_module_accesser.h>
#include <so/posture/so_posture_module_simple.h>

wnCaptainBlueFalcon::wnCaptainBlueFalcon(s32 articleId, const wnArticleBuildInfo& info, const wnCaptainBlueFalconData* data) :
    wnWeaponBuilder<wnCaptainBlueFalconModuleAccesserBuildConfig>(
        "CaptainBlueFalcon", articleId, info,
        wnModuleAccesserBuildData(0x8E, data, info.getHeapModule()->getInstanceHeap(), Heaps::FighterTechqniq,
                                  info.getHeapModule()->getNWMotionInstanceHeap(), data->m_resGroupNo, -1, &m_paramAccesser,
                                  0, 0, 0, 0, 0, 0, 0)),
    m_param(data->m_param), m_paramAccesser(data->m_param) {
    Weapon::deactivate(false);
}

void wnCaptainBlueFalcon::activate(int founderTaskId, int resourceId, int team, const Vec3f* position, float lr, bool attached,
                                   float scale) {
    float scaleCopy = scale;
    wnActivateDesc desc;
    desc.founderTaskId = founderTaskId;
    desc.resourceId = resourceId;
    desc.unk8 = resourceId;
    desc.unkC = resourceId;
    desc.unk10 = -1;
    desc.unk14 = -1;
    desc.unk18 = 0;
    desc.unk1C = 0;
    desc.pos = *position;
    desc.lr = lr;
    desc.team = team;
    desc.life = 0;
    desc.unk38 = 2;
    desc.unk3C = 0x80;
    desc.unk40 = 0;
    desc.unk44 = 0x35F;
    desc.unk48 = 0;
    desc.flagsHigh = 1;
    desc.flagsMidHigh = 0;
    desc.flagsMidLow = 1;
    desc.flagsLow = 0;
    desc.unk4DHigh = 0;
    if (attached) {
        desc.unk38 = 5;
    }
    Weapon::activate(&desc);
    soPostureModule& posture = m_moduleAccesser->getPostureModule();
    if (attached) {
        posture.setRot(&Vec3f(0.0f, 0.0f, 0.0f), 0);
        updateNodeSRT();
        constraint(founderTaskId, 0, 0);
    } else {
        posture.setScale(scaleCopy);
    }
}

bool wnCaptainBlueFalcon::notifyEventCollisionAttackCheck(u32) {
    return false;
}
