#pragma force_active off
#include <so/so_array.h>
#include <so/templates/so_instance_unit.h>
class ftEntryEventObserver;

typedef soInstanceUnitFullProperty<ftEntryEventObserver*> VelaElm;

// This unit holds only the members defined below. The stand-in class gives the compiler the class shape
// it needs for them, so nothing else is emitted here.
template <>
class soArrayContractible<VelaElm> {
public:
    virtual void unitKey();
    virtual ~soArrayContractible();
};

soArrayContractible<VelaElm>::~soArrayContractible() { }
