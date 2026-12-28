#pragma force_active off
#include <so/so_array_vector_ctor_unit.h>

extern const float lbl_27_rodata_2708; // the shared constants of another unit
extern const float lbl_27_rodata_270C;

// MATCH-ONLY: a copy of so_array_value_wnPikminPikminOwnerInfo.h's record that reads the shared constants.
class wnPikminPikminOwnerInfo {
public:
    float unk0[2];
    float unk8;
    union { u32 unkc; struct { u8 unkc, unkd, unke, unkf; } bytes; struct { u32 condition : 5; u32 rest : 27; } bits; } unkc;

    wnPikminPikminOwnerInfo() {
        unk0[0] = lbl_27_rodata_2708;
        unk0[1] = lbl_27_rodata_2708;
        unk8 = lbl_27_rodata_270C;
        unkc.bits.condition = 31;
        unkc.bytes.unkd = 0;
    }
    ~wnPikminPikminOwnerInfo() { }
};

typedef wnPikminPikminOwnerInfo VelaElm;
SO_ARRAY_VECTOR_CTOR_DTOR_UNIT(VelaElm, 36);

// The size argument is ignored: the vector always starts empty (Fighter Pikmin passes a zero argument).
soArrayVector<VelaElm, 36>::soArrayVector(s32) : m_topIndex(0), m_lastIndex(0), m_size(0), m_isFull(false) { }

soArrayVector<VelaElm, 36>::~soArrayVector() { }
