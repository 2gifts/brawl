#pragma force_active off
#include <so/so_array_vector_ctor_unit.h>
#include <so/templates/so_instance_unit.h>
#include <so/templates/so_array_value_soTransitionTerm.h>

typedef soInstanceUnitFullProperty<soTransitionTerm> VelaElm;

// The element is built and destroyed by members that live in other units.
template <> soInstanceUnitFullProperty<soTransitionTerm>::soInstanceUnitFullProperty();
template <> soInstanceUnitFullProperty<soTransitionTerm>::~soInstanceUnitFullProperty();

SO_ARRAY_VECTOR_CTOR_DTOR_UNIT(VelaElm, 18);

// The size argument is ignored: the vector always starts empty.
soArrayVector<VelaElm, 18>::soArrayVector(s32) : m_topIndex(0), m_lastIndex(0), m_size(0), m_isFull(false) { }

soArrayVector<VelaElm, 18>::~soArrayVector() { }
