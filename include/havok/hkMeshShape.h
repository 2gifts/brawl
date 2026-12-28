#pragma once

#include <havok/hkShape.h>
#include <havok/hkShapeContainer.h>
#include <havok/hkShapeCollection.h>

#include <havok/hkArray.h>
#include <havok/hkWorldCinfo.h>

// One subpart of a mesh (0x30 bytes). Layout from hkMeshShapeClass.cpp.
struct hkMeshShapeSubpart {
    enum MaterialIndexStridingType {
        MATERIAL_INDICES_INVALID = 0,
        MATERIAL_INDICES_INT8 = 1,
        MATERIAL_INDICES_INT16 = 2,
    };

    void* m_vertexBase;                 // 0x00
    int m_vertexStriding;               // 0x04
    int m_numVertices;                  // 0x08
    enum IndexStridingType {
        INDICES_INVALID = 0,
        INDICES_INT16 = 1,
        INDICES_INT32 = 2,
    };

    void* m_indexBase;                  // 0x0C
    hkEnum<IndexStridingType, s8> m_stridingType; // 0x10
    hkEnum<MaterialIndexStridingType, s8> m_materialIndexStridingType; // 0x11
    int m_indexStriding;                // 0x14
    int m_numTriangles;                 // 0x18
    void* m_materialIndexBase;          // 0x1C
    int m_materialIndexStriding;        // 0x20
    void* m_materialBase;               // 0x24
    int m_materialStriding;             // 0x28
    int m_numMaterials;                 // 0x2C
};

// Triangle mesh shape (0x50 bytes). Layout from hkMeshShapeClass.cpp. The container interface is
// the embedded hkShapeContainer at 0x0C of the collection base.
struct hkMeshShape : hkShapeCollection {
    u8 unk14[0x0C];                         // 0x14 HYPOTHESIS: not in the reflection data
    hkVector4 m_scaling;                    // 0x20
    int m_numBitsForSubpartIndex;           // 0x30
    hkArray<hkMeshShapeSubpart> m_subparts; // 0x34
    hkReal m_radius;                        // 0x40
    int m_pad[3];                           // 0x44

    hkMeshShape(const hkFinishLoadedObjectFlag& flag) __attribute__((never_inline)); // finish-loading ctor: vtables and refcount only
    // Inline: the first copy is in hkFastMeshShape.o (the unit ahead of hkMeshShape.o).
    virtual ~hkMeshShape() {}

    static void finishLoadedObjecthkMeshShape(void* p);
    static void cleanupLoadedObjecthkMeshShape(void* p);
    static const void* getVtablehkMeshShape();

    virtual void calcStatistics(hkStatisticsCollector* collector) const; // 0x0C
    virtual int getType() const; // 0x10
    virtual void getAabb(const hkTransform& xf, hkReal tolerance, hkAabb& out) const; // 0x14
    // The filter info of the triangle's material (the first word of the material), 0 without materials.
    virtual u32 getCollisionFilterInfo(u32 key) const; // 0x44
    // Primary-vtable entries of the container overrides follow (the container sub-vtable at 0x28 reaches them
    // through thunks). HYPOTHESIS: addSubpart's parameter.
    virtual void addSubpart(const hkMeshShapeSubpart& part); // 0x48
    virtual int getFirstKey() const;                          // 0x4C
    virtual int getNextKey(int key) const;                    // 0x50
    virtual const hkShape* getChildShape(u32 key, ShapeBuffer& buffer) const; // 0x54
};
