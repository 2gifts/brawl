// Havok translation unit hkMeshShape.o (main.dol 0x802D51F4-0x802D5CAC).
// Functions in address order:
//   0x802D51F4    52  finishLoadedObjecthkMeshShape
//   0x802D5228    20  cleanupLoadedObjecthkMeshShape
//   0x802D523C    72  getVtablehkMeshShape
//   0x802D5284   112  __ct
//   0x802D52F4     8  getType
//   0x802D54A0   508  getChildShape
//   0x802D5734   348  addToAabb
//   0x802D5890   544  getAabb
//   0x802D5AB0   244  addSubpart
//   0x802D5BA4   180  calcStatistics
//   0x802D5C58    84  __sinit_\hkMeshShape_cpp

#include <havok/hkMeshShape.h>
#include <havok/hkAabb.h>
#include <havok/hkTransform.h>
#include <havok/hkRegistry.h>
#include <havok/hkShapeType.h>

// BYTES: the flag goes in as a copy, built inside the placement new (after its null check).
void hkMeshShape::finishLoadedObjecthkMeshShape(void* p) {
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = 1;
    ::new (p) hkMeshShape(hkFinishLoadedObjectFlag(flag));
}

void hkMeshShape::cleanupLoadedObjecthkMeshShape(void* p) {
    ((hkBaseObject*)p)->~hkBaseObject();
}

#pragma push
#pragma auto_inline off
const void* hkMeshShape::getVtablehkMeshShape() {
    char buf[0x50] __attribute__((aligned(16)));
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = 0;
    ::new (buf) hkMeshShape(hkFinishLoadedObjectFlag(flag));
    return *(const void**)buf;
}
#pragma pop

hkMeshShape::hkMeshShape(const hkFinishLoadedObjectFlag& flag) : m_subparts(flag) {
    if (flag.m_finishing == 0) {
        return;
    }
    // Subparts loaded without a material index striding type get the default (int8).
    for (int i = 0; i < m_subparts.getSize(); i++) {
        if (m_subparts[i].m_materialIndexStridingType == hkMeshShapeSubpart::MATERIAL_INDICES_INVALID) {
            m_subparts[i].m_materialIndexStridingType = hkMeshShapeSubpart::MATERIAL_INDICES_INT8;
        }
    }
}


int hkMeshShape::getType() const {
    return HK_SHAPE_TRIANGLE_COLLECTION;
}



#include <havok/hkTriangleShape.h>

// hkTriangleUtil::isDegenerate (hkTriangleUtil.o) and its default tolerance (an .sdata float, 1e-7).
// TODO: clean up: declare both in an hkTriangleUtil header and name them in symbols.txt.
extern "C" hkBool isDegenerate__14hkTriangleUtilFRC9hkVector4RC9hkVector4RC9hkVector4f(const hkVector4& a, const hkVector4& b, const hkVector4& c, hkReal tolerance);
extern "C" hkReal lbl_8059EFC8;

// The first key whose triangle is not degenerate.
int hkMeshShape::getFirstKey() const {
    ShapeBuffer buffer;
    const hkTriangleShape* triangle = (const hkTriangleShape*)getChildShape(0, buffer);
    if (!isDegenerate__14hkTriangleUtilFRC9hkVector4RC9hkVector4RC9hkVector4f(triangle->m_vertexA, triangle->m_vertexB, triangle->m_vertexC, lbl_8059EFC8)) {
        return 0;
    }
    return getNextKey(0);
}

// Keys hold the subpart index in the top m_numBitsForSubpartIndex bits and the triangle index below; degenerate
// triangles are skipped, -1 ends the walk.
int hkMeshShape::getNextKey(int key) const {
    u32 subpart = (u32)key >> (32 - m_numBitsForSubpartIndex);
    int triangleIndex = key & (0xFFFFFFFF >> m_numBitsForSubpartIndex);
    int nextKey;
    do {
        triangleIndex++;
        if (triangleIndex >= m_subparts[subpart].m_numTriangles) {
            subpart++;
            if (subpart >= (u32)m_subparts.m_size) {
                return -1;
            }
            triangleIndex = 0;
        }
        nextKey = triangleIndex | (subpart << (32 - m_numBitsForSubpartIndex));
        ShapeBuffer buffer;
        const hkTriangleShape* triangle = (const hkTriangleShape*)getChildShape(nextKey, buffer);
        if (!isDegenerate__14hkTriangleUtilFRC9hkVector4RC9hkVector4RC9hkVector4f(triangle->m_vertexA, triangle->m_vertexB, triangle->m_vertexC, lbl_8059EFC8)) {
            break;
        }
    } while (true);
    return nextKey;
}

