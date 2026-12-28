#pragma force_active off
#include <so/so_array_vector_ctor_unit.h>
// MATCH-ONLY: stand-in element of the real size whose members are defined elsewhere.
class soControllerClatter {
    u32 m_data[5];

public:
    soControllerClatter();
    ~soControllerClatter();
};

typedef soControllerClatter VelaElm;
SO_ARRAY_VECTOR_CTOR_DTOR_UNIT(VelaElm, 1);

soArrayVector<VelaElm, 1>::soArrayVector(s32 size, s32) : m_topIndex(0), m_lastIndex(0), m_size(size), m_isFull(false) {
    soArrayVectorCalculator::postInitialize(SO_ARRAY_VECTOR_DTOR_UNIT_CALC(*this), size, 1);
}

soArrayVector<VelaElm, 1>::~soArrayVector() { }
