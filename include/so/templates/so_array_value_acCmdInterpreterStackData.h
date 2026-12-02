#pragma once

#include <StaticAssert.h>
#include <types.h>

// Local copy layout used only by abstract array instantiations; SDK unchanged.
// HYPOTHESIS: field grouping follows copies; field meanings remain unknown.
class acCmdInterpreterStackData {
public:
    u32 unk0;
    u32 unk4;
    u8 unk8;
    u32 unkc;
    float unk10;
#ifdef SO_ACCMD_STACKDATA_CTOR // MATCH-ONLY: the static null element of soArrayNull is constructed
    acCmdInterpreterStackData() : unk0(-1), unk4(0), unk8(0), unkc(0), unk10(0.0f) { }
#endif
};
static_assert(sizeof(acCmdInterpreterStackData) == 20, "Class is wrong size!");
