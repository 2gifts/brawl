#pragma force_active off
#include <types.h>

class itGenArchive;
// MATCH-ONLY: stand-ins with the real layout. Their first virtual is defined nowhere, so no vtable or weak member
// comes out here.
template <class T>
class soArrayFixed;
template <class T>
class soArrayContractible;
template <class T>
class soArray;
template <>
class soArrayFixed<itGenArchive*> {
public:
    virtual void unitKey();
    virtual ~soArrayFixed();
};

template <>
class soArrayContractible<itGenArchive*> {
public:
    virtual void unitKey();
    virtual ~soArrayContractible();
};

template <>
class soArray<itGenArchive*> {
public:
    virtual void unitKey();
    virtual ~soArray();
};

soArrayFixed<itGenArchive*>::~soArrayFixed() { }
soArrayContractible<itGenArchive*>::~soArrayContractible() { }
soArray<itGenArchive*>::~soArray() { }