#include <havok/hkTriangleShape.h>

// Builds the key's triangle (scaled vertices, w = 0) in the buffer.
const hkShape* hkMeshShape::getChildShape(u32 key, ShapeBuffer& buffer) const {
    // TODO: clean up (the aligned local only switches copy propagation off: the materialized striding-type test).
    int dummy __attribute__((aligned(16))) = 0;
    int triangleIndex = key & (0xffffffff >> m_numBitsForSubpartIndex);
    int subpartIndex = key >> (32 - m_numBitsForSubpartIndex);
    const hkMeshShapeSubpart& part = m_subparts[subpartIndex];
    const hkReal* p0;
    const hkReal* p1;
    const hkReal* p2;
    if (part.m_stridingType == hkMeshShapeSubpart::INDICES_INT16) {
        const u16* tri = (const u16*)((const char*)part.m_indexBase + part.m_indexStriding * triangleIndex);
        p0 = (const hkReal*)((const char*)part.m_vertexBase + part.m_vertexStriding * tri[0]);
        p1 = (const hkReal*)((const char*)part.m_vertexBase + part.m_vertexStriding * tri[1]);
        p2 = (const hkReal*)((const char*)part.m_vertexBase + part.m_vertexStriding * tri[2]);
    } else {
        const int* tri = (const int*)((const char*)part.m_indexBase + part.m_indexStriding * triangleIndex);
        p0 = (const hkReal*)((const char*)part.m_vertexBase + part.m_vertexStriding * tri[0]);
        p1 = (const hkReal*)((const char*)part.m_vertexBase + part.m_vertexStriding * tri[1]);
        p2 = (const hkReal*)((const char*)part.m_vertexBase + part.m_vertexStriding * tri[2]);
    }
    hkVector4 v0;
    v0.set(p0[0] * m_scaling.x, p0[1] * m_scaling.y, p0[2] * m_scaling.z, 0.0f);
    hkVector4 v1;
    v1.set(p1[0] * m_scaling.x, p1[1] * m_scaling.y, p1[2] * m_scaling.z, 0.0f);
    hkVector4 v2;
    v2.set(p2[0] * m_scaling.x, p2[1] * m_scaling.y, p2[2] * m_scaling.z, 0.0f);
    hkTriangleShape* triangle = ::new (buffer) hkTriangleShape(m_radius);
    triangle->m_vertexA = v0;
    triangle->m_vertexB = v1;
    triangle->m_vertexC = v2;
    return triangle;
}

// A key holds the subpart index in its top m_numBitsForSubpartIndex bits and the triangle index below them.
// The subparts base is read before the key is split (its register order).
u32 hkMeshShape::getCollisionFilterInfo(u32 key) const {
    const hkMeshShapeSubpart* parts = m_subparts.begin();
    int subpartIndex = key >> (32 - m_numBitsForSubpartIndex);
    int triangleIndex = key & (0xffffffff >> m_numBitsForSubpartIndex);
    const hkMeshShapeSubpart& part = parts[subpartIndex];
    const u32* material;
    const u8* indexBase = (const u8*)part.m_materialIndexBase;
    if (indexBase != NULL) {
        int materialIndex;
        if (part.m_materialIndexStridingType == hkMeshShapeSubpart::MATERIAL_INDICES_INT8) {
            materialIndex = indexBase[triangleIndex * part.m_materialIndexStriding];
        } else {
            materialIndex = *(const u16*)(indexBase + triangleIndex * part.m_materialIndexStriding);
        }
        material = (const u32*)((const u8*)part.m_materialBase + part.m_materialStriding * materialIndex);
    } else {
        material = NULL;
    }
    if (material != NULL) {
        return *material;
    }
    return 0;
}

