#pragma force_active off
#include <so/so_array.h>
#include <so/templates/so_instance_unit.h>
#include <so/templates/so_array_value_soArticleEventObserver.h>
#include <new>

typedef soInstanceUnitFullProperty<soArticleEventObserver*> VelaElm;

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
