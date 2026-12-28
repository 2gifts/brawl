#pragma force_active off
#pragma RTTI off
#define IT_GENERAL_FLAG_OOL // BYTES: the element constructors stay out of line
#define IT_GENERAL_FLAG_DEFAULT
#define IT_GENERAL_FLAG_DTOR
#define WN_MARIO_FIREBALL_UNIT // BYTES: the fill constructor counts with a signed index and initializes the members in its initializer list
#include <so/so_array.h>
#include <new>

// The element constructor and destructor are out of line (the array code constructs through __construct_array).
template <typename T>
soGeneralFlag<T>::soGeneralFlag() : flag(0) { }
template <typename T>
soGeneralFlag<T>::soGeneralFlag(T init) : flag(init) { }
template <typename T>
soGeneralFlag<T>::~soGeneralFlag() { }

typedef soGeneralFlag<s32> VelaElm;
typedef soArrayVector<VelaElm, 7> VelaVec;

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
