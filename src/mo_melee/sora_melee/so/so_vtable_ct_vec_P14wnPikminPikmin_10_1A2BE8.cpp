#pragma force_active off
#define SO_ARRAY_LIST_CTOR_FLAG // the Pikmin troops manager calls this copy with the ignored argument (so/so_array.h)
#include <so/so_array.h>
class wnPikminPikmin;
#include <new>

typedef wnPikminPikmin* VelaElm;
typedef soArrayVector<VelaElm, 10> VelaVec;

// The flag constructor (the argument is not used).
template <class T, s32 C>
soArrayVector<T, C>::soArrayVector(int) : m_topIndex(0), m_lastIndex(0), m_size(0), m_isFull(false) { }

// MATCH-ONLY: constructing the vector forces its vtable and special members into this unit.
#pragma dont_inline on
void vela_a(void* p) { new (p) VelaVec(0); }
void vela_b(void* p) { new (p) VelaVec(1, 0); }
void vela_c(void* p, const VelaElm& e) { new (p) VelaVec(1, e, 0); }
void vela_del(VelaVec* p) { delete p; }
#pragma dont_inline reset
