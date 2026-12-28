#pragma force_active off
#include <so/so_array_vector_ctor_unit.h>
#include <so/controller/so_controller_impl.h>

typedef soControllerImpl VelaElm;
SO_ARRAY_VECTOR_CTOR_UNIT(VelaElm, 1);

soArrayVector<VelaElm, 1>::soArrayVector(s32 size, s32) : m_topIndex(0), m_lastIndex(0), m_size(size), m_isFull(false) {
    soArrayVectorCalculator::postInitialize(SO_ARRAY_VECTOR_CTOR_UNIT_CALC(*this), size, 1);
}
