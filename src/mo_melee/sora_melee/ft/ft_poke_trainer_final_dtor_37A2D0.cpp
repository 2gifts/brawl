// The article and its status builder are destroyed in the trainer unit.
#define WN_PARAM_CUSTOMIZE_INLINE_DTOR // BYTES: the builder destructors expand the empty param customize module destructor
#define WN_PARAM_ACCESSER_INLINE_DTOR // BYTES: the empty soParamAccesser base destructor is inlined in sora_melee
#define WN_MARIO_FIREBALL_UNIT // the sora_melee article unit mode shared with the Mario fireball (builders out of line)
#define WN_ZELDA_LIGHTING_BOW_UNIT // the member layout and constructor of the module builder of this unit mode
#define WN_POKE_TRAINER_FINAL_UNIT
#define FT_MODULE_BUILDER
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_ARTICLE_BUILDER_DTOR_OWNER // ft_poke_trainer.cpp owns the inside event builder destructor
#define WN_WEAPON_NO_COMMON_ENERGIES
#define WN_STATUS_NO_TAIL
#define WN_ARTICLE_ANIMCMD_INT
#define FT_REL_LINK_EXTERN
#define SO_NULLABLE_INLINE_CTOR
#define SO_OTHER_ANIM_CTOR
#define SO_COLLISION_GROUP_ALIGNED
#define FT_POKETRAINER_MOTION_DTOR
#define FT_POKETRAINER_ATTACK_SEVEN
#include <wn/wn_module_accesser_builder.h>
#include <wn/poke/wn_poke_trainer_final.h>
#include <so/so_module_accesser.h>

// BYTES: the empty base destructors that sora_melee always expands (they have no out-of-line copy there).
inline soTeam::~soTeam() { }
inline soSound3dGeneratorAccesserImpl::~soSound3dGeneratorAccesserImpl() { }
inline soResourceIdAccesser::~soResourceIdAccesser() { }

inline wnPokeTrainerFinalParamAccesser::~wnPokeTrainerFinalParamAccesser() { }

// BYTES: expand the accesser teardown but keep its module builder calls out of line.
#pragma dont_inline on
inline soModuleAccesserBuilder<wnPokeTrainerFinalModuleAccesserBuildConfig>::~soModuleAccesserBuilder() { }
#pragma dont_inline reset

wnPokeTrainerFinal::~wnPokeTrainerFinal() { }
