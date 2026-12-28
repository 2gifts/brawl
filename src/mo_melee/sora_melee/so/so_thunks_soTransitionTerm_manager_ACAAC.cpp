#pragma force_active off
#pragma RTTI off
#include <so/so_array.h>
#include <so/templates/so_instance_unit.h>
#include <new>

// This unit holds only adjustor thunks. The stand-in classes below give the compiler the class shape it
// needs to emit them; everything else they produce is weak, unreferenced and dropped by the linker.
class soTransitionTerm;
template <class T>
class soInstanceUnitFullProperty;

struct ThunkUnitBase0 {
    virtual void unused0() { }
};
struct ThunkUnitBase1 {
    virtual void substitution(s32, s32) { }
};
struct ThunkUnitBase2 {
    virtual soAttributeFlag getAttribute(s32) const { return soAttributeFlag(0); }
    virtual void getAttributeArray(soAttributeFlag, soArray<soTransitionTerm*>&) { }
};

typedef soInstanceUnitFullProperty<soTransitionTerm>* VelaElm;

template <>
class soArrayVectorAbstract<VelaElm> : public ThunkUnitBase0, public ThunkUnitBase1 {
public:
    soArrayVectorAbstract() { }
    inline virtual void substitution(s32, s32);
};

template <class T>
class soInstanceManagerFullPropertyEccentric;
template <>
class soInstanceManagerFullPropertyEccentric<soTransitionTerm> : public ThunkUnitBase0, public ThunkUnitBase2 {
public:
    soInstanceManagerFullPropertyEccentric() { }
    inline virtual soAttributeFlag getAttribute(s32) const;
    inline virtual void getAttributeArray(soAttributeFlag, soArray<soTransitionTerm*>&);
};

typedef soArrayVectorAbstract<VelaElm> ThunkUnitEmitA;
typedef soInstanceManagerFullPropertyEccentric<soTransitionTerm> ThunkUnitEmitB;
__declspec(weak) void thunkUnitEmitA(void* p);
__declspec(weak) void thunkUnitEmitB(void* p);
void thunkUnitEmitA(void* p) { new (p) ThunkUnitEmitA; }
void thunkUnitEmitB(void* p) { new (p) ThunkUnitEmitB; }
