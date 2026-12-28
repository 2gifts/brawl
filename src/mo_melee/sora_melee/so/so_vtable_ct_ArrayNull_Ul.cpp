#pragma force_active off
#include <types.h>

// MATCH-ONLY: stand-in whose first virtual is defined nowhere, so the vtable stays external.
template <class T>
class soArrayNull;
template <>
class soArrayNull<u32> {
public:
    soArrayNull();
    virtual void unitKey();
    virtual ~soArrayNull();
};

soArrayNull<u32>::soArrayNull() { }
