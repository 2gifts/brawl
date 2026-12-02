#define SO_STATUS_KINETIC_SLOT
#define WN_FOX_LAND_MASTER_SHELL_FULL
#define FT_MODULE_BUILDER
#define WN_PARAM_CUSTOMIZE_INLINE_DTOR // BYTES: the builder destructors expand the empty param customize module destructor
#define WN_PARAM_ACCESSER_INLINE_DTOR // BYTES: the article destructor expands the empty soParamAccesser base destructor
#define WN_FOX_LAND_MASTER_UNIT
#define WN_FOX_LAND_MASTER_TRANSACTOR_OUTLINE
#define WN_ANIMCMD_UNIT5_SELECT
#define WN_WEAPON_NO_COMMON_ENERGIES
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
#define WN_ARTICLE_ANIMCMD_INT
#define FT_REL_LINK_EXTERN
#define WN_KINETIC_GENERIC_BUILDER
#define WN_KINETIC_NORMAL_HOLDER_DEFAULT
#define WN_KINETIC_NORMAL_EXTERN
#define WN_INSIDE_EVENT_NULL_TAIL
#define SO_SHAKE_TERM_CTOR
#define SO_EFFECT_CONTINUAL_CTOR
#define SO_OTHER_ANIM_CTOR
#define SO_COLLISION_GROUP_ALIGNED
#define WN_TRANSITION_CTOR_INLINE
#define WN_TRANSITION_INFO_BARE
#define WN_ATTACK_ABSOLUTE_DTOR_INLINE
#define SO_NULLABLE_INLINE_CTOR
#define WN_ANIMCMD_UNIT_CTOR_OUTLINE
#define WN_ANIMCMD_UNIT_FLOAT_ARG
#define WN_ANIMCMD_STACK_PTR
#define WN_ACCESSER_CTOR_INLINE
#include <wn/wn_module_accesser_builder.h>
#include <wn/fox/wn_fox_blaster.h>
#include <wn/fox/wn_fox_land_master.h>
#include <wn/wn_extend_param_accesser.h>
#include <so/so_module_accesser.h>
#include <so/status/so_status_module_impl.h>
#include <so/work/so_work_manage_module_impl.h>
#include <so/so_value_accesser.h>
#include <so/so_module_hyp.h>
#include <types.h>

#include <wn/wn_class_info_impl.h>

// Registers the Fox Land Master article class (kind 33) in the class info table during static initialization.
wnClassInfoImpl<33, wnFoxLandMaster, wnFoxLandMasterData> g_wnFoxLandMasterClassInfo;

// MATCH-ONLY: the pool loops of the kinetic mediator's updateEnergy1 (the original emits them in this unit's text).
void matchOnlyFoxLandMasterPoolLoops(wnFoxLandMasterKineticPools* pools, soModuleAccesser* acc) {
    soKineticUpdateEnergyHolderHelper<wnFoxLandMasterKineticTransactor> helper(soKineticAttributeMask(0));
    pools->updateEnergy1(helper, acc);
}
