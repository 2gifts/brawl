// Havok translation unit hkShape.o (main.dol 0x802D4AB4-0x802D4C7C).
// Functions in address order:
//   0x802D4AB4   456  getMaximumProjection

#include <havok/hkShape.h>

// TODO: clean up (the aligned local only switches copy propagation off, so the identity address stays in a register).
// The corner of the local AABB on the side of the direction, projected on it.
hkReal hkShape::getMaximumProjection(const hkVector4& direction) const {
    int dummy __attribute__((aligned(16))) = 0;
    hkTransform identity;
    hkTransform* t = &identity;
    t->setIdentity();
    hkAabb aabb;
    getAabb(*t, 0.0f, aabb);
    hkReal h = 0.5f;
    hkVector4 half;
    hkVector4 center;
    half.setSub4(aabb.m_max, aabb.m_min);
    half.mul4(h);
    center.setAdd4(aabb.m_max, aabb.m_min);
    center.mul4(h);
    half.setFlipSign4(half, direction);
    half.add4(center);
    return half.dot3(direction);
}
