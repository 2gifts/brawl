#pragma force_active off
#include <types.h>

class itArchive;
// MATCH-ONLY: a stand-in for the list unit with its real layout.
template <class T, class I>
class soArrayListUnit;
template <>
class soArrayListUnit<itArchive*, s16> {
    bool m_isUsed : 1;
    u32 m_element;
    s16 m_prev;
    s16 m_next;

public:
    soArrayListUnit();
    ~soArrayListUnit();
};

soArrayListUnit<itArchive*, s16>::soArrayListUnit() : m_isUsed(false), m_prev(-1), m_next(-1) { }
soArrayListUnit<itArchive*, s16>::~soArrayListUnit() { }
