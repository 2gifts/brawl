#pragma once

#include <havok/hkBase.h>
#include <havok/hkVector4.h>

// Triangle and segment closest-point helpers (Havok hkCollideTriangleUtil). Static functions, no state.
// Parameter and result layouts are HYPOTHESIS until the callers are recovered.
#ifdef HK_COLLIDE_TRIANGLE_UTIL_INLINE_MODULO3
// The vertex table of hkCollideCapsuleUtil.o: predecessors at [0..2], successors at [2..4].
extern "C" const s8 lbl_805A47DC[];
#endif

struct hkCollideTriangleUtil {
    // Per-triangle cache read by hkCollideCapsuleUtil_calcTrianglePlaneDirections (0x14 bytes, written by
    // setupPointTriangleDistanceCache). HYPOTHESIS: the member names.
    struct PointTriangleDistanceCache {
        hkReal m_invEdgeLen[3]; // 0x00: 1/|v2-v1|, 1/|v0-v2|, 1/|v1-v0|
        hkReal m_invNormalLen;  // 0x0C: 1/|n|, n = (v2-v1) x (v0-v2)
        hkReal m_normalLen;     // 0x10: |n|
    };

    // Result record of closestLineSegLineSeg. hkCollideCapsuleUtilCapsVsTri reads the closest point on the first
    // segment at 0x00, the difference vector at 0x10 and the squared distance at 0x20 (0x30 bytes on its stack).
    // HYPOTHESIS: the names and the two fractions after the distance.
    struct ClosestLineSegLineSegResult {
        ClosestLineSegLineSegResult() {}
        hkVector4 m_closestPointA;         // 0x00
        hkVector4 m_closestAminusClosestB; // 0x10
        hkReal m_distanceSquared;          // 0x20
        hkReal m_fractionA;                // 0x24
        hkReal m_fractionB;                // 0x28
    };

    // Result of closestPointTriangle: the unit direction from the triangle to the point and the distance.
    // HYPOTHESIS: the names.
    struct ClosestPointTriangleResult {
        hkVector4 m_hitDirection; // 0x00
        hkReal m_distance;        // 0x10
    };

    // Closest points of the segments a..a+dA and b..b+dB. Returns a mask with bit 0 / bit 1 set when the closest
    // point of the first segment is its start / end (HYPOTHESIS from hkCollideCapsuleUtilCapsVsTri's use).
    static int closestLineSegLineSeg(const hkVector4& a, const hkVector4& dA, const hkVector4& b, const hkVector4& dB,
                                     ClosestLineSegLineSegResult& result);

    // Index helpers for the three triangle vertices: (i + 1) % 3 and (i + 2) % 3, read from a lookup table.
#ifdef HK_COLLIDE_TRIANGLE_UTIL_INLINE_MODULO3
    // Opt-in inline bodies for the units that inline them (hkGsk.o); hkCollideCapsuleUtil.o keeps the out-of-line
    // copies (the table holds the predecessors at [0..2] and the successors at [2..4]).
    static int getNextModulo3(int i) { return lbl_805A47DC[i + 2]; }
    static int getPrevModulo3(int i) { return lbl_805A47DC[i]; }
#else
    static int getNextModulo3(int i);
    static int getPrevModulo3(int i);
#endif

    // Closest point of the segment a..b to p, written to out (w is copied from the point, see the asm).
    // Returns 8 when a is closest, 4 when b is closest and 0 for an interior point. HYPOTHESIS: out is the point.
    // Cache for the closest point of a triangle (tri: three vertices, 16 bytes apart; the edges are taken from
    // vertex 1). cache.x, y, z: |a|^2, |c|^2, a.c divided by the Gram determinant; cache.w: |a x c|.
    static void setupClosestPointTriangleCache(const hkVector4* tri, hkVector4* cache);
    // Fills the distance cache of a triangle (three vertices, 16 bytes apart) for the point-triangle queries
    // (map name; the agents keep one per triangle).
    static void setupPointTriangleDistanceCache(const hkVector4* triangle, PointTriangleDistanceCache& cache);
    // Closest point of the triangle to the position, using the cache of setupClosestPointTriangleCache. Returns 0 when
    // the point projects into the triangle (the direction is then the face normal) and 1 for an edge or vertex.
    static int closestPointTriangle(const hkVector4& position, const hkVector4* tri, const hkVector4& cache,
                                    ClosestPointTriangleResult& result);
    static int closestPointLineSeg(const hkVector4& p, const hkVector4& a, const hkVector4& b, hkVector4& out);
};
