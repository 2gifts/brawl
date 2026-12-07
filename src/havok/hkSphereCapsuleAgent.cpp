// Havok translation unit hkSphereCapsuleAgent.o (main.dol 0x802C3E88-0x802C6490).
// Not yet decompiled. Functions in address order:
//   0x802C3E88    92  __dt
//   0x802C3EE4   204  registerAgent
//   0x802C3FB0   120  createCapsuleSphereAgent
//   0x802C4028    92  __dt
//   0x802C4084   120  createSphereCapsuleAgent
//   0x802C40FC   104  cleanup
//   0x802C4164  1640  getClosestPoints
//   0x802C47CC  1640  staticGetClosestPoints
//   0x802C4E34  1100  staticGetPenetrations
//   0x802C5280    20  getPenetrations
//   0x802C5294  1768  processCollision
//   0x802C597C    72  getPenetrations
//   0x802C59C4    72  staticGetPenetrations
//   0x802C5A0C    72  getClosestPoints
//   0x802C5A54    72  staticGetClosestPoints
//   0x802C5A9C   352  staticLinearCast
//   0x802C5BFC  2100  processCollision
//   0x802C6430     4  updateShapeCollectionFilter
//   0x802C6434    92  __dt

#include <havok/hkSphereBoxAgent.h>
#include <havok/hkSphereCapsuleAgent.h>
#include <havok/hkCollisionInput.h>
#include <havok/hkSymmetricAgentFlipCollectors.h>
#include <havok/hkShapeType.h>
#include <havok/hkCollisionDispatcher.h>
#include <havok/hkCapsuleShape.h>
#include <havok/hkSphereShape.h>
#include <havok/hkCdBodyPairCollector.h>
#include <havok/hkCollideTriangleUtil.h>
#include <havok/hkMonitorStream.h>
#include <havok/hkTransform.h>

// Stand-ins for the symmetric linear cast (staticLinearCast, not written yet) and the linear cast of other units.
void hkSphereCapsuleAgent::registerAgent(hkCollisionDispatcher* dispatcher) {
    hkAgentFuncs capsule;
    capsule.create = (hkAgentFunc)createCapsuleSphereAgent;
    capsule.staticGetPenetrations = (hkAgentFunc)hkSymmetricAgentLinearCast_20hkSphereCapsuleAgent_::staticGetPenetrations;
    capsule.staticGetClosestPoints = (hkAgentFunc)hkSymmetricAgentLinearCast_20hkSphereCapsuleAgent_::staticGetClosestPoints;
    capsule.staticLinearCast = (hkAgentFunc)hkSymmetricAgentLinearCast_20hkSphereCapsuleAgent_::staticLinearCast;
    capsule.symmetricA = 1;
    capsule.symmetricB = 0;
    dispatcher->registerCollisionAgent(&capsule, HK_SHAPE_CAPSULE, HK_SHAPE_SPHERE);

    hkAgentFuncs sphere;
    sphere.create = (hkAgentFunc)createSphereCapsuleAgent;
    sphere.staticGetPenetrations = (hkAgentFunc)staticGetPenetrations;
    sphere.staticGetClosestPoints = (hkAgentFunc)staticGetClosestPoints;
    sphere.staticLinearCast = (hkAgentFunc)hkIterativeLinearCastAgent::staticLinearCast;
    sphere.symmetricA = 0;
    sphere.symmetricB = 0;
    dispatcher->registerCollisionAgent(&sphere, HK_SHAPE_SPHERE, HK_SHAPE_CAPSULE);
}

hkSphereCapsuleAgent* hkSphereCapsuleAgent::createCapsuleSphereAgent(void* unk0, void* unk1, void* unk2, hkContactMgr* contactMgr) {
    return new hkSphereCapsuleAgent(contactMgr);
}

hkSphereCapsuleAgent* hkSphereCapsuleAgent::createSphereCapsuleAgent(void* unk0, void* unk1, void* unk2, hkContactMgr* contactMgr) {
    return new hkSymmetricAgentLinearCast_20hkSphereCapsuleAgent_(contactMgr);
}

