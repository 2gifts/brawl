#pragma force_active off
#pragma RTTI off
#include <so/so_array.h>
#include <so/templates/so_instance_unit.h>
class soCollisionReflectorEventObserver;
#include <new>

typedef soArrayVector<soInstanceUnitFullProperty<soCollisionReflectorEventObserver*>, 1> Vec;

// This unit holds only adjustor thunks. The stand-in classes below give the compiler the class shape it
// needs to emit them; everything else they produce is weak, unreferenced and dropped by the linker.
struct ThunkUnitBase0 {
    virtual void unused0() { }
};
struct ThunkUnitBase1 {
    virtual void substitution(s32, s32) { }
    virtual void onFull() { }
    virtual void offFull() { }
    virtual void setTopIndex(s32) { }
    virtual void setLastIndex(s32) { }
    virtual ~ThunkUnitBase1() { }
};

template <>
class soArrayVectorAbstract<soInstanceUnitFullProperty<soCollisionReflectorEventObserver*> > : public ThunkUnitBase0, public ThunkUnitBase1 {
public:
    virtual void substitution(s32, s32);
};

template <>
class soArrayVector<soInstanceUnitFullProperty<soCollisionReflectorEventObserver*>, 1> : public soArrayVectorAbstract<soInstanceUnitFullProperty<soCollisionReflectorEventObserver*> > {
public:
    soArrayVector() { }
    inline virtual void onFull();
    inline virtual void offFull();
    inline virtual void setTopIndex(s32);
    inline virtual void setLastIndex(s32);
    inline virtual ~soArrayVector();
};

typedef soArrayVector<soInstanceUnitFullProperty<soCollisionReflectorEventObserver*>, 1> ThunkUnitEmitType;
__declspec(weak) void thunkUnitEmit(void* p);
void thunkUnitEmit(void* p) { new (p) ThunkUnitEmitType; }
