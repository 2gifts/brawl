// Havok translation unit hkCylinderShape.o (main.dol 0x802D2628-0x802D4688).
// Functions in address order:
//   0x802D2628    52  finishLoadedObjecthkCylinderShape
//   0x802D265C    20  cleanupLoadedObjecthkCylinderShape
//   0x802D2670    92  __dt
//   0x802D26CC    72  getVtablehkCylinderShape
//   0x802D2714   132  minValueRoundedUpTo1
//   0x802D2798     4  assertRoundUpThreshold
//   0x802D279C    96  __ct
//   0x802D27FC     8  getCylinderRadius
//   0x802D2804  1080  getSupportingVertex
//   0x802D2C3C   740  convertVertexIdsToVertices
//   0x802D2F20    36  getFirstVertex
//   0x802D2F44     8  getNumVertices
//   0x802D2F4C    20  getCollisionSpheresInfo
//   0x802D45C8     8  getType
//   0x802D45D0   100  calcStatistics

#include <havok/hkCylinderShape.h>
#include <havok/hkRegistry.h>
#include <havok/hkShapeType.h>
#include <havok/hkMath.h>
#include <havok/hkShapeRayCastInput.h>
#include <havok/hkMonitorStream.h>
#include <havok/hkCapsuleShape.h>
#include <havok/hkCdPoint.h>

hkReal hkCylinderShape::s_virtualTesselationParameter = 2.6874115f;
hkReal hkCylinderShape::s_virtualTesselationParameterInv = 0.37210527f;
hkReal hkCylinderShape::s_intRoundUpThreshold = -1.0f;

void hkCylinderShape::finishLoadedObjecthkCylinderShape(void* p) {
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = 1;
    ::new (p) hkCylinderShape(flag);
}

void hkCylinderShape::cleanupLoadedObjecthkCylinderShape(void* p) {
    ((hkBaseObject*)p)->~hkBaseObject();
}

hkCylinderShape::~hkCylinderShape() {
}

#pragma push
#pragma auto_inline off
const void* hkCylinderShape::getVtablehkCylinderShape() {
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = 0;
    char buf[0x60] __attribute__((aligned(16)));
    ::new (buf) hkCylinderShape(flag);
    return *(const void**)buf;
}
#pragma pop

// BYTES: not an inline candidate (the constructor calls it).
#pragma push
#pragma auto_inline off
hkReal hkCylinderShape::minValueRoundedUpTo1() {
    for (hkReal x = 0.0f; x < 1.1f; x += 0.01f) {
        if (hkMath::hkFloatToInt(x)) {
            return x;
        }
    }
    return 1.0f;
}
#pragma pop

// BYTES: called out of line by getSupportingVertex.
#pragma push
#pragma auto_inline off
void hkCylinderShape::assertRoundUpThreshold(hkReal threshold) {
}
#pragma pop

// BYTES: called out of line by the loaded-object helpers above.
#pragma push
#pragma auto_inline off
hkCylinderShape::hkCylinderShape(hkFinishLoadedObjectFlag flag) {
    if (s_intRoundUpThreshold < 0.0f) {
        s_intRoundUpThreshold = 1.0f - minValueRoundedUpTo1();
    }
}
#pragma pop

hkReal hkCylinderShape::getCylinderRadius() const {
    return m_cylRadius;
}

// TODO: clean up: the same with the infinity word owned by the caller (MATCH-ONLY: a caller-scope word takes the
// other stack slot).
static inline hkReal hkCylinderShape_sqrtInvB(hkReal x, u32& bits) {
    if (x <= 0.0f) {
        bits = 0x7f800000;
        return *(hkReal*)&bits;
    }
    double estimate = __frsqrte(x);
    hkReal r = (hkReal)estimate;
    return (0.5f * r) * -(r * (x * r) - 3.0f);
}

// The reciprocal square root with the estimate held in a double.
static inline hkReal hkCylinderShape_sqrtInvD(hkReal x) {
    if (x <= 0.0f) {
        u32 bits = 0x7f800000;
        return *(hkReal*)&bits;
    }
    double estimate = __frsqrte(x);
    hkReal r = (hkReal)estimate;
    return (0.5f * r) * -(r * (x * r) - 3.0f);
}

