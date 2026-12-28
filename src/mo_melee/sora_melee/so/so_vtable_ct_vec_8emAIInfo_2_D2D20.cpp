#pragma force_active off
#define WN_MARIO_FIREBALL_UNIT // BYTES: signed index, members set in the initializer list
#include <so/so_array_vector_ctor_unit.h>
class emAIInfo {
public:
    int m_unitIndex;
    int unk4;
    emAIInfo();
    ~emAIInfo();
};

typedef emAIInfo VelaElm;
SO_ARRAY_VECTOR_ELEM_CTOR_UNIT(VelaElm, 2);

emAIInfo::emAIInfo() : m_unitIndex(-2), unk4(-1) { }
emAIInfo::~emAIInfo() { }

soArrayVector<VelaElm, 2>::soArrayVector(s32 size, const VelaElm& element, s32) : m_topIndex(0), m_lastIndex(0), m_size(0), m_isFull(false) {
    size = soArrayVectorCalculator::resize(SO_ARRAY_VECTOR_ELEM_UNIT_CALC(*this), size, this->isEmpty(), this->isFull(),
                                           this->capacity(), this->getTopIndex(), this->getLastIndex());
    for (s32 i = 0; i < size; i++) {
        this->push(element);
    }
}

soArrayVector<VelaElm, 2>::~soArrayVector() { }
