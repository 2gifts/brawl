#pragma force_active off
#define IT_GENERAL_FLAG_OOL // BYTES: the element constructors stay out of line
#define IT_GENERAL_FLAG_DEFAULT
#define IT_GENERAL_FLAG_DTOR
#define WN_MARIO_FIREBALL_UNIT // BYTES: the fill constructor counts with a signed index and initializes the members in its initializer list
#include <so/so_array_vector_ctor_unit.h>

// The element constructor and destructor are out of line (the array code constructs through __construct_array).
template <typename T>
soGeneralFlag<T>::soGeneralFlag() : flag(0) { }
template <typename T>
soGeneralFlag<T>::soGeneralFlag(T init) : flag(init) { }
template <typename T>
soGeneralFlag<T>::~soGeneralFlag() { }

typedef soGeneralFlag<s32> VelaElm;
SO_ARRAY_VECTOR_ELEM_CTOR_UNIT(VelaElm, 16);

soArrayVector<VelaElm, 16>::soArrayVector(s32 size, const VelaElm& element, s32) : m_topIndex(0), m_lastIndex(0), m_size(0), m_isFull(false) {
    size = soArrayVectorCalculator::resize(SO_ARRAY_VECTOR_ELEM_UNIT_CALC(*this), size, this->isEmpty(), this->isFull(),
                                           this->capacity(), this->getTopIndex(), this->getLastIndex());
    for (s32 i = 0; i < size; i++) {
        this->push(element);
    }
}

soArrayVector<VelaElm, 16>::~soArrayVector() { }
