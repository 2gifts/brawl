#pragma force_active off
#define WN_MARIO_FIREBALL_UNIT // BYTES: signed index, members set in the initializer list
#include <so/so_array_vector_ctor_unit.h>
#include <so/so_array_vector_ctor_unit.h>
#include <so/collision/so_collision.h>

// MATCH-ONLY: stand-in for the target vector: its vtable and members stay external.
template <>
class soArrayVector<clTarget, 6> : public soArrayVectorCtorUnitBase, public soArrayVectorCtorUnitCalc {
    s32 m_topIndex : sizeof(bit_width<6>) + 1;
    s32 m_lastIndex : sizeof(bit_width<6>) + 1;
    s32 m_size : sizeof(bit_width<6>) + 1;
    u32 m_isFull : 1;
    clTarget m_elements[6];

public:
    soArrayVector() : m_topIndex(0), m_lastIndex(0), m_size(0), m_isFull(false) { }
    virtual void unitKey();
    virtual ~soArrayVector();
};

class soCollisionSearchPart {
    s32 unk0;
    u32 m_data[6];
    soArrayVector<clTarget, 6> m_targets;
    s32 unk58;
    s32 unk5C;

public:
    soCollisionSearchPart();
    ~soCollisionSearchPart();
};


typedef soCollisionSearchPart VelaElm;
SO_ARRAY_VECTOR_ELEM_CTOR_UNIT(VelaElm, 1);

soCollisionSearchPart::soCollisionSearchPart() { }

soArrayVector<VelaElm, 1>::soArrayVector(s32 size, const VelaElm& element, s32) : m_topIndex(0), m_lastIndex(0), m_size(0), m_isFull(false) {
    size = soArrayVectorCalculator::resize(SO_ARRAY_VECTOR_ELEM_UNIT_CALC(*this), size, this->isEmpty(), this->isFull(),
                                           this->capacity(), this->getTopIndex(), this->getLastIndex());
    for (s32 i = 0; i < size; i++) {
        this->push(element);
    }
}

soArrayVector<VelaElm, 1>::~soArrayVector() { }