void hkSphereCapsuleAgent::cleanup() {
    u16 slot = unkC;
    if (slot != 0xFFFF) {
        ((hkContactMgr*)unk8)->removeContactPoint(slot);
    }
    delete this;
}

// Havok's hkTransform assignment: all four columns are read before any is written.
static inline void hkSphereCapsuleAgent_copyTransform(hkTransform& out, const hkTransform& t) {
    hkVector4 c0, c1, c2, tr;
    c0.x = t.m_rotation.m_col0.x; c0.y = t.m_rotation.m_col0.y; c0.z = t.m_rotation.m_col0.z; c0.w = t.m_rotation.m_col0.w;
    c1.x = t.m_rotation.m_col1.x; c1.y = t.m_rotation.m_col1.y; c1.z = t.m_rotation.m_col1.z; c1.w = t.m_rotation.m_col1.w;
    c2.x = t.m_rotation.m_col2.x; c2.y = t.m_rotation.m_col2.y; c2.z = t.m_rotation.m_col2.z; c2.w = t.m_rotation.m_col2.w;
    tr.x = t.m_translation.x; tr.y = t.m_translation.y; tr.z = t.m_translation.z; tr.w = t.m_translation.w;
    out.m_rotation.m_col0.x = c0.x; out.m_rotation.m_col0.y = c0.y; out.m_rotation.m_col0.z = c0.z; out.m_rotation.m_col0.w = c0.w;
    out.m_rotation.m_col1.x = c1.x; out.m_rotation.m_col1.y = c1.y; out.m_rotation.m_col1.z = c1.z; out.m_rotation.m_col1.w = c1.w;
    out.m_rotation.m_col2.x = c2.x; out.m_rotation.m_col2.y = c2.y; out.m_rotation.m_col2.z = c2.z; out.m_rotation.m_col2.w = c2.w;
    out.m_translation.x = tr.x; out.m_translation.y = tr.y; out.m_translation.z = tr.z; out.m_translation.w = tr.w;
}

// Havok's hkVector4Util::transformPoints: out[i] = t * in[i] through a copy of the transform.
static inline void hkSphereCapsuleAgent_transformPoints(const hkTransform& t, const hkVector4* in, int n, hkVector4* out) {
    hkTransform unaliased;
    hkSphereCapsuleAgent_copyTransform(unaliased, t);
    for (int i = 0; i < n; i++) {
        hkVector4& o = out[i];
        hkReal z = in[i].z;
        hkReal y = in[i].y;
        hkReal x = in[i].x;
        o.x = unaliased.m_translation.x + (x * unaliased.m_rotation.m_col0.x + y * unaliased.m_rotation.m_col1.x + z * unaliased.m_rotation.m_col2.x);
        o.y = unaliased.m_translation.y + (x * unaliased.m_rotation.m_col0.y + y * unaliased.m_rotation.m_col1.y + z * unaliased.m_rotation.m_col2.y);
        o.z = unaliased.m_translation.z + (x * unaliased.m_rotation.m_col0.z + y * unaliased.m_rotation.m_col1.z + z * unaliased.m_rotation.m_col2.z);
        o.w = 0.0f;
    }
}

