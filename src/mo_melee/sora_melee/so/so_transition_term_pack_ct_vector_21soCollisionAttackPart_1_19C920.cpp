#pragma force_active off
#define YK_STAGE_INLINE
#include <so/so_array_vector_ctor_unit.h>
#include <so/collision/templates/so_collision_attack_part.h>

// MATCH-ONLY: stand-ins for the argument table inside a term pack; its vtable stays external.
class acCmdArgConv;
template <class T> class soArrayContractibleTable;
struct VelaTableBase {
    virtual void unitKey();
    u32 m_elements;
    VelaTableBase() : m_elements(0) { }
};
template <>
class soArrayContractibleTable<const acCmdArgConv> : public VelaTableBase {
public:
    u32 m_size;
    u32 m_capacity;
    soArrayContractibleTable() : m_size(0), m_capacity(0) { }
    virtual void unitKey();
};

struct soTransitionTermPack {
    u32 unk0;
    soArrayContractibleTable<const acCmdArgConv> m_argList;
    soTransitionTermPack();
};

soTransitionTermPack::soTransitionTermPack() { }

typedef soCollisionAttackPart VelaElm;
SO_ARRAY_VECTOR_ELEM_CTOR_UNIT(VelaElm, 1);

soArrayVector<VelaElm, 1>::soArrayVector(s32 size, const VelaElm& element, s32) : m_topIndex(0), m_lastIndex(0), m_size(0), m_isFull(false) {
    size = soArrayVectorCalculator::resize(SO_ARRAY_VECTOR_ELEM_UNIT_CALC(*this), size, this->isEmpty(), this->isFull(),
                                           this->capacity(), this->getTopIndex(), this->getLastIndex());
    for (s32 i = 0; i < size; i++) {
        this->push(element);
    }
}
