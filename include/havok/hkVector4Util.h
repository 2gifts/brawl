#pragma once

#include <havok/hkTransform.h>

// Vector helpers on arrays (Havok hkVector4Util). Only the members a written caller needs are declared.
struct hkVector4Util {
    // vOut[i] = t * (vIn[i].xyz, 1) for i < numVectors (out-of-line copy in hkCollideCapsuleUtil.o, not written yet).
    // HYPOTHESIS: the lane layout of the result (the caller reads x, y, z and w of each output).
    static void mul4xyz1Points(const hkTransform& t, const hkVector4* vIn, int numVectors, hkVector4* vOut);
};

// Havok's hkTransform assignment: all four columns are read before any is written.
static inline void hkVector4Util_copyTransform(hkTransform& out, const hkTransform& t) {
    hkVector4 c0, c1, c2, tr;
    c0.x = t.m_rotation.m_col0.x; c0.y = t.m_rotation.m_col0.y; c0.z = t.m_rotation.m_col0.z; c0.w = t.m_rotation.m_col0.w;
    c1.x = t.m_rotation.m_col1.x; c1.y = t.m_rotation.m_col1.y; c1.z = t.m_rotation.m_col1.z; c1.w = t.m_rotation.m_col1.w;
    c2.x = t.m_rotation.m_col2.x; c2.y = t.m_rotation.m_col2.y; c2.z = t.m_rotation.m_col2.z; c2.w = t.m_rotation.m_col2.w;
    tr.x = t.m_translation.x; tr.y = t.m_translation.y; tr.z = t.m_translation.z; tr.w = t.m_translation.w;
    out.m_rotation.m_col0.x = c0.x; out.m_rotation.m_col0.y = c0.y; out.m_rotation.m_col0.z = c0.z; out.m_rotation.m_col0.w = c0.w;
    out.m_rotation.m_col1.x = c1.x; out.m_rotation.m_col1.y = c1.y; out.m_rotation.m_col1.z = c1.z; out.m_rotation.m_col1.w = c1.w;
    out.m_rotation.m_col2.x = c2.x; out.m_rotation.m_col2.y = c2.y; out.m_rotation.m_col2.z = c2.z; out.m_rotation.m_col2.w = c2.w;
    out.m_translation.x = tr.x; out.m_translation.y = tr.y; out.m_translation.z = tr.z; out.m_translation.w = tr.w;
}

// Havok's hkVector4Util::transformPoints: out[i] = t * in[i] through a copy of the transform (w cleared).
static inline void hkVector4Util_transformPoints(const hkTransform& t, const hkVector4* in, int n, hkVector4* out) {
    hkTransform unaliased;
    hkVector4Util_copyTransform(unaliased, t);
    // TODO: clean up -- counted-down loop and named input pointer only for the image's loop shape.
    for (int i = 0; n > 0; n--, i++) {
#ifdef HK_TRANSFORM_POINTS_OUTPUT_FIRST
        // MATCH-ONLY: hkCapsuleTriangleAgent.o declares the output reference first (register order).
        hkVector4& o = out[i];
        const hkVector4& v = in[i];
#else
        const hkVector4& v = in[i];
        hkVector4& o = out[i];
#endif
        hkReal z = v.z;
        hkReal y = v.y;
        hkReal x = v.x;
        o.x = unaliased.m_translation.x + (x * unaliased.m_rotation.m_col0.x + y * unaliased.m_rotation.m_col1.x + z * unaliased.m_rotation.m_col2.x);
        o.y = unaliased.m_translation.y + (x * unaliased.m_rotation.m_col0.y + y * unaliased.m_rotation.m_col1.y + z * unaliased.m_rotation.m_col2.y);
        o.z = unaliased.m_translation.z + (x * unaliased.m_rotation.m_col0.z + y * unaliased.m_rotation.m_col1.z + z * unaliased.m_rotation.m_col2.z);
        o.w = 0.0f;
    }
}
