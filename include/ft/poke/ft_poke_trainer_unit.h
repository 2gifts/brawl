// The switches and includes of the two units that need the whole Pokemon Trainer class: ft_poke_trainer.cpp and
// ft_poke_trainer_wandering_module.cpp. Include it first; it selects the forms of the shared builder headers.
#pragma once

template <typename Info, typename Next> class soInstancePoolSub;
#include <types.h>
template <class T, s32 C> class soArrayVector;
template <typename Transactor> class soKineticUpdateEnergyHolderHelper;
template <class T> class soArrayFixed;
template <typename BC> class ftFighterBuilder;
template <class PoolList, class AssignmentList, class KindInfo, class Extra> class soArticleMediatorImpl;
template <typename List, typename Transactors> class soKineticMediatorImpl;
#define FT_REL_LINK_EXTERN // BYTES: the fighter REL calls the sora_melee copies of the event-unit and instance-manager constructors (no weak copies here)
// BYTES: the shared vectors live in sora_melee: their constructors, destructors and members are called there, so this unit
// defines none of them (no weak copies, no vtables).
#define FT_POOL_ROOT_NONPOLYMORPHIC
#define SO_GENERAL_WORK_BOUNDED_CLEAR
#define FT_MODULE_ACCESSER_BUILDER_BASE_BUILD_DATA // BYTES: the original pool keeps 20.0f from the weak getSlopeAngleLimit copy the linker drops (ft/builder/ft_module_accesser_builder.h)
#define WN_KINETIC_MEDIATOR_OUT_OF_CLASS // BYTES: link order, the bike's mediator is instantiated at the end of the unit
#define WN_DAMAGE_ACTOR_INTERFACE
#define WN_KINETIC_MEDIATOR_INLINE_DTOR // BYTES: the garlic teardown expands the null mediator teardown
#define SO_CONTROLLER_LINK_REF_INLINE_DTOR // BYTES: the bike teardown expands these two
#define SO_KINETIC_ROTATION_FIELDWISE_ZERO // BYTES: this unit's getRotation writes the fields
#define SO_ARTICLE_CHECK_ACTIVATE
// The article pools, the kinetic mediator and the team and kinetic module destructors in the original's form (RTTI names,
// weak copies): wn/wn_article_pool.h, ft/builder/ft_builder_kinetic.h, so/team/so_team.h, so/kinetic/so_kinetic_module_impl.h.
#define WN_ARTICLE_POOL_INSTANCE_NAMES
#define SO_ARRAY_LINE_HIERARCHY_RENAMED
#define FT_KINETIC_MEDIATOR_TEMPLATE_NAME
#define SO_LINE_INVERT_HIERARCHY_IMPLICIT_DTOR
#define FT_KINETIC_MEDIATOR_T_TEMPLATE_NAME
#define FT_KINETIC_MEDIATOR_T_OUT_OF_CLASS
#define SO_LINE_INVERT_HIERARCHY_CLEAR_SPEED
#define FT_ARTICLE_KIND_INFO ftPokeTrainerArticleKindInfo
#define FT_WEAK_KINETIC_ENERGY_DTOR
#define FT_FIGHTER_ANIMCMD_LONG
#define WN_WEAPON_ANIMCMD_LONG
#define SO_KINETIC_ENERGY_INLINE_CTOR
#define SO_KINETIC_ENERGY_ABSTRACT
#define FT_TEAM_TYPED_INTERFACE
#define SO_STATUS_KINETIC_SLOT // the articles: an empty slot between the status and kinetic builders (ft_module_accesser_builder.h)
#define FT_STATUS_NO_TAIL_FOR_WN
#define FT_LINK_ORDER // BYTES: the shared headers in the form that gives the order of the original (ft/builder/ft_class_order.h)
#define FT_MODULE_BUILDER
#define FT_COLLISION_ATTACK_FIGHTER_NATIVE // the attack callback with its real signature (ft/fighter.h)
#define FT_POKETRAINER_ARTICLE_POOLS
#define FT_NULL_TAIL_MODULES
#define FT_POKETRAINER_PRESENTER_CHECK_MANAGE_ID
#define FT_PRESENTER_RELOAD_MANAGE_ID
#define SO_EVENT_PRESENTER_STORE_NULL_LIST
#define FT_POKETRAINER_NULL_SHAKE
#define FT_POKETRAINER_AREA_CONFIG
#define FT_POKETRAINER_MOTION
#define FT_POKETRAINER_HIT_CATEGORY
#define FT_POKETRAINER_ATTACK_SEVEN
#define FT_POKETRAINER_DISGUISE_PUSH_RANGE
#define SO_COLLISION_GROUP_ALIGNED
#define SO_OTHER_ANIM_CTOR
#define SO_NULLABLE_INLINE_CTOR
#define WN_POKE_TRAINER_FINAL_UNIT // gates a size check of wn/poke/wn_poke_lizardon_rock_stone.h
#define WN_WEAPON_BUILDER_ENERGIES_BY_CONFIG // the Final Smash has no common energies
#define WN_MARIO_FIREBALL_UNIT
#define WN_ZELDA_LIGHTING_BOW_UNIT
#define WN_ANIMCMD_UNIT_FLOAT_ARG
#define WN_ANIMCMD_STACK_PTR
#define SO_EFFECT_TIME_CTOR
#define WN_ANIMCMD_PRESENTER_LOCAL_STORE
#define WN_PARAM_ACCESSER_INLINE_DTOR
#define WN_TRANSITION_CTOR_INLINE
#define FT_GIMMICK_POOL_INLINE_DTOR
#define FT_STATUS_BUILDER_DTOR_NOINLINE
#define FT_VIRTUAL_NODE_POOL_INLINE_DTOR
#define IT_RESOURCE_ACCESSER_DTOR_INLINE
#define FT_ARTICLE_MEDIATOR_DTOR_INLINE
#define FT_TEAM_INLINE_DTOR
#define FT_SOUND_GENERATOR_DTOR_INLINE
#define SO_EVENT_OBSERVER_DTOR_INLINE
#define FT_KINETIC_IMPL_DTOR_INLINE
#define WN_EVENT_UNIT_NULL_CTOR_OWNER
#define WN_EVENT_UNIT_DTOR_INLINE
#define SO_ARTICLE_EVENT_OBSERVER_FULL
#define SO_ARRAY_VECTOR_NATIVE // BYTES: this unit owns the weak copies of its vectors, in the original's declaration order (so/so_array.h)
#define SO_ARRAY_VECTOR_SIZE_CTOR_BELOW
#define FT_BUILDER_CTOR_BELOW // BYTES: link order, the destructor tree comes before the modules' constructors (ft/ft_fighter_builder.h)
#define FT_LINK_ORDER_CTOR_FIRST // BYTES: the constructor comes before the destructors of its builders (ft/builder/ft_builder_animcmd.h)
#include <so/event/so_event_system.h>
#include <ft/ft_event_unit_instance.h>
#include <ft/builder/ft_class_order.h>
#include <ft/builder/ft_dol_array_list.h>
#include <so/controller/so_controller_module_link_ref.h>
#include <ft/poke/ft_poke_trainer.h>
#include <ft/ft_class_info_impl.h>
#include <ft/ft_manager.h>
#include <ft/builder/ft_builder_article.h>
#include <ft/ft_common_data_accesser.h>
#include <ft/ft_owner.h>
#include <so/so_slow.h>
#include <so/motion/so_motion_change_param.h>
#include <mt/mt_prng.h>
#include <so/so_external_value_accesser.h>
#include <gf/gf_task_scheduler.h>
#include <so/so_value_accesser.h>
#include <st/stage.h>
#include <types.h>
