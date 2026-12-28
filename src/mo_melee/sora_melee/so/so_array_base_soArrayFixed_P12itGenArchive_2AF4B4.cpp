#pragma force_active off
#include <so/so_array.h>
class itGenArchive;
#include <new>

typedef itGenArchive* VelaElm;
typedef soArrayList<VelaElm, 3> VelaList;

// This unit holds only the members defined below. The stand-in classes give the compiler the class shape
// it needs for them, so nothing else is emitted here.
template <>
class soArrayFixed<VelaElm> {
public:
    virtual void unitKey();
    virtual void entry1();
    virtual void entry2();
    virtual s32 size() const;
    bool isEmpty() const;
};

bool soArrayFixed<VelaElm>::isEmpty() const { return this->size() == 0; }
