#define IP_NULL_INPUT_CONT_NO // IpNull inherits Input::getContNo in this REL
#define YK_DATA_INLINE_CTOR // the ykData / ykDataGroup constructors are inline in this REL
#define YK_CLTARGET_4_FIRST // the clTarget constructor writes the second member first in this REL
#define YK_STAGE_INLINE // inline members of the shared SO headers that the stage RELs emit themselves
#define YK_STAGE_FULL // ... and the ones of the stage RELs that also hold the damage module
#define SO_COLLISION_GROUP_ALIGNED // soArrayVector<soCollisionGroup, N> places its elements 4-aligned
#define SO_COLLISION_GROUP_MEMBERWISE // ... and copies it member by member
#define SO_COLLISION_GROUP_MEMBERWISE_PAIRS // BYTES: the original copies eight word pairs of the group as two-word aggregates
#define GR_UNIT_CLASS_FIRST // BYTES: the ground classes are defined before the so/yk classes (below)
#define SO_ARRAY_VECTOR_CTORS_FIRST // BYTES: weak order of the vector members (see so_array.h)
#define SO_ARRAY_VECTOR_NATIVE // BYTES: native declaration order of the array overriders
#define SO_ARRAY_NULL_IN_CLASS // BYTES: the null array's members come out before the vectors' (see so_array.h)
#define SO_COLLISION_ATTACK_BUILD_CONFIG_CTOR_OUT_OF_CLASS // BYTES: weak order of the attack-object arrays
#define SO_COLLISION_HIT_BUILD_CONFIG_CTOR_OUT_OF_CLASS // BYTES: weak order of the hit-object arrays
#define SO_EVENT_OBSERVER_PRIVATE_OUT_OF_CLASS // BYTES: the event unit wrappers' RTTI come with the template instances
#define SO_COLLISION_ATTACK_OBSERVER_ADD_LATE // BYTES: ... the attack observer's one last of all
#define YK_DAMAGE_ARRAY_TOP_LEVEL // BYTES: weak order of the damage records (see yk_normal.h)
#define YK_DAMAGE_NULL_TRANSACTOR_SHARED // BYTES: one null transactor static for every hit object of the REL (see yk_normal.h)
#define YK_STAGE_NO_BIND_TAIL // BYTES: the vtable of soDamageTransactorNull stops at checkDownDamage in this REL
#define SO_DAMAGE_IMPLICIT_DTOR // BYTES: the damage record's destructor is generated late (see so_damage.h)

// BYTES: the original declares these two array templates first: the template sweep then emits the array base
// destructors (referenced only by their vtables) with the other destructors, template by template.
template <class T> class soArrayFixed;
template <class T> class soArrayContractible;
#include <types.h>
template <u32 N> struct ykDamageArray; // BYTES: declared first, so the damage array comes last in the pending-template sweep

#include <st_mariopast/gr_mariopast.h>

// BYTES: the array and so classes in the original's definition order (their RTTI and vtables are placed in reverse order
// in .data). The size checks instantiate the array classes.
#include <so/so_array.h>
class soCollisionGroup;
class soCollisionHitPart;
class soCollisionHitGroup;
class soCollisionAttackPart;
class soCollisionAttackAbsolute;
class soDamage;
static_assert(sizeof(soArray<soCollisionGroup>) == 4, "Class is wrong size!");
static_assert(sizeof(soArray<soCollisionHitPart>) == 4, "Class is wrong size!");
static_assert(sizeof(soArray<soCollisionHitGroup>) == 4, "Class is wrong size!");
#include <so/collision/so_collision_hit_part.h>
static_assert(sizeof(soArray<soCollisionAttackPart>) == 4, "Class is wrong size!");
static_assert(sizeof(soArrayNull<soCollisionAttackAbsolute>) == 4, "Class is wrong size!");
#include <so/collision/so_collision_attack_part.h>
static_assert(sizeof(soArray<soDamage>) == 4, "Class is wrong size!");
#include <so/event/so_event_system.h>
#include <so/anim/so_anim_cmd_event_presenter.h>
#include <ip/input.h>
#include <ip/ip_null.h>
#include <so/link/so_link_event_presenter.h>
#include <so/stageobject.h>
#include <so/damage/so_damage_transactor_actor.h>
#include <so/damage/so_damage_transactor_null.h>
#include <so/collision/so_collision_attack_event_presenter.h>
#include <so/so_module_accesser.h>
#include <yk/yakumono.h>
// MATCH-ONLY: never called. The event unit's RTTI name follows the anim command observer's in .data.
inline soEventUnit* toEventUnit(soEventObserver<soAnimCmdEventObserver>* observer) { return dynamic_cast<soEventUnit*>(observer); }

// MATCH-ONLY: never called. In this REL the anim command wrapper's RTTI comes right after the yakumono's (see gr_village_balloon.cpp).
inline soEventUnitWrapper<soAnimCmdEventObserver>* toAnimCmdWrapper(soEventUnit* unit) { return dynamic_cast<soEventUnitWrapper<soAnimCmdEventObserver>*>(unit); }
static_assert(sizeof(soArrayVectorAbstract<soCollisionGroup>) == 8, "Class is wrong size!");
static_assert(sizeof(soEventUnitWrapper<soLinkEventObserver>) == 0x8, "Class is wrong size!");
#include <st_mariopast/st_mariopast.h>
#include <yk/yk_normal.h>

// HYPOTHESIS: two small id pairs with a constructor (gr_mariopast_blockpos_lite.cpp has the same two).
struct grMarioPastBlockPosDummy {
    int m_a;
    int m_b;
    grMarioPastBlockPosDummy(int a, int b) {
        m_a = a;
        m_b = b;
    }
};
static grMarioPastBlockPosDummy sDummyA(0xFF, 0);
static grMarioPastBlockPosDummy sDummyB(0xFF, 1);

// MATCH-ONLY: the original's own functions are gone; only the weak functions that gr_mariopast_blockpos_lite.cpp shares are left
// of it, so all that is known is that it created a ykDataGroup and a ykNormal hit object. The link strips this function.
// HYPOTHESIS: it was the first version of the block class.
Yakumono* createBlockPosYakumono(ykInitInfo* info) {
    info->m_work = new (Heaps::StageInstance) ykDataGroup[1];
    typedef ykNormal<soCollisionAttackModuleBuildConfigNull,
                     soCollisionHitModuleBuildConfig<soCollision::Category_Gimmick, 1, 1, soCollisionHitModuleImpl, 0x3FF, true> >
        Config;
    return new (Heaps::StageInstance) Config(info);
}
