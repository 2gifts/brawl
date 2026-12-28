#pragma force_active off
#include <types.h>

// MATCH-ONLY: only the name and size of the nested record are needed.
class itManager {
public:
    struct ItemInfo {
        u16 m_variation;
        u32 m_kind : 16;
    };
};

// MATCH-ONLY: stand-ins with the real layout. Their first virtual is defined nowhere, so no vtable or weak member
// comes out here.
template <class T, class I>
class soArrayListUnit;
template <>
class soArrayListUnit<itManager::ItemInfo, s8> {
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
class soArrayList<itManager::ItemInfo, 12> {
public:
    virtual void unitKey();
    virtual ~soArrayList();

private:
    u32 m_head;
    soArrayListUnit<itManager::ItemInfo, s8> m_units[12];
};

soArrayList<itManager::ItemInfo, 12>::~soArrayList() { }
