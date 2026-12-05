// Havok translation unit hkBoxShape.o (main.dol 0x802CD884-0x802CE588).
// Functions in address order:
//   0x802CD884    32  finishLoadedObjecthkBoxShape
//   0x802CD8A4    20  cleanupLoadedObjecthkBoxShape
//   0x802CD8B8    92  __dt
//   0x802CD914    60  getVtablehkBoxShape
//   0x802CD950    96  calcStatistics
//   0x802CD9B0     8  getType
//   0x802CD9B8    36  getFirstVertex
//   0x802CD9DC   748  getAabb
//   0x802CDCC8   204  getSupportingVertex
//   0x802CDD94   300  convertVertexIdsToVertices
//   0x802CDEC0    20  getCollisionSpheresInfo
//   0x802CDED4   448  getCollisionSpheres
//   0x802CE094  1184  castRay
//   0x802CE534    84  __sinit_\hkBoxShape_cpp

#include <havok/hkBoxShape.h>
#include <havok/hkRegistry.h>
#include <havok/hkShapeType.h>
#include <havok/hkShapeRayCastInput.h>
#include <havok/hkMonitorStream.h>

void hkBoxShape::finishLoadedObjecthkBoxShape(void* p) {
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = 1;
    ::new (p) hkBoxShape(flag);
}

void hkBoxShape::cleanupLoadedObjecthkBoxShape(void* p) {
    ((hkBaseObject*)p)->~hkBaseObject();
}

hkBoxShape::~hkBoxShape() {
}

#pragma push
#pragma auto_inline off
const void* hkBoxShape::getVtablehkBoxShape() {
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = 0;
    char buf[0x20] __attribute__((aligned(16)));
    hkBoxShape* p = ::new (buf) hkBoxShape(flag);
    return *(const void**)p;
}
#pragma pop

int hkBoxShape::getType() const {
    return HK_SHAPE_BOX;
}

void hkBoxShape::getFirstVertex(hkVector4& out) const {
    out = m_halfExtents;
}

// HYPOTHESIS: Havok's hkAabbUtil::calcAabb (no out-of-line copy in the image).
static inline void hkBoxShape_calcAabb(const hkTransform& xf, const hkVector4& halfExtents, hkReal extraRadius, hkAabb& out) {
    hkVector4 he0;
    he0.setAll(halfExtents.x);
    hkVector4 he1;
    he1.setAll(halfExtents.y);
    hkVector4 he2;
    he2.setAll(halfExtents.z);
    hkVector4 ax0;
    ax0.setMul4(he0, xf.m_rotation.m_col0);
    ax0.setAbs4(ax0);
    hkVector4 ax1;
    ax1.setMul4(he1, xf.m_rotation.m_col1);
    ax1.setAbs4(ax1);
    hkVector4 ax2;
    ax2.setMul4(he2, xf.m_rotation.m_col2);
    ax2.setAbs4(ax2);
    hkVector4 max;
    hkVector4 min;
    hkVector4 tol;
    tol.setAll(extraRadius);
    // TODO: clean up: the target loads out.m_min into the min temporary (dead, overwritten below).
    min = out.m_min;
    max.setAdd4(ax0, ax1);
    ax2.add4(tol);
    max.add4(ax2);
    min.setNeg4(max);
    max.add4(xf.m_translation);
    min.add4(xf.m_translation);
    out.m_max = max;
    out.m_min = min;
}

// TODO: clean up: draft (65.7): register allocation and scheduling differ; the target keeps more of the dead
// stack stores (raw products, partial sums) and writes out only after all stack stores.
void hkBoxShape::getAabb(const hkTransform& xf, hkReal tolerance, hkAabb& out) const {
    hkBoxShape_calcAabb(xf, m_halfExtents, tolerance + m_radius, out);
}

void hkBoxShape::getCollisionSpheresInfo(hkCollisionSpheresInfo* out) const {
    out->m_numSpheres = 8;
    out->m_flag = 1;
}

