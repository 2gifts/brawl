// The out-of-line soDamage constructor that the soArrayVector<soDamage> units call (so_vtable_ct_vec_8soDamage_1_D2FF0.cpp).
#define SO_ARRAY_ELEMENT_CTOR
#include <so/templates/so_damage.h>

// BYTES: the earlier array units also load this constant.
extern "C" const float lbl_27_rodata_F00;

soDamage::soDamage() {
    unk60 = lbl_27_rodata_F00;
    unk64 = lbl_27_rodata_F00;
    unk68 = lbl_27_rodata_F00;
    unk74 = unk74 & ~0x1F; // HYPOTHESIS: five flag bits of the word at 0x74 are cleared
}

extern "C" const float lbl_27_rodata_F00 = 1.0f;
