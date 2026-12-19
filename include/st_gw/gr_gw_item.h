#pragma once

#include <it/it_manager.h>
#include <math.h>
#include <mt/mt_common.h>
#include <mt/mt_vector.h>
#include <so/so_module_accesser.h>
#include <so/situation/so_situation_module_impl.h>
#include <types.h>

// HYPOTHESIS: two static objects of the original (the constants {0xFF, 0} and {0xFF, 1}; nothing refers to them in the
// files, they only make the static initializer of the file).
struct grGWMarker {
    int m_a;
    int m_b;
    grGWMarker(int a, int b) : m_a(a), m_b(b) { }
};

// HYPOTHESIS: the original uses its own inline length helper (float FLT_MIN compare and inline fabs) instead of
// Vec3f::length from the shared header (the same helper as in the glide statuses).
static inline float gwLength(const Vec3f& v) {
    float lengthSq = v.m_z * v.m_z + (v.m_x * v.m_x + v.m_y * v.m_y);
    float length;
    if ((float)__fabs(lengthSq) <= 1.17549435e-38f) {
        length = 0.0f;
    } else {
        length = lengthSq * rsqrtf(lengthSq);
    }
    return length;
}

