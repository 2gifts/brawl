#pragma force_active off
#pragma RTTI off
#include <so/so_array.h>
class BaseItem;
#include <new>

typedef BaseItem* VelaElm;
typedef soArrayVector<VelaElm, 1> VelaVec;

// This unit holds only adjustor thunks. The stand-in classes below give the compiler the class shape it
// needs to emit them; everything else they produce is weak, unreferenced and dropped by the linker.
struct ThunkUnitBase0 {
    virtual void unused0() { }
};
struct ThunkUnitBase1 {
    virtual ~ThunkUnitBase1() { }
};

template <>
class soArrayVectorAbstract<VelaElm> : public ThunkUnitBase0, public ThunkUnitBase1 {
public:
    soArrayVectorAbstract() { }
    inline virtual ~soArrayVectorAbstract();
};

typedef soArrayVectorAbstract<VelaElm> ThunkUnitEmitType;
__declspec(weak) void thunkUnitEmit(void* p);
void thunkUnitEmit(void* p) { new (p) ThunkUnitEmitType; }
