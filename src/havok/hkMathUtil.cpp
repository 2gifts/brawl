// hkMathUtil.o (main.dol 0x802821DC-0x802829C4)
// only decompose4x4ColTransform is in this build: splits a 4x4 matrix into translation, rotation, scale and skew.
// the calls follow the asm one for one
//   0x802821DC  2024  decompose4x4ColTransform
#include <havok/hkMathUtil.h>
#include <havok/hkTransform.h>

// the identity transform sitting in .data (hkTransform::getIdentity), used for the skew check at the end
extern hkMatrix3 lbl_804864F0;

// HYPOTHESIS: hkVector4::normalize3 with the scale kept in a local that starts at zero (BYTES: this declaration order
// picks the float registers).
static inline void hkMathUtil_normalize3(hkVector4& v) {
    hkReal inv = 0.0f;
    hkReal r;
    hkReal lenSq = v.x * v.x + v.y * v.y + v.z * v.z;
    if (lenSq != inv) {
        if (lenSq <= 0.0f) {
            u32 bits = 0x7f800000;
            inv = *(hkReal*)&bits;
        } else {
            double estimate = __frsqrte(lenSq);
            r = (hkReal)estimate;
            inv = (0.5f * r) * -(r * (lenSq * r) - 3.0f);
        }
    }
    v.mul4(inv);
}

// HYPOTHESIS: the four lane form of hkVector4::lengthInverse3.
static inline hkReal hkMathUtil_lengthInverse4(const hkVector4& v) {
    hkReal lenSq = v.x * v.x + v.y * v.y + v.z * v.z + v.w * v.w;
    if (lenSq) {
        if (lenSq <= 0.0f) {
            u32 bits = 0x7f800000;
            return *(hkReal*)&bits;
        }
        double estimate = __frsqrte(lenSq);
        hkReal r = (hkReal)estimate;
        return (0.5f * r) * -(r * (lenSq * r) - 3.0f);
    }
    return 0.0f;
}

// HYPOTHESIS: hkVector4::equals3 with the lane-wise setSub4.
static inline hkBool hkMathUtil_equals3(const hkVector4& a, const hkVector4& b, hkReal epsilon) {
    hkVector4 diff;
    hkVector4 eps;
    diff.setSub4(a, b);
    diff.setAbs4(diff);
    eps.setAll(epsilon);
    return (eps.compareLessThan4(diff) & 0xE) == 0;
}

void hkMathUtil::decompose4x4ColTransform(const hkReal* matrixIn, Decomposition& out) {
    // this is an iteration so give up after 30 rounds
    const int maxNumIterations = 30;
    const hkReal tolerance = 1.1920929e-07f;

    hkTransform t;
    t.set4x4ColumnMajor(matrixIn);

    out.m_translation = t.m_translation;

    // basis: keep averaging the matrix with its inverse transpose until it stops changing, that converges
    // on the closest pure rotation (polar decomposition)
    {
        hkRotation qCur, qNext, qInvT;

        // TODO: clean up (the references keep both addresses in saved registers across the loop, as the target does)
        hkRotation& rNext = qNext;
        hkRotation& rCur = qCur;
        bool again;
        int numIterations = 0;
        rNext = t.m_rotation;
        do {
            rCur = rNext;

            qInvT = rCur;
            qInvT.invert(tolerance);
            qInvT.transpose();

            hkMatrix3 temp;
            temp = rCur;
            temp.add(qInvT);
            rNext.setMul(0.5f, temp);

            numIterations++;
            again = false;
            if (numIterations < maxNumIterations) {
                if (!(bool)rNext.isApproximatelyEqual(tolerance, rCur)) {
                    again = true;
                }
            }
        } while (again);

        out.m_basis = qNext;
    }

    // rotation quaternion + whether the basis mirrors things
    {
        hkMatrix3& basis = out.m_basis;
        hkVector4 c1 = basis.m_col0;
        hkMathUtil_normalize3(c1);
        hkVector4 c2 = basis.m_col1;
        hkMathUtil_normalize3(c2);
        hkVector4 c3 = basis.m_col2;
        hkMathUtil_normalize3(c3);

        hkVector4 r0;
        r0.setCross(c2, c3);
        hkReal determinant = c1.dot3(r0);

        if (determinant < 0.0f) {
            // handedness got flipped, so flip one column back. the scale will undo it
            hkSimdReal minusOne = -1.0f;
            c1.mul4(minusOne);
        }

        out.m_flips = (determinant < 0.0f);

        {
            hkRotation rot;
            rot.m_col0 = c1;
            rot.m_col1 = c2;
            rot.m_col2 = c3;
            out.m_rotation = hkQuaternion(rot);
            out.m_rotation.m_vec.mul4(hkMathUtil_lengthInverse4(out.m_rotation.m_vec));
        }
    }

    // scale and skew: undo the rotation and what's left over is both
    {
        const hkReal w = out.m_rotation.m_vec.w;
        hkQuaternion rotInvQ;
        rotInvQ.m_vec.x = -out.m_rotation.m_vec.x;
        rotInvQ.m_vec.y = -out.m_rotation.m_vec.y;
        rotInvQ.m_vec.z = -out.m_rotation.m_vec.z;
        rotInvQ.m_vec.w = w;
        hkRotation rotInvM;
        rotInvM.set(rotInvQ);

        out.m_scaleAndSkew.setMul(rotInvM, t.m_rotation);
    }

    // scale is just the diagonal
    {
        hkMatrix3& ss = out.m_scaleAndSkew;
        out.m_scale.set(ss.m_col0.x, ss.m_col1.y, ss.m_col2.z, 0.0f);

        // HYPOTHESIS: 0.001 is the tolerance for "is the scale 1"
        hkVector4 one;
        one.setAll(1.0f);
        out.m_hasScale = !(bool)hkMathUtil_equals3(out.m_scale, one, 0.001f);
    }

    // skew: scaleAndSkew = scale * skew, so skew = inverse(scale) * scaleAndSkew. if that isn't the identity there's skew
    {
        hkMatrix3 scaleInv;
        scaleInv.setDiagonal(1.0f / out.m_scale.x, 1.0f / out.m_scale.y, 1.0f / out.m_scale.z);
        out.m_skew.setMul(scaleInv, out.m_scaleAndSkew);

        out.m_hasSkew = !(bool)out.m_skew.isApproximatelyEqual(0.001f, lbl_804864F0);
    }
}
