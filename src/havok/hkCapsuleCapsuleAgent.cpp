// Havok translation unit hkCapsuleCapsuleAgent.o (main.dol 0x802AA9B8-0x802AC30C).
// Not yet decompiled. Functions in address order:
//   0x802AA9B8   128  createCapsuleCapsuleAgent
//   0x802AAA38   104  registerAgent
//   0x802AAAA0   144  cleanup
//   0x802AAB30    92  __dt
//   0x802AAB8C  1392  getClosestPoints
//   0x802AB0FC  1392  staticGetClosestPoints
//   0x802AB66C  1540  staticGetPenetrations
//   0x802ABC70    20  getPenetrations
//   0x802ABC84  1672  processCollision

#include <havok/hkCapsuleCapsuleAgent.h>
#include <havok/hkShapeType.h>
#include <havok/hkCollisionDispatcher.h>
#include <havok/hkCollisionInput.h>
#include <havok/hkCapsuleShape.h>
#include <havok/hkCdBodyPairCollector.h>
#include <havok/hkCollideTriangleUtil.h>
#include <havok/hkMonitorStream.h>
#include <havok/hkVector4Util.h>

// Stand-in for the linear cast of another unit (not written yet).
hkCapsuleCapsuleAgent* hkCapsuleCapsuleAgent::createCapsuleCapsuleAgent(void* unk0, void* unk1, void* unk2,
                                                                       hkContactMgr* contactMgr) {
    return new hkCapsuleCapsuleAgent(contactMgr);
}

void hkCapsuleCapsuleAgent::registerAgent(hkCollisionDispatcher* dispatcher) {
    hkAgentFuncs capsule;
    capsule.create = (hkAgentFunc)createCapsuleCapsuleAgent;
    capsule.staticGetPenetrations = (hkAgentFunc)staticGetPenetrations;
    capsule.staticGetClosestPoints = (hkAgentFunc)staticGetClosestPoints;
    capsule.staticLinearCast = (hkAgentFunc)hkIterativeLinearCastAgent::staticLinearCast;
    capsule.symmetricA = 0;
    capsule.symmetricB = 0;
    dispatcher->registerCollisionAgent(&capsule, HK_SHAPE_CAPSULE, HK_SHAPE_CAPSULE);
}

void hkCapsuleCapsuleAgent::cleanup() {
    for (int i = 0; i < 3; i++) {
        u16 key = unkC[i];
        if (key != 0xFFFF) {
            ((hkContactMgr*)unk8)->removeContactPoint(key);
        }
    }
    delete this;
}

// The pair penetrates when the two segments (in world space) are closer than the sum of the radii.
void hkCapsuleCapsuleAgent::staticGetPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, hkCollisionInput& input,
                                                  void* collector) {
    HK_TIMER_BEGIN("CapsCaps");
    const hkCapsuleShape* capsA = (const hkCapsuleShape*)bodyA.getShape();
    const hkCapsuleShape* capsB = (const hkCapsuleShape*)bodyB.getShape();

    hkVector4 endPointsA[2];
    hkVector4Util::transformPoints(bodyA.getTransform(), &capsA->m_vertexA, 2, endPointsA);
    hkVector4 endPointsB[2];
    hkVector4Util::transformPoints(bodyB.getTransform(), &capsB->m_vertexA, 2, endPointsB);

    hkVector4 dA;
    dA.setSub4(endPointsA[1], endPointsA[0]);
    hkVector4 dB;
    dB.setSub4(endPointsB[1], endPointsB[0]);

    hkCollideTriangleUtil::ClosestLineSegLineSegResult result;
    hkCollideTriangleUtil::closestLineSegLineSeg(endPointsA[0], dA, endPointsB[0], dB, result);

    hkReal radiusB = capsB->m_radius;
    hkReal radiusA = capsA->m_radius;
    const hkSimdReal radiusSum = radiusA + radiusB;
    if (result.m_distanceSquared < radiusSum * radiusSum) {
        ((hkCdBodyPairCollector*)collector)->addCdBodyPair(bodyA, bodyB);
    }
    HK_TIMER_END();
}

void hkCapsuleCapsuleAgent::getPenetrations(const hkCdBody& unk0, const hkCdBody& unk1, hkCollisionInput& unk2, void* unk3) {
    staticGetPenetrations(unk0, unk1, unk2, unk3);
}
