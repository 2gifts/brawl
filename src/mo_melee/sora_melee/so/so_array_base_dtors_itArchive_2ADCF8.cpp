#pragma force_active off
#include <types.h>

class itArchive;
// MATCH-ONLY: stand-ins with the real layout. Their first virtual is defined nowhere, so no vtable or weak member
// comes out here.
template <class T>
class soArrayFixed;
template <class T>
class soArrayContractible;
template <class T>
class soArray;
template <>
class soArrayFixed<itArchive*> {
public:
    virtual void unitKey();
    virtual ~soArrayFixed();
};

template <>
class soArrayContractible<itArchive*> {
public:
    virtual void unitKey();
    virtual ~soArrayContractible();
};

template <>
class soArray<itArchive*> {
public:
    virtual void unitKey();
    virtual ~soArray();
};

soArrayFixed<itArchive*>::~soArrayFixed() { }
soArrayContractible<itArchive*>::~soArrayContractible() { }
soArray<itArchive*>::~soArray() { }
