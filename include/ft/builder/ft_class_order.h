#pragma once

// The order in which the fighter units define the engine's classes.
// BYTES, link order: MWCC writes the type information, the vtables and the weak virtual functions of a unit in the reverse
// order of its class definitions, so the order of these includes is the order of the original .data (checked on Wolf).
// The object classes come before the module headers: they only name soModuleAccesser (SO_ACC_FWD) and, for StageObject,
// the event units (SO_EV_FWD). Include it first in a fighter main unit, before ft/builder/ft_dol_array_list.h.
#define SO_ACC_FWD
#define SO_RESOURCE_FWD
#include <gf/gf_task.h>
#include <so/so_null.h>
#define SO_EV_FWD
#include <so/anim/so_anim_cmd_event_presenter.h>
#include <so/link/so_link_event_presenter.h>
#include <ip/input.h>
#include <so/stageobject.h>
#undef SO_EV_FWD
#include <so/event/so_event_system.h>
#include <so/anim/so_anim_cmd_interpreter.h>
#include <so/resource/so_resource_id_accesser.h>
#include <ft/ft_resource_id_accesser_impl.h>
#include <so/damage/so_damage_event_presenter.h>
#include <ft/ft_entry.h>
#include <so/situation/so_situation_event_presenter.h>
#include <so/capture/so_capture_event_presenter.h>
#include <so/collision/so_collision_attack_event_presenter.h>
#include <so/collision/so_collision_hit_event_presenter.h>
#include <so/collision/so_collision_shield_event_presenter_shield.h>
#include <so/collision/so_collision_shield_event_presenter_reflector.h>
#include <so/collision/so_collision_shield_event_presenter_absorber.h>
#include <so/collision/so_collision_search_event_presenter.h>
#include <so/status/so_status_event_presenter.h>
#include <so/anim/so_anim_cmd_module_impl.h>
#define SO_ARTICLE_MEDIATOR_FORWARD_DECLS
#include <so/article/so_article_mediator.h>
#include <so/article/so_article.h>
#include <so/item/so_item_manage_event_presenter.h>
#include <ft/builder/ft_kinetic_mediator.h>
#include <so/motion/so_motion_event_presenter.h>
#include <so/so_enable.h>
#include <so/turn/so_turn_event_presenter.h>
#include <ft/fighter.h>
#include <so/work/so_general_work_simple.h>
#include <ft/builder/ft_instance_pool_root.h>
#include <so/status/so_status_uniq_process.h>
#include <ut/ut_list.h>
#ifdef FT_KIRBY_RESOURCE_ID_ACCESSER_ORDER
// BYTES (Kirby): the unit keeps the eight weak soResourceIdAccesser functions (its accesser's vtable, defined in the copy
// ability unit, points at them) between the soGeneralWorkSimple and the soKineticEnergy ones, in the order index getters,
// id setters, index setters. MWCC writes them with the last defined class whose vtable names them, so two accessers
// that the unit never constructs stand here: the second one leaves out the index setters. The classes of the original
// that did this are unknown.
class ftKirbyResourceIdAccesserOrderTail : public ftResourceIdAccesserImpl {
public:
    ftKirbyResourceIdAccesserOrderTail(soModuleAccesser* acc) : ftResourceIdAccesserImpl(acc) { }
    virtual ~ftKirbyResourceIdAccesserOrderTail() { }
};
class ftKirbyResourceIdAccesserOrderHead : public ftResourceIdAccesserImpl {
public:
    ftKirbyResourceIdAccesserOrderHead(soModuleAccesser* acc) : ftResourceIdAccesserImpl(acc) { }
    virtual ~ftKirbyResourceIdAccesserOrderHead() { }
    virtual void setMdlResIndex(u16 idx) { }
    virtual void setTexResIndex(u16 idx) { }
};
#endif
#undef SO_RESOURCE_FWD
#include <so/resource/so_resource_module_impl.h>
#include <so/so_suspend.h>
#include <so/kinetic/so_kinetic_energy.h>
#include <so/kinetic/so_kinetic_energy_null.h>
#include <so/so_value_accesser.h>
#ifdef FT_CLASS_ORDER_KINETIC_NORMAL // Sonic: the normal energy is defined here, before the article class
#include <so/so_kinetic_energy_normal.h>
#endif
#include <wn/weapon.h>
#ifdef FT_CLASS_ORDER_GRAVITY // Link and Toon Link: the gravity energy is defined here, before the other energies
#include <ft/ft_kinetic_energy_gravity.h>
#endif
#ifdef SO_DAMAGE_MODULE_ACTOR_FULL // the Pokemon: the unit casts to the actor damage module and holds its type information
#define SO_DAMAGE_MODULE_PRIVATE_NULL_BASE // the base list of soDamageModule has soNullable only
#include <so/damage/so_damage_module_impl.h>
#endif
#include <so/sound/so_sound_3d_generator_accesser_impl.h>
#include <ft/ft_area_module_impl.h>
#ifdef SO_DAMAGE_MODULE_ACTOR_FULL
#include <so/damage/so_damage_module_actor.h>
#endif
#include <ft/ft_status_uniq_process_gimmick.h>
#include <ft/ft_virtual_node_matrix_pool.h>
#undef SO_ACC_FWD
