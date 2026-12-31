// Havok translation unit hkMathTypes.o (main.dol 0x802820A4-0x802821DC).
// Not yet decompiled. Functions in address order:
//   0x802820A4   164  hkMath_atan2fApproximation
//   0x80282148   148  hkFloatToInt
#include <havok/hkMath.h>
#include <havok/hkQuaternion.h>
#include <math.h>

const hkQuadReal hkQuadRealMinusHalf = {-0.5f, -0.5f, -0.5f, -0.5f};

// Polynomial atan2 approximation; the ratio is the smaller over the larger absolute value.
float hkMathTypes::hkMath_atan2fApproximation(hkReal y, hkReal x) {
    hkReal ay = (hkReal)fabs(y);
    hkReal ax = (hkReal)fabs(x);
    hkReal r;

    if (ay <= ax) {
        // MATCH-ONLY: a per-branch epsilon temporary keeps the constant loads and fadds operand order
        hkReal eps = 1.1920929e-07f;
        r = ay / (ax + eps);
        hkReal p = r + r * (-0.121079f * r);
        r = p + r * (r * (-0.09352282f * r));
    } else {
        hkReal eps = 1.1920929e-07f;
        r = ax / (ay + eps);
        hkReal p = r + r * (-0.121079f * r);
        p += r * (r * (-0.09352282f * r));
        r = 1.5707964f - p;
    }
    if (x < 0.0f) {
        r = 3.1415927f - r;
    }
    if (y < 0.0f) {
        r = -r;
    }
    return r;
}

// Float to int by bit manipulation (truncation toward zero), written as the original's branchless sequence.
// HYPOTHESIS: the sign/zero/exponent masks follow the original data flow; the source-level expression is a guess.
int hkMath::hkFloatToInt(hkReal f) {
    union {
        hkReal f;
        s32 i;
    } u;
    u.f = f;
    s32 bits = u.i;
    s32 exponent = (bits >> 23) & 0xff;
    s32 leftShift = exponent - 150; // for values of 2^24 and up
    s32 unbiased = exponent - 127;
    s32 rightShift = 23 - unbiased; // for smaller values
    s32 below24 = (leftShift - 1) >> 31;
    rightShift &= below24;
    s32 numKept = (23 & below24) - rightShift;
    leftShift &= ~below24;

    s32 zeroMask = ((bits & 0x7fffffff) - 1) >> 31;
    bits &= ~zeroMask;
    s32 mantissa = (bits & 0x7fffff) | 0x800000;
    s32 keepMask = (s32)0xff800000 >> numKept;
    keepMask |= ~below24;
    mantissa &= keepMask;

    // plus or minus the mantissa, and zero below one
    s32 signMask = (bits & (s32)0x80000000) >> 31;
    s32 value = ((mantissa * 2 - 1) | signMask) - mantissa + 1;
    value &= ~(unbiased >> 31);
    return (value >> rightShift) << leftShift;
}
