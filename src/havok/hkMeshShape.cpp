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

hkMeshShape::~hkMeshShape() {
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

// A key holds the subpart index in its top m_numBitsForSubpartIndex bits and the triangle index below them.
// TODO: clean up: 98.7%; the triangle index and the subpart pointer swap registers (r6/r7).
u32 hkMeshShape::getCollisionFilterInfo(u32 key) const {
    int subpartIndex = key >> (32 - m_numBitsForSubpartIndex);
    int triangleIndex = key & (0xffffffff >> m_numBitsForSubpartIndex);
    const hkMeshShapeSubpart& part = m_subparts[subpartIndex];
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

// Not yet decompiled in this unit:
//   0x802D5AB0   244  addSubpart
//   0x802D5BA4   180  calcStatistics

static hkStaticTypeInfo hkMeshShapeTypeInfo("hkMeshShape", hkMeshShape::finishLoadedObjecthkMeshShape, hkMeshShape::cleanupLoadedObjecthkMeshShape,
                                      hkMeshShape::getVtablehkMeshShape());

// fn_802D5BA4: body from https://github.com/jj-link/brawl src/havok/fn_802D5BA4.cpp (namespaced; labels as in our symbols).
#include <types.h>
namespace jj_fn_802D5BA4 {
extern "C" char lbl_80410C88[];

struct Obj {
    virtual void v0();
    virtual void v1(const char*, int, void*);
    virtual void v2(const char*, int, int, int, int);
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};

struct Data {
    char pad[0x34];
    int a;
    int b;
    unsigned c;
};

// TODO: cleanup (shape from jj-link/brawl fn_802D5BA4)
extern "C" void fn_802D5BA4(Data* d, Obj* o) {
    o->v1(lbl_80410C88, 1, d);
    unsigned c = d->c;
    const char* s = lbl_80410C88 + 10;
    if ((c & 0x80000000) == 0) {
        o->v2(s, 1, d->a, d->b * 0x30, (c & 0x3fffffff) * 0x30);
    }
    o->v6();
}
} // namespace jj_fn_802D5BA4

// fn_802D5AB0: body from https://github.com/jj-link/brawl src/havok/fn_802D5AB0.cpp (namespaced; memory singletons rebound to our names).
#include <types.h>
#include <havok/hkMemory.h>
#include <havok/hkThreadMemory.h>
#include <havok/hkArray.h>
namespace jj_fn_802D5AB0 {
struct Entry {
    int a, b, c, d;
    unsigned char e, f;
    int g, h;
    float* p;
    int i;
    float* q;
    int j, k;
};

struct Vec {
    Entry* data;
    int size;
    unsigned int capacity;
};

struct Object {
    unsigned char pad[0x34];
    Vec vec;
};

extern "C" float lbl_80532550[4];

// TODO: cleanup (shape from jj-link/brawl fn_802D5AB0)
extern "C" void fn_802D5AB0(Object* self, const Entry* src) {
    if (self->vec.size == (int)(self->vec.capacity & 0x3FFFFFFF)) {
        hkArrayUtil::_reserveMore((hkArrayBase*)(&self->vec), 0x30);
    }

    Entry* dst = &self->vec.data[self->vec.size++];
    dst->a = src->a;
    dst->b = src->b;
    dst->c = src->c;
    dst->d = src->d;
    dst->e = src->e;
    dst->f = src->f;
    dst->g = src->g;
    dst->h = src->h;
    dst->p = src->p;
    dst->i = src->i;
    dst->q = src->q;
    dst->j = src->j;
    dst->k = src->k;

    if (dst->p == 0) {
        dst->k = 1;
        dst->q = lbl_80532550;
        dst->p = lbl_80532550;
    }
}
} // namespace jj_fn_802D5AB0

#include <types.h>

// fn_802D5CAC: body from https://github.com/jj-link/brawl src/havok/fn_802D5CAC.cpp (namespaced).
namespace jj_fn_802D5CAC {
// TODO: cleanup: the container interface thunk of getChildShape (shape from jj-link/brawl fn_802D5CAC)
extern "C" const hkShape* fn_802D5CAC(void* self, u32 key, hkShapeContainer::ShapeBuffer& buffer) {
    return ((const hkMeshShape*)(reinterpret_cast<u8*>(self) - 0xc))->hkMeshShape::getChildShape(key, buffer);
}
} // namespace jj_fn_802D5CAC

// fn_802D5CB4: body from https://github.com/jj-link/brawl src/havok/fn_802D5CB4.cpp (namespaced).
namespace jj_fn_802D5CB4 {
// MATCH-ONLY: secondary-base this-adjusting thunk; the callee is bound by its mangled name until the
// owning class (hkShapeContainer base at +0xC) is modelled.
extern "C" void __dt__11hkMeshShapeFv(void*);

// TODO: cleanup (shape from jj-link/brawl fn_802D5CB4)
extern "C" void fn_802D5CB4(void* self) {
    __dt__11hkMeshShapeFv(reinterpret_cast<u8*>(self) - 0xc);
}
} // namespace jj_fn_802D5CB4



#include <havok/hkTriangleShape.h>

// hkTriangleUtil::isDegenerate (hkTriangleUtil.o) and its default tolerance (an .sdata float, 1e-7).
// TODO: clean up: declare both in an hkTriangleUtil header and name them in symbols.txt.
extern "C" hkBool fn_802D7260(const hkVector4& a, const hkVector4& b, const hkVector4& c, hkReal tolerance);
extern "C" hkReal lbl_8059EFC8;

// The first key whose triangle is not degenerate.
int hkMeshShape::getFirstKey() const {
    ShapeBuffer buffer;
    const hkTriangleShape* triangle = (const hkTriangleShape*)getChildShape(0, buffer);
    if (!fn_802D7260(triangle->m_vertexA, triangle->m_vertexB, triangle->m_vertexC, lbl_8059EFC8)) {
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
        if (!fn_802D7260(triangle->m_vertexA, triangle->m_vertexB, triangle->m_vertexC, lbl_8059EFC8)) {
            break;
        }
    } while (true);
    return nextKey;
}
