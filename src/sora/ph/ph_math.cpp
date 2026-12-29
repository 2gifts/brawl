#include <ph/ph_math.h>

#include <havok/hkVector4.h>

#include <math.h>
#include <mt/mt_common.h>
#include <nw4r/math/math_triangular.h>

// BYTES: The array keeps the shared 1.0f at the start of .sdata2, before the reciprocal square root constants.
static const hkReal s_one[] = {1.0f};

// Reciprocal square root (one Newton step on the estimate), +infinity for x <= 0.
// TODO: clean up: the estimate goes through a double local so its frsp gets a register of its own as in the target.
static inline hkReal phSqrtInverse(hkReal x) {
    if (x <= 0.0f) {
        u32 bits = 0x7f800000;
        return *(hkReal*)&bits;
    }
    double e = __frsqrte(x);
    hkReal r = (hkReal)e;
    return (0.5f * r) * (3.0f - r * (x * r));
}

// Distance between two Havok points (phMath::getLength in ph_math.h is the hypothesised name).
extern "C" hkReal fn_8009BA40(const hkVector4& a, const hkVector4& b) {
    hkVector4 d;
    d = a;
    d.sub4(b);
    hkReal lenSq = d.lengthSquared3();
    return s_one[0] / phSqrtInverse(lenSq);
}

f32 phMath::getAngleForNW2Vector(nw4r::math::VEC3* a, nw4r::math::VEC3* b) {
    nw4r::math::VEC3Normalize(a, a);
    nw4r::math::VEC3Normalize(b, b);
    f32 dot = nw4r::math::VEC3Dot(a, b);
    if ((f32)fabs(dot) < s_one[0]) {
        return nw4r::math::Atan2Rad(mtSqrtf(s_one[0] - dot * dot), dot);
    }
    if (dot < 0.0f) {
        return 3.1415927f;
    }
    return 0.0f;
}

f32 phMath::getAngleForNW2VectorVerAcos(nw4r::math::VEC3* a, nw4r::math::VEC3* b) {
    nw4r::math::VEC3Normalize(a, a);
    nw4r::math::VEC3Normalize(b, b);
    f32 dot = nw4r::math::VEC3Dot(a, b);
    if (dot < s_one[0]) {
        return acos(dot);
    }
    return 0.0f;
}

// Rotation matrix for an axis-angle rotation; the identity when the axis is (near) zero.
extern "C" void fn_8009BC34(nw4r::math::MTX34* out, nw4r::math::VEC3 axis, const f32& angle) {
    PSMTXIdentity(*out);
    f64 ay = fabs(axis.y);
    f64 ax = fabs(axis.x);
    f64 az = fabs(axis.z);
    if ((f32)ax + (f32)ay + (f32)az >= 1e-16) {
        nw4r::math::VEC3Normalize(&axis, &axis);
        f32 s = nw4r::math::SinRad(0.5f * angle);
        f32 c = nw4r::math::CosRad(0.5f * angle);
        axis *= s;
        nw4r::math::QUAT q(axis.x, axis.y, axis.z, c);
        nw4r::math::QUATToMTX34(out, &q);
    }
}

void phMath::getNWMatrixSeparation(const nw4r::math::MTX34* src, nw4r::math::MTX34* trans,
                                   nw4r::math::MTX34* rot) {
    PSMTXIdentity(*trans);
    *rot = *src;
    trans->_03 = src->_03;
    trans->_13 = src->_13;
    trans->_23 = src->_23;
    rot->_03 = 0.0f;
    rot->_13 = 0.0f;
    rot->_23 = 0.0f;
}
