#include <havok/hkMultiSphereAgent.h>
#include <havok/hkVector4Util.h>
#include <havok/hkCollisionInput.h>
#include <havok/hkSymmetricAgentFlipCollectors.h>
#include <havok/hkCollisionDispatcher.h>
#include <havok/hkShapeType.h>
#include <havok/hkMultiSphereShape.h>
#include <havok/hkMonitorStream.h>
#include <havok/hkCdBody.h>
#include <havok/hkCdBodyPairCollector.h>
#include <havok/hkTriangleShape.h>
#include <havok/hkCollideTriangleUtil.h>
#include <havok/hkSymmetricAgentProcessCollision.h>

static inline int getNumSpheres(const hkMultiSphereShape* shape) {
    return shape->m_numSpheres;
}

void hkMultiSphereTriangleAgent::registerAgent(hkCollisionDispatcher* dispatcher) {
    hkAgentFuncs triangle;
    triangle.create = (hkAgentFunc)createTriangleMultiSphereAgent;
    triangle.staticGetPenetrations = (hkAgentFunc)hkSymmetricAgentLinearCast<hkMultiSphereTriangleAgent>::staticGetPenetrations;
    triangle.staticGetClosestPoints = (hkAgentFunc)hkSymmetricAgentLinearCast<hkMultiSphereTriangleAgent>::staticGetClosestPoints;
    triangle.staticLinearCast = (hkAgentFunc)hkSymmetricAgentLinearCast<hkMultiSphereTriangleAgent>::staticLinearCast;
    triangle.symmetricA = 1;
    triangle.symmetricB = 0;
    dispatcher->registerCollisionAgent(&triangle, HK_SHAPE_TRIANGLE, HK_SHAPE_MULTI_SPHERE);

    hkAgentFuncs multiSphere;
    multiSphere.create = (hkAgentFunc)createMultiSphereTriangleAgent;
    multiSphere.staticGetPenetrations = (hkAgentFunc)staticGetPenetrations;
    multiSphere.staticGetClosestPoints = (hkAgentFunc)staticGetClosestPoints;
    multiSphere.staticLinearCast = (hkAgentFunc)hkIterativeLinearCastAgent::staticLinearCast;
    multiSphere.symmetricA = 0;
    multiSphere.symmetricB = 0;
    dispatcher->registerCollisionAgent(&multiSphere, HK_SHAPE_MULTI_SPHERE, HK_SHAPE_TRIANGLE);
}

hkMultiSphereTriangleAgent::hkMultiSphereTriangleAgent(const hkCdBody& triangleBody, hkContactMgr* contactMgr)
    : hkIterativeLinearCastAgent((int)contactMgr) {
    for (int i = 0; i < 8; i++) {
        m_contactPointId[i] = 0xFFFF;
    }
    const hkTriangleShape* triangle = (const hkTriangleShape*)triangleBody.m_shape;
    hkCollideTriangleUtil::setupClosestPointTriangleCache(&triangle->m_vertexA, (hkVector4*)m_closestPointTriangleCache);
}

hkMultiSphereTriangleAgent* hkMultiSphereTriangleAgent::createTriangleMultiSphereAgent(const hkCdBody& bodyA, const hkCdBody& bodyB,
                                                                                    hkCollisionInput& input, hkContactMgr* contactMgr) {
    return new hkSymmetricAgentLinearCast<hkMultiSphereTriangleAgent>(bodyA, contactMgr);
}

hkMultiSphereTriangleAgent* hkMultiSphereTriangleAgent::createMultiSphereTriangleAgent(const hkCdBody& bodyA, const hkCdBody& bodyB,
                                                                                    hkCollisionInput& input, hkContactMgr* contactMgr) {
    return new hkMultiSphereTriangleAgent(bodyB, contactMgr);
}

void hkMultiSphereTriangleAgent::cleanup() {
    for (int i = 0; i < 8; i++) {
        if (m_contactPointId[i] != 0xFFFF) {
            ((hkContactMgr*)unk8)->removeContactPoint(m_contactPointId[i]);
        }
    }
    delete this;
}

#include <havok/hkCdPoint.h>

