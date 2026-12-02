#define SO_NULLABLE_INLINE_CTOR
#define WN_TRANSITION_INFO_BARE
#define WN_ACCESSER_CTOR_INLINE
#define WN_ANIMCMD_UNIT_CTOR_OUTLINE
#define SO_SHAKE_TERM_CTOR
#define SO_EFFECT_CONTINUAL_CTOR
#define SO_OTHER_ANIM_CTOR
#define SO_COLLISION_GROUP_ALIGNED
#define WN_ANIMCMD_UNIT5_SELECT
#define WN_PARAM_CUSTOMIZE_INLINE_DTOR
#define WN_PARAM_ACCESSER_INLINE_DTOR
#define WN_ANIMCMD_UNIT_FLOAT_ARG
#define WN_ANIMCMD_STACK_PTR
#define WN_INSIDE_EVENT_NULL_TAIL
#define SO_EVENT_OBSERVER_CTOR_EXTERN
#define SO_COLLISION_SEARCH_OBSERVER_INLINE_CTOR
#define WN_DAMAGE_ACTOR_INTERFACE
#define SO_DAMAGE_EFFECTOR_NULL_IMPLICIT_DTOR
#define WN_DAMAGE_TRANSACTOR_NULL_ACCESSOR
#define SO_DAMAGE_EFFECTOR_PRIVATE_NULL_BASE
#define SO_COLLISION_SEARCH_BUILDER_BYTE_CATEGORY
#define FT_MODULE_BUILDER
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
#define WN_ARTICLE_ANIMCMD_INT
#define WN_TRANSITION_CTOR_INLINE
#define FT_REL_LINK_EXTERN
#define WN_WEAPON_NO_COMMON_ENERGIES
#define WN_STATUS_NO_TAIL
#include <types.h>
#include <wn/wn_module_accesser_builder.h>
#include <wn/snake/wn_snake_rpg7.h>
#include <wn/wn_activate_desc.h>


wnSnakeRpg7::wnSnakeRpg7(s32 articleId, const wnArticleBuildInfo& info, const wnSnakeRpg7Data* data) :
    wnWeaponBuilder<wnSnakeRpg7ModuleAccesserBuildConfig>(
        "SnakeRpg7", articleId, info,
        wnModuleAccesserBuildData(0x15, data, info.getHeapModule()->getInstanceHeap(), info.getHeapModule()->getNWModelInstanceHeap(),
                                  info.getHeapModule()->getNWMotionInstanceHeap(), data->m_resGroupNo, -1, &g_soParamAccesserNull,
                                  0, 0, 0, 0, 0, 0, 0)) {
    Weapon::deactivate(false);
}

void wnSnakeRpg7::activate(int founderTaskId, int etcResourceId) {
    Vec3f pos(0.0f, 0.0f, 0.0f);
    wnActivateDesc desc(founderTaskId, etcResourceId, etcResourceId, etcResourceId, -1, -1, 0, 0, pos, 0.0f, -1, 0, 2,
                        0x80, 0, 0x35F, 0);
    desc.flagBit7 = 1;
    desc.flagBit6 = 1;
    desc.flagsMidPair = 0;
    desc.flagsBit3 = 1;
    desc.flagsLow = 0;
    desc.unk4DHigh = 0;
    Weapon::activate(&desc);
}
