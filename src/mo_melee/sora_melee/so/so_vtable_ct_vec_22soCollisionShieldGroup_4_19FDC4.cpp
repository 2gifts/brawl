#pragma force_active off
#include <so/so_array_vector_ctor_unit.h>
#include <so/collision/so_collision_shield_group.h>

typedef soCollisionShieldGroup VelaElm;
SO_ARRAY_VECTOR_CTOR_DTOR_UNIT(VelaElm, 4);

soArrayVector<VelaElm, 4>::soArrayVector(s32 size, s32) : m_topIndex(0), m_lastIndex(0), m_size(size), m_isFull(false) {
    soArrayVectorCalculator::postInitialize(SO_ARRAY_VECTOR_DTOR_UNIT_CALC(*this), size, 4);
}

soArrayVector<VelaElm, 4>::~soArrayVector() { }
