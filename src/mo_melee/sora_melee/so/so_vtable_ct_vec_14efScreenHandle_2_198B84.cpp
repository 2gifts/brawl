#pragma force_active off
#define WN_MARIO_FIREBALL_UNIT // BYTES: efScreenHandle gets its default constructor (unk0 = -1) and the fill constructor counts with a signed index
#include <so/so_array_vector_ctor_unit.h>
#include <ef/ef_screen_handle.h>

typedef efScreenHandle VelaElm;
SO_ARRAY_VECTOR_CTOR_UNIT(VelaElm, 2);

soArrayVector<VelaElm, 2>::soArrayVector(s32 size, s32) : m_topIndex(0), m_lastIndex(0), m_size(size), m_isFull(false) {
    soArrayVectorCalculator::postInitialize(SO_ARRAY_VECTOR_CTOR_UNIT_CALC(*this), size, 2);
}
