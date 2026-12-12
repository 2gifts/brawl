#pragma once

#include <types.h>

// HYPOTHESIS: an eight-byte tag object of two words. The original builds two of them as file-local statics, (0xff, 0)
// and (0xff, 1), in the adventure item box unit (the same pairs as st_adv_versus_item_drop and mu_adv_result);
// nothing reads them, they only make the static initializer of the file.
struct grAdventureNewItemBoxUnk8 {
    int unk0;
    int unk4;
    grAdventureNewItemBoxUnk8(int a, int b) : unk0(a), unk4(b) { }
};
