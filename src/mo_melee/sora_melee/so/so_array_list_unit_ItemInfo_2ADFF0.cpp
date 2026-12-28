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

// MATCH-ONLY: a stand-in for the list unit with its real layout.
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

soArrayListUnit<itManager::ItemInfo, s8>::soArrayListUnit() : m_isUsed(false), m_prev(-1), m_next(-1) { }
soArrayListUnit<itManager::ItemInfo, s8>::~soArrayListUnit() { }
