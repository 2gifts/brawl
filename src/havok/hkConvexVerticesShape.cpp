// Havok translation unit hkConvexVerticesShape.o (main.dol 0x802D1588-0x802D256C).
// Functions in address order:
//   0x802D1588    32  finishLoadedObjecthkConvexVerticesShape
//   0x802D15A8    20  cleanupLoadedObjecthkConvexVerticesShape
//   0x802D15BC   196  __dt
//   0x802D1680    60  getVtablehkConvexVerticesShape
//   0x802D16BC     8  getType
//   0x802D16C4    48  getFirstVertex
//   0x802D16F4    20  getCollisionSpheresInfo
//   0x802D1708   452  getCollisionSpheres
//   0x802D18CC  1004  getAabb
//   0x802D1CB8   800  getSupportingVertex
//   0x802D1FD8   324  convertVertexIdsToVertices
//   0x802D211C   776  castRay
//   0x802D2424   244  calcStatistics
//   0x802D2518    84  __sinit_\hkConvexVerticesShape_cpp

#define HK_VECTOR4_LANE_VARIANTS // MATCH-ONLY: getAabb
#include <havok/hkConvexVerticesShape.h>
#include <havok/hkVector4ByIndex.h>
#include <havok/hkRegistry.h>
#include <havok/hkShapeType.h>
#include <havok/hkShapeRayCastInput.h>
#include <havok/hkMonitorStream.h>

void hkConvexVerticesShape::finishLoadedObjecthkConvexVerticesShape(void* p) {
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = 1;
    ::new (p) hkConvexVerticesShape(flag);
}

void hkConvexVerticesShape::cleanupLoadedObjecthkConvexVerticesShape(void* p) {
    ((hkBaseObject*)p)->~hkBaseObject();
}

hkConvexVerticesShape::~hkConvexVerticesShape() {
}

#pragma push
#pragma auto_inline off
const void* hkConvexVerticesShape::getVtablehkConvexVerticesShape() {
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = 0;
    char buf[0x50] __attribute__((aligned(16)));
    hkConvexVerticesShape* p = ::new (buf) hkConvexVerticesShape(flag);
    return *(const void**)p;
}
#pragma pop

int hkConvexVerticesShape::getType() const {
    return HK_SHAPE_CONVEX_VERTICES;
}

void hkConvexVerticesShape::getFirstVertex(hkVector4& out) const {
    out.x = m_rotatedVertices.begin()[0].m_x.x;
    out.y = m_rotatedVertices.begin()[0].m_y.x;
    out.z = m_rotatedVertices.begin()[0].m_z.x;
    out.w = 1.0f;
}

void hkConvexVerticesShape::getCollisionSpheresInfo(hkCollisionSpheresInfo* out) const {
    out->m_numSpheres = m_numVertices;
    out->m_flag = 1;
}

// Signed distance of a point from a plane equation (normal in xyz, offset in w). Written as one inline: dot3 plus
// w spelled out gave other registers for the products.
static inline hkReal hkConvexVerticesShape_planeDist(const hkVector4& plane, const hkVector4& p) {
    return plane.x * p.x + plane.y * p.y + plane.z * p.z + plane.w;
}

// Ray against the convex hull through its plane equations: the parameter where the ray enters the last front
// plane is the hit, unless the ray leaves a back plane first.
hkBool hkConvexVerticesShape::castRay(const hkShapeRayCastInput& input, hkShapeRayCastOutput& results) const {
    // TODO: clean up (the aligned local only switches copy propagation off, as in the original).
    int dummy __attribute__((aligned(16))) = 0;
    HK_TIMER_BEGIN("rcConvexVert");
    hkReal enter = -1.0f;
    hkReal leave = results.m_hitFraction;
    hkVector4 normal;
    for (int i = m_planeEquations.getSize() - 1; i >= 0; i--) {
        const hkVector4& plane = m_planeEquations[i];
        hkReal distFrom = hkConvexVerticesShape_planeDist(plane, input.m_from);
        hkReal distTo = hkConvexVerticesShape_planeDist(plane, input.m_to);
        if (distFrom >= 0.0f) {
            if (distTo >= 0.0f) {
                HK_TIMER_END();
                return false;
            }
            hkReal t = distFrom / (distFrom - distTo);
            if (enter <= t) {
                enter = t;
                normal = plane;
            }
        } else {
            if (distTo >= 0.0f) {
                hkReal t = distFrom / (distFrom - distTo);
                leave = (leave < t) ? leave : t;
            } else {
                continue;
            }
        }
        if (leave < enter) {
            HK_TIMER_END();
            return false;
        }
    }
    if (enter < 0.0f) {
        HK_TIMER_END();
        return false;
    }
    results.m_normal = normal;
    results.m_hitFraction = enter;
    results.unk18[results.unk38] = 0xFFFFFFFF;
    HK_TIMER_END();
    return true;
}

