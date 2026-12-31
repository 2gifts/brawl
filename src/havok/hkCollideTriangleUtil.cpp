// Havok translation unit hkCollideTriangleUtil.o (main.dol 0x803249DC-0x80325BB0).
// Functions in address order:
//   0x803249DC  1020  calcBarycentricCoordinates
//   0x80324DD8   604  closestLineSegLineSeg
//   0x80325034   336  closestPointLineSeg
//   0x80325184   432  setupClosestPointTriangleCache
//   0x80325334   744  setupPointTriangleDistanceCache
//   0x8032561C  1428  closestPointTriangle

#include <havok/hkCollideTriangleUtil.h>
#include <math.h>

// The region table is also read by hkGsk::reduceDimension.
extern "C" const s8 lbl_80414558[16] = {-1, -1, 2, -1, 1, -1, -8, -1, 0, -1, -7, -1, -6, -1, -1, -1};

// Barycentric coordinates of p in triangle abc. A degenerate triangle projects onto its longest edge.
#pragma push
#pragma fp_contract on
extern "C" void fn_803249DC(const hkVector4* p, const hkVector4* a, const hkVector4* b, const hkVector4* c, hkVector4* out) {
    hkVector4 cb;
    hkVector4 ab;
    ab.setSub4(*a, *b);
    cb.setSub4(*c, *b);

    f32 aa = ab.dot3(ab);
    f32 cc = cb.dot3(cb);
    f32 ac = cb.dot3(ab);
    f32 det = aa * cc;
    f32 acac = ac * ac;
    det = det - acac;

    if (det > 0.0f) {
        f32 inv = 1.0f / det;
        hkVector4 bp;
        bp.setSub4(*b, *p);
        f32 w0 = bp.dot3(ab);
        f32 w1 = bp.dot3(cb);
        f32 s = w1 * ac - cc * w0;
        f32 t = w0 * ac - aa * w1;
        det = det - s;
        det = det - t;
        out->x = inv * s;
        out->z = inv * t;
        out->y = inv * det;
        return;
    }

    hkVector4 ca;
    ca.setSub4(*a, *c);
    f32 dd = ca.dot3(ca);

    if (aa >= cc) {
        if (dd >= aa) {
            out->y = 0.0f;
            if (dd > 0.0f) {
                hkVector4 pc;
                pc.setSub4(*p, *c);
                f32 t = pc.dot3(ca) / dd;
                out->x = t;
                out->z = 1.0f - t;
            } else {
                out->x = 0.0f;
                out->z = out->x;
            }
        } else {
            hkVector4 pb;
            pb.setSub4(*p, *b);
            out->z = 0.0f;
            f32 t = pb.dot3(ab) / aa;
            out->x = t;
            out->y = 1.0f - t;
        }
        return;
    }

    if (dd >= cc) {
        hkVector4 pc;
        pc.setSub4(*p, *c);
        out->y = 0.0f;
        f32 t = pc.dot3(ca) / dd;
        out->x = t;
        out->z = 1.0f - t;
    } else {
        hkVector4 pb;
        pb.setSub4(*p, *b);
        out->x = 0.0f;
        f32 t = pb.dot3(cb) / cc;
        out->z = t;
        out->y = 1.0f - t;
    }
}
#pragma pop

