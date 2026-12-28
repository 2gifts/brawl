#pragma force_active off
#include <so/so_array_vector_ctor_unit.h>

// MATCH-ONLY: stand-ins with the real layout. Their first virtuals are defined nowhere, so no vtable comes out here.
class soTransitionTermGroup {
    u32 m_data[5];

public:
    soTransitionTermGroup();
    ~soTransitionTermGroup();
};

template <>
class soArrayFixed<soTransitionTermGroup> {
public:
    virtual bool isNull() const;
    virtual soTransitionTermGroup& at(s32 index);
    virtual const soTransitionTermGroup& at(s32 index) const;
    virtual s32 size() const;
    bool isEmpty() const;
};

template <>
class soArrayVector<soTransitionTermGroup, 1> : public soArrayVectorDtorUnitBase, public soArrayVectorDtorUnitCalc {
    s32 m_topIndex : sizeof(bit_width<1>) + 1;
    s32 m_lastIndex : sizeof(bit_width<1>) + 1;
    s32 m_size : sizeof(bit_width<1>) + 1;
    u32 m_isFull : 1;
    soTransitionTermGroup m_elements[1];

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
soArrayVector<soTransitionTermGroup, 1>::soArrayVector(s32) : m_topIndex(0), m_lastIndex(0), m_size(0), m_isFull(false) { }

soArrayVector<soTransitionTermGroup, 1>::~soArrayVector() { }
s32 soArrayVector<soTransitionTermGroup, 1>::getTopIndex() const {
    return m_topIndex;
}
void soArrayVector<soTransitionTermGroup, 1>::setTopIndex(s32 index) {
    m_topIndex = index;
}
s32 soArrayVector<soTransitionTermGroup, 1>::getLastIndex() const {
    return m_lastIndex;
}
void soArrayVector<soTransitionTermGroup, 1>::setLastIndex(s32 index) {
    m_lastIndex = index;
}
soTransitionTermGroup& soArrayVector<soTransitionTermGroup, 1>::getArrayValueConst(s32 index) {
    return m_elements[index];
}
void soArrayVector<soTransitionTermGroup, 1>::onFull() {
    m_isFull = true;
}
void soArrayVector<soTransitionTermGroup, 1>::offFull() {
    m_isFull = false;
}
bool soArrayVector<soTransitionTermGroup, 1>::isFull() const {
    return m_isFull;
}
s32 soArrayVector<soTransitionTermGroup, 1>::capacity() const {
    return 1;
}
s32 soArrayVector<soTransitionTermGroup, 1>::size() const {
    return m_size;
}
void soArrayVector<soTransitionTermGroup, 1>::setSize(s32 size) {
    m_size = size;
}
bool soArrayFixed<soTransitionTermGroup>::isEmpty() const {
    return this->size() == 0;
}
