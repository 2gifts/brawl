// Havok translation unit hkSphereCapsuleAgent.o (main.dol 0x802C3E88-0x802C6490).
// Functions in address order:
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
#include <havok/hkVector4Util.h>
#include <havok/hkVector4PerpendicularVector.h>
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
#include <havok/hkMath.h>
#include <havok/hkSymmetricAgentProcessCollision.h>
#include <havok/hkCdPoint.h>
#include <havok/hkProcessCollisionOutput.h>

// TODO: clean up -- hkVector4_sqrtInverse with the estimate kept in its own double register.
static inline hkReal hkSphereCapsuleAgent_sqrtInverse(hkReal x) {
    if (x <= 0.0f) {
        u32 bits = 0x7f800000;
        return *(hkReal*)&bits;
    }
    double e = __frsqrte(x);
    hkReal r = (hkReal)e;
    return (0.5f * r) * -(r * (x * r) - 3.0f);
}

static inline hkReal hkSphereShape_getRadius(const hkSphereShape* s) { return s->m_radius; }
static inline hkReal hkCapsShape_getRadius(const hkCapsuleShape* s) { return s->m_radius; }
// Closest point of the capsule (B) to the sphere (A), when the surfaces are within the tolerance: the point is on the
// capsule's surface, the normal points to the sphere and its w holds the distance between the surfaces. A sphere centre
// on the capsule's segment takes any direction perpendicular to the segment.
static inline int hkSphereCapsuleAgent_getClosestPoint(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input,
                                                      hkContactPoint& contact) {
    const hkSphereShape* sphereA = (const hkSphereShape*)bodyA.getShape();
    const hkCapsuleShape* capsB = (const hkCapsuleShape*)bodyB.getShape();
    const hkVector4& posA = bodyA.getTransform().m_translation;
    const hkTransform& tB = *(const hkTransform*)bodyB.m_motion;
    hkVector4 posB[2];
    hkVector4Util::transformPoints(tB, &capsB->m_vertexA, 2, posB);

    hkVector4 closestPoint;
    hkCollideTriangleUtil::closestPointLineSeg(posA, posB[0], posB[1], closestPoint);
    hkVector4 aMinusB;
    aMinusB.setSub4(posA, closestPoint);
    // Declared first: the declaration order picks the two registers.
    hkReal radiusSum = hkSphereShape_getRadius(sphereA) + hkCapsShape_getRadius(capsB);
    hkReal checkRadius = radiusSum + input.getTolerance();
    hkReal lenSq = aMinusB.lengthSquared3();
    if (lenSq >= checkRadius * checkRadius) {
        return 0;
    }
    hkReal len;
    if (lenSq > 0.0f) {
        len = 1.0f / hkSphereCapsuleAgent_sqrtInverse(lenSq);
        contact.m_normal = aMinusB;
    } else {
        len = 0.0f;
        hkVector4 dir;
        dir.setSub4(posB[1], posB[0]);
        hkVector4Util_calculatePerpendicularVector(dir, contact.m_normal);
    }
    hkVector4& n = contact.m_normal;
    hkVector4& m = n;
    {
        hkReal nLenSq;
        nLenSq = m.x * m.x + m.y * m.y + m.z * m.z;
        hkReal inv = 0.0f;
        if (nLenSq != inv) {
            inv = hkSphereCapsuleAgent_sqrtInverse(nLenSq);
        }
        m.mul4(inv);
    }
    hkReal s = capsB->m_radius;
    s = s - len;
    contact.m_position.setAddMul4(posA, n, s);
    contact.m_normal.w = len - radiusSum;
    return 1;
}

