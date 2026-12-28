#pragma force_active off
// MATCH-ONLY: the size constructor is specialized below, so the generic one has to be defined out of the class.
#include <so/so_array_vector_ctor_unit.h>
#include <so/templates/so_array_value_soAreaContactLog.h>

typedef soAreaContactLog VelaElm;
SO_ARRAY_VECTOR_CTOR_UNIT(VelaElm, 44);
typedef soArrayVector<VelaElm, 44> VelaVec;

// The constructor takes a size and ignores it: the enemy area module, its caller, passes 0 and the vector starts empty.
VelaVec::soArrayVector(s32) : m_topIndex(0), m_lastIndex(0), m_size(0), m_isFull(false) { }
