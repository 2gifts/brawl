#pragma force_active off
#include <so/so_array.h>
#include <so/transition/so_transition_module_impl.h>
#include <new>

typedef soArrayVector<soTransitionTermGroup, 20> VelaVec;

// MATCH-ONLY: constructing the vector forces the vtable and its adjustor thunks into this unit.
void vela_use(void* p) { new (p) VelaVec(); }