void hkSphereCapsuleAgent::registerAgent(hkCollisionDispatcher* dispatcher) {
    hkAgentFuncs capsule;
    capsule.create = (hkAgentFunc)createSphereCapsuleAgent;
    capsule.staticGetPenetrations = (hkAgentFunc)hkSymmetricAgentLinearCast<hkSphereCapsuleAgent>::staticGetPenetrations;
    capsule.staticGetClosestPoints = (hkAgentFunc)hkSymmetricAgentLinearCast<hkSphereCapsuleAgent>::staticGetClosestPoints;
    capsule.staticLinearCast = (hkAgentFunc)hkSymmetricAgentLinearCast<hkSphereCapsuleAgent>::staticLinearCast;
    capsule.symmetricA = 1;
    capsule.symmetricB = 0;
    dispatcher->registerCollisionAgent(&capsule, HK_SHAPE_CAPSULE, HK_SHAPE_SPHERE);

    hkAgentFuncs sphere;
    sphere.create = (hkAgentFunc)createCapsuleSphereAgent;
    sphere.staticGetPenetrations = (hkAgentFunc)staticGetPenetrations;
    sphere.staticGetClosestPoints = (hkAgentFunc)staticGetClosestPoints;
    sphere.staticLinearCast = (hkAgentFunc)hkIterativeLinearCastAgent::staticLinearCast;
    sphere.symmetricA = 0;
    sphere.symmetricB = 0;
    dispatcher->registerCollisionAgent(&sphere, HK_SHAPE_SPHERE, HK_SHAPE_CAPSULE);
}

hkSphereCapsuleAgent* hkSphereCapsuleAgent::createSphereCapsuleAgent(void* unk0, void* unk1, void* unk2, hkContactMgr* contactMgr) {
    return new hkSymmetricAgentLinearCast<hkSphereCapsuleAgent>(contactMgr);
}

hkSphereCapsuleAgent* hkSphereCapsuleAgent::createCapsuleSphereAgent(void* unk0, void* unk1, void* unk2, hkContactMgr* contactMgr) {
    return new hkSphereCapsuleAgent(contactMgr);
}

void hkSphereCapsuleAgent::cleanup() {
    u16 slot = unkC;
    if (slot != 0xFFFF) {
        ((hkContactMgr*)unk8)->removeContactPoint(slot);
    }
    delete this;
}

void hkSphereCapsuleAgent::getClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, hkCollisionInput& input, void* collector) {
    HK_TIMER_BEGIN("SphereCapsule");
    hkCdPoint event;
    event.m_cdBodyA = &bodyA;
    event.m_cdBodyB = &bodyB;
    if (hkSphereCapsuleAgent_getClosestPoint(bodyA, bodyB, input, event.m_contact) != 0) {
        ((hkCdPointCollector*)collector)->addCdPoint(&event);
    }
    HK_TIMER_END();
}

void hkSphereCapsuleAgent::staticGetClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, hkCollisionInput& input, void* collector) {
    HK_TIMER_BEGIN("SphereCapsule");
    hkCdPoint event;
    event.m_cdBodyA = &bodyA;
    event.m_cdBodyB = &bodyB;
    if (hkSphereCapsuleAgent_getClosestPoint(bodyA, bodyB, input, event.m_contact) != 0) {
        ((hkCdPointCollector*)collector)->addCdPoint(&event);
    }
    HK_TIMER_END();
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
    hkVector4Util::transformPoints(tB, &capsB->m_vertexA, 2, posB);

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

// Keeps one contact point while the sphere is within the tolerance of the capsule: written straight into the output's
// next free point, registered with the contact manager the first time, and removed again once they separate.
// BYTES: the inline method owns its timer strings separately from the shared query strings, and the symmetric
// processCollision inlines its whole body.
inline void hkSphereCapsuleAgent::processCollision(const hkCdBody& bodyA, const hkCdBody& bodyB, hkProcessCollisionInput& input, void* out) {
    HK_MONITOR_TIMER_COMMAND_END_FIRST("TtSphereCapsule");
    hkProcessCollisionOutput& output = *(hkProcessCollisionOutput*)out;
    hkProcessCdPoint& point = *output.m_firstFreeContactPoint;
    if (hkSphereCapsuleAgent_getClosestPoint(bodyA, bodyB, input, point.m_contact) != 0) {
        if (unkC == 0xFFFF) {
            unkC = ((hkContactMgr*)unk8)->addContactPoint(bodyA, bodyB, input, output, 0, point.m_contact);
        }
        if (unkC != 0xFFFF) {
            point.m_contactPointId = unkC;
            output.m_firstFreeContactPoint++;
        }
    } else if (unkC != 0xFFFF) {
        ((hkContactMgr*)unk8)->removeContactPoint(unkC);
        unkC = 0xFFFF;
    }
    HK_MONITOR_TIMER_COMMAND_END_FIRST("Et");
}