// The dot products are evaluated in this order on purpose (det inline in the fabs for its register).
// Closest points of the segments a + t*dA and b + u*dB (t, u in [0, 1]). The flags tell which end clamped the
// result: 1 / 2 for t = 1 / 0, 4 / 8 for u = 1 / 0.
int hkCollideTriangleUtil::closestLineSegLineSeg(const hkVector4& a, const hkVector4& dA, const hkVector4& b,
                                                 const hkVector4& dB, ClosestLineSegLineSegResult& result) {
    hkVector4 d;
    d.setSub4(b, a);
    hkReal ab = dA.dot3(dB);
    hkReal ad = dA.dot3(d);
    hkReal bd = dB.dot3(d);
    hkReal aa = dA.dot3(dA);
    hkReal bb = dB.dot3(dB);
    hkReal t = ad * bb - bd * ab;
    hkReal absDet = (hkReal)__fabs(aa * bb - ab * ab);
    int flags;
    if (t * absDet >= absDet * absDet) {
        t = 1.0f;
        flags = 1;
    } else if (t <= 0.0f) {
        t = 0.0f;
        flags = 2;
    } else if (absDet > 9.536743e-07f * (aa * bb + ab * ab)) {
        t = t / absDet;
        flags = 0;
    } else {
        t = 1.0f;
        flags = 1;
    }
    hkReal u = t * ab - bd;
    if (u >= bb) {
        u = 1.0f;
        flags = 4;
    } else if (u <= 0.0f) {
        u = 0.0f;
        flags = 8;
    } else {
        u = u / bb;
        goto done;
    }
    t = u * ab + ad;
    if (t <= 0.0f) {
        t = 0.0f;
        flags |= 2;
    } else if (t >= aa) {
        t = 1.0f;
        flags |= 1;
    } else {
        t = t / aa;
    }
done:
    result.m_closestPointA.setAddMul4(a, dA, t);
    hkVector4 pointB;
    pointB.setAddMul4(b, dB, u);
    result.m_closestAminusClosestB.setSub4(result.m_closestPointA, pointB);
    result.m_distanceSquared = result.m_closestAminusClosestB.lengthSquared3();
    return flags;
}

// Closest point on the segment a..b to p. The parameter is the projection of (p - a) on (b - a).
// BYTES: the triangle query calls this helper out of line.
#pragma push
#pragma auto_inline off
int hkCollideTriangleUtil::closestPointLineSeg(const hkVector4& p, const hkVector4& a, const hkVector4& b, hkVector4& out) {
    hkVector4 ap;
    hkVector4 ab;
    ap.setSub4(p, a);
    ab.setSub4(b, a);
    hkReal dot = ab.dot3(ap);
    hkReal lenSq = ab.lengthSquared3();
    if (dot <= 0.0f) {
        out = a;
        return 8;
    }
    if (dot >= lenSq) {
        out.setAdd4(a, ab);
        return 4;
    }
    out.setAddMul4(a, ab, dot / lenSq);
    return 0;
}

#pragma pop

// The reciprocal square root with the estimate kept as a double (frsqrte and frsp in different registers).
static inline hkReal hkCollideTriangleUtil_sqrtInv(hkReal x) {
    if (x <= 0.0f) {
        u32 bits = 0x7f800000;
        return *(hkReal*)&bits;
    }
    double estimate = __frsqrte(x);
    hkReal r = (hkReal)estimate;
    return (0.5f * r) * -(r * (x * r) - 3.0f);
}

// Gram terms of the two edges a = v0 - v1 and c = v2 - v1, normalised by the Gram determinant.
void hkCollideTriangleUtil::setupClosestPointTriangleCache(const hkVector4* tri, hkVector4* cache) {
    hkVector4 a;
    a.setSub4(tri[0], tri[1]);
    hkVector4 c;
    c.setSub4(tri[2], tri[1]);
    hkReal aa = a.lengthSquared3();
    hkReal cc = c.lengthSquared3();
    hkReal ac = c.dot3(a);
    hkReal aacc = aa * cc;
    hkReal acac = ac * ac;
    hkReal inv = aacc - acac;
    inv = 1.0f / inv;
    cache->x = aa * inv;
    cache->y = cc * inv;
    cache->z = ac * inv;
    hkVector4 n;
    n.setCross(a, c);
    hkReal len = 1.0f / hkCollideTriangleUtil_sqrtInv(n.lengthSquared3());
    cache->w = 1.0f / len;
}

