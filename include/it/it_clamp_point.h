#pragma once

#include <mt/mt_vector.h>

// Componentwise clamp of a point to [lo, hi] with paired-single selects (x/y as a pair, z alone).
static inline void itClampPoint(register Vec3f* out, register const Vec3f* v, register const Vec3f* lo, register const Vec3f* hi) {
#ifdef IT_CLAMP_POINT_Z_FIRST
    // BYTES: opt-in; the same text with the halves declared the other way round (BaseItem::searchTarget).
    register float diffZ, hiZ, loZ, z, vZ, diffXY, vXY, loXY, xy, hiXY;
#else
    register float xy, diffXY, loXY, diffZ, z, vZ, hiZ, hiXY, loZ, vXY;
#endif
    // clang-format off
    asm {
        psq_l  vXY, Vec3f.m_x(v), 0, 0
        psq_l  loXY, Vec3f.m_x(lo), 0, 0
        ps_sub diffXY, vXY, loXY
        psq_l  vZ, Vec3f.m_z(v), 1, 0
        psq_l  loZ, Vec3f.m_z(lo), 1, 0
        ps_sel xy, diffXY, vXY, loXY
        psq_l  hiXY, Vec3f.m_x(hi), 0, 0
        ps_sub diffZ, vZ, loZ
        ps_sub diffXY, xy, hiXY
        psq_l  hiZ, Vec3f.m_z(hi), 1, 0
        ps_sel z, diffZ, vZ, loZ
        ps_sub diffZ, z, hiZ
        ps_sel xy, diffXY, hiXY, xy
        ps_sel z, diffZ, hiZ, z
        psq_st z, Vec3f.m_z(out), 1, 0
        psq_st xy, Vec3f.m_x(out), 0, 0
    }
    // clang-format on
}
