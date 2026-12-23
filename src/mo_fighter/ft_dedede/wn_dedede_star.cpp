#define SO_ARTICLE_LOG_HELPER_LATE // BYTES: the Weapon thunk of updateLogAttackInfo follows getActiveGlobalFrame's
#define WN_KINETIC_MANAGER_INSTANTIATED_AFTER_MEDIATOR_DTOR_ORDER_POKE_TRAINER_ICE_DODGE_PAD_LENGTH_SCANNED_ON_WINDOWS_CI_AND_LINUX_SERVER_CI_WITH_WN_ICE_PAD_INCLUDE_2026_12_23_AFTER_PR_1258_M // BYTES: the kinetic manager destructor comes out after the mediator's
#define IP_INPUT_BUTTON_RAW
#define MT_VEC3F_IMPLICIT_ASSIGN // BYTES: this unit copies Vec3f as an aggregate (word moves), see mt_vector.h
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
#define WN_STATUS_HOLDER_INSTANTIATED // BYTES: link order, the status holder destructor follows the general work builder's
#define WN_ARTICLE_ANIMCMD_INT
#define FT_REL_LINK_EXTERN
#define MT_VEC2F_CTOR_NOINLINE
#define IP_NULL_STICK_ZERO_FIELDS
#define SO_ARRAY_CONTRACTIBLE_DTORS_NOINLINE
#define WN_EXTEND_PARAM_ACCESSER_NOINLINE
#define SO_SOUND_3D_GENERATOR_ACCESSER_DTOR_WEAK // this unit owns the weak copy of the sound accesser destructor
#define SO_KINETIC_ENERGY_ABSTRACT // the base vtable (empty pure slots) and its friction switches are weak copies here
#define WN_BUILD_DATA_INLINE_DTOR // BYTES: this unit owns the weak copy of the build data destructor
// BYTES: link order. MWCC emits the weak vtables (and with them their inline virtual functions) in reverse order of the
// class definitions; these headers come first, in the order the original defines the classes (as in the follower).
#define WN_PARAM_CUSTOMIZE_BUILDER_PARTIAL // BYTES: link order, the two module builders below are instantiated on use
#define WN_TEAM_MODULE_BUILDER_PARTIAL
#define SO_TEAM_DTOR_WEAK // this unit owns the weak copy of the empty team base destructor
#define SO_PARAM_CUSTOMIZE_IMPL_LATE
#define SO_KINETIC_MEDIATOR_NULL_UPDATE_REVERSED
#include <ip/ip_null.h>
#include <so/kinetic/so_kinetic_energy.h>
#include <wn/wn_kinetic_energy_normal.h>
#include <so/team/so_team.h>
#include <so/team/so_team_impl.h>
#include <so/kinetic/so_kinetic_energy_null.h>
#include <so/kinetic/so_kinetic_mediator_null.h>
#include <so/article/so_article_mediator_null.h>
#include <so/param/so_param_customize_module_impl.h>
#include <wn/wn_module_accesser_builder.h>
#include <wn/dedede/wn_dedede_star.h>
#include <wn/dedede/wn_dedede_follower_param_accesser.h>
#include <wn/wn_activate_desc.h>
#include <so/so_module_accesser.h>
#include <wn/wn_kinetic_energy_normal.h>
#include <wn/wn_kinetic_energy_gravity.h>
#include <wn/wn_kinetic_transactor.h>
#include <wn/dedede/wn_dedede_follower_kinetic_transactor.h>
#include <so/kinetic/so_kinetic_module_impl.h>
#include <so/link/so_link_module_impl.h>
#include <so/situation/so_situation_module_impl.h>
#include <so/so_value_accesser.h>
#include <so/so_kinetic_utility.h>
#include <so/ground/so_ground_module_impl.h>
#include <ft/ft_kinetic_energy.h>
#include <math.h>

wnDededeStar::wnDededeStar(s32 articleId, const wnArticleBuildInfo& info, const wnDededeStarData* data) :
    wnWeaponBuilder<wnDededeStarModuleAccesserBuildConfig>(
        "DededeStar", articleId, info,
        wnModuleAccesserBuildData(0x31, data, info.getHeapModule()->getInstanceHeap(), info.getHeapModule()->getNWModelInstanceHeap(),
                                  info.getHeapModule()->getNWMotionInstanceHeap(), data->m_resGroupNo, -1, &g_soParamAccesserNull,
                                  0, 0, 0, 0, 0, 0, 0)),
    m_param(data->m_param) {
    Weapon::deactivate(false);
}

wnDededeStar::~wnDededeStar() { }

// The star is thrown from the position at the angle (degrees, mirrored when flipped) with the speed of 1.5 scaled by dir.
void wnDededeStar::activate(int founderTaskId, int unused, int team, const Vec3f* position, bool flip, float dir, float angle) {
    float lr;
    if (flip) {
        m_moduleAccesser->getWorkManageModule().onFlag(0x22000000);
        angle = 180.0f - angle;
        lr = -1.0f;
    } else {
        m_moduleAccesser->getWorkManageModule().offFlag(0x22000000);
        lr = 1.0f;
    }
    wnActivateDesc desc;
    s32 life = m_param->unk0;
    desc.founderTaskId = founderTaskId;
    desc.resourceId = 0xFFFF;
    desc.unk8 = 0xFFFF;
    desc.unkC = 0xFFFF;
    desc.unk10 = -1;
    desc.unk14 = -1;
    desc.unk18 = 0;
    desc.unk1C = 0;
    desc.pos = *position;
    desc.lr = lr;
    desc.team = team;
    desc.life = life;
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
    Weapon::activate(&desc);
    float sine;
    float speed = 1.5f;
    angle = 0.017453292f * angle;
    wnKineticEnergyNormal& normal = dynamic_cast<wnKineticEnergyNormal&>(*m_moduleAccesser->getKineticModule().getEnergy(0));
    sine = sin(angle);
    float cosine = cos(angle);
    Vec2f velocity(dir * (speed * cosine), speed * sine);
    normal.m_speed.m_x = velocity.m_x;
    normal.m_speed.m_y = velocity.m_y;
    m_moduleAccesser->getStatusModule().changeStatusForce(0, m_moduleAccesser);
}

// The star adds nothing to the weapon's handling of animation commands.
bool wnDededeStar::notifyEventAnimCmd(acAnimCmd* acmd, soModuleAccesser* moduleAccesser, int unk3) {
    return Weapon::notifyEventAnimCmd(acmd, moduleAccesser, unk3);
}
