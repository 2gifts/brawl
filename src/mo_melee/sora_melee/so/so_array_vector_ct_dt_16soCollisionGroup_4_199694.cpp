#pragma force_active off
#include <so/so_array_vector_ctor_unit.h>
// MATCH-ONLY: stand-in element of the real size whose members are defined elsewhere.
class soCollisionGroup {
    u32 m_data[30];

public:
    soCollisionGroup();
    ~soCollisionGroup();
};

typedef soCollisionGroup VelaElm;
SO_ARRAY_VECTOR_CTOR_DTOR_UNIT(VelaElm, 4);

soArrayVector<VelaElm, 4>::soArrayVector(s32 size, s32) : m_topIndex(0), m_lastIndex(0), m_size(size), m_isFull(false) {
    soArrayVectorCalculator::postInitialize(SO_ARRAY_VECTOR_DTOR_UNIT_CALC(*this), size, 4);
}

soArrayVector<VelaElm, 4>::~soArrayVector() { }