// Statistics collector slots used here (vtable offsets 0x0C, 0x10 and 0x20).
struct hkStatisticsCollectorIface {
    virtual void unk00();
    virtual void addObject(const char* name, int count, const void* object);                     // 0x0C
    virtual void addArrayBytes(const char* name, int type, const void* data, int used, int allocated); // 0x10
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void endObject();                                                                    // 0x20

    // Arrays that own their storage report their used and allocated bytes.
    template <typename T>
    void addArray(const char* name, int type, const hkArray<T>& array) {
        if ((array.m_capacityAndFlags & hkArrayBase::DONT_DEALLOCATE_FLAG) == 0) {
            addArrayBytes(name, type, array.m_data, array.m_size * sizeof(T), array.getCapacity() * sizeof(T));
        }
    }
};

void hkConvexVerticesShape::calcStatistics(hkStatisticsCollector* collector) const {
    hkStatisticsCollectorIface* c = (hkStatisticsCollectorIface*)collector;
    c->addObject("CvxVerts", 1, this);
    c->addArray("Verts", 1, m_rotatedVertices);
    c->addArray("Verts", 1, m_planeEquations);
    c->endObject();
}

// HYPOTHESIS: Havok's hkAabbUtil::calcAabb (the overload with a box centre; the image has no out-of-line copy).
// The half extents rotated into world space and widened by the radius, around the transformed box centre.
static inline void hkConvexVerticesShape_calcAabb(const hkTransform& xf, const hkVector4& halfExtents, const hkVector4& localCenter, hkReal extraRadius, hkAabb& out) {
    const hkMatrix3& rotation = xf.m_rotation;
    hkVector4 he0;
    he0.setAllLanes(halfExtents.x);
    hkVector4 he1;
    he1.setAllLanes(halfExtents.y);
    hkVector4 he2;
    he2.setAllLanes(halfExtents.z);
    hkVector4 ax0;
    ax0.setMul4(he0, rotation.m_col0);
    hkVector4 ax1;
    ax1.setMul4(he1, rotation.m_col1);
    hkVector4 ax2;
    ax2.setMul4(he2, rotation.m_col2);
    ax0.setAbs4Lanes(ax0);
    ax1.setAbs4Lanes(ax1);
    ax2.setAbs4Lanes(ax2);
    // Both start as copies of the output box and are overwritten below, as in hkBoxShape::getAabb.
    hkVector4 max = out.m_max;
    hkVector4 min = out.m_min;
    hkVector4 tol;
    tol.setAll(extraRadius);
    ax2.add4(tol);
    max.setAdd4(ax0, ax1);
    max.add4(ax2);
    min.setNeg4(max);
    hkVector4 center;
    hkSetTransformedPosByIndex(center, xf, localCenter);
    max.add4(center);
    min.add4(center);
    out.m_max = max;
    out.m_min = min;
}

void hkConvexVerticesShape::getAabb(const hkTransform& xf, hkReal tolerance, hkAabb& out) const {
    hkConvexVerticesShape_calcAabb(xf, m_aabbHalfExtents, m_aabbCenter, tolerance + m_radius, out);
}

// One sphere of the convex radius per vertex; the vertices are stored four to a block, one lane each.
hkVector4* hkConvexVerticesShape::getCollisionSpheres(hkVector4* out) const {
    hkVector4* sphere = out;
    const hkConvexVerticesShapeFourVectors* fv = m_rotatedVertices.begin();
    int i = m_numVertices - 1;
    for (; i >= 3; i -= 4) {
        hkVector4 v;
        v.set(fv->m_x.x, fv->m_y.x, fv->m_z.x, m_radius);
        sphere[0] = v;
        v.set(fv->m_x.y, fv->m_y.y, fv->m_z.y, m_radius);
        sphere[1] = v;
        v.set(fv->m_x.z, fv->m_y.z, fv->m_z.z, m_radius);
        sphere[2] = v;
        v.set(fv->m_x.w, fv->m_y.w, fv->m_z.w, m_radius);
        sphere[3] = v;
        sphere += 4;
        fv++;
    }
    if (i >= 0) {
        hkVector4 v;
        v.set(fv->m_x.x, fv->m_y.x, fv->m_z.x, m_radius);
        *sphere = v;
        sphere++;
    }
    if (i >= 1) {
        hkVector4 v;
        v.set(fv->m_x.y, fv->m_y.y, fv->m_z.y, m_radius);
        *sphere = v;
        sphere++;
    }
    if (i >= 2) {
        hkVector4 v;
        v.set(fv->m_x.z, fv->m_y.z, fv->m_z.z, m_radius);
        *sphere = v;
    }
    return out;
}