// The eight corners of the unit box, indexed by vertex id / 2: id bit 3 = -x, bit 2 = -y, bit 1 = -z.
static const hkReal s_boxVertexSigns[8][4] = {
    {1.0f, 1.0f, 1.0f, 0.0f},  {1.0f, 1.0f, -1.0f, 0.0f},  {1.0f, -1.0f, 1.0f, 0.0f},  {1.0f, -1.0f, -1.0f, 0.0f},
    {-1.0f, 1.0f, 1.0f, 0.0f}, {-1.0f, 1.0f, -1.0f, 0.0f}, {-1.0f, -1.0f, 1.0f, 0.0f}, {-1.0f, -1.0f, -1.0f, 0.0f},
};

// The corner on the side of the direction: the half extents with the direction's sign bits; w holds the vertex id
// (the negative-lane mask without the w bit).
// TODO: clean up: the sign copy works on the float bits through u32 views; a readable version would be an hkVector4
// helper (setFlipSign4) once its out-of-line form is known.
void hkBoxShape::getSupportingVertex(const hkVector4& direction, hkVector4& out) const {
    out = m_halfExtents;
    const u32* d = (const u32*)&direction;
    u32* o = (u32*)&out;
    o[0] ^= d[0] & 0x80000000;
    o[1] ^= d[1] & 0x80000000;
    o[2] ^= d[2] & 0x80000000;
    o[3] ^= d[3] & 0x80000000;
    out.setIntW(out.compareLessThanZero4() & 0xE);
}

// Each id selects a corner (half extents times the corner's signs); w keeps the id.
// TODO: clean up: the byte offset is formed first and the table address added to it (the target updates the
// offset register with lfsux); a plain &s_boxVertexSigns[0][0] + id * 2 gives lfsx.
void hkBoxShape::convertVertexIdsToVertices(const u16* ids, int numIds, hkVector4* out) const {
    for (int i = numIds - 1; i >= 0; i--) {
        int id = *ids++;
        u32 off = id * 8;
        off += (u32)s_boxVertexSigns;
        const hkReal* sign = (const hkReal*)off;
        out->x = m_halfExtents.x * sign[0];
        out->y = m_halfExtents.y * sign[1];
        out->z = m_halfExtents.z * sign[2];
        out->w = m_halfExtents.w * sign[3];
        out->setIntW(id);
        out++;
    }
}

// The eight corners of the box, each a sphere of the convex radius.
hkVector4* hkBoxShape::getCollisionSpheres(hkVector4* out) const {
    static const hkReal s_cornerSigns[8][4] = {
        {1.0f, 1.0f, 1.0f, 1.0f},   {-1.0f, 1.0f, 1.0f, 1.0f},   {1.0f, -1.0f, 1.0f, 1.0f},   {-1.0f, -1.0f, 1.0f, 1.0f},
        {1.0f, 1.0f, -1.0f, 1.0f},  {-1.0f, 1.0f, -1.0f, 1.0f},  {1.0f, -1.0f, -1.0f, 1.0f},  {-1.0f, -1.0f, -1.0f, 1.0f},
    };
    hkVector4 extents;
    extents.x = m_halfExtents.x;
    extents.y = m_halfExtents.y;
    extents.z = m_halfExtents.z;
    extents.w = m_radius;
    hkVector4* sphere = out;
    const hkVector4* sign = (const hkVector4*)s_cornerSigns;
    for (int i = 0; i < 4; i++) {
        hkVector4 a;
        a.setMul4(extents, sign[0]);
        sphere[0] = a;
        hkVector4 b;
        b.setMul4(extents, sign[1]);
        sphere[1] = b;
        sphere += 2;
        sign += 2;
    }
    return out;
}

static hkStaticTypeInfo hkBoxShapeTypeInfo("hkBoxShape", hkBoxShape::finishLoadedObjecthkBoxShape, hkBoxShape::cleanupLoadedObjecthkBoxShape,
                                      hkBoxShape::getVtablehkBoxShape());

