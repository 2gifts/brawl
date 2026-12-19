// Verified copy layout for the abstract-template instantiation.
#pragma once

#include <StaticAssert.h>
#include <mt/mt_vector.h>
#include <so/so_array.h>
#include <so/collision/so_collision.h>
#include <types.h>

#include <so/collision/templates/so_collision_hit_data.h>

class soCollisionHitPart {
    int m_status;
    u32 unk4;
    soCollisionHitData m_hitData;
    soArrayVector<clTarget, 6> m_clTargetArrayVector;
    u8 unk64;
    u8 unk65;

public:
#ifdef YK_STAGE_FULL
    soCollisionHitPart() { } // the stage RELs emit the default constructor themselves (only the clTarget array is constructed)
#else
    soCollisionHitPart();
#endif
    soCollisionHitPart(soCollision::Category selfCategory, u32 opponentCategory);
    ~soCollisionHitPart();
};
static_assert(sizeof(soCollisionHitPart) == 0x68, "Class is wrong size!");
