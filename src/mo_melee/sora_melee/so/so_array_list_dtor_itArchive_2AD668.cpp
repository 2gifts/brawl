#pragma force_active off
#include <types.h>

class itArchive;
// MATCH-ONLY: stand-ins with the real layout. Their first virtual is defined nowhere, so no vtable or weak member
// comes out here.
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

template <class T, s32 C>
class soArrayList;
template <>
class soArrayList<itArchive*, 128> {
public:
    virtual void unitKey();
    virtual ~soArrayList();

private:
    u32 m_head[2];
    soArrayListUnit<itArchive*, s16> m_units[128];
};

soArrayList<itArchive*, 128>::~soArrayList() { }
