#define IP_INPUT_BUTTON_RAW
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_TRANSITION_CTOR_INLINE
#define WN_SHARED_ARRAYS_1
#define WN_ARTICLE_ANIMCMD_INT
#define FT_REL_LINK_EXTERN
#define MT_VEC3F_CTOR_NOINLINE
#define MT_VEC3F_ASSIGN_NOINLINE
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
#include <wn/lucario/wn_lucario_qigong.h>
#include <wn/wn_activate_desc.h>
#include <so/so_module_accesser.h>
#include <wn/wn_kinetic_energy_normal.h>

wnLucarioQigong::wnLucarioQigong(s32 articleId, const wnArticleBuildInfo& info, const wnLucarioQigongData* data) :
    wnWeaponBuilder<wnLucarioQigongModuleAccesserBuildConfig>(
        "LucarioQigong", articleId, info,
        wnModuleAccesserBuildData(0x64, data, info.getHeapModule()->getInstanceHeap(), info.getHeapModule()->getNWModelInstanceHeap(),
                                  info.getHeapModule()->getNWMotionInstanceHeap(), data->m_resGroupNo, -1, &m_paramAccesser,
                                  0, 0, 0, 0, 0, 0, 0)),
    m_param(data->m_param), m_paramAccesser(data->m_param) {
    Weapon::deactivate(false);
}

// The aura sphere is activated at the position with the facing and the attack power multiplier of its charge.
void wnLucarioQigong::activate(int founderTaskId, int team, float lr, const Vec3f* position, float powerMul) {
    wnActivateDesc desc(founderTaskId, 0xFFFF, 0xFFFF, 0xFFFF, -1, -1, 0, 0, *position, lr, team, 0, 2, 0x80, 0, 0x35F,
                        0);
    desc.flagsHigh = 1;
    desc.flagsMidHigh = 0;
    desc.flagsMidLow = 1;
    desc.flagsLow = 0;
    desc.unk4DHigh = 0;
    Weapon::activate(&desc);
    soModuleAccesser* accesser = m_moduleAccesser;
    accesser->getStatusModule().changeStatusForce(0, accesser);
    accesser->getCollisionAttackModule().setPowerMul(powerMul);
}

// A reflected sphere changes sides: it takes the reflector's team and owner and keeps flying.
bool wnLucarioQigong::notifyEventCollisionAttackCheck(u32 flags) {
    if (flags & 0x10) {
        return false;
    }
    if (flags & 8) {
        int team = m_moduleAccesser->getReflectModule().getTeam();
        m_moduleAccesser->getTeamModule().setTeam(team, true);
        m_moduleAccesser->getTeamModule().setHitTeam(team);
        soReflectModule& reflector = m_moduleAccesser->getReflectModule();
        m_moduleAccesser->getTeamModule().setTeamOwnerId(reflector.getTaskId());
        return false;
    }
    return true;
}
