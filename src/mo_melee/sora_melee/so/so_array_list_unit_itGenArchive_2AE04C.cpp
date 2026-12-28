#pragma force_active off
#include <types.h>

class itGenArchive;
// MATCH-ONLY: a stand-in for the list unit with its real layout.
template <class T, class I>
class soArrayListUnit;
template <>
class soArrayListUnit<itGenArchive*, s8> {
    bool m_isUsed : 1;
    u32 m_element;
    s8 m_prev;
    s8 m_next;

public:
    soArrayListUnit();
    ~soArrayListUnit();
};

soArrayListUnit<itGenArchive*, s8>::soArrayListUnit() : m_isUsed(false), m_prev(-1), m_next(-1) { }
soArrayListUnit<itGenArchive*, s8>::~soArrayListUnit() { }