// The vertex of the virtual tesselation furthest along the direction: the angle around the axis is quantized into
// cells of the first octant (see convertVertexIdsToVertices for the id layout).
void hkCylinderShape::getSupportingVertex(const hkVector4& direction, hkVector4& out) const {
    // TODO: clean up: the aligned local only switches copy propagation off (the materialized hkBool tests); the
    // caller-scope infinity words (inf0, inf2), the atA temporary, the decode order (dswap before a) and the t
    // temporaries are match-only.
    int dummy __attribute__((aligned(16))) = 0;
    u32 inf0;
    u32 inf2;
    hkVector4 axis;
    axis.setSub4(m_vertexB, m_vertexA);
    hkReal d1 = m_perpendicular1.dot3(direction);
    hkReal d2 = m_perpendicular2.dot3(direction);
    hkReal lenSq = d2 * d2 + d1 * d1;
    hkReal c;
    hkReal s;
    if (lenSq >= 1.4210855e-14f) {
        hkReal inv = hkCylinderShape_sqrtInvB(lenSq, inf0);
        s = d2 * inv;
        c = d1 * inv;
    } else {
        s = 0.0f;
        c = 1.0f;
    }
    int positive2 = s >= 0.0f;
    int positive1 = c >= 0.0f;
    hkReal absS = (hkReal)__fabs(s);
    hkReal absC = (hkReal)__fabs(c);
    int swap = absS <= absC;
    hkReal value = swap ? absS : absC;
    int atA = (axis.dot3(direction) <= 0.0f) << 7;
    int id = atA;
    id += positive2 << 6;
    id += positive1 << 5;
    id += swap << 4;
    assertRoundUpThreshold(s_intRoundUpThreshold);
    id += hkMath::hkFloatToInt(0.05f + (value * s_virtualTesselationParameter - s_intRoundUpThreshold));

    hkBool dswap = (id >> 4) & 1;
    hkReal a = (hkReal)(id & 0xf);
    a += 0.5f;
    a *= s_virtualTesselationParameterInv;
    hkBool datA = (id >> 7) & 1;
    hkBool dpositive2 = (id >> 6) & 1;
    hkBool dpositive1 = (id >> 5) & 1;
    hkReal f1;
    hkReal f2;
    if (dswap) {
        hkReal t = 1.0f - a * a;
        f1 = 1.0f / hkCylinderShape_sqrtInvD(t);
        f2 = a;
    } else {
        hkReal t = 1.0f - a * a;
        f1 = a;
        f2 = 1.0f / hkCylinderShape_sqrtInvB(t, inf2);
    }
    if (dpositive2) {
    } else {
        f2 = -f2;
    }
    if (dpositive1) {
    } else {
        f1 = -f1;
    }
    hkVector4 p2;
    hkVector4 p1;
    p1.setMul4(f1, m_perpendicular1);
    p2.setMul4(f2, m_perpendicular2);
    hkVector4 radial;
    radial.setAdd4(p1, p2);
    radial.mul4(m_cylRadius);
    {
        const hkVector4* vertices = &m_vertexA;
        out.setAdd4(vertices[1 - datA], radial);
    }
    out.setIntW(id);
}

