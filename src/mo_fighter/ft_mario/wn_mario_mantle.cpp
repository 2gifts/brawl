#define SO_BUILD_DATA_SLOPE_LIMIT_EXTERNAL
// BYTES: IpNull::getButton returns the raw button mask, not a struct copy.
#define IP_INPUT_BUTTON_RAW
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_ARTICLE_ANIMCMD_INT
#define WN_SHARED_ARRAYS_1
#define WN_TRANSITION_CTOR_INLINE
#define WN_WEAPON_NO_COMMON_ENERGIES
#define FT_REL_LINK_EXTERN
#define WN_MARIO_MANTLE_GENERIC_BUILDER
#define SO_PARAM_CUSTOMIZE_IMPL_LATE
#define SO_ARTICLE_LOG_HELPER_LATE
// BYTES: the weak virtuals of the builder parts come out in reverse order of class definition; the original defines
// these in this order, ahead of the builder headers.
#include <ip/ip_null.h>
#include <ft/builder/ft_dol_array_list.h> // its array specializations precede the uses in the mediator header
#include <so/resource/so_resource_id_accesser.h>
#include <so/team/so_team_impl.h>
#include <so/article/so_article_mediator_null.h>
#include <wn/wn_module_accesser_builder.h>
#include <wn/mario/wn_mario_mantle.h>
#include <wn/wn_activate_desc.h>
#include <so/motion/so_motion_change_param.h>

// The article inlines its work-storage setup; the fighter owns the weak copy.
inline soGeneralWorkSimple::soGeneralWorkSimple(s32* ints, u32 numInts, float* floats, u32 numFloats,
                                                u32* flags, u32 numFlags) :
    soGeneralWorkAbstract(false), m_intWorks(ints), m_intWorkSize(numInts), m_floatWorks(floats),
    m_floatWorkSize(numFloats), m_flagWorks(flags), m_flagWorkSize(numFlags) { }

wnMarioMantle::wnMarioMantle(s32 articleId, const wnArticleBuildInfo& info, const wnMarioMantleData* data) :
    wnWeaponBuilder<wnMarioMantleModuleAccesserBuildConfig>(
        "MarioMantle", articleId, info,
        wnModuleAccesserBuildData(1, data, info.getHeapModule()->getInstanceHeap(), info.getHeapModule()->getNWModelInstanceHeap(),
                                  info.getHeapModule()->getNWMotionInstanceHeap(), 2, -1, &g_soParamAccesserNull,
                                  0, 0, 0, 0, 0, 0, 0)) {
    Weapon::deactivate(false);
}

void wnMarioMantle::activate(int founderTaskId, int resourceId, int team, int situationKind) {
    Vec3f origin(0.0f, 0.0f, 0.0f);
    wnActivateDesc desc(founderTaskId, resourceId, resourceId, resourceId, -1, -1, 0, 0, origin, 0.0f, team, 0, 2, 0x80,
                        0, 0x35F, 0);
    desc.flagBit7 = true;
    desc.flagBit6 = true;
    desc.flagBit5 = false;
    desc.flagBit4 = false;
    desc.flagBit3 = true;
    desc.flagBit2 = false;
    desc.flagBit1 = false;
    desc.flagBit0 = false;
    desc.flag4DBit7 = false;
    desc.flag4DBit6 = false;
    Weapon::activate(&desc);
    soMotionChangeParam motion;
    motion.m_kind = situationKind != 0 ? 1 : 0;
    motion.m_frame = 0.0f;
    motion.m_rate = 1.0f;
    motion._12 = 0;
    motion._13 = 0;
    motion._14 = 0;
    motion._15 = 0;
    m_moduleAccesser->getMotionModule().changeMotion(&motion);
}

// TODO(link): the destructor chain is emitted in reverse order compared with the original, and other weak
// functions are also out of order.
