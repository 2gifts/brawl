#pragma once

#include <StaticAssert.h>
#include <mt/mt_vector.h>
#include <types.h>

struct grFixedPath {
    u16 m_offsetToNextEntry;
    Vec3f* m_data; // the points of the path
    u8 unk8[0x38];
};
static_assert(sizeof(grFixedPath) == 0x40, "Class is the wrong size!");

class grFixedPathCollection {
public:
    u32 m_count;
    grFixedPath* m_paths;
    u8 unk8[0x18];
    grFixedPath m_pathData[]; // UBFIX: C99 flexible array member

    void relocation();
};
// TODO size assertion