// A vertex id holds the angle cell of the virtual tesselation in bits 0-3, the quadrant in bits 4-6 (bit 4 swaps the
// two perpendicular factors, bits 5/6 keep their signs) and the end of the axis in bit 7 (set: vertexA).
// TODO: clean up: the decode order (swap before a), the t temporaries and the function-scope infinity word of the
// second branch (inf2) are match-only.
void hkCylinderShape::convertVertexIdsToVertices(const u16* ids, int numIds, hkVector4* out) const {
    // TODO: clean up (the aligned local only switches copy propagation off: the materialized hkBool tests).
    int dummy __attribute__((aligned(16))) = 0;
    const hkVector4* vertices = &m_vertexA;
    u32 inf2;
    for (int i = numIds - 1; i >= 0; i--) {
        int id = ids[0];
        hkBool swap = (id >> 4) & 1;
        hkReal a = (hkReal)(id & 0xf);
        a += 0.5f;
        a *= s_virtualTesselationParameterInv;
        hkBool atA = (id >> 7) & 1;
        hkBool positive2 = (id >> 6) & 1;
        hkBool positive1 = (id >> 5) & 1;
        hkReal f1;
        hkReal f2;
        if (swap) {
            hkReal t = 1.0f - a * a;
            f1 = 1.0f / hkCylinderShape_sqrtInvD(t);
            f2 = a;
        } else {
            hkReal t = 1.0f - a * a;
            f1 = a;
            f2 = 1.0f / hkCylinderShape_sqrtInvB(t, inf2);
        }
        if (positive2) {
        } else {
            f2 = -f2;
        }
        if (positive1) {
        } else {
            f1 = -f1;
        }
        hkVector4 p2;
        hkVector4 p1;
        p1.setMul4(f1, m_perpendicular1);
        p2.setMul4(f2, m_perpendicular2);
        hkVector4 radial;
        radial.setAdd4(p1, p2);
        radial.mul4(m_cylRadius);
        const hkVector4& v = vertices[1 - atA];
        out->setAdd4(v, radial);
        out->setIntW(ids[0]);
        ids++;
        out++;
    }
}

void hkCylinderShape::getFirstVertex(hkVector4& out) const {
    out = m_vertexB;
}

int hkCylinderShape::getNumVertices() const {
    return -1;
}

void hkCylinderShape::getCollisionSpheresInfo(hkCollisionSpheresInfo* out) const {
    out->m_numSpheres = 18;
    out->m_flag = 1;
}

// TODO: clean up: draft (96.2): the direction setup is scheduled and colored differently. The lane-by-lane setup in
// this odd statement order was found by search (it only steers the scheduler); the loop and the end spheres match.
// Eight spheres around each end of the axis (the perpendicular directions every 45 degrees at the cylinder
// radius) and, for a long cylinder, one sphere past each end along the axis.
hkVector4* hkCylinderShape::getCollisionSpheres(hkVector4* spheres) const {
    hkVector4 axis;
    hkVector4 b;
    hkVector4 c;
    hkVector4 a;
    hkVector4 d;
    hkVector4 vr;
    hkVector4 n;
    hkReal offset = 0.0f;
    hkReal radius = m_cylRadius;
    axis.setSub4(m_vertexB, m_vertexA);
    if (axis.lengthSquared3() >= 4.0f * radius * radius) {
        offset = radius;
        radius *= m_cylBaseRadiusFactorForHeightFieldCollisions;
    }
    a.x = radius * m_perpendicular1.x;
    b.y = m_perpendicular1.y + m_perpendicular2.y;
    a.y = radius * m_perpendicular1.y;
    a.z = radius * m_perpendicular1.z;
    b.z = m_perpendicular1.z + m_perpendicular2.z;
    b.x = m_perpendicular1.x + m_perpendicular2.x;
    c.y = m_perpendicular1.y - m_perpendicular2.y;
    c.z = m_perpendicular1.z - m_perpendicular2.z;
    c.x = m_perpendicular1.x - m_perpendicular2.x;
    hkReal diag = 0.70710677f * radius;
    b.y *= diag;
    b.x *= diag;
    b.z *= diag;
    c.x *= diag;
    c.y *= diag;
    c.z *= diag;
    d.x = radius * m_perpendicular2.x;
    d.y = radius * m_perpendicular2.y;
    d.z = radius * m_perpendicular2.z;
    a.w = 0.0f;
    d.w = 0.0f;
    b.w = 0.0f;
    c.w = 0.0f;
    const hkVector4* vertices = &m_vertexA;
    for (int i = 0; i < 2; i++) {
        const hkVector4& v = vertices[i];
        hkVector4* out = &spheres[i * 8];
        vr = v;
        vr.w = m_radius;
        out[0].setAdd4(vr, a);
        out[1].setAdd4(vr, b);
        out[2].setAdd4(vr, d);
        out[3].setSub4(vr, c);
        out[4].setSub4(vr, a);
        out[5].setSub4(vr, b);
        out[6].setSub4(vr, d);
        out[7].setAdd4(vr, c);
    }
    n.setCross(m_perpendicular1, m_perpendicular2);
    spheres[16].setAddMul4(m_vertexA, n, offset);
    spheres[17].setAddMul4(m_vertexB, n, -offset);
    spheres[16].w = offset + m_radius;
    spheres[17].w = offset + m_radius;
    return spheres;
}

