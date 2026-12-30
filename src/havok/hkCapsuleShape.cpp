// Havok translation unit hkCapsuleShape.o (main.dol 0x802CEB14-0x802D0144).
// Functions in address order:
//   0x802CEB14    32  finishLoadedObjecthkCapsuleShape
//   0x802CEB34    20  cleanupLoadedObjecthkCapsuleShape
//   0x802CEB48    92  __dt
//   0x802CEBA4    60  getVtablehkCapsuleShape
//   0x802CEBE0   136  __ct
//   0x802CEC68   200  getSupportingVertex
//   0x802CED30   288  convertVertexIdsToVertices
//   0x802CEE50    36  getFirstVertex
//   0x802CEE74     8  getNumVertices
//   0x802CEE7C    20  getCollisionSpheresInfo
//   0x802CF338   668  closestInfLineSegInfLineSeg
//   0x802CF5D4   352  closestPointLineSeg
//   0x802D0084     8  getType
//   0x802D008C   100  calcStatistics
//   0x802D00F0    84  __sinit_\hkCapsuleShape_cpp

#include <havok/hkCapsuleShape.h>
#include <havok/hkRegistry.h>
#include <havok/hkShapeType.h>
#include <havok/hkShapeRayCastInput.h>
#include <havok/hkMonitorStream.h>
#include <havok/hkSphereShape.h>
#include <havok/hkCdPoint.h>


void hkCapsuleShape::finishLoadedObjecthkCapsuleShape(void* p) {
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = 1;
    ::new (p) hkCapsuleShape(flag);
}

void hkCapsuleShape::cleanupLoadedObjecthkCapsuleShape(void* p) {
    ((hkBaseObject*)p)->~hkBaseObject();
}

hkCapsuleShape::~hkCapsuleShape() {
}

#pragma push
#pragma auto_inline off
const void* hkCapsuleShape::getVtablehkCapsuleShape() {
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = 0;
    char buf[0x30] __attribute__((aligned(16)));
    hkCapsuleShape* p = ::new (buf) hkCapsuleShape(flag);
    return *(const void**)p;
}
#pragma pop

hkCapsuleShape::hkCapsuleShape(const hkVector4& vertexA, const hkVector4& vertexB, hkReal radius)
    : hkConvexShape(radius) {
    // TODO: clean up (the aligned local keeps the inlined base constructors' vtable stores).
    int dummy __attribute__((aligned(16))) = 0;
    m_vertexA = vertexA;
    m_vertexB = vertexB;
    m_vertexA.w = radius;
    m_vertexB.w = radius;
}

void hkCapsuleShape::convertVertexIdsToVertices(const u16* ids, int numIds, hkVector4* out) const {
    const hkVector4* vertices = &m_vertexA;
    for (numIds = numIds - 1; numIds >= 0; numIds--) {
        int id = *ids++;
        const hkVector4& vertex = *(const hkVector4*)((const char*)vertices + id);
        *out = vertex;
        out->setIntW(id);
        out++;
    }
}

void hkCapsuleShape::getFirstVertex(hkVector4& out) const {
    out.x = m_vertexB.x;
    out.y = m_vertexB.y;
    out.z = m_vertexB.z;
    out.w = m_vertexB.w;
}

int hkCapsuleShape::getNumVertices() const {
    return 2;
}

void hkCapsuleShape::getCollisionSpheresInfo(hkCollisionSpheresInfo* out) const {
    out->m_numSpheres = 2;
    out->m_flag = 1;
}

// The two capsule end points, copied in order.
hkVector4* hkCapsuleShape::getCollisionSpheres(hkVector4* out) const {
    hkVector4* result = out;
    out[0] = m_vertexA;
    out[1] = m_vertexB;
    return result;
}