// Every sphere of A against the triangle B, in world space: a sphere within the tolerance reports the closest point
// of the triangle (on its surface, the normal pointing to the sphere, w the distance between the surfaces). The agent
// keeps the triangle cache; the static form builds it on the stack.
#pragma push
#pragma fp_contract on
void hkMultiSphereTriangleAgent::getClosestPoints(const hkCdBody& a, const hkCdBody& b, hkCollisionInput& c, void* target) {
    HK_TIMER_BEGIN("MultiSphereTriangle");
    const hkTriangleShape* triB = (const hkTriangleShape*)b.getShape();
    hkVector4 triVertices[3];
    const hkMultiSphereShape* msA = (const hkMultiSphereShape*)a.getShape();
    hkVector4Util::transformPoints(b.getTransform(), triB->getVertices(), 3, triVertices);
    const hkVector4* localSpheres = msA->m_spheres;
    int numSpheres = msA->m_numSpheres;
    hkVector4 worldSpheres[8];
    hkVector4Util::transformPoints(a.getTransform(), localSpheres, numSpheres, worldSpheres);
    hkCdPoint event;
    event.m_cdBodyA = &a;
    event.m_cdBodyB = &b;
    for (int i = 0; i < numSpheres; i++) {
        const hkVector4& spherePos = worldSpheres[i];
        hkReal sphereRadius = localSpheres[i].w;
        hkSimdReal radiusSum = sphereRadius + triB->m_radius;
        hkCollideTriangleUtil::ClosestPointTriangleResult result;
        hkCollideTriangleUtil::closestPointTriangle(spherePos, triVertices, *(const hkVector4*)m_closestPointTriangleCache, result);
        if (result.m_distance < radiusSum + c.getTolerance()) {
            hkReal triR = triB->m_radius;
            hkReal d = -result.m_distance + triR;
            hkReal sep = result.m_distance - radiusSum;
            event.m_contact.m_position.setAddMul4(spherePos, result.m_hitDirection, d);
            event.m_contact.m_normal = result.m_hitDirection;
            event.m_contact.m_normal.w = sep;
            ((hkCdPointCollector*)target)->addCdPoint(&event);
        }
    }
    HK_TIMER_END();
}

void hkMultiSphereTriangleAgent::staticGetClosestPoints(const hkCdBody& a, const hkCdBody& b, hkCollisionInput& c, void* target) {
    HK_TIMER_BEGIN("MultiSphereTriangle");
    const hkTriangleShape* triB = (const hkTriangleShape*)b.getShape();
    const hkMultiSphereShape* msA = (const hkMultiSphereShape*)a.getShape();
    hkVector4 triVertices[3];
    hkVector4Util::transformPoints(b.getTransform(), triB->getVertices(), 3, triVertices);
    const hkVector4* localSpheres = msA->m_spheres;
    int numSpheres = msA->m_numSpheres;
    hkVector4 worldSpheres[8];
    hkVector4Util::transformPoints(a.getTransform(), localSpheres, numSpheres, worldSpheres);
    hkCdPoint event;
    event.m_cdBodyA = &a;
    event.m_cdBodyB = &b;
    u8 cache[16];
    hkCollideTriangleUtil::setupClosestPointTriangleCache(&triB->m_vertexA, (hkVector4*)cache);
    for (int i = 0; i < numSpheres; i++) {
        const hkVector4& spherePos = worldSpheres[i];
        hkReal sphereRadius = localSpheres[i].w;
        hkSimdReal radiusSum = sphereRadius + triB->m_radius;
        hkCollideTriangleUtil::ClosestPointTriangleResult result;
        hkCollideTriangleUtil::closestPointTriangle(spherePos, triVertices, *(const hkVector4*)cache, result);
        if (result.m_distance < radiusSum + c.getTolerance()) {
            hkReal triR = triB->m_radius;
            hkReal d = triR - result.m_distance;
            hkReal sep = result.m_distance - radiusSum;
            event.m_contact.m_position.setAddMul4(spherePos, result.m_hitDirection, d);
            event.m_contact.m_normal = result.m_hitDirection;
            event.m_contact.m_normal.w = sep;
            ((hkCdPointCollector*)target)->addCdPoint(&event);
        }
    }
    HK_TIMER_END();
}
// The pair penetrates when some sphere of A is closer to the triangle B (in world space) than the sum of the radii;
// the first such sphere reports it. No timer bracket.
void hkMultiSphereTriangleAgent::getPenetrations(const hkCdBody& a, const hkCdBody& b, hkCollisionInput& c, void* target) {
    const hkTriangleShape* triB = (const hkTriangleShape*)b.getShape();
    hkVector4 triVertices[3];
    const hkMultiSphereShape* msA = static_cast<const hkMultiSphereShape*>(a.getShape());
    hkVector4Util::transformPoints(b.getTransform(), triB->getVertices(), 3, triVertices);
    const hkVector4* localSpheres = msA->m_spheres;
    int numSpheres = msA->m_numSpheres;
    hkVector4 worldSpheres[8];
    hkVector4Util::transformPoints(a.getTransform(), localSpheres, numSpheres, worldSpheres);
    hkCdPoint event; // TODO: clean up -- unused; the target keeps its body stores (the query was copied from getClosestPoints)
    event.m_cdBodyA = &a;
    event.m_cdBodyB = &b;
    for (int i = 0; i < numSpheres; i++) {
        const hkVector4& spherePos = worldSpheres[i];
        hkReal sphereRadius = localSpheres[i].w;
        hkSimdReal radiusSum = sphereRadius + triB->m_radius;
        hkCollideTriangleUtil::ClosestPointTriangleResult result;
        hkCollideTriangleUtil::closestPointTriangle(spherePos, triVertices, *(const hkVector4*)m_closestPointTriangleCache, result);
        if (result.m_distance < radiusSum) {
            ((hkCdBodyPairCollector*)target)->addCdBodyPair(a, b);
            return;
        }
    }
}

