#pragma force_active off
#pragma RTTI off
#define SO_INSTANCE_MANAGER_EXTERNAL_SIZE
#define SO_INSTANCE_MANAGER_EXTERNAL_AT
#define SO_INSTANCE_MANAGER_EXTERNAL_FREE_ID
#define SO_INSTANCE_MANAGER_EXTERNAL_IS_CONTAIN
#include <so/templates/so_array_value_soAnimCmdControlUnit.h>
#include <so/templates/so_instance_manager.h>
class soAnimCmdControlUnit;

#include <new>

typedef soInstanceManagerFullPropertyVector<soAnimCmdControlUnit, 11> Mgr;

// This unit holds only adjustor thunks. The stand-in classes below give the compiler the class shape it
// needs to emit them; everything else they produce is weak, unreferenced and dropped by the linker.
struct ThunkUnitBase0 {
    virtual void unused0() { }
};
struct ThunkUnitBase1 {
    virtual void unused1() { }
};
struct ThunkUnitBase2 {
    virtual void getPriorityArray(soArray<soAnimCmdControlUnit*>&) { }
};
struct ThunkUnitBase3 {
    virtual soAttributeFlag getAttribute(s32) const { return soAttributeFlag(); }
    virtual void getAttributeArray(soAttributeFlag, soArray<soAnimCmdControlUnit*>&) { }
};

template <>
class soInstanceManagerFullPropertyVector<soAnimCmdControlUnit, 11> : public ThunkUnitBase0, public ThunkUnitBase1, public ThunkUnitBase2, public ThunkUnitBase3 {
public:
    virtual soAttributeFlag getAttribute(s32) const;
    virtual void getAttributeArray(soAttributeFlag, soArray<soAnimCmdControlUnit*>&);
    virtual void getPriorityArray(soArray<soAnimCmdControlUnit*>&);
};

struct ThunkUnitEmit : public soInstanceManagerFullPropertyVector<soAnimCmdControlUnit, 11> {
    ThunkUnitEmit() { }
};

typedef ThunkUnitEmit ThunkUnitEmitType;
__declspec(weak) void thunkUnitEmit(void* p);
void thunkUnitEmit(void* p) { new (p) ThunkUnitEmitType; }
