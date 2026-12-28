#pragma force_active off
#include <types.h>

class itGenArchive;
// MATCH-ONLY: stand-ins with the real layout. Their first virtual is defined nowhere, so no vtable or weak member
// comes out here.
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

template <class T, s32 C>
class soArrayList;
template <>
class soArrayList<itGenArchive*, 3> {
public:
    virtual void unitKey();
    virtual ~soArrayList();

private:
    u32 m_head;
    soArrayListUnit<itGenArchive*, s8> m_units[3];
};

soArrayList<itGenArchive*, 3>::~soArrayList() { }
