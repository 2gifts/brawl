#define IP_INPUT_BUTTON_RAW // BYTES: IpNull::getButton returns the raw button mask (as in wn_pit_ikarus.cpp)
#define WN_ARTICLE_ANIMCMD_INT
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define FT_REL_LINK_EXTERN
#define MT_VEC3F_CTOR_NOINLINE
// BYTES: link order. MWCC emits the weak vtables (and with them their inline virtual functions) in reverse order of the
// class definitions; these headers come first, in the order the original defines the classes (as in wn_game_watch_rescue.cpp).
#define SO_PARAM_CUSTOMIZE_IMPL_LATE
#define SO_KINETIC_MEDIATOR_NULL_UPDATE_REVERSED
#define SO_ARTICLE_LOG_HELPER_LATE
#include <ip/ip_null.h>
#include <so/team/so_team.h>
#include <so/resource/so_resource_id_accesser.h>
#include <so/team/so_team_impl.h>
#include <so/kinetic/so_kinetic_mediator_null.h>
#include <so/article/so_article_mediator_null.h>
#include <so/param/so_param_customize_module_impl.h>
#include <wn/wn_module_accesser_builder.h>
#include <wn/falco/wn_falco_illusion.h>
#include <wn/wn_activate_desc.h>
#include <so/so_module_accesser.h>

#include <wn/fox/wn_fox_illusion_util.h>

wnFalcoIllusion::wnFalcoIllusion(s32 articleId, const wnArticleBuildInfo& info, const wnFalcoIllusionData* data) :
    wnWeaponBuilder<wnFalcoIllusionModuleAccesserBuildConfig>(
        "FalcoIllusion", articleId, info,
        wnModuleAccesserBuildData(37, data,
            info.getHeapModule()->getInstanceHeap(),
            info.getHeapModule()->getNWModelInstanceHeap(),
            info.getHeapModule()->getNWMotionInstanceHeap(),
            static_cast<u8>(data->m_resGroupNo), -1, &m_paramAccesser,
            0, 0, 0, 0, 0, 0, 0)),
    m_param(data->m_param), m_paramAccesser(data->m_param) {
    Weapon::deactivate(false);
}

void wnFalcoIllusion::activate(s32 founderTaskId, s32 unk1, s32 team, u8 situationKind, float lr, bool followUp) {
    Vec3f pos(0.0f, 0.0f, 0.0f);
    wnActivateDesc desc(founderTaskId, 0xFFFF, 0xFFFF, 0xFFFF, -1, -1, 0, 0, pos, lr, team, 0, 2, 0x80, 0, 0x35F, 0);
    desc.flagsHigh = 1;
    desc.flagsMidHigh = 0;
    desc.flagsMidLow = 1;
    desc.flagsLow = 0;
    desc.unk4D = (desc.unk4D & ~0xC0) | 0x80;

    Weapon::activate(&desc);
    wnFoxIllusionUtil::activate(m_moduleAccesser, situationKind, followUp);
}

void wnFalcoIllusion::processUpdate() {
    wnFoxIllusionUtil::processUpdate(m_moduleAccesser);
    Weapon::processUpdate();
}

bool wnFalcoIllusion::notifyEventCollisionAttackCheck(u32) {
    return false;
}
