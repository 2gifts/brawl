// Havok translation unit hkCollideTriangleUtil.o (main.dol 0x80325184-0x80325BB0).
// Not yet decompiled. Functions in address order:
//   0x80325184   432  setupClosestPointTriangleCache
//   0x80325334   744  setupPointTriangleDistanceCache
//   0x8032561C  1428  closestPointTriangle

#include <havok/hkCollideTriangleUtil.h>
#include <math.h>

// +infinity (same helper as hkQuaternion.cpp).
static hkReal hkInfinity() {
    u32 bits = 0x7f800000;
    return *(hkReal*)&bits;
}

// 1/sqrt(x) with the hardware estimate and one Newton step; +infinity for non-positive x (same helper as hkQuaternion.cpp).
static hkReal hkRsqrtApprox(hkReal x) {
    if (0.0f < x) {
        hkReal r = (hkReal)__frsqrte(x);
        return (0.5f * r) * -(r * (x * r) - 3.0f);
    }
    return hkInfinity();
}

// Gram terms of the two edges a = v0 - v1 and c = v2 - v1, normalised by the Gram determinant.
void hkCollideTriangleUtil::setupClosestPointTriangleCache(const hkVector4* tri, hkVector4* cache) {
    hkVector4 a;
    a.setSub4(tri[0], tri[1]);
    hkVector4 c;
    c.setSub4(tri[2], tri[1]);
    hkReal aa = a.y * a.y + a.x * a.x + a.z * a.z;
    hkReal cc = c.y * c.y + c.x * c.x + c.z * c.z;
    hkReal ac = c.y * a.y + c.x * a.x + c.z * a.z;
    hkReal inv = 1.0f / (aa * cc - ac * ac);
    cache->x = aa * inv;
    cache->y = cc * inv;
    cache->z = ac * inv;
    hkVector4 n;
    n.setCrossLegacy(a, c);
    hkReal nn = n.y * n.y + n.x * n.x + n.z * n.z;
    hkReal s = 1.0f / hkRsqrtApprox(nn);
    cache->w = 1.0f / s;
}

// Reciprocal lengths of the three edges and of the triangle normal, plus the normal length.
void hkCollideTriangleUtil::setupPointTriangleDistanceCache(const hkVector4* triangle, PointTriangleDistanceCache& cache) {
    hkVector4 e2;
    e2.setSub4(triangle[2], triangle[1]);
    hkVector4 e0;
    e0.setSub4(triangle[0], triangle[2]);
    hkVector4 e1;
    e1.setSub4(triangle[1], triangle[0]);
    hkVector4 normal;
    normal.setCrossLegacy(e2, e0);
    hkVector4 lenSq;
    lenSq.x = e2.lengthSquared3();
    lenSq.y = e0.lengthSquared3();
    lenSq.z = e1.lengthSquared3();
    lenSq.w = normal.lengthSquared3();
    hkVector4 inv;
    inv.x = hkVector4_sqrtInverse(lenSq.x);
    inv.y = hkVector4_sqrtInverse(lenSq.y);
    inv.z = hkVector4_sqrtInverse(lenSq.z);
    inv.w = hkVector4_sqrtInverse(lenSq.w);
    cache.m_invEdgeLen[0] = inv.x;
    cache.m_invEdgeLen[1] = inv.y;
    cache.m_invEdgeLen[2] = inv.z;
    cache.m_invNormalLen = inv.w;
    cache.m_normalLen = inv.w * lenSq.w;
}
