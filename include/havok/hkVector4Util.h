#pragma once

#include <havok/hkTransform.h>

// Vector helpers on arrays (Havok hkVector4Util). Only the members a written caller needs are declared.
struct hkVector4Util {
    // vOut[i] = t * (vIn[i].xyz, 1) for i < numVectors (out-of-line copy in hkCollideCapsuleUtil.o, not written yet).
    // HYPOTHESIS: the lane layout of the result (the caller reads x, y, z and w of each output).
    static void mul4xyz1Points(const hkTransform& t, const hkVector4* vIn, int numVectors, hkVector4* vOut);

    // vOut[i] = t * vIn[i] (w cleared) through an unaliased copy of the transform: all four columns are read before
    // any is written (Havok's hkTransform assignment). Inlined in the capsule agents.
    static inline void transformPoints(const hkTransform& t, const hkVector4* vIn, int numVectors, hkVector4* vOut) {
        hkTransform unaliased;
        {
            // BYTES: declared in reverse; the image has col0 at the highest of the four stack slots.
            hkVector4 tr, c2, c1, c0;
            c0.x = t.m_rotation.m_col0.x; c0.y = t.m_rotation.m_col0.y; c0.z = t.m_rotation.m_col0.z; c0.w = t.m_rotation.m_col0.w;
            c1.x = t.m_rotation.m_col1.x; c1.y = t.m_rotation.m_col1.y; c1.z = t.m_rotation.m_col1.z; c1.w = t.m_rotation.m_col1.w;
            c2.x = t.m_rotation.m_col2.x; c2.y = t.m_rotation.m_col2.y; c2.z = t.m_rotation.m_col2.z; c2.w = t.m_rotation.m_col2.w;
            tr.x = t.m_translation.x; tr.y = t.m_translation.y; tr.z = t.m_translation.z; tr.w = t.m_translation.w;
            unaliased.m_rotation.m_col0.x = c0.x; unaliased.m_rotation.m_col0.y = c0.y; unaliased.m_rotation.m_col0.z = c0.z; unaliased.m_rotation.m_col0.w = c0.w;
            unaliased.m_rotation.m_col1.x = c1.x; unaliased.m_rotation.m_col1.y = c1.y; unaliased.m_rotation.m_col1.z = c1.z; unaliased.m_rotation.m_col1.w = c1.w;
            unaliased.m_rotation.m_col2.x = c2.x; unaliased.m_rotation.m_col2.y = c2.y; unaliased.m_rotation.m_col2.z = c2.z; unaliased.m_rotation.m_col2.w = c2.w;
            unaliased.m_translation.x = tr.x; unaliased.m_translation.y = tr.y; unaliased.m_translation.z = tr.z; unaliased.m_translation.w = tr.w;
        }
        for (int i = 0; i < numVectors; i++) {
            hkVector4& o = vOut[i];
            hkReal z = vIn[i].z;
            hkReal y = vIn[i].y;
            hkReal x = vIn[i].x;
            o.x = unaliased.m_translation.x + (x * unaliased.m_rotation.m_col0.x + y * unaliased.m_rotation.m_col1.x + z * unaliased.m_rotation.m_col2.x);
            o.y = unaliased.m_translation.y + (x * unaliased.m_rotation.m_col0.y + y * unaliased.m_rotation.m_col1.y + z * unaliased.m_rotation.m_col2.y);
            o.z = unaliased.m_translation.z + (x * unaliased.m_rotation.m_col0.z + y * unaliased.m_rotation.m_col1.z + z * unaliased.m_rotation.m_col2.z);
            o.w = 0.0f;
        }
    }
};