// Vertex id = block index * 4 + lane; w keeps the id.
void hkConvexVerticesShape::convertVertexIdsToVertices(const u16* ids, int numIds, hkVector4* out) const {
    for (int i = 0; i <= numIds - 1; i++) {
        int id = ids[i];
        const hkReal* lane = &m_rotatedVertices.begin()[id >> 2].m_x.x + (id & 3);
        out[i].x = lane[0];
        out[i].y = lane[4];
        out[i].z = lane[8];
        out[i].setIntW(id);
    }
}

// MATCH-ONLY: without the common subexpression pragma the vertex array pointer is loaded once and kept (95.0).
// Four vertices per step: the dot products of a block go to one vector, and only lanes that beat the best so far
// are searched (one case per mask of improved lanes; mask bits x=8, y=4, z=2, w=1).
#pragma push
#pragma opt_common_subs off
void hkConvexVerticesShape::getSupportingVertex(const hkVector4& direction, hkVector4& out) const {
    hkVector4 bestDot;
    bestDot.setAll(-3.40282e38f);
    const hkConvexVerticesShapeFourVectors* fv = m_rotatedVertices.begin();
    int bestIndex = 0;
    int n = m_rotatedVertices.getSize() * 4;
    for (int i = 0; i < n; i += 4) {
        hkVector4 dot;
        hkVector4 px;
        hkVector4 py;
        hkVector4 pz;
        px.setMul4(direction.x, fv->m_x);
        py.setMul4(direction.y, fv->m_y);
        dot.setAdd4(px, py);
        pz.setMul4(direction.z, fv->m_z);
        dot.add4(pz);
        int mask = bestDot.compareLessThan4(dot);
        if (mask) {
            hkReal best;
            switch (mask) {
            case 8:
            case 0:
                best = dot.x;
                bestIndex = i;
                break;
            case 4:
                best = dot.y;
                bestIndex = i + 1;
                break;
            case 2:
                best = dot.z;
                bestIndex = i + 2;
                break;
            case 1:
                best = dot.w;
                bestIndex = i + 3;
                break;
            case 11:
            caseXZW:
                if (dot.x > dot.z) {
                    if (dot.x > dot.w) {
                        best = dot.x;
                        bestIndex = i;
                    } else {
                        best = dot.w;
                        bestIndex = i + 3;
                    }
                } else if (dot.z > dot.w) {
                    best = dot.z;
                    bestIndex = i + 2;
                } else {
                    best = dot.w;
                    bestIndex = i + 3;
                }
                break;
            case 7:
            caseYZW:
                if (dot.y > dot.z) {
                    if (dot.y > dot.w) {
                        best = dot.y;
                        bestIndex = i + 1;
                    } else {
                        best = dot.w;
                        bestIndex = i + 3;
                    }
                } else if (dot.z > dot.w) {
                    best = dot.z;
                    bestIndex = i + 2;
                } else {
                    best = dot.w;
                    bestIndex = i + 3;
                }
                break;
            case 15:
            default:
                if (dot.x > dot.y) {
                    goto caseXZW;
                } else {
                    goto caseYZW;
                }
            }
            bestDot.setAll(best);
        }
        fv++;
    }
    const hkReal* lane = &m_rotatedVertices.begin()[(u32)bestIndex >> 2].m_x.x;
    lane += bestIndex & 3;
    out.x = lane[0];
    out.y = lane[4];
    out.z = lane[8];
    out.setIntW(bestIndex);
}
#pragma pop

static hkStaticTypeInfo hkConvexVerticesShapeTypeInfo("hkConvexVerticesShape", hkConvexVerticesShape::finishLoadedObjecthkConvexVerticesShape, hkConvexVerticesShape::cleanupLoadedObjecthkConvexVerticesShape,
                                      hkConvexVerticesShape::getVtablehkConvexVerticesShape());

