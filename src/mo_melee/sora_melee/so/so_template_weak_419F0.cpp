#pragma force_active off
#include <so/so_array.h>
#include <so/collision/so_collision.h>
#include <new>

typedef soArrayVector<clTarget, 6> VelaVec;

// MATCH-ONLY: constructing the vector forces its vtable, virtuals and adjustor thunks into this unit.
void vela_use_419F0(void* p) { new (p) VelaVec(); }
