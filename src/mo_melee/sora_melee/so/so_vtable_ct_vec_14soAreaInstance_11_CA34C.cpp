#pragma force_active off
#include <so/so_array_vector_ctor_unit.h>

// MATCH-ONLY: stand-in element of the real size whose members are defined elsewhere.
class soAreaInstance {
    u32 m_data[9];

public:
    soAreaInstance();
    ~soAreaInstance();
};

typedef soAreaInstance VelaElm;
SO_ARRAY_VECTOR_CTOR_UNIT(VelaElm, 11);

// The size argument is ignored: the vector always starts empty.
soArrayVector<VelaElm, 11>::soArrayVector(s32) : m_topIndex(0), m_lastIndex(0), m_size(0), m_isFull(false) { }

soArrayVector<VelaElm, 11>::soArrayVector(s32 size, s32) : m_topIndex(0), m_lastIndex(0), m_size(size), m_isFull(false) {
    soArrayVectorCalculator::postInitialize(SO_ARRAY_VECTOR_CTOR_UNIT_CALC(*this), size, 11);
}
