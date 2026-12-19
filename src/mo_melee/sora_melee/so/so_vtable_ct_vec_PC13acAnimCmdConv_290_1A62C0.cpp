#pragma force_active off
#define SO_ARRAY_SPLIT_VECTOR_CTOR // the constructor is the one-argument form (declared in the primary template)
#include <so/so_array.h>
class acAnimCmdConv;
#include <new>

typedef const acAnimCmdConv* VelaElm;
typedef soArrayVector<VelaElm, 290> VelaVec;

// The fighter RELs (Captain, Ganondorf, Lucas, Meta Knight) call this constructor with a zero argument (li r4, 0); it
// ignores the argument and starts empty.
template <>
VelaVec::soArrayVector(s32) : m_topIndex(0), m_lastIndex(0), m_size(0), m_isFull(false) { }

// MATCH-ONLY: constructing the vector forces its vtable and special members into this unit.
#pragma dont_inline on
void vela_a(void* p) { new (p) VelaVec(0); }
void vela_b(void* p) { new (p) VelaVec(1, 0); }
void vela_c(void* p, const VelaElm& e) { new (p) VelaVec(1, e, 0); }
void vela_del(VelaVec* p) { delete p; }
#pragma dont_inline reset
