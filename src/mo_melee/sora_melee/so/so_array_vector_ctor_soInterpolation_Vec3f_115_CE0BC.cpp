#pragma force_active off
#include <so/so_array_vector_ctor_unit.h>

class Vec3f;
template <class T>
class soInterpolation;
// MATCH-ONLY: stand-in element of the real size; its destructor is defined elsewhere.
template <>
class soInterpolation<Vec3f> {
    u32 m_data[12];

public:
    soInterpolation();
    ~soInterpolation();
};

soInterpolation<Vec3f>::soInterpolation() { }

typedef soInterpolation<Vec3f> VelaElm;
SO_ARRAY_VECTOR_CTOR_UNIT(VelaElm, 115);

soArrayVector<VelaElm, 115>::soArrayVector(s32 size, s32) : m_topIndex(0), m_lastIndex(0), m_size(size), m_isFull(false) {
    soArrayVectorCalculator::postInitialize(SO_ARRAY_VECTOR_CTOR_UNIT_CALC(*this), size, 115);
}
