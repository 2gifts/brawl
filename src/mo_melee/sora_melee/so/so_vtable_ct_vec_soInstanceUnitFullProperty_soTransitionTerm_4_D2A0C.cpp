#pragma force_active off
#define SO_ATTRIBUTE_FLAG_TRIVIAL_DTOR
#define SO_INSTANCE_UNIT_EXTERNAL_FULL_PROPERTY_DTOR
#define SO_TRANSITION_TERM_DEFAULT_CTOR
#include <so/so_array_vector_ctor_unit.h>
#include <so/templates/so_instance_unit.h>
#include <so/templates/so_array_value_soTransitionTerm.h>

typedef soInstanceUnitFullProperty<soTransitionTerm> VelaElm;
template soInstanceUnitFullProperty<soTransitionTerm>::soInstanceUnitFullProperty();
SO_ARRAY_VECTOR_CTOR_DTOR_UNIT(VelaElm, 4);

// The size argument is ignored: the vector always starts empty and its units are default constructed in place.
soArrayVector<VelaElm, 4>::soArrayVector(s32) : m_topIndex(0), m_lastIndex(0), m_size(0), m_isFull(false) { }

soArrayVector<VelaElm, 4>::~soArrayVector() { }
