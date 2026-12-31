#pragma once

// The order in which the Enemy unit (enemy.cpp) defines the engine's classes.
// BYTES, link order: MWCC writes the type information and the vtables of a unit in the reverse order of its class
// definitions (class template instances where they are first completed), so the order of these includes is the original
// .data of enemy.cpp read backwards. The object classes only name soModuleAccesser (SO_ACC_FWD), as in
// ft/builder/ft_class_order.h. Include it first, before em/enemy.h.
#define SO_ACC_FWD
#define GR_COLL_STATUS_RECEIVER_LATE
#define FT_DOL_TYPES_AREA_LATE
#include <gf/gf_task.h>
class gfArea;
#include <gf/gf_area_event_reciver.h>
#include <so/so_null.h>
#define SO_EV_FWD
#include <so/anim/so_anim_cmd_event_presenter.h>
#undef SO_EV_FWD
#include <so/event/so_event_system.h>
static_assert(sizeof(soEventPresenter<soAnimCmdEventObserver>) != 0, "");
static_assert(sizeof(soEventUnitWrapper<soAnimCmdEventObserver>) != 0, "");
#include <so/link/so_link_module.h>
#include <ip/ip_null.h>
#include <so/link/so_link_event_presenter.h>
#include <so/stageobject.h>
#include <so/article/so_article.h>
#include <so/article/so_generate_article_manage_module_iface.h>
#include <so/ground/so_ground_module.h>
#include <so/status/so_status_event_presenter.h>
#include <gr/collision/gr_collision_status_event_receiver.h>
#include <so/ground/so_ground_module_impl.h>
#include <so/work/so_general_work_abstract.h>
#include <so/resource/so_resource_id_accesser.h>
#include <so/transition/so_transition_module_impl.h>
#include <em/ground/em_ground_module_impl.h>
#include <so/situation/so_situation_event_presenter.h>
#include <so/team/so_team_impl.h>
#include <so/collision/so_collision_search_event_presenter.h>
#include <so/collision/so_collision_shield_event_presenter_absorber.h>
#include <so/collision/so_collision_shield_event_presenter_reflector.h>
#include <so/anim/so_anim_cmd_address_pack_conv.h>
static_assert(sizeof(soArrayFixed<soAnimCmdAddressPackConv>) != 0, "");
#include <so/anim/so_anim_cmd_control_unit.h>
static_assert(sizeof(soInstanceManagerFullProperty<soAnimCmdControlUnit>) != 0, "");
#include <so/collision/so_collision_attack_event_presenter.h>
#include <so/status/so_status_module_impl.h>
#include <so/work/so_general_work_simple.h>
#include <em/status/em_status_module_impl.h>
#include <so/anim/so_anim_cmd_module_impl.h>
#include <so/link/so_link_module_impl.h>
#include <em/link/em_link_module_impl.h>
#include <so/collision/so_collision_hit_event_presenter.h>
#include <so/kinetic/so_kinetic_module_impl.h>
#include <so/event/so_gimmick_event_presenter.h>
#include <em/kinetic/em_kinetic_module_impl.h>
#include <so/area/so_area_module_impl.h>
#include <em/em_area_module_impl.h>
#include <so/capture/so_capture_event_presenter.h>
#undef SO_ACC_FWD