int hkCylinderShape::getType() const {
    return HK_SHAPE_CYLINDER;
}

// BYTES: the ray code is compiled with fused multiply-add contraction.
#pragma fp_contract on

// Havok's hkTransform assignment: all four columns are read before any is written.
static inline void hkCylinderShape_copyTransform(hkTransform& out, const hkTransform& t) {
    hkVector4 tr, c2, c1, c0;
    c0.x = t.m_rotation.m_col0.x; c0.y = t.m_rotation.m_col0.y; c0.z = t.m_rotation.m_col0.z; c0.w = t.m_rotation.m_col0.w;
    c1.x = t.m_rotation.m_col1.x; c1.y = t.m_rotation.m_col1.y; c1.z = t.m_rotation.m_col1.z; c1.w = t.m_rotation.m_col1.w;
    c2.x = t.m_rotation.m_col2.x; c2.y = t.m_rotation.m_col2.y; c2.z = t.m_rotation.m_col2.z; c2.w = t.m_rotation.m_col2.w;
    tr.x = t.m_translation.x; tr.y = t.m_translation.y; tr.z = t.m_translation.z; tr.w = t.m_translation.w;
    out.m_rotation.m_col0.x = c0.x; out.m_rotation.m_col0.y = c0.y; out.m_rotation.m_col0.z = c0.z; out.m_rotation.m_col0.w = c0.w;
    out.m_rotation.m_col1.x = c1.x; out.m_rotation.m_col1.y = c1.y; out.m_rotation.m_col1.z = c1.z; out.m_rotation.m_col1.w = c1.w;
    out.m_rotation.m_col2.x = c2.x; out.m_rotation.m_col2.y = c2.y; out.m_rotation.m_col2.z = c2.z; out.m_rotation.m_col2.w = c2.w;
    out.m_translation.x = tr.x; out.m_translation.y = tr.y; out.m_translation.z = tr.z; out.m_translation.w = tr.w;
}

// The box around both end discs: per axis lane a disc reaches cylRadius * sqrt(1.01 - axis^2) (slightly widened)
// out of its centre, plus the convex radius and the tolerance. The end points are transformed through a copy of the
// transform (Havok's hkVector4Util::transformPoints).
void hkCylinderShape::getAabb(const hkTransform& localToWorld, hkReal tolerance, hkAabb& out) const {
    hkVector4 axis;
    hkVector4 ext;
    hkVector4 obj[2];
    hkTransform unaliased;
    hkCylinderShape_copyTransform(unaliased, localToWorld);
    // TODO: clean up: float views with the j = i * 4 offset, as in hkCapsuleShape::getAabb.
    const hkReal* input = &m_vertexA.x;
    for (int i = 0; i < 2; i++) {
        int j = i * 4;
        hkReal* dst = (hkReal*)obj + j;
        const hkReal* src = input + j;
        hkReal x = src[0], y = src[1], z = src[2];
        dst[0] = unaliased.m_translation.x + (x * unaliased.m_rotation.m_col0.x + y * unaliased.m_rotation.m_col1.x + z * unaliased.m_rotation.m_col2.x);
        dst[1] = unaliased.m_translation.y + (x * unaliased.m_rotation.m_col0.y + y * unaliased.m_rotation.m_col1.y + z * unaliased.m_rotation.m_col2.y);
        dst[2] = unaliased.m_translation.z + (x * unaliased.m_rotation.m_col0.z + y * unaliased.m_rotation.m_col1.z + z * unaliased.m_rotation.m_col2.z);
        dst[3] = 0.0f;
    }
    axis.setSub4(obj[1], obj[0]);
    {
        hkReal lenSq = axis.lengthSquared3();
        hkReal inv = 0.0f;
        if (lenSq != inv) {
            inv = hkCylinderShape_sqrtInvD(lenSq);
        }
        axis.mul4(inv);
    }
    axis.x = 1.0f / hkCylinderShape_sqrtInvD(1.01f - axis.x * axis.x);
    axis.y = 1.0f / hkCylinderShape_sqrtInvD(1.01f - axis.y * axis.y);
    axis.z = 1.0f / hkCylinderShape_sqrtInvD(1.01f - axis.z * axis.z);
    axis.mul4(m_cylRadius);
    ext.setAll(tolerance + m_radius);
    ext.add4(axis);
    out.m_min.setMin4(obj[0], obj[1]);
    out.m_min.sub4(ext);
    out.m_max.setMax4(obj[0], obj[1]);
    out.m_max.add4(ext);
}

