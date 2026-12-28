#pragma force_active off
#pragma RTTI off
#include <types.h>
#include <new>
#include <so/templates/so_array_value_soOtherAnim.h>

template <class T> class soArrayVectorAbstract;

struct ThunkUnitA { virtual void a0() { } };
struct ThunkUnitB { virtual void substitution(s32, s32) { } };

template <>
class soArrayVectorAbstract<soOtherAnim> : public ThunkUnitA, public ThunkUnitB {
public:
    virtual void substitution(s32, s32);
};

struct ThunkUnitEmit : public soArrayVectorAbstract<soOtherAnim> {
    ThunkUnitEmit() { }
};
__declspec(weak) void thunkUnitEmit(void* p);
void thunkUnitEmit(void* p) { new (p) ThunkUnitEmit; }
