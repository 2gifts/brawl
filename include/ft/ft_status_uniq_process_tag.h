#pragma once

#include <StaticAssert.h>
#include <types.h>

// HYPOTHESIS: an eight-byte tag object of two words. The original builds two of them as file-local statics,
// (0xff, 0) and (0xff, 1), ahead of the status instance in several sora_melee status units (the same tags as
// ftWarioUnk8 / ftRobotUnk8); nothing reads them, they only shape each unit's static initializer.
struct ftStatusUniqProcessTag {
    u32 m_0;
    u32 m_4;
    ftStatusUniqProcessTag(u32 first, u32 second) : m_0(first), m_4(second) { }
};
static_assert(sizeof(ftStatusUniqProcessTag) == 8, "Status tag extent");
