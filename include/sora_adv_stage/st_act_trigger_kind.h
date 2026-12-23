#pragma once

#include <types.h>

// HYPOTHESIS: the word at 0x8 of the adventure trigger callbacks. It is stored before the derived vtable, so it comes
// from a non-virtual base and not from a member of the derived class.
struct stActTriggerKind {
    u32 unk8;

    stActTriggerKind(u32 value) : unk8(value) { }
};
