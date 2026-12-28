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
template <class T>
class soArrayFixed;
template <class T>
class soArrayContractible;
template <class T>
class soArray;
template <>
class soArrayFixed<itManager::ItemInfo> {
public:
    virtual void unitKey();
    virtual ~soArrayFixed();
};

template <>
class soArrayContractible<itManager::ItemInfo> {
public:
    virtual void unitKey();
    virtual ~soArrayContractible();
};

template <>
class soArray<itManager::ItemInfo> {
public:
    virtual void unitKey();
    virtual ~soArray();
};

soArrayFixed<itManager::ItemInfo>::~soArrayFixed() { }
soArrayContractible<itManager::ItemInfo>::~soArrayContractible() { }
soArray<itManager::ItemInfo>::~soArray() { }
