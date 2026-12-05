// Havok translation unit hkShape.o (main.dol 0x802D4AB4-0x802D4C7C).
// Functions in address order:
//   0x802D4AB4   456  getMaximumProjection

#include <havok/hkShape.h>

// TODO: clean up: draft (70.4): the target keeps a dead zero vector at the bottom of the frame and forms the
// identity address in r0; half and center stack slots differ.
// The corner of the local AABB on the side of the direction, projected on it.
hkReal hkShape::getMaximumProjection(const hkVector4& direction) const {
    hkTransform identity;
    identity.setIdentity();
    hkAabb aabb;
    getAabb(identity, 0.0f, aabb);
    hkVector4 half;
    hkVector4 center;
    center.setAdd4(aabb.m_max, aabb.m_min);
    center.mul4(0.5f);
    half.setSub4(aabb.m_max, aabb.m_min);
    half.mul4(0.5f);
    half.setFlipSign4(half, direction);
    half.add4(center);
    return half.dot3(direction);
}
