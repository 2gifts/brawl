#pragma force_active off
#include <so/so_array_vector_ctor_unit.h>
#include <so/templates/so_array_value_soMotionAnimObjCacheUnit.h>

typedef soMotionAnimObjCacheUnit<nw4r::g3d::AnmObjChrRes> VelaElm;
SO_ARRAY_VECTOR_CTOR_DTOR_UNIT(VelaElm, 4);

// The size argument is ignored: the vector always starts empty.
soArrayVector<VelaElm, 4>::soArrayVector(s32) : m_topIndex(0), m_lastIndex(0), m_size(0), m_isFull(false) { }

soArrayVector<VelaElm, 4>::~soArrayVector() { }
