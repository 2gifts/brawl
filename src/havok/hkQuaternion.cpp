// Havok translation unit hkQuaternion.o (main.dol 0x8028564C-0x80285A6C).
// Not yet decompiled. Functions in address order:
//   0x8028564C   152  setAxisAngle
//   0x802856E4   552  quaternionFromRotatation
//   0x8028590C     4  set
//   0x80285910   312  setFlippedRotation
#include <havok/hkQuaternion.h>
#include <havok/hkRotation.h>
#include <math.h>

// HYPOTHESIS: identity quaternion held in a static (static initialisation in __sinit_).
static hkQuaternion s_identityQuaternion(0.0f, 0.0f, 0.0f, 1.0f);

// IEEE single-precision +infinity (0x7F800000), used when the square root argument is not positive.
static hkReal hkInfinity() {
    union {
        u32 i;
        hkReal f;
    } u;
    u.i = 0x7f800000;
    return u.f;
}

// Quaternion from axis (unit vector) and angle: (sin(a/2) * axis, cos(a/2)).
void hkQuaternion::setAxisAngle(const hkVector4& axis, hkReal angle) {
    hkReal half = 0.5f * angle;
    hkReal s = (hkReal)sin(half);
    m_vec.x = s * axis.x;
    m_vec.y = s * axis.y;
    m_vec.z = s * axis.z;
    m_vec.w = s * axis.w;
    m_vec.w = (hkReal)cos(half);
}

// 1/sqrt(x) with the hardware estimate and one Newton step; +infinity for non-positive x.
static hkReal hkRsqrtApprox(hkReal x) {
    if (0.0f < x) {
        hkReal r = (hkReal)__frsqrte(x);
        return (0.5f * r) * -(r * (x * r) - 3.0f);
    }
    return hkInfinity();
}

// Shoemake-style quaternion from a rotation matrix (column-major m[col * 4 + row]).
// Element (row, col) through the column (the target indexes col * 16 + row * 4).
static inline hkReal rotationElement(const hkRotation& r, int row, int col) {
    return r.getColumn(col)(row);
}

void hkQuadReal::quaternionFromRotatation(hkQuaternion* out, const hkRotation& rot) {
    hkVector4 q;
    const hkReal trace = rot.m_col0.x + rot.m_col1.y + rot.m_col2.z;
    if (trace > 0.0f) {
        const hkReal s = 1.0f / hkVector4_sqrtInverse(1.0f + trace);
        const hkReal t = 0.5f / s;
        q.x = t * (rot.m_col1.z - rot.m_col2.y);
        q.y = t * (rot.m_col2.x - rot.m_col0.z);
        q.z = t * (rot.m_col0.y - rot.m_col1.x);
        q.w = 0.5f * s;
    } else {
        const int next[3] = {1, 2, 0};
        int i = 0;
        if (rot.m_col1.y > rot.m_col0.x) {
            i = 1;
        }
        if (rot.m_col2.z > rotationElement(rot, i, i)) {
            i = 2;
        }
        const int j = next[i];
        const int k = next[j];
        const hkReal s = 1.0f / hkVector4_sqrtInverse(
            1.0f + (rotationElement(rot, i, i) - (rotationElement(rot, j, j) + rotationElement(rot, k, k))));
        const hkReal t = 0.5f / s;
        q(i) = 0.5f * s;
        q(3) = t * (rotationElement(rot, k, j) - rotationElement(rot, j, k));
        q(j) = t * (rotationElement(rot, j, i) + rotationElement(rot, i, j));
        q(k) = t * (rotationElement(rot, k, i) + rotationElement(rot, i, k));
    }
    out->m_vec = q;
}

void hkQuaternion::set(const hkRotation& r) {
    hkQuadReal::quaternionFromRotatation(this, r);
}

// Returns a unit-length vector perpendicular to the input (a rotation by 90 degrees about a coordinate axis).
// A half turn around an axis perpendicular to q's vector part: the axis comes from the two largest components.
void hkQuaternion::setFlippedRotation(const hkQuaternion& q) {
    const hkVector4& from = q.m_vec;
    const hkReal ax = (hkReal)fabs(from.x);
    const hkReal ay = (hkReal)fabs(from.y);
    const hkReal az = (hkReal)fabs(from.z);
    // TODO: clean up (97.05: late assignments and the lane pointer pick the integer registers; the final scale
    // still loads x/y into swapped float registers)
    int k;
    int j;
    int smallest;
    hkReal minAbs = ax;
    smallest = 0;
    j = 1;
    k = 2;
    if (ay < ax) {
        minAbs = ay;
        j = 0;
        smallest = 1;
    }
    if (az < minAbs) {
        k = smallest;
        smallest = 2;
    }
    hkVector4 axis;
    hkReal* p = &axis.x;
    p[smallest] = 0.0f;
    axis.w = 0.0f;
    p[j] = from(k);
    p[k] = -from(j);
    hkReal lenSq = axis.lengthSquared3();
    hkReal inv = 0.0f;
    if (lenSq != inv) {
        inv = hkVector4_sqrtInverse(lenSq);
    }
    axis.mul4(inv);
    axis.w = 0.0f;
    m_vec = axis;
}
