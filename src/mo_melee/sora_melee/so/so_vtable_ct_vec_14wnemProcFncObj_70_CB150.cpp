#pragma force_active off
#define SO_ARRAY_INLINE_ELEMENT_CTOR
#include <so/so_array_vector_ctor_unit.h>
#include <so/templates/so_array_value_wnemProcFncObj.h>

typedef wnemProcFncObj VelaElm;
SO_ARRAY_VECTOR_CTOR_UNIT(VelaElm, 70);

soArrayVector<VelaElm, 70>::soArrayVector(s32 size, s32) : m_topIndex(0), m_lastIndex(0), m_size(size), m_isFull(false) {
    soArrayVectorCalculator::postInitialize(SO_ARRAY_VECTOR_CTOR_UNIT_CALC(*this), size, 70);
}
