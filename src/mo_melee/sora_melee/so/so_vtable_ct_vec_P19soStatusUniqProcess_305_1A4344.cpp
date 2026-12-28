#pragma force_active off
#include <so/so_array_vector_ctor_unit.h>
class soStatusUniqProcess;

typedef soStatusUniqProcess* VelaElm;
SO_ARRAY_VECTOR_CTOR_UNIT(VelaElm, 305);

// The size argument is ignored: the vector always starts empty (its callers pass a zero argument).
soArrayVector<VelaElm, 305>::soArrayVector(s32)
    : m_topIndex(0), m_lastIndex(0), m_size(0), m_isFull(false) { }
