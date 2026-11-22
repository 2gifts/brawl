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
u32 hkMeshShape::getCollisionFilterInfo(u32 key) const {
    int subpartIndex = key >> (32 - m_numBitsForSubpartIndex);
    int triangleIndex = key & (0xffffffff >> m_numBitsForSubpartIndex);
    const hkMeshShapeSubpart& part = m_subparts[subpartIndex];
    const u32* material;
    if (part.m_materialIndexBase != NULL) {
        const u8* materialBase = (const u8*)part.m_materialBase;
        int materialStriding = part.m_materialStriding;
        int materialIndex;
        if (part.m_materialIndexStridingType == hkMeshShapeSubpart::MATERIAL_INDICES_INT8) {
            materialIndex = ((const u8*)part.m_materialIndexBase)[triangleIndex * part.m_materialIndexStriding];
        } else {
            materialIndex = *(const u16*)((const u8*)part.m_materialIndexBase + triangleIndex * part.m_materialIndexStriding);
        }
        material = (const u32*)(materialBase + materialIndex * materialStriding);
    } else {
        material = NULL;
    }
    if (material != NULL) {
        return *material;
    }
    return 0;
}

// Not yet decompiled in this unit:
//   0x802D5284   112  __ct
//   0x802D52FC   168  getFirstKey
//   0x802D53A4   252  getNextKey
//   0x802D54A0   508  getChildShape
//   0x802D5734   348  addToAabb
//   0x802D5890   544  getAabb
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
extern "C" void fn_802D54A0(void*);

// TODO: cleanup (shape from jj-link/brawl fn_802D5CAC)
extern "C" void fn_802D5CAC(void* self) {
    fn_802D54A0(reinterpret_cast<u8*>(self) - 0xc);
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

// TODO: clean up, give variables real names
namespace jj_802D5734 {
extern "C" void fn_802878F0(f32 *out, void *m, f32 *v);
extern "C" f32 lbl_805A4138;

extern "C" void fn_802D5734(f32 *bounds, void *m, const f32 *a, const f32 *b) {
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f4;
    f32 v[4] __attribute__((aligned(16)));
    f32 out[4] __attribute__((aligned(16)));

    temp_f4 = a[2] * b[2];
    temp_f3 = a[1] * b[1];
    temp_f1 = a[0] * b[0];
    v[2] = temp_f4;
    v[1] = temp_f3;
    v[0] = temp_f1;
    v[3] = lbl_805A4138;

    fn_802878F0(out, m, v);

    bounds[0] = (bounds[0] < out[0]) ? bounds[0] : out[0];
    bounds[1] = (bounds[1] < out[1]) ? bounds[1] : out[1];
    bounds[2] = (bounds[2] < out[2]) ? bounds[2] : out[2];
    bounds[3] = (bounds[3] < out[3]) ? bounds[3] : out[3];
    bounds[4] = (bounds[4] > out[0]) ? bounds[4] : out[0];
    bounds[5] = (bounds[5] > out[1]) ? bounds[5] : out[1];
    bounds[6] = (bounds[6] > out[2]) ? bounds[6] : out[2];
    bounds[7] = (bounds[7] > out[3]) ? bounds[7] : out[3];
}
}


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