// The pair penetrates when the sphere centre is closer to the capsule's segment (in world space) than the sum of
// the radii.
void hkSphereCapsuleAgent::staticGetPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, hkCollisionInput& input,
                                                 void* collector) {
    HK_TIMER_BEGIN("SphereCapsule");
    const hkSphereShape* sphereA = (const hkSphereShape*)bodyA.getShape();
    const hkCapsuleShape* capsB = (const hkCapsuleShape*)bodyB.getShape();

    const hkTransform& tB = bodyB.getTransform();
    const hkVector4& posA = bodyA.getTransform().m_translation;
    hkVector4 posB[2];
    hkSphereCapsuleAgent_transformPoints(tB, &capsB->m_vertexA, 2, posB);

    hkVector4 closestPoint;
    hkCollideTriangleUtil::closestPointLineSeg(posA, posB[0], posB[1], closestPoint);
    hkVector4 aMinusB;
    aMinusB.setSub4(closestPoint, posA);
    hkReal capsRadius = capsB->m_radius;
    hkReal sphereRadius = sphereA->m_radius;
    const hkReal radiusSum = sphereRadius + capsRadius;
    if (aMinusB.lengthSquared3() < radiusSum * radiusSum) {
        ((hkCdBodyPairCollector*)collector)->addCdBodyPair(bodyA, bodyB);
    }
    HK_TIMER_END();
}

void hkSphereCapsuleAgent::getPenetrations(const hkCdBody& unk0, const hkCdBody& unk1, hkCollisionInput& unk2, void* unk3) {
    staticGetPenetrations(unk0, unk1, unk2, unk3);
}

// Symmetric wrappers: the shapes are swapped and the collector is replaced by a flipping collector on the stack.
void hkSymmetricAgentLinearCast_20hkSphereCapsuleAgent_::getPenetrations(const hkCdBody& unk0, const hkCdBody& unk1, hkCollisionInput& unk2, void* unk3) {
    hkSymmetricAgentFlipBodyCollector flip(unk3);
    hkSphereCapsuleAgent::getPenetrations(unk1, unk0, unk2, &flip);
}

void hkSymmetricAgentLinearCast_20hkSphereCapsuleAgent_::staticGetPenetrations(const hkCdBody& unk0, const hkCdBody& unk1, hkCollisionInput& unk2, void* unk3) {
    hkSymmetricAgentFlipBodyCollector flip(unk3);
    hkSphereCapsuleAgent::staticGetPenetrations(unk1, unk0, unk2, &flip);
}

void hkSymmetricAgentLinearCast_20hkSphereCapsuleAgent_::getClosestPoints(const hkCdBody& unk0, const hkCdBody& unk1, hkCollisionInput& unk2, void* unk3) {
    hkSymmetricAgentFlipCollector flip(unk3);
    hkSphereCapsuleAgent::getClosestPoints(unk1, unk0, unk2, &flip);
}

void hkSymmetricAgentLinearCast_20hkSphereCapsuleAgent_::staticGetClosestPoints(const hkCdBody& unk0, const hkCdBody& unk1, hkCollisionInput& unk2, void* unk3) {
    hkSymmetricAgentFlipCollector flip(unk3);
    hkSphereCapsuleAgent::staticGetClosestPoints(unk1, unk0, unk2, &flip);
}

hkSymmetricAgentLinearCast_20hkSphereCapsuleAgent_::~hkSymmetricAgentLinearCast_20hkSphereCapsuleAgent_() {}

// Destructor of the symmetric box agent (map places it in this unit).
hkSymmetricAgentLinearCast_16hkSphereBoxAgent_::~hkSymmetricAgentLinearCast_16hkSphereBoxAgent_() {}

// The linear cast with the bodies swapped: the path is negated and each collector is wrapped in one that turns
// the points back.
void hkSymmetricAgentLinearCast_20hkSphereCapsuleAgent_::staticLinearCast(const hkCdBody& a, const hkCdBody& b, hkLinearCastCollisionInput& c, void* target, void* d) {
    const hkLinearCastCollisionInput& input = c;
    hkLinearCastCollisionInput flippedInput = input;
    flippedInput.m_path.setNeg4(input.m_path);
    hkSymmetricAgentFlipCastCollector flipped(input.m_path, target);
    if (d != 0) {
        hkSymmetricAgentFlipCastCollector flippedStart(input.m_path, d);
        hkIterativeLinearCastAgent::staticLinearCast(b, a, flippedInput, &flipped, &flippedStart);
    } else {
        hkIterativeLinearCastAgent::staticLinearCast(b, a, flippedInput, &flipped, 0);
    }
}
