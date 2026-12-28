#pragma force_active off
#include <so/so_array_vector_ctor_unit.h>

class wnPikminPikmin;

// MATCH-ONLY: as SO_ARRAY_VECTOR_CTOR_UNIT, for the constructor that takes an int (the Pikmin troops manager calls it).
template <>
class soArrayVector<wnPikminPikmin*, 10> : public soArrayVectorCtorUnitBase, public soArrayVectorCtorUnitCalc {
    s32 m_topIndex : sizeof(bit_width<10>) + 1;
    s32 m_lastIndex : sizeof(bit_width<10>) + 1;
    s32 m_size : sizeof(bit_width<10>) + 1;
    u32 m_isFull : 1;
    wnPikminPikmin* m_elements[10];

public:
    soArrayVector(int flag);
    virtual void unitKey();
    virtual ~soArrayVector();
};

soArrayVector<wnPikminPikmin*, 10>::soArrayVector(int) : m_topIndex(0), m_lastIndex(0), m_size(0), m_isFull(false) { }
