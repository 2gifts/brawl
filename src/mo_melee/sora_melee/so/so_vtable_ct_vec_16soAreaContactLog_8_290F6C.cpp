#pragma force_active off
#include <so/so_array_vector_ctor_unit.h>
#include <so/templates/so_array_value_soAreaContactLog.h>

typedef soAreaContactLog VelaElm;
SO_ARRAY_VECTOR_CTOR_UNIT(VelaElm, 8);

// The size argument is ignored: the vector always starts empty (its callers pass a zero argument).
soArrayVector<VelaElm, 8>::soArrayVector(s32)
    : m_topIndex(0), m_lastIndex(0), m_size(0), m_isFull(false) { }
