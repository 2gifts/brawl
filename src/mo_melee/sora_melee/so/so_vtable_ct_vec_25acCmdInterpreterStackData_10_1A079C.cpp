#pragma force_active off
#include <so/so_array_vector_ctor_unit.h>

class acAnimCmdConv;
// MATCH-ONLY: a copy of ac/ac_cmd_interpreter.h's record whose 0.0f is the shared constant of another unit.
extern const float lbl_27_rodata_2708;
struct acCmdInterpreterStackData {
    s32 kind;
    s32 intData;
    bool boolData;
    const acAnimCmdConv* addressData;
    float floatData;
    acCmdInterpreterStackData() : kind(-1), intData(0), boolData(false), addressData(0), floatData(lbl_27_rodata_2708) { }
};

typedef acCmdInterpreterStackData VelaElm;
SO_ARRAY_VECTOR_CTOR_UNIT(VelaElm, 10);

// The size argument is ignored: the vector always starts empty and its elements are default constructed in place.
soArrayVector<VelaElm, 10>::soArrayVector(s32) : m_topIndex(0), m_lastIndex(0), m_size(0), m_isFull(false) { }
