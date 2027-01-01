#pragma once

#include <havok/hkVector4.h>

// The direction normal to two edges. BYTES: the product is one inline level deeper than a direct setCross call (its
// lanes take their registers in the order x, y, z). HYPOTHESIS: the helper and its name.
static inline void hkGsk_calcEdgeNormal(hkVector4& normalOut, const hkVector4& edge0, const hkVector4& edge1) {
    normalOut.setCross(edge0, edge1);
}
