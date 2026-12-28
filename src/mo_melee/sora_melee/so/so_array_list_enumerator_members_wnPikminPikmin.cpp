#pragma force_active off
#include <types.h>

class wnPikminPikmin;
// MATCH-ONLY: stand-ins with the real layout. Their first virtual is defined nowhere, so no vtable or weak member
// comes out here.
template <class T, class I>
class soArrayListEnumerator;
struct soArrayListEnumeratorUnit {
    u32 m_flags;
    wnPikminPikmin* m_element;
    s8 m_prev;
    s8 m_next;
};
template <>
class soArrayListEnumerator<wnPikminPikmin*, s8> {
    virtual bool isNull() const;

public:
    virtual bool next();
    virtual bool hasNext() const;
    bool isEnd() const;
    wnPikminPikmin*& getCurrent() const;

private:
    u32 m_unk4;
    soArrayListEnumeratorUnit* m_units;
    s32 m_next;
};

bool soArrayListEnumerator<wnPikminPikmin*, s8>::next() {
    if (!hasNext()) {
        m_next = -1;
        return false;
    }
    m_next = m_units[m_next].m_next;
    return true;
}
bool soArrayListEnumerator<wnPikminPikmin*, s8>::hasNext() const {
    return m_units[m_next].m_next >= 0;
}
wnPikminPikmin*& soArrayListEnumerator<wnPikminPikmin*, s8>::getCurrent() const {
    return m_units[m_next].m_element;
}
bool soArrayListEnumerator<wnPikminPikmin*, s8>::isEnd() const {
    return m_next < 0;
}
