// The article and its status builder are destroyed in the trainer unit.
#define SO_EVENT_UNIT_NULL_OUTLINE_DTOR
#define WN_POKE_TRAINER_M_BALL_UNIT // gates the Mario fireball size checks in wn/mario/wn_mario_fireball.h
#define FT_POKETRAINER_MOTION_DTOR // the Poke Ball keeps its own out-of-line motion builder teardown (wn_module_accesser_builder.h)
#define WN_PARAM_CUSTOMIZE_INLINE_DTOR // BYTES: the builder destructors expand the empty param customize module destructor
#define WN_PARAM_ACCESSER_INLINE_DTOR // BYTES: the empty soParamAccesser base destructor is inlined in sora_melee
#define WN_EVENT_UNIT_DTOR_INLINE // BYTES: the inside event builder destructor expands the event unit destructors

#define FT_MODULE_BUILDER
#define WN_MARIO_FIREBALL_UNIT // the sora_melee article unit mode shared with the Mario fireball (builders out of line)
#define WN_ZELDA_LIGHTING_BOW_UNIT // the member layout and constructor of the module builder of this unit mode
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_ARTICLE_BUILDER_DTOR_OWNER // ft_poke_trainer.cpp owns the inside event builder destructor
#define WN_STATUS_NO_TAIL
#define SO_OTHER_ANIM_CTOR // BYTES: the sora_melee motion builder constructs and destroys its other-animation slot
#define WN_ARTICLE_ANIMCMD_INT // BYTES: the builder vtable takes Weapon's int-index notifyEventAnimCmd thunk, as in the original
#define FT_REL_LINK_EXTERN
#define SO_NULLABLE_INLINE_CTOR
#include <wn/wn_module_accesser_builder.h>
#include <wn/zelda/wn_zelda_lighting_bow.h>
#include <wn/poke/wn_poke_trainer_m_ball.h>
#include <so/so_module_accesser.h>

// BYTES: the empty base destructors that sora_melee always expands (they have no out-of-line copy there).
inline soTeam::~soTeam() { }
inline soSound3dGeneratorAccesserImpl::~soSound3dGeneratorAccesserImpl() { }
inline soResourceIdAccesser::~soResourceIdAccesser() { }

inline wnPokeTrainerMBallParamAccesser::~wnPokeTrainerMBallParamAccesser() { }

// BYTES: expand the accesser teardown but keep its module builder calls out of line.
#pragma dont_inline on
inline soModuleAccesserBuilder<wnPokeTrainerMBallModuleAccesserBuildConfig>::~soModuleAccesserBuilder() { }
#pragma dont_inline reset

wnPokeTrainerMBall::~wnPokeTrainerMBall() { }
