#pragma force_active off
// BYTES: the element constructor counts with a signed index here.
#define SO_ARRAY_VECTOR_ELEMENT_CTOR_SIGNED_LOOP
#include <so/so_array.h>
#include <new>

typedef s32 VelaElm;
typedef soArrayVector<VelaElm, 2> VelaVec;

// MATCH-ONLY: constructing the vector forces its vtable and special members into this unit.
#pragma dont_inline on
void vela_a(void* p) { new (p) VelaVec(); }
void vela_b(void* p) { new (p) VelaVec(1, 0); }
void vela_c(void* p, const VelaElm& e) { new (p) VelaVec(1, e, 0); }
void vela_del(VelaVec* p) { delete p; }
#pragma dont_inline reset
