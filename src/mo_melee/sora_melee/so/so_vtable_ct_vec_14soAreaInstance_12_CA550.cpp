#pragma force_active off
#include <so/so_array_vector_ctor_unit.h>
#include <so/templates/so_area_instance.h>

typedef soAreaInstance VelaElm;
SO_ARRAY_VECTOR_CTOR_UNIT(VelaElm, 12);

// The size argument is ignored: the vector always starts empty.
soArrayVector<VelaElm, 12>::soArrayVector(s32) : m_topIndex(0), m_lastIndex(0), m_size(0), m_isFull(false) { }
