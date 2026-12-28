#pragma force_active off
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

// This unit holds only the members defined below. The stand-in classes give the compiler the class shape
// it needs for them, so nothing else is emitted here.
template <>
class soArrayVectorAbstract<VelaElm> {
public:
    virtual void unitKey();
    virtual ~soArrayVectorAbstract();
};

soArrayVectorAbstract<VelaElm>::~soArrayVectorAbstract() { }