void hkMultiSphereTriangleAgent::staticGetPenetrations(const hkCdBody& a, const hkCdBody& b, hkCollisionInput& c, void* target) {
    const hkTriangleShape* triB = (const hkTriangleShape*)b.getShape();
    hkVector4 triVertices[3];
    const hkMultiSphereShape* msA = (const hkMultiSphereShape*)a.getShape();
    hkVector4Util::transformPoints(b.getTransform(), triB->getVertices(), 3, triVertices);
    const hkVector4* localSpheres = msA->m_spheres;
    int numSpheres = msA->m_numSpheres;
    hkVector4 worldSpheres[8];
    hkVector4Util::transformPoints(a.getTransform(), localSpheres, numSpheres, worldSpheres);
    u8 cache[16];
    hkCollideTriangleUtil::setupClosestPointTriangleCache(&triB->m_vertexA, (hkVector4*)cache);
    hkCdPoint event; // TODO: clean up -- unused; the target keeps its body stores (the query was copied from getClosestPoints)
    event.m_cdBodyA = &a;
    event.m_cdBodyB = &b;
    for (int i = 0; i < numSpheres; i++) {
        const hkVector4& spherePos = worldSpheres[i];
        hkReal sphereRadius = localSpheres[i].w;
        hkSimdReal radiusSum = sphereRadius + triB->m_radius;
        hkCollideTriangleUtil::ClosestPointTriangleResult result;
        hkCollideTriangleUtil::closestPointTriangle(spherePos, triVertices, *(const hkVector4*)cache, result);
        if (result.m_distance < radiusSum) {
            ((hkCdBodyPairCollector*)target)->addCdBodyPair(a, b);
            return;
        }
    }
}

#include <havok/hkProcessCollisionOutput.h>

// Keeps one contact point per sphere of A while it is within the tolerance of the triangle B: written straight into the
// output's next free point, registered with the contact manager the first time, and removed once they separate. The
// spheres are walked forwards while the id index counts down from the last sphere.
// BYTES: the symmetric processCollision inlines this whole body (the unit's auto-inline limit is raised for it).
#pragma push
#pragma inline_max_auto_size(2000)
// BYTES: inline gives the timer literals their own weak definitions outside the shared string pool.
inline void hkMultiSphereTriangleAgent::processCollision(const hkCdBody& a, const hkCdBody& b, hkProcessCollisionInput& input, void* out) {
    HK_MONITOR_TIMER_COMMAND_END_FIRST("TtMultiSphereTri");
    const hkTriangleShape* triB = (const hkTriangleShape*)b.getShape();
    hkVector4 triVertices[3];
    const hkMultiSphereShape* msA = (const hkMultiSphereShape*)a.getShape();
    hkVector4Util::transformPoints(b.getTransform(), triB->getVertices(), 3, triVertices);
    const hkVector4* spheres = msA->m_spheres;
    // MATCH-ONLY: the count is bound by reference to the getter result; a plain int copy takes the
    // transform input register instead.
    const int& numSpheres = getNumSpheres(msA);
    hkVector4 worldSpheres[8];
    hkVector4Util::transformPoints(a.getTransform(), spheres, numSpheres, worldSpheres);
    const hkVector4* spherePos = worldSpheres;
    const hkVector4* localSpheres = spheres;
    for (int i = numSpheres - 1; i >= 0; spherePos++, localSpheres++, i--) {
        hkReal triangleRadius;
        hkReal sphereRadius = localSpheres->w;
        triangleRadius = triB->m_radius;
        hkSimdReal radiusSum = sphereRadius + triangleRadius;
        hkCollideTriangleUtil::ClosestPointTriangleResult result;
        hkCollideTriangleUtil::closestPointTriangle(*spherePos, triVertices, *(const hkVector4*)m_closestPointTriangleCache, result);
        if (result.m_distance < radiusSum + input.getTolerance()) {
            hkReal triR = triB->m_radius;
            hkReal d = triR - result.m_distance;
            hkProcessCollisionOutput& output = *(hkProcessCollisionOutput*)out;
            hkProcessCdPoint& point = *output.m_firstFreeContactPoint;
            point.m_contact.m_position.setAddMul4(*spherePos, result.m_hitDirection, d);
            point.m_contact.m_normal = result.m_hitDirection;
            point.m_contact.m_normal.w = result.m_distance - radiusSum;
            if (m_contactPointId[i] == 0xFFFF) {
                m_contactPointId[i] = ((hkContactMgr*)unk8)->addContactPoint(a, b, input, output, 0, point.m_contact);
            }
            if (m_contactPointId[i] != 0xFFFF) {
                output.m_firstFreeContactPoint++;
                point.m_contactPointId = m_contactPointId[i];
            }
        } else if (m_contactPointId[i] != 0xFFFF) {
            ((hkContactMgr*)unk8)->removeContactPoint(m_contactPointId[i]);
            m_contactPointId[i] = 0xFFFF;
        }
    }
    HK_MONITOR_TIMER_COMMAND_END_FIRST("Et");
}
#pragma pop

#pragma pop
