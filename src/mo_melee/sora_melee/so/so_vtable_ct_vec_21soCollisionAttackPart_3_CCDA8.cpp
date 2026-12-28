#pragma force_active off
#define SO_COLLISION_PART_ELEMENT_CTOR
#define SO_ATTACK_DATA_SHARED_ONE lbl_27_rodata_F00
#define WN_MARIO_FIREBALL_UNIT // BYTES: signed index, members set in the initializer list
#include <so/so_array_vector_ctor_unit.h>
#include <so/so_array_vector_ctor_unit.h>
#include <so/collision/so_collision.h>

// MATCH-ONLY: stand-in for the target vector: its vtable and members stay external.
template <>
class soArrayVector<clTarget, 7> : public soArrayVectorCtorUnitBase, public soArrayVectorCtorUnitCalc {
    s32 m_topIndex : sizeof(bit_width<7>) + 1;
    s32 m_lastIndex : sizeof(bit_width<7>) + 1;
    s32 m_size : sizeof(bit_width<7>) + 1;
    u32 m_isFull : 1;
    clTarget m_elements[7];

public:
    soArrayVector() : m_topIndex(0), m_lastIndex(0), m_size(0), m_isFull(false) { }
    virtual void unitKey();
    virtual ~soArrayVector();
};

#include <revolution/gx.h>
#include <so/collision/so_collision_attack_part.h>

typedef soCollisionAttackPart VelaElm;
SO_ARRAY_VECTOR_ELEM_CTOR_UNIT(VelaElm, 3);

soCollisionAttackPart::soCollisionAttackPart() : m_attackData() { }

soArrayVector<VelaElm, 3>::soArrayVector(s32 size, const VelaElm& element, s32) : m_topIndex(0), m_lastIndex(0), m_size(0), m_isFull(false) {
    size = soArrayVectorCalculator::resize(SO_ARRAY_VECTOR_ELEM_UNIT_CALC(*this), size, this->isEmpty(), this->isFull(),
                                           this->capacity(), this->getTopIndex(), this->getLastIndex());
    for (s32 i = 0; i < size; i++) {
        this->push(element);
    }
}
