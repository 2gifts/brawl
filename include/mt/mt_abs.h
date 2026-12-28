#pragma once

// The absolute value of a number. The module maps name the float copy ABS<f>; every module keeps one weak copy of its own, in the
// first unit that calls it.
template <class T> inline T ABS(T x) {
    return x < 0 ? -x : x;
}

// HYPOTHESIS: the body. The compiler does not expand a function with inline assembly, and every caller in the game calls the copy.
template <> inline float ABS<float>(register float x) {
    asm { fabs x, x }
    return x;
}
