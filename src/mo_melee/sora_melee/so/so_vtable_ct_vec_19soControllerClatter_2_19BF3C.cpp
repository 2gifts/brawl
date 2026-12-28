#pragma force_active off
#define SO_ARRAY_ELEMENT_CTOR
#include <so/so_array_vector_ctor_unit.h>
#include <so/templates/so_array_value_soControllerClatter.h>

typedef soControllerClatter VelaElm;
SO_ARRAY_VECTOR_CTOR_DTOR_UNIT(VelaElm, 2);

soArrayVector<VelaElm, 2>::soArrayVector(s32 size, s32) : m_topIndex(0), m_lastIndex(0), m_size(size), m_isFull(false) {
    soArrayVectorCalculator::postInitialize(SO_ARRAY_VECTOR_DTOR_UNIT_CALC(*this), size, 2);
}

soArrayVector<VelaElm, 2>::~soArrayVector() { }
