#pragma once
#include <StaticAssert.h>
#include <ac/ac_anim_cmd_impl.h>

// Motion transition identifier and its animation-command arguments.
// The argument-list type is verified by the Sonic dash constructor and RTTI.
struct soTransitionTermPack {
    u32 unk0;
    acCmdArgList unk4;
#ifdef SO_NULL_ELEMENT_DTOR_INLINE // MATCH-ONLY: the Null array units emit the inline destructor
    ~soTransitionTermPack() { }
#endif
};
static_assert(sizeof(soTransitionTermPack) == 20, "Class is wrong size!");
