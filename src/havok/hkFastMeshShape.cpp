// Havok translation unit hkFastMeshShape.o (main.dol 0x802D46F4-0x802D4A94).
// Functions in address order:
//   0x802D46F4    84  finishLoadedObjecthkFastMeshShape
//   0x802D4748   152  __dt
//   0x802D47E0    20  cleanupLoadedObjecthkFastMeshShape
//   0x802D47F4   156  __dt
//   0x802D4890    92  getVtablehkFastMeshShape
//   0x802D48EC   344  getChildShape
//   0x802D4A44    80  __sinit_\hkFastMeshShape_cpp

#include <havok/hkFastMeshShape.h>
#include <havok/hkRegistry.h>
#include <havok/hkShapeType.h>

void hkFastMeshShape::finishLoadedObjecthkFastMeshShape(void* p) {
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = 1;
    ::new (p) hkFastMeshShape(hkFinishLoadedObjectFlag(flag));
}

void hkFastMeshShape::cleanupLoadedObjecthkFastMeshShape(void* p) {
    ((hkBaseObject*)p)->~hkBaseObject();
}

// The hkMeshShape destructor is emitted in this translation unit (the original has it here, not in hkMeshShape.o).
hkMeshShape::~hkMeshShape() {
}

hkFastMeshShape::~hkFastMeshShape() {
}

#pragma push
#pragma auto_inline off
const void* hkFastMeshShape::getVtablehkFastMeshShape() {
    char buf[0x50] __attribute__((aligned(16)));
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = 0;
    // BYTES: the flag goes in as a copy, built inside the placement new (after its null check).
    hkFastMeshShape* p = ::new (buf) hkFastMeshShape(hkFinishLoadedObjectFlag(flag));
    return *(const void**)p;
}
#pragma pop

#include <havok/hkTriangleShape.h>

// The fast mesh has one subpart with 16-bit indices: the key is the triangle index.
const hkShape* hkFastMeshShape::getChildShape(u32 key, ShapeBuffer& buffer) const {
    // TODO: clean up (the aligned local only switches copy propagation off: with it the base vtable stores stay).
    int dummy __attribute__((aligned(16))) = 0;
    const hkMeshShapeSubpart& part = m_subparts[0];
    const u16* indices = (const u16*)((const char*)part.m_indexBase + part.m_indexStriding * key);
    const hkVector4* v0 = (const hkVector4*)((const char*)part.m_vertexBase + part.m_vertexStriding * indices[0]);
    const hkVector4* v1 = (const hkVector4*)((const char*)part.m_vertexBase + part.m_vertexStriding * indices[1]);
    const hkVector4* v2 = (const hkVector4*)((const char*)part.m_vertexBase + part.m_vertexStriding * indices[2]);
    hkTriangleShape* triangle = ::new (buffer) hkTriangleShape(m_radius);
    triangle->m_vertexA.setMul4(*v0, m_scaling);
    triangle->m_vertexB.setMul4(*v1, m_scaling);
    triangle->m_vertexC.setMul4(*v2, m_scaling);
    return triangle;
}

static hkStaticTypeInfo hkFastMeshShapeTypeInfo("hkFastMeshShape", hkFastMeshShape::finishLoadedObjecthkFastMeshShape, hkFastMeshShape::cleanupLoadedObjecthkFastMeshShape,
                                      hkFastMeshShape::getVtablehkFastMeshShape());

#include <types.h>

// fn_802D4A94: body from https://github.com/jj-link/brawl src/havok/fn_802D4A94.cpp (namespaced).
namespace jj_fn_802D4A94 {
// TODO: cleanup: the container interface thunk of getChildShape (shape from jj-link/brawl fn_802D4A94)
// BYTES: a tail call (getChildShape is defined above and would be inlined).
#pragma push
#pragma dont_inline on
extern "C" const hkShape* fn_802D4A94(void* self, u32 key, hkShapeContainer::ShapeBuffer& buffer) {
    return ((const hkFastMeshShape*)(reinterpret_cast<u8*>(self) - 0xc))->hkFastMeshShape::getChildShape(key, buffer);
}
#pragma pop
} // namespace jj_fn_802D4A94

// fn_802D4A9C: body from https://github.com/jj-link/brawl src/havok/fn_802D4A9C.cpp (namespaced).
namespace jj_fn_802D4A9C {
extern "C" void fn_802D53A4(void*);

// TODO: cleanup (shape from jj-link/brawl fn_802D4A9C)
extern "C" void fn_802D4A9C(void* self) {
    fn_802D53A4(reinterpret_cast<u8*>(self) - 0xc);
}
} // namespace jj_fn_802D4A9C

// fn_802D4AA4: body from https://github.com/jj-link/brawl src/havok/fn_802D4AA4.cpp (namespaced).
namespace jj_fn_802D4AA4 {
extern "C" void fn_802D52FC(void*);

// TODO: cleanup (shape from jj-link/brawl fn_802D4AA4)
extern "C" void fn_802D4AA4(void* self) {
    fn_802D52FC(reinterpret_cast<u8*>(self) - 0xc);
}
} // namespace jj_fn_802D4AA4

// fn_802D4AAC: body from https://github.com/jj-link/brawl src/havok/fn_802D4AAC.cpp (namespaced).
namespace jj_fn_802D4AAC {
// MATCH-ONLY: secondary-base this-adjusting thunk; the callee is bound by its mangled name until the
// owning class (hkShapeContainer base at +0xC) is modelled.
extern "C" void __dt__15hkFastMeshShapeFv(void*);

// TODO: cleanup (shape from jj-link/brawl fn_802D4AAC)
extern "C" void fn_802D4AAC(void* self) {
    __dt__15hkFastMeshShapeFv(reinterpret_cast<u8*>(self) - 0xc);
}
} // namespace jj_fn_802D4AAC
