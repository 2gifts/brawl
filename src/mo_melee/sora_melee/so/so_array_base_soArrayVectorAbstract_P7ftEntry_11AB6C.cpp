#pragma force_active off
#include <so/so_array.h>
class ftEntry;
#include <new>

typedef ftEntry* VelaElm;

// This unit holds only the members defined below. The stand-in classes give the compiler the class shape
// it needs for them, so nothing else is emitted here.
template <>
class soArrayVectorAbstract<VelaElm> {
public:
    virtual void unitKey();
    virtual ~soArrayVectorAbstract();
};

soArrayVectorAbstract<VelaElm>::~soArrayVectorAbstract() { }
