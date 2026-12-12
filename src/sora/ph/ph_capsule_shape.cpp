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

static inline void phToMtx34(nw4r::math::MTX34* out, const hkMatrix4& m) {
    out->_00 = m.m_col0.x;
    out->_01 = m.m_col1.x;
    out->_02 = m.m_col2.x;
    out->_03 = m.m_col3.x;
    out->_10 = m.m_col0.y;
    out->_11 = m.m_col1.y;
    out->_12 = m.m_col2.y;
    out->_13 = m.m_col3.y;
    out->_20 = m.m_col0.z;
    out->_21 = m.m_col1.z;
    out->_22 = m.m_col2.z;
    out->_23 = m.m_col3.z;
}

#pragma opt_lifetimes off
#pragma opt_dead_assignments off
// Debug drawing of the capsule's axis.
// TODO: clean up: the class and member names (phCapsuleShape::draw) are not recovered; the aligned dummy switches copy
// propagation off so the posture address stays in a register, and the posture copy m sits right below the camera matrix
// instead of at the bottom of the frame (stack layout is the only remaining difference).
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
    hkMatrix4 m;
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
    m = *p;
    phToMtx34(&mtx, m);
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