#pragma push
#pragma fp_contract on
// Havok's hkTransform assignment: all four columns are read before any is written.
static inline void hkCapsuleShape_copyTransform(hkTransform& out, const hkTransform& t) {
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

// The box around the two end points in world space (transformed through a copy of the transform, as Havok's
// hkVector4Util::transformPoints does), grown by the radius and the tolerance.
void hkCapsuleShape::getAabb(const hkTransform& localToWorld, hkReal tolerance, hkAabb& out) const {
    hkVector4 tol4;
    hkVector4 obj[2];
    hkTransform unaliased;
    hkReal d = tolerance + m_radius;
    tol4.x = d; tol4.y = d; tol4.z = d; tol4.w = d;
    hkCapsuleShape_copyTransform(unaliased, localToWorld);
    // TODO: clean up: the float views with the j = i * 4 offset keep the two unrolled points interleaved; obj[i] and
    // (&m_vertexA)[i] give the same code with the points one after the other (81%).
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
    out.m_min.setMin4(obj[0], obj[1]);
    out.m_min.sub4(tol4);
    out.m_max.setMax4(obj[0], obj[1]);
    out.m_max.add4(tol4);
}
#pragma pop

int hkCapsuleShape::getType() const {
    return HK_SHAPE_CAPSULE;
}

// Not yet decompiled in this unit:
//   0x802CF5D4   352  closestPointLineSeg
//   0x802CF734  2384  castRay

static hkStaticTypeInfo hkCapsuleShapeTypeInfo("hkCapsuleShape", hkCapsuleShape::finishLoadedObjecthkCapsuleShape, hkCapsuleShape::cleanupLoadedObjecthkCapsuleShape,
                                      hkCapsuleShape::getVtablehkCapsuleShape());

// BYTES: the ray code is compiled with fused multiply-add contraction (as the rest of the unit after it).
#pragma fp_contract on

// The reciprocal square root with the estimate held in a double.
static inline hkReal hkCapsuleShape_sqrtInv(hkReal x) {
    if (x <= 0.0f) {
        u32 bits = 0x7f800000;
        return *(hkReal*)&bits;
    }
    double estimate = __frsqrte(x);
    hkReal r = (hkReal)estimate;
    return (0.5f * r) * -(r * (x * r) - 3.0f);
}

// A ray starting inside the capsule misses. Otherwise the ray is tested against the infinite cylinder around the
// axis: a hit between the end points is a body hit; anything else goes to the sphere of the nearer end.
// TODO: clean up: draft (91.9); the rayPoint/axisPoint-first declaration order and the dead rd copy of rayDir
// only reproduce the target stack layout.
// The two segment endpoints as an array (0 = vertexA, 1 = vertexB).
static inline const hkVector4& getVertex(const hkCapsuleShape* shape, int i) {
    return (&shape->m_vertexA)[i];
}

hkBool hkCapsuleShape::castRay(const hkShapeRayCastInput& input, hkShapeRayCastOutput& results) const {
    HK_TIMER_BEGIN("rcCapsule");
    {
        hkVector4 closest;
        closestPointLineSeg(input.m_from, getVertex(this, 0), getVertex(this, 1), closest);
        hkVector4 fromToAxis;
        fromToAxis.setSub4(input.m_from, closest);
        if (1.0f / hkCapsuleShape_sqrtInv(fromToAxis.lengthSquared3()) < m_radius) {
            goto rayMissed;
        }
    }
    {
        hkVector4 rayPoint;
        hkVector4 axisPoint;
        hkReal distSquared = HK_REAL_MAX;
        hkVector4 rayDir;
        rayDir.setSub4(input.m_to, input.m_from);
        hkVector4 axis;
        axis.setSub4(getVertex(this, 1), getVertex(this, 0));
        hkReal rayT;
        hkReal axisT;
        closestInfLineSegInfLineSeg(input.m_from, rayDir, getVertex(this, 0), axis, distSquared, rayT, axisT, rayPoint,
                                    axisPoint);
        if (distSquared > m_radius * m_radius) {
            goto rayMissed;
        }

        hkVector4 axisDir = axis;
        hkReal axisLength;
        if (axisDir.lengthSquared3() > 1.1920929e-07f) {
            axisLength = 1.0f / hkCapsuleShape_sqrtInv(axisDir.lengthSquared3());
            axisDir.mul4(1.0f / axisLength);
        } else {
            axisDir.setZero4();
            axisLength = 0.0f;
        }

        // back from the closest approach to where the ray enters the cylinder
        hkReal along = rayDir.dot3(axisDir);
        hkVector4 rd = rayDir;
        hkVector4 perpendicular;
        perpendicular.setAddMul4(rd, axisDir, -along);
        hkReal halfChord = 1.0f / hkCapsuleShape_sqrtInv(m_radius * m_radius - distSquared);
        hkReal perpLengthInv = 0.0f;
        hkReal perpLengthSq = perpendicular.lengthSquared3();
        if (perpLengthSq != perpLengthInv) {
            perpLengthInv = hkCapsuleShape_sqrtInv(perpLengthSq);
        }
        hkReal back = halfChord * perpLengthInv;
        hkReal t = rayT - back;
        if (t >= results.m_hitFraction) {
            goto rayMissed;
        }

        hkVector4 hit;
        hit.setInterpolate4(input.m_from, input.m_to, t);
        hkReal axisStart = getVertex(this, 0).dot3(axisDir);
        hkReal hitAlong = hit.dot3(axisDir) - axisStart;
        if (t >= 0.0f && hitAlong > 0.0f && hitAlong < axisLength) {
            hkVector4 onAxis;
            onAxis.setInterpolate4(getVertex(this, 0), getVertex(this, 1), hitAlong / axisLength);
            hkVector4 normal;
            normal.setSub4(hit, onAxis);
            {
                hkReal lenSq = normal.lengthSquared3();
                hkReal inv = 0.0f;
                if (lenSq != inv) {
                    inv = hkVector4_sqrtInverse(lenSq);
                }
                normal.mul4(inv);
            }
            results.m_normal = normal;
            results.m_hitFraction = t;
            results.unk14 = HIT_BODY;
            results.unk18[results.unk38] = 0xFFFFFFFF;
            HK_TIMER_END();
            return true;
        }

        {
            hkReal fromAlong = input.m_from.dot3(axisDir) - axisStart;
            hkVector4 fromOnAxis;
            fromOnAxis.setInterpolate4(getVertex(this, 0), getVertex(this, 1), fromAlong / axisLength);
            hkVector4 fromToAxis;
            fromToAxis.setSub4(input.m_from, fromOnAxis);
            if (1.0f / hkCapsuleShape_sqrtInv(fromToAxis.lengthSquared3()) > m_radius && t < 0.0f) {
                goto rayMissed;
            }
        }

        // the end sphere on the side of the hit
        hkShapeRayCastInput sphereInput;
        sphereInput.unk20 = 0;
        sphereInput.unk24 = 0;
        int cap = (hitAlong <= 0.0f) ? HIT_CAP0 : HIT_CAP1;
        const hkVector4* verts = &getVertex(this, 0);
        const hkVector4& capCenter = verts[cap];
        sphereInput.m_from.setSub4(input.m_from, capCenter);
        sphereInput.m_to.setSub4(input.m_to, capCenter);
        hkSphereShape sphere(m_radius);
        HK_TIMER_END();
        if (sphere.castRay(sphereInput, results)) {
            results.unk14 = cap;
            return true;
        }
        return false;
    }

rayMissed:
    HK_TIMER_END();
    return false;
}

// Statistics collector slots used by calcStatistics (vtable offsets 0x0C and 0x20); see hkCylinderShape.cpp.
// Shape from https://github.com/jj-link/brawl src/havok/fn_802D008C.cpp.
struct hkStatisticsCollectorIface {
    virtual void unk00();
    virtual void addObject(const char* name, int count, const void* object); // 0x0C
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();                                                    // 0x20
};

// TODO: cleanup (shape from jj-link/brawl fn_802D008C)
void hkCapsuleShape::calcStatistics(hkStatisticsCollector* collector) const {
    ((hkStatisticsCollectorIface*)collector)->addObject("CapsuleShape", 1, this);
    ((hkStatisticsCollectorIface*)collector)->unk20();
}

// fn_802CEC68: body from https://github.com/jj-link/brawl src/havok/fn_802CEC68.cpp (namespaced; labels as in our symbols).
#include <types.h>
namespace jj_fn_802CEC68 {
#pragma fp_contract on

extern "C" {

extern "C" float lbl_805A4068;

struct Vec4 {
    float x, y, z, w;
};

struct Seg {
    char pad[0x10];
    Vec4 a;
    Vec4 b;
};

struct Out {
    float x, y, z;
    union {
        float w;
        int id;
    };
};

// TODO: cleanup (shape from jj-link/brawl fn_802CEC68)
void fn_802CEC68(Seg* s, Vec4* dir, Out* out) {
    __declspec(align(16)) Vec4 d;
    d.x = s->b.x - s->a.x;
    d.y = s->b.y - s->a.y;
    d.z = s->b.z - s->a.z;
    d.w = s->b.w - s->a.w;
    float dot = d.x * dir->x + d.y * dir->y + d.z * dir->z;
    int id;
    if (dot < lbl_805A4068) {
        out->x = s->a.x;
        id = 0;
        out->y = s->a.y;
        out->z = s->a.z;
        out->w = s->a.w;
    } else {
        out->x = s->b.x;
        id = 0x10;
        out->y = s->b.y;
        out->z = s->b.z;
        out->w = s->b.w;
    }
    out->id = id;
}

}
} // namespace jj_fn_802CEC68

// fn_802CF5D4: body from https://github.com/jj-link/brawl src/havok/fn_802CF5D4.cpp (namespaced; labels as in our symbols).
#include <types.h>
// Closest points of the two infinite lines a + t * dA and b + u * dB (t = 0 when they are parallel), and the
// squared distance between them.
// BYTES: the statement order of the dot products and hkAbsLane for both absolute values set the registers.
void hkCapsuleShape::closestInfLineSegInfLineSeg(const hkVector4& a, const hkVector4& dA, const hkVector4& b,
                                                 const hkVector4& dB, hkReal& distSquared, hkReal& t, hkReal& u,
                                                 hkVector4& pointA, hkVector4& pointB) {
    hkVector4 ab;
    ab.setSub4(b, a);
    hkReal dAdB = dA.dot3(dB);
    hkReal dAdA = dA.dot3(dA);
    hkReal dAab = dA.dot3(ab);
    hkReal dBdB = dB.dot3(dB);
    hkReal dBab = dB.dot3(ab);
    hkReal det = dAdA * dBdB - dAdB * dAdB;
    hkReal tolerance = 9.536743e-7f * (hkAbsLane(dAdA * dBdB) + dAdB * dAdB);
    if (hkAbsLane(det) > tolerance) {
        t = (dAab * dBdB - dBab * dAdB) / det;
    } else {
        t = 0.0f;
    }
    u = (t * dAdB - dBab) / dBdB;
    hkVector4 pa;
    pa = a;
    pa.setAddMul4(pa, dA, t);
    hkVector4 pb;
    pb = b;
    pb.setAddMul4(pb, dB, u);
    pointA = pa;
    pointB = pb;
    hkVector4 d;
    d.setSub4(pa, pb);
    distSquared = d.lengthSquared3();
}

namespace jj_fn_802CF5D4 {
#pragma fp_contract on
extern "C" float lbl_805A4068;
struct V4 { float x, y, z, w; } __attribute__((aligned(16)));

static inline float dot3(const V4& a, const V4& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

} // namespace jj_fn_802CF5D4

// TODO: cleanup (shape from jj-link/brawl fn_802CF5D4)
void hkCapsuleShape::closestPointLineSeg(const hkVector4& point, const hkVector4& segA, const hkVector4& segB,
                                         hkVector4& closest) {
    using namespace jj_fn_802CF5D4;
    const V4* a = (const V4*)&point;
    const V4* b = (const V4*)&segA;
    const V4* c = (const V4*)&segB;
    V4* out = (V4*)&closest;
    V4 d, e;
    d.x = b->x - a->x; d.y = b->y - a->y; d.z = b->z - a->z; d.w = b->w - a->w;
    e.x = c->x - b->x; e.y = c->y - b->y; e.z = c->z - b->z; e.w = c->w - b->w;
    float p = dot3(e, d);
    p = -p;
    float l = dot3(e, e);
    if (p <= lbl_805A4068) {
        out->x = b->x; out->y = b->y; out->z = b->z; out->w = b->w;
    } else if (p >= l) {
        out->x = c->x; out->y = c->y; out->z = c->z; out->w = c->w;
    } else {
        p /= l;
        out->x = p * e.x + b->x; out->y = p * e.y + b->y;
        out->z = p * e.z + b->z; out->w = p * e.w + b->w;
    }
}

