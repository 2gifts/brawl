// Havok translation unit hkMathTypes.o (main.dol 0x802820A4-0x802821DC).
// Functions in address order:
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
        hkReal value;
        u32 raw;
        s32 word;
    } bits;
    bits.value = f;
    s32 fractionMask = (s32)0xff800000;
    s32 exponent = (bits.raw & 0x7f800000) >> 23;
    exponent -= 127;

    s32 left = exponent - 23;
    s32 right = 23 - exponent;
    s32 rightMask = (left - 1) >> 31;
    left &= ~rightMask;
    right &= rightMask;

    s32 zero = bits.word & 0x7fffffff;
    zero = (zero - 1) >> 31;
    bits.word &= ~zero;
    // Variable shift counts here and below rely on PowerPC shift semantics.
    fractionMask >>= (23 & rightMask) - right;
    fractionMask |= ~rightMask;

    s32 sign = (s32)(bits.raw & 0x80000000);
    sign >>= 31;
    bits.word = (bits.word & 0x7fffff) | 0x800000;
    bits.word &= fractionMask;

    s32 adjusted = (bits.word << 1) - 1;
    adjusted |= sign;
    bits.word = adjusted - bits.word + 1;
    bits.word &= ~(exponent >> 31);
    bits.word >>= right;
    return bits.word << left;
}
