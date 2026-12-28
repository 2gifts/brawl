#pragma force_active off
#include <so/so_array_vector_ctor_unit.h>
#include <so/templates/so_array_value_soArticleEventObserver.h>

typedef soArticleEventObserver VelaElm;
SO_ARRAY_VECTOR_CTOR_UNIT(VelaElm, 8);

soArrayVector<VelaElm, 8>::soArrayVector(s32 size, s32) : m_topIndex(0), m_lastIndex(0), m_size(size), m_isFull(false) {
    soArrayVectorCalculator::postInitialize(SO_ARRAY_VECTOR_CTOR_UNIT_CALC(*this), size, 8);
}
