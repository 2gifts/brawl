#pragma force_active off
#pragma RTTI off
#include <so/templates/so_instance_manager.h>
#include <new>

class soCollisionReflectorEventObserver;

typedef soInstanceManagerFullPropertyVector<soCollisionReflectorEventObserver*, 1> Mgr;

// This unit holds only adjustor thunks. The stand-in classes below give the compiler the class shape it
// needs to emit them; everything else they produce is weak, unreferenced and dropped by the linker.
struct ThunkUnitBase0 {
    virtual void unused0() { }
};
struct ThunkUnitBase1 {
    virtual void unused1() { }
};
struct ThunkUnitBase2 {
    virtual void getPriorityArray(soArray<soCollisionReflectorEventObserver**>&) { }
};
struct ThunkUnitBase3 {
    virtual soAttributeFlag getAttribute(s32) const { return soAttributeFlag(); }
    virtual void getAttributeArray(soAttributeFlag, soArray<soCollisionReflectorEventObserver**>&) { }
};

template <>
class soInstanceManagerFullPropertyVector<soCollisionReflectorEventObserver*, 1> : public ThunkUnitBase0, public ThunkUnitBase1, public ThunkUnitBase2, public ThunkUnitBase3 {
public:
    virtual soAttributeFlag getAttribute(s32) const;
    virtual void getAttributeArray(soAttributeFlag, soArray<soCollisionReflectorEventObserver**>&);
    virtual void getPriorityArray(soArray<soCollisionReflectorEventObserver**>&);
};

struct ThunkUnitEmit : public soInstanceManagerFullPropertyVector<soCollisionReflectorEventObserver*, 1> {
    ThunkUnitEmit() { }
};

typedef ThunkUnitEmit ThunkUnitEmitType;
__declspec(weak) void thunkUnitEmit(void* p);
void thunkUnitEmit(void* p) { new (p) ThunkUnitEmitType; }
