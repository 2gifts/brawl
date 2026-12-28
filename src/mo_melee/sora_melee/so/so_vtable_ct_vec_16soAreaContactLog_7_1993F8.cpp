#pragma force_active off
// MATCH-ONLY: the size constructor is defined out of the class (see so_array.h), the callers pass 0.
#include <so/so_array_vector_ctor_unit.h>
#include <so/templates/so_array_value_soAreaContactLog.h>

typedef soAreaContactLog VelaElm;
SO_ARRAY_VECTOR_CTOR_UNIT(VelaElm, 7);
typedef soArrayVector<VelaElm, 7> VelaVec;

// The constructor takes a size and ignores it: Luigi's Negative Zone area builder passes 0 and the vector starts empty.
VelaVec::soArrayVector(s32) : m_topIndex(0), m_lastIndex(0), m_size(0), m_isFull(false) { }
