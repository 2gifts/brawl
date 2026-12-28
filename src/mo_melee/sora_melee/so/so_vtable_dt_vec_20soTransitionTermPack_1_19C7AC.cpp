#pragma force_active off
#include <so/so_array_vector_ctor_unit.h>

// MATCH-ONLY: stand-in element of the real size whose members are defined elsewhere.
class soTransitionTermPack {
    u32 m_data[5];

public:
    soTransitionTermPack();
    ~soTransitionTermPack();
};

typedef soTransitionTermPack VelaElm;
SO_ARRAY_VECTOR_CTOR_UNIT(VelaElm, 1);

// The size argument is ignored: the vector always starts empty.
soArrayVector<VelaElm, 1>::soArrayVector(s32) : m_topIndex(0), m_lastIndex(0), m_size(0), m_isFull(false) { }
