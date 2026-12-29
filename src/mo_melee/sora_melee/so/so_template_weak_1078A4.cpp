#define SO_ARRAY_VECTOR_NATIVE
#pragma force_active off
#include <so/so_array.h>
#include <so/collision/templates/so_collision_search_part.h>
#include <so/templates/so_array_value_soCollisionShieldPart.h>
#include <so/transition/so_transition_module_impl.h>

template soArrayVector<soCollisionSearchPart, 1>::soArrayVector();
template soArrayVector<soCollisionShieldPart, 1>::soArrayVector();
template soArrayVector<soTransitionTermGroup, 1>::soArrayVector();
