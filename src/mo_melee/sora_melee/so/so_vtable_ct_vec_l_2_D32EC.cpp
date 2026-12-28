#pragma force_active off
// BYTES: the element constructor counts with a signed index here.
#define SO_ARRAY_VECTOR_ELEMENT_CTOR_SIGNED_LOOP
#include <so/so_array_vector_ctor_unit.h>

typedef s32 VelaElm;
SO_ARRAY_VECTOR_ELEM_CTOR_UNIT(VelaElm, 2);

soArrayVector<VelaElm, 2>::soArrayVector(s32 size, s32) : m_topIndex(0), m_lastIndex(0), m_size(size), m_isFull(false) {
    soArrayVectorCalculator::postInitialize(SO_ARRAY_VECTOR_ELEM_UNIT_CALC(*this), size, 2);
}

soArrayVector<VelaElm, 2>::soArrayVector(s32 size, const VelaElm& element, s32) : m_topIndex(0), m_lastIndex(0), m_size(0), m_isFull(false) {
    size = soArrayVectorCalculator::resize(SO_ARRAY_VECTOR_ELEM_UNIT_CALC(*this), size, this->isEmpty(), this->isFull(),
                                           this->capacity(), this->getTopIndex(), this->getLastIndex());
    for (s32 i = 0; i < size; i++) {
        this->push(element);
    }
}
