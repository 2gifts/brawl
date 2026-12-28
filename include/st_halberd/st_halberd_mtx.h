#pragma once

#include <types.h>

// The matrices are plain storage (the constructors set them to the identity themselves, not through Matrix's own).
struct stHalberdMtx {
    float m[3][4];
};
