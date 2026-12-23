// soCollisionHitData of the copy layout (split from so_collision_hit_part.h: a unit can include the hit record
// types without the array templates of the hit part).
#pragma once

#include <StaticAssert.h>
#include <mt/mt_vector.h>
#include <types.h>

// HYPOTHESIS: the part of a hit sphere that both of its forms begin with. The stage RELs set its shape type as the top bit
// of the byte at 0x1c and copy it into the simple form with its implicit assignment (the positions as words, the size,
// the whole shape byte).
struct soCollisionHitSphere {
    Vec3f m_startOffsetPos;
    Vec3f m_endOffsetPos;
    float m_size;
#ifdef SO_COLLISION_HIT_DATA_FLAG_WORD // opt-in: the whole flag word, as in so_collision_hit_part.h, for a unit that fills one
    unsigned int m_nodeIndex : 9;
    unsigned int m_part : 2;
    unsigned int m_height : 2;
    unsigned int m_0x1c_3 : 2;
    unsigned int m_shapeType : 1; // soCollision::ShapeType
    unsigned int m_0x1c_1 : 16;
#else
    u8 m_shapeType : 1; // soCollision::ShapeType
#endif
};
static_assert(sizeof(soCollisionHitSphere) == 32, "Class is wrong size!");

struct soCollisionHitData : soCollisionHitSphere {
    enum Height {
        Height_Low = 0x1,
        Height_Center = 0x2,
        Height_High = 0x3,
    };

    // MATCH-ONLY: aggregate positions and the flag word preserve the original bitwise copy.
    soCollisionHitData& operator=(const soCollisionHitData& other) {
        union DataWords { u32 words[8]; };
        *(DataWords*)this = *(const DataWords*)&other;
        return *this;
    }

    struct Simple : soCollisionHitSphere {
        Height m_height;
        unsigned int m_nodeIndex;

        Simple& operator=(const soCollisionHitSphere& sphere) {
            soCollisionHitSphere::operator=(sphere);
            return *this;
        }
    };
    static_assert(sizeof(Simple) == 40, "Class is wrong size!");

};
static_assert(sizeof(soCollisionHitData) == 32, "Class is wrong size!");