// TODO: clean up: draft (95.1): mostly floating-point register coloring (the target colors the inner axis f26/f28,
// axisLength f1, halfChord f4); the rd copy of rayDir and the separate back product are match-only.
// The cylinder is the inner segment (the axis ends pulled in by the convex radius) grown by the cylinder radius
// plus the convex radius. A ray starting inside misses; otherwise the infinite cylinder is tested first (a hit
// between the end planes is a body hit) and the end caps after it.
hkBool hkCylinderShape::castRay(const hkShapeRayCastInput& input, hkShapeRayCastOutput& results) const {
    HK_TIMER_BEGIN("rcCylinder");
    {
        hkVector4 offset;
        {
            hkReal cz, cy, cx;
            cx = m_perpendicular2.y * m_perpendicular1.z - m_perpendicular2.z * m_perpendicular1.y;
            cy = m_perpendicular2.z * m_perpendicular1.x - m_perpendicular2.x * m_perpendicular1.z;
            cz = m_perpendicular2.x * m_perpendicular1.y - m_perpendicular2.y * m_perpendicular1.x;
            offset.set(cx, cy, cz, 0.0f);
        }
        offset.mul4(m_radius);
        hkVector4 start;
        start.setAdd4(m_vertexA, offset);
        hkVector4 end;
        end.setSub4(m_vertexB, offset);
        hkReal totalRadius = m_radius + m_cylRadius;

        {
            hkVector4 closest;
            hkCapsuleShape::closestPointLineSeg(input.m_from, start, end, closest);
            hkVector4 fromToAxis;
            fromToAxis.setSub4(input.m_from, closest);
            if (1.0f / hkCylinderShape_sqrtInvD(fromToAxis.lengthSquared3()) < totalRadius) {
                // within the radius: inside unless the start is beyond one of the end planes
                hkVector4 axis;
                axis.setSub4(end, start);
                hkVector4 fromStart;
                fromStart.setSub4(input.m_from, start);
                if (axis.dot3(fromStart) > 0.0f) {
                    hkVector4 fromEnd;
                    fromEnd.setSub4(input.m_from, end);
                    if (axis.dot3(fromEnd) < 0.0f) {
                        goto rayMissed;
                    }
                }
            }
        }

        hkVector4 rayPoint;
        hkVector4 axisPoint;
        hkReal distSquared = HK_REAL_MAX;
        hkVector4 rayDir;
        rayDir.setSub4(input.m_to, input.m_from);
        hkVector4 axis;
        axis.setSub4(end, start);
        hkReal rayT;
        hkReal axisT;
        hkCapsuleShape::closestInfLineSegInfLineSeg(input.m_from, rayDir, start, axis, distSquared, rayT, axisT,
                                                    rayPoint, axisPoint);
        if (distSquared > totalRadius * totalRadius) {
            goto rayMissed;
        }
        hkVector4 axisDir = axis;
        if (!(axisDir.lengthSquared3() > 1.1920929e-07f)) {
            goto rayMissed;
        }
        hkReal axisLength = 1.0f / hkCylinderShape_sqrtInvD(axisDir.lengthSquared3());
        axisDir.mul4(1.0f / axisLength);

        // back from the closest approach to where the ray enters the infinite cylinder
        hkVector4 rd = rayDir;
        hkVector4 perpendicular;
        perpendicular.setAddMul4(rd, axisDir, -rd.dot3(axisDir));
        hkReal halfChord = 1.0f / hkCylinderShape_sqrtInvD(totalRadius * totalRadius - distSquared);
        hkReal perpLengthInv = 0.0f;
        hkReal perpLengthSq = perpendicular.lengthSquared3();
        if (perpLengthSq != 0.0f) {
            perpLengthInv = hkCylinderShape_sqrtInvD(perpLengthSq);
        }
        hkReal back = halfChord * perpLengthInv;
        hkReal t = rayT - back;
        if (t >= results.m_hitFraction) {
            goto rayMissed;
        }
        hkVector4 hit;
        hit.setInterpolate4(input.m_from, input.m_to, t);
        hkReal startAlong = start.dot3(axisDir);
        hkReal hitAlong = hit.dot3(axisDir) - startAlong;
        if (t >= 0.0f && hitAlong > 0.0f && hitAlong < axisLength) {
            hkVector4 onAxis;
            onAxis.setInterpolate4(start, end, hitAlong / axisLength);
            hkVector4 normal;
            normal.setSub4(hit, onAxis);
            {
                hkReal lenSq = normal.lengthSquared3();
                hkReal inv = 0.0f;
                if (lenSq != inv) {
                    inv = hkCylinderShape_sqrtInvD(lenSq);
                }
                normal.mul4(inv);
            }
            results.m_normal = normal;
            results.m_hitFraction = t;
            results.unk18[results.unk38] = 0xFFFFFFFF;
            HK_TIMER_END();
            return true;
        }

        // the end cap on the side of the ray start
        {
            hkReal fromAlong = input.m_from.dot3(axisDir);
            hkVector4 capCenter;
            hkReal side;
            if (fromAlong < startAlong) {
                capCenter = start;
                side = -1.0f;
            } else if (fromAlong > startAlong + axisLength) {
                capCenter = end;
                side = 1.0f;
            } else {
                goto rayMissed;
            }
            hkVector4 toCap;
            toCap.setSub4(capCenter, input.m_from);
            hkReal num = -1.0f * (side * toCap.dot3(axisDir));
            if (num < 0.0f) {
                goto rayMissed;
            }
            hkReal denom = (-1.0f * side) * rayDir.dot3(axisDir);
            if (num >= denom * results.m_hitFraction) {
                goto rayMissed;
            }
            hkReal capT = num / denom;
            hkVector4 capHit;
            capHit.setInterpolate4(input.m_from, input.m_to, capT);
            hkVector4 onCap;
            onCap.setSub4(capHit, capCenter);
            if (onCap.lengthSquared3() > totalRadius * totalRadius) {
                goto rayMissed;
            }
            results.m_normal.setMul4(side, axisDir);
            results.m_hitFraction = capT;
            results.unk18[results.unk38] = 0xFFFFFFFF;
            HK_TIMER_END();
            return true;
        }
    }

rayMissed:
    HK_TIMER_END();
    return false;
}

// Statistics collector slots used by calcStatistics (vtable offsets 0x0C and 0x20).
struct hkStatisticsCollectorIface {
    virtual void unk00();
    virtual void addObject(const char* name, int count, const void* object); // 0x0C
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();                                                    // 0x20
};

void hkCylinderShape::calcStatistics(hkStatisticsCollector* collector) const {
    ((hkStatisticsCollectorIface*)collector)->addObject("Cylinder", 1, this);
    ((hkStatisticsCollectorIface*)collector)->unk20();
}

// Not yet decompiled in this unit:
//   0x802D2714   132  minValueRoundedUpTo1
//   0x802D2798     4  assertRoundUpThreshold
//   0x802D279C    96  __ct
//   0x802D45D0   100  calcStatistics

static hkStaticTypeInfo hkCylinderShapeTypeInfo("hkCylinderShape", hkCylinderShape::finishLoadedObjecthkCylinderShape, hkCylinderShape::cleanupLoadedObjecthkCylinderShape,
                                      hkCylinderShape::getVtablehkCylinderShape());
