#pragma force_active off
#include <so/so_array_vector_ctor_unit.h>
#include <mt/mt_vector.h>

template <class T> class soInterpolation;
template <>
class soInterpolation<Vec3f> {
    u32 m_data[12];

public:
    soInterpolation();
    ~soInterpolation();
};

typedef soInterpolation<Vec3f> VelaElm;
SO_ARRAY_VECTOR_CTOR_UNIT(VelaElm, 106);

soArrayVector<VelaElm, 106>::soArrayVector(s32 size, s32) : m_topIndex(0), m_lastIndex(0), m_size(size), m_isFull(false) {
    soArrayVectorCalculator::postInitialize(SO_ARRAY_VECTOR_CTOR_UNIT_CALC(*this), size, 106);
}
