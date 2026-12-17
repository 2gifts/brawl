#pragma force_active off
#define WN_MARIO_FIREBALL_UNIT // BYTES: efScreenHandle gets its default constructor (unk0 = -1) and the fill constructor counts with a signed index
#include <so/so_array.h>
#include <ef/ef_screen_handle.h>
#include <new>

typedef efScreenHandle VelaElm;
typedef soArrayVector<VelaElm, 1> VelaVec;

// MATCH-ONLY: constructing the vector forces its vtable and special members into this unit.
#pragma dont_inline on
void vela_a(void* p) { new (p) VelaVec(); }
void vela_b(void* p) { new (p) VelaVec(1, 0); }
void vela_c(void* p, const VelaElm& e) { new (p) VelaVec(1, e, 0); }
void vela_del(VelaVec* p) { delete p; }
#pragma dont_inline reset
