#define FT_EFFECT_SCREEN_SINGLETON_HOLDER
// BYTES: the empty teardowns of the sound generator accesser and of the parameter accesser interface are weak copies
// emitted in this unit's destructor chain.
#define SO_SOUND_3D_GENERATOR_ACCESSER_DTOR_WEAK
#define WN_PARAM_ACCESSER_INLINE_DTOR
#define SO_PARAM_ACCESSER_DTOR_NEVER_INLINE
#define IP_INPUT_BUTTON_RAW // BYTES: the null-input query returns its mask directly.
#define MT_VEC3F_IMPLICIT_ASSIGN // BYTES: this unit copies Vec3f as an aggregate (word moves), see mt_vector.h
#define WN_WEAPON_BUILDER
#define WN_TRANSITION_CTOR_INLINE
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
#include <wn/metaknight/wn_metaknight_mantle.h>
#include <wn/wn_activate_desc.h>
#include <so/so_module_accesser.h>


wnMetaknightMantle::wnMetaknightMantle(s32 articleId, const wnArticleBuildInfo& info, const wnMetaknightMantleData* data) :
    wnWeaponBuilder<wnMetaknightMantleModuleAccesserBuildConfig>(
        "MetaknightMantle", articleId, info,
        wnModuleAccesserBuildData(0x6F, data, info.getHeapModule()->getInstanceHeap(), info.getHeapModule()->getNWModelInstanceHeap(),
                                  info.getHeapModule()->getNWMotionInstanceHeap(), data->m_resGroupNo, -1, &m_paramAccesser,
                                  0, 0, 0, 0, 0, 0, 0)),
    m_param(data->m_param), m_paramAccesser(data->m_param) {
    Weapon::deactivate(false);
}

void wnMetaknightMantle::activate(int founderTaskId, int resourceId, int unkC, int team) {
    Vec3f position(0.0f, 0.0f, 0.0f);
    wnActivateDesc desc;
    desc.founderTaskId = founderTaskId;
    desc.resourceId = resourceId;
    desc.unk8 = resourceId;
    desc.unk18 = 0;
    desc.unk1C = 0;
    desc.pos = position;
    desc.lr = 0.0f;
    desc.team = team;
    desc.life = 0;
    desc.unk38 = 2;
    desc.unk3C = 0x80;
    desc.unk40 = 0;
    desc.unk44 = 0x35F;
    desc.unk48 = 0;
    // The two top bits of each flag byte are separate one-bit flags: the original writes them one at a time.
    desc.flagBit7 = 1;
    desc.flagBit6 = 1;
    desc.flagsMidPair = 0;
    desc.flagsBit3 = 1;
    desc.flagsLow = 0;
    desc.flag4DBit7 = 0;
    desc.flag4DBit6 = 0;
    desc.unkC = unkC;
    desc.unk14 = 0;
    desc.unk10 = 1;
    desc.flag4DBit6 = 1;
    Weapon::activate(&desc);
}