#pragma push
#pragma auto_inline off
void hkAabb::addToAabb(const hkTransform& localToWorld, const hkReal* v, const hkVector4& scaling) {
    hkVector4 vertex;
    vertex.set(v[0] * scaling.x, v[1] * scaling.y, v[2] * scaling.z, 0.0f);
    hkVector4 world;
    world.setTransformedPos(localToWorld, vertex);
    m_min.setMin4(m_min, world);
    m_max.setMax4(m_max, world);
}
#pragma pop

// The box of every triangle's three scaled vertices, widened by the radius and the tolerance.
void hkMeshShape::getAabb(const hkTransform& localToWorld, hkReal tolerance, hkAabb& out) const {
    out.m_min.set(3.40282e38f, 3.40282e38f, 3.40282e38f, 0.0f);
    out.m_max.set(-3.40282e38f, -3.40282e38f, -3.40282e38f, 0.0f);
    for (int s = 0; s < m_subparts.getSize(); s++) {
        const hkMeshShapeSubpart& part = m_subparts[s];
        for (int i = 0; i < part.m_numTriangles; i++) {
            const hkReal* v0;
            const hkReal* v1;
            const hkReal* v2;
            if (part.m_stridingType == hkMeshShapeSubpart::INDICES_INT16) {
                const u16* tri = (const u16*)((const char*)part.m_indexBase + part.m_indexStriding * i);
                v0 = (const hkReal*)((const char*)part.m_vertexBase + part.m_vertexStriding * tri[0]);
                v1 = (const hkReal*)((const char*)part.m_vertexBase + part.m_vertexStriding * tri[1]);
                v2 = (const hkReal*)((const char*)part.m_vertexBase + part.m_vertexStriding * tri[2]);
            } else {
                const int* tri = (const int*)((const char*)part.m_indexBase + part.m_indexStriding * i);
                v0 = (const hkReal*)((const char*)part.m_vertexBase + part.m_vertexStriding * tri[0]);
                v1 = (const hkReal*)((const char*)part.m_vertexBase + part.m_vertexStriding * tri[1]);
                v2 = (const hkReal*)((const char*)part.m_vertexBase + part.m_vertexStriding * tri[2]);
            }
            out.addToAabb(localToWorld, v0, m_scaling);
            out.addToAabb(localToWorld, v1, m_scaling);
            out.addToAabb(localToWorld, v2, m_scaling);
        }
    }
    // BYTES: the aligned-typedef value turns copy propagation off (the materialized striding-type test).
    hkSimdReal tol = tolerance + m_radius;
    hkVector4 tol4;
    tol4.setAll(tol);
    out.m_min.sub4(tol4);
    out.m_max.add4(tol4);
}

// A subpart without materials points its material base and index base at a zero vector (one material).
void hkMeshShape::addSubpart(const hkMeshShapeSubpart& part) {
    hkMeshShapeSubpart& sp = m_subparts.expandOne();
    sp = part;
    if (sp.m_materialIndexBase == 0) {
        sp.m_numMaterials = 1;
        sp.m_materialBase = &hkVector4Zero;
        sp.m_materialIndexBase = &hkVector4Zero;
    }
}

// Statistics collector slots used here (vtable offsets 0x0C, 0x10 and 0x20); see hkConvexVerticesShape.cpp.
struct hkMeshShapeStatisticsCollector {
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

void hkMeshShape::calcStatistics(hkStatisticsCollector* collector) const {
    hkMeshShapeStatisticsCollector* c = (hkMeshShapeStatisticsCollector*)collector;
    c->addObject("MeshShape", 1, this);
    c->addArray("SubParts", 1, m_subparts);
    c->endObject();
}

hkStaticTypeInfo hkMeshShapeTypeInfo("hkMeshShape", hkMeshShape::finishLoadedObjecthkMeshShape, hkMeshShape::cleanupLoadedObjecthkMeshShape,
                                      hkMeshShape::getVtablehkMeshShape());
