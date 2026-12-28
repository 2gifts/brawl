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
template <>
class soArrayFixed<itManager::ItemInfo> {
public:
    virtual bool isNull() const;
    virtual itManager::ItemInfo& at(s32 index);
    virtual const itManager::ItemInfo& at(s32 index) const;
    virtual s32 size() const;
    bool isEmpty() const;
};

bool soArrayFixed<itManager::ItemInfo>::isEmpty() const {
    return this->size() == 0;
}
