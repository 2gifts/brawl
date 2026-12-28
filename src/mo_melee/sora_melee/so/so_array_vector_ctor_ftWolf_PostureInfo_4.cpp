#pragma force_active off
#define WN_MARIO_FIREBALL_UNIT // BYTES: the fill constructor counts with a signed index and initializes the members in its initializer list
#include <so/so_array_vector_ctor_unit.h>
#include <so/templates/so_array_value_ftWolf_PostureInfo.h>

typedef ftWolf::PostureInfo VelaElm;
SO_ARRAY_VECTOR_ELEM_CTOR_UNIT(VelaElm, 4);

soArrayVector<VelaElm, 4>::soArrayVector(s32 size, const VelaElm& element, s32) : m_topIndex(0), m_lastIndex(0), m_size(0), m_isFull(false) {
    size = soArrayVectorCalculator::resize(SO_ARRAY_VECTOR_ELEM_UNIT_CALC(*this), size, this->isEmpty(), this->isFull(),
                                           this->capacity(), this->getTopIndex(), this->getLastIndex());
    for (s32 i = 0; i < size; i++) {
        this->push(element);
    }
}