// Lane-wise reciprocal square root.
static inline void hkCollideTriangleUtil_sqrtInv4(hkVector4& out, const hkVector4& in) {
    out.x = hkCollideTriangleUtil_sqrtInv(in.x);
    out.y = hkCollideTriangleUtil_sqrtInv(in.y);
    out.z = hkCollideTriangleUtil_sqrtInv(in.z);
    out.w = hkCollideTriangleUtil_sqrtInv(in.w);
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
    normal.setCross(e2, e0);
    hkVector4 lenSq;
    lenSq.x = e2.lengthSquared3();
    lenSq.y = e0.lengthSquared3();
    lenSq.z = e1.lengthSquared3();
    lenSq.w = normal.lengthSquared3();
    hkVector4 inv;
    hkCollideTriangleUtil_sqrtInv4(inv, lenSq);
    cache.m_invEdgeLen[0] = inv.x;
    cache.m_invEdgeLen[1] = inv.y;
    cache.m_invEdgeLen[2] = inv.z;
    cache.m_invNormalLen = inv.w;
    cache.m_normalLen = inv.w * lenSq.w;
}

// Vertex indices shared with the capsule and GSK helpers. Predecessors at [0..2], successors at [2..4].
extern "C" const s8 lbl_805A47DC[5] = {2, 0, 1, 2, 0};

// Barycentric test of the projected point (slightly widened); inside the triangle the face normal gives the
// distance, otherwise the closest point is on one edge (negative table entry: -8 + the opposite vertex) or near one
// vertex (the closer of its two edges).
int hkCollideTriangleUtil::closestPointTriangle(const hkVector4& position, const hkVector4* tri, const hkVector4& cache,
                                                ClosestPointTriangleResult& result) {
    hkVector4 relPos;
    relPos.setSub4(tri[1], position);
    hkVector4 q;
    q.setSub4(tri[0], tri[1]);
    hkReal relQ = relPos.dot3(q);
    hkVector4 w;
    w.setSub4(tri[2], tri[1]);
    hkReal relW = relPos.dot3(w);
    hkReal u = relW * cache.z - cache.y * relQ;
    hkReal v = relQ * cache.z - cache.x * relW;
    hkVector4 bary;
    bary.x = 0.001f + u;
    bary.y = (1.001f - u) - v;
    bary.z = 0.001f + v;
    bary.w = 0.001f;
    int mask = hkVector4Zero.compareLessThan4(bary) & 0xE;
    if (mask == 0xE) {
        result.m_hitDirection.setCross(q, w);
        result.m_hitDirection.mul4(cache.w);
        hkReal dist = result.m_hitDirection.dot3(relPos);
        result.m_distance = dist;
        if (dist > 0.0f) {
            result.m_hitDirection.setNeg4(result.m_hitDirection);
        } else {
            result.m_distance = -dist;
        }
        return 0;
    }
    int region = lbl_80414558[mask];
    if (region < 0) {
        region += 8;
        hkVector4 closest;
        closestPointLineSeg(position, tri[lbl_805A47DC[region + 2]], tri[lbl_805A47DC[region]], closest);
        result.m_hitDirection.setSub4(position, closest);
        hkReal len = 1.0f / hkCollideTriangleUtil_sqrtInv(
            result.m_hitDirection.x * result.m_hitDirection.x +
            result.m_hitDirection.y * result.m_hitDirection.y +
            result.m_hitDirection.z * result.m_hitDirection.z);
        result.m_distance = len;
        result.m_hitDirection.mul4(1.0f / len);
    } else {
        hkVector4 closest0;
        closestPointLineSeg(position, tri[region], tri[lbl_805A47DC[region + 2]], closest0);
        hkVector4 closest1;
        closestPointLineSeg(position, tri[lbl_805A47DC[region]], tri[region], closest1);
        hkVector4 d0;
        d0.setSub4(position, closest0);
        hkVector4 d1;
        d1.setSub4(position, closest1);
        hkReal lenSq0 = d0.lengthSquared3();
        hkReal lenSq1 = d1.lengthSquared3();
        if (lenSq0 < lenSq1) {
            hkReal inv = hkCollideTriangleUtil_sqrtInv(lenSq0);
            result.m_distance = lenSq0 * inv;
            result.m_hitDirection.setMul4(inv, d0);
        } else {
            hkReal inv = hkCollideTriangleUtil_sqrtInv(lenSq1);
            result.m_distance = lenSq1 * inv;
            result.m_hitDirection.setMul4(inv, d1);
        }
    }
    return 1;
}
