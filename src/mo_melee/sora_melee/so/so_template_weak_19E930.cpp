#pragma force_active off
#include <so/so_array_vector_ctor_unit.h>

// MATCH-ONLY: stand-ins with the real layout. Their key virtuals are defined nowhere in this unit, so no vtable or
// weak member comes out here.
class soTransitionTermGroup {
    u32 m_data[5];

public:
    soTransitionTermGroup();
    ~soTransitionTermGroup();
};

template <>
class soArrayVector<soTransitionTermGroup, 20> : public soArrayVectorDtorUnitBase, public soArrayVectorDtorUnitCalc {
    s32 m_topIndex : sizeof(bit_width<20>) + 1;
    s32 m_lastIndex : sizeof(bit_width<20>) + 1;
    s32 m_size : sizeof(bit_width<20>) + 1;
    u32 m_isFull : 1;
    soTransitionTermGroup m_elements[20];

public:
    soArrayVector(s32);
    virtual void unitKey();
    virtual ~soArrayVector();
    s32 getTopIndex() const;
    void setTopIndex(s32 index);
    s32 getLastIndex() const;
    void setLastIndex(s32 index);
    soTransitionTermGroup& getArrayValueConst(s32 index);
    void onFull();
    void offFull();
    bool isFull() const;
    s32 capacity() const;
    s32 size() const;
    void setSize(s32 size);
};

// The size argument is ignored: the vector always starts empty and its groups are default constructed in place.
soArrayVector<soTransitionTermGroup, 20>::soArrayVector(s32) : m_topIndex(0), m_lastIndex(0), m_size(0), m_isFull(false) { }

soArrayVector<soTransitionTermGroup, 20>::~soArrayVector() { }
s32 soArrayVector<soTransitionTermGroup, 20>::getTopIndex() const {
    return m_topIndex;
}
void soArrayVector<soTransitionTermGroup, 20>::setTopIndex(s32 index) {
    m_topIndex = index;
}
s32 soArrayVector<soTransitionTermGroup, 20>::getLastIndex() const {
    return m_lastIndex;
}
void soArrayVector<soTransitionTermGroup, 20>::setLastIndex(s32 index) {
    m_lastIndex = index;
}
soTransitionTermGroup& soArrayVector<soTransitionTermGroup, 20>::getArrayValueConst(s32 index) {
    return m_elements[index];
}
void soArrayVector<soTransitionTermGroup, 20>::onFull() {
    m_isFull = true;
}
void soArrayVector<soTransitionTermGroup, 20>::offFull() {
    m_isFull = false;
}
bool soArrayVector<soTransitionTermGroup, 20>::isFull() const {
    return m_isFull;
}
s32 soArrayVector<soTransitionTermGroup, 20>::capacity() const {
    return 20;
}
s32 soArrayVector<soTransitionTermGroup, 20>::size() const {
    return m_size;
}
void soArrayVector<soTransitionTermGroup, 20>::setSize(s32 size) {
    m_size = size;
}
