// Brawl physics wrapper translation unit ph_capsule_shape.o (main.dol 0x800962E0-0x80096690).
// Functions in address order with their map names:
//   0x800962E0   944  draw

#include <gf/gf_camera.h>
#include <havok/hkCapsuleShape.h>
#include <havok/hkMatrix4.h>
#include <havok/hkRigidBody.h>
#include <havok/hkRigidBodyCinfo.h>
#include <havok/hkTransform.h>
#include <ph/ph_shape.h>
#include <revolution/GX.h>

// phShape::draw (sets up the debug line state) and phShape::getMatrixPosture (returns the body's posture matrix).
extern "C" void fn_8009616C(phShape* shape);
extern "C" void fn_800960C8(hkMatrix4* out, phShape* shape);

// The debug drawing calls are compiled out of this build; their arguments are still built (address-taken locals).
static inline void phDebugSetMatrix(const nw4r::math::MTX34* m) {}
static inline void phDebugDrawLine(const nw4r::math::MTX34* view, const float* a, const float* b,
                                   const GXColor* colorA, const GXColor* colorB) {}

// The posture as a 3x4 matrix for the debug drawer, from copies of its columns.
static inline void phToMtx34(nw4r::math::MTX34* out, const hkMatrix4& in) {
    hkVector4 c0;
    c0 = in.m_col0;
    hkVector4 c1;
    c1 = in.m_col1;
    hkVector4 c2;
    c2 = in.m_col2;
    hkVector4 c3;
    c3 = in.m_col3;
    out->_00 = c0.x;
    out->_01 = c1.x;
    out->_02 = c2.x;
    out->_03 = c3.x;
    out->_10 = c0.y;
    out->_11 = c1.y;
    out->_12 = c2.y;
    out->_13 = c3.y;
    out->_20 = c0.z;
    out->_21 = c1.z;
    out->_22 = c2.z;
    out->_23 = c3.z;
}

// Debug drawing of the capsule's axis.
// TODO: clean up: the class and member names (phCapsuleShape::draw) are not recovered; the aligned dummy only switches
// copy propagation off (the posture address stays in a register) and the posture pointer is match-only.
extern "C" void fn_800962E0(phShape* self) {
    fn_8009616C(self);
    hkRigidBody* body = self->m_rigidBody;
    if (body == NULL) {
        return;
    }
    int dummy __attribute__((aligned(16))) = 0;
    hkRigidBodyCinfo cinfo;
    body->getCinfo(cinfo);
    const hkShape* shape = cinfo.m_shape;
    if (shape == NULL) {
        return;
    }
    if (shape->getType() != 8) {
        return;
    }
    const hkCapsuleShape* capsule = (const hkCapsuleShape*)shape;
    hkMatrix4 localA;
    hkMatrix4 localB;
    hkRotation rotation;
    hkTransform transformA;
    hkTransform transformB;
    hkMatrix4 posture;
    nw4r::math::MTX34 mtx;
    hkMatrix4 worldA;
    hkMatrix4 worldB;
    nw4r::math::MTX34 view;
    hkVector4 vertexA;
    hkVector4 vertexB;
    hkVector4 posA;
    hkVector4 posB;
    float pointA[3];
    float pointB[3];
    vertexA = capsule->m_vertexA;
    vertexB = capsule->m_vertexB;
    rotation.setIdentity();
    transformA.m_rotation = rotation;
    transformA.m_translation = vertexA;
    transformB.m_rotation = rotation;
    transformB.m_translation = vertexB;
    localA.set(transformA);
    localB.set(transformB);
    fn_800960C8(&posture, self);
    const hkMatrix4* p = &posture;
    phToMtx34(&mtx, *p);
    phDebugSetMatrix(&mtx);
    worldA.setMul(*p, localA);
    worldB.setMul(*p, localB);
    posA = worldA.m_col3;
    posB = worldB.m_col3;
    pointA[0] = posA.x;
    pointA[1] = posA.y;
    pointA[2] = posA.z;
    pointB[0] = posB.x;
    pointB[1] = posB.y;
    pointB[2] = posB.z;
    (nw4r::math::_MTX34&)view = gfCameraManager::getManager()->m_cameras[0].m_viewMatrix;
    GXColor colorA = {0x4F, 0xC4, 0x60, 0xFF};
    GXColor colorB = {0x4F, 0xC4, 0x60, 0xFF};
    phDebugDrawLine(&view, pointA, pointB, &colorA, &colorB);
}
