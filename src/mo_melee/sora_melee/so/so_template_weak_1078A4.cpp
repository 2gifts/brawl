#pragma force_active off
#include <so/so_array.h>
#include <so/collision/templates/so_collision_search_part.h>
#include <so/templates/so_array_value_soCollisionShieldPart.h>
#include <so/transition/so_transition_module_impl.h>
#include <new>

typedef soArrayVector<soCollisionSearchPart, 1> VelaVecSearch;
typedef soArrayVector<soCollisionShieldPart, 1> VelaVecShield;
typedef soArrayVector<soTransitionTermGroup, 1> VelaVecGroup;

// MATCH-ONLY: constructing the vectors forces the vtables and their adjustor thunks into this unit.
void vela_use_1078A4_search(void* p) { new (p) VelaVecSearch(); }
void vela_use_1078A4_shield(void* p) { new (p) VelaVecShield(); }
void vela_use_1078A4_group(void* p) { new (p) VelaVecGroup(); }