// Statistics collector slots used by calcStatistics (vtable offsets 0x0C and 0x20); see hkCylinderShape.cpp.
// Shape from https://github.com/jj-link/brawl src/havok/fn_802CD950.cpp.
struct hkStatisticsCollectorIface {
    virtual void unk00();
    virtual void addObject(const char* name, int count, const void* object); // 0x0C
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();                                                    // 0x20
};

// TODO: cleanup (shape from jj-link/brawl fn_802CD950)
void hkBoxShape::calcStatistics(hkStatisticsCollector* collector) const {
    ((hkStatisticsCollectorIface*)collector)->addObject("BoxShape", 1, this);
    ((hkStatisticsCollectorIface*)collector)->unk20();
}

// Ray against the box expanded by the convex radius, with outcodes per side: the ray misses when both ends are
// outside the same face, or starts inside. The entering parameter grows and the leaving one shrinks over the faces
// the ray crosses; the normal is the axis of the last entered face.
hkBool hkBoxShape::castRay(const hkShapeRayCastInput& input, hkShapeRayCastOutput& results) const {
    // TODO: clean up (the aligned local only switches copy propagation off, as in the original).
    int dummy __attribute__((aligned(16))) = 0;
    HK_TIMER_BEGIN("rcBox");
    {
        // Declared in reverse for the stack slots of the target.
        hkVector4 negHalfExtents;
        hkVector4 halfExtents;
        hkVector4 radius;
        radius.setAll3(m_radius);
        halfExtents.setAdd4(m_halfExtents, radius);
        negHalfExtents.setNeg4(halfExtents);

        int outFromPos = halfExtents.compareLessEqual4(input.m_from) & 0xe;
        int outFromNeg = input.m_from.compareLessEqual4(negHalfExtents) & 0xe;
        int outToPos = halfExtents.compareLessEqual4(input.m_to) & 0xe;
        int outToNeg = input.m_to.compareLessEqual4(negHalfExtents) & 0xe;
        if ((outFromPos & outToPos) || (outFromNeg & outToNeg) || (outFromPos | outFromNeg) == 0) {
            goto rayMissed;
        }

        static const int axisBits[3] = {8, 4, 2};
        // TODO: clean up: the table is read through a pointer (gives the lwzu of the target).
        const int* ab = axisBits;
        int bits[3] = {ab[0], ab[1], ab[2]};
        hkReal enter = 0.0f;
        hkReal leave = results.m_hitFraction;
        hkReal sign = 1.0f;
        hkVector4 normal;
        int bit; // TODO: clean up: declared out here for the register order of the target
        int outFrom = outFromPos;
        int outcode = outFromPos | outToPos;
        for (int side = 1; side >= 0; side--) {
            for (int i = 2; i >= 0; i--) {
                bit = bits[i];
                if (outcode & bit) {
                    // TODO: clean up: one load of the plane offset for both ends (register order of the target).
                    hkReal h = negHalfExtents(i);
                    hkReal dFrom = sign * input.m_from(i) + h;
                    hkReal dTo = sign * input.m_to(i) + h;
                    hkReal t = dFrom / (dFrom - dTo);
                    if (outFrom & bit) {
                        if (t >= enter) {
                            enter = t;
                            normal.setZero4();
                            normal(i) = sign;
                        }
                    } else {
                        leave = (leave < t) ? leave : t;
                    }
                    if (leave < enter) {
                        HK_TIMER_END();
                        return false;
                    }
                }
            }
            sign = -1.0f;
            outFrom = outFromNeg;
            outcode = outFromNeg | outToNeg;
        }

        results.m_normal = normal;
        results.m_hitFraction = enter;
        results.unk18[results.unk38] = 0xFFFFFFFF;
    }
    HK_TIMER_END();
    return true;

rayMissed:
    HK_TIMER_END();
    return false;
}
