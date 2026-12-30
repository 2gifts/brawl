#pragma once

#include <havok/hkMath.h>
#include <havok/hkVector4.h>

// Havok's hkMath::fabs (map name hkMath__fabs), inlined here: its parameter copy gives the target's register for |z|.
inline float(hkMath::fabs)(float x) { return (float)__fabs(x); }

// A unit vector perpendicular to in (not normalised here): the smallest lane is cleared and the other two are swapped,
// one of them negated (Havok's hkVector4Util::calculatePerpendicularVector). The w lane is left as it is.
static inline void hkVector4Util_calculatePerpendicularVector(const hkVector4& in, hkVector4& out) {
    int min = 0;
    int ok1 = 1;
    int ok2 = 2;
    hkReal* o = &out(0);
    hkReal a0 = (hkMath::fabs)(in.x);
    hkReal a1 = (hkMath::fabs)(in.y);
    hkReal a2 = (hkMath::fabs)(in.z);
    if (a1 < a0) {
        a0 = a1;
        ok1 = 0;
        min = 1;
    }
    if (a2 < a0) {
        ok2 = min;
        min = 2;
    }
    o[min] = 0.0f;
    o[3] = 0.0f;
    o[ok1] = in(ok2);
    o[ok2] = -in(ok1);
}
