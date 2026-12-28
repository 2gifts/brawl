#pragma force_active off
#include <types.h>

class BaseItem;
// MATCH-ONLY: a stand-in for the list unit with its real layout.
template <class T, class I>
class soArrayListUnit;
template <>
class soArrayListUnit<BaseItem*, s8> {
    bool m_isUsed : 1;
    u32 m_element;
    s8 m_prev;
    s8 m_next;

public:
    soArrayListUnit();
    ~soArrayListUnit();
};

soArrayListUnit<BaseItem*, s8>::soArrayListUnit() : m_isUsed(false), m_prev(-1), m_next(-1) { }
soArrayListUnit<BaseItem*, s8>::~soArrayListUnit() { }
