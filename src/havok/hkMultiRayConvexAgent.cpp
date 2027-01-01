#define HK_MULTI_RAY_CONVEX_AGENT_DEFER_DTOR
#define HK_TRANSFORM_POS_ELEMENT_ACCESS
#include <havok/hkMultiRayConvexAgent.h>
#include <havok/hkCollisionInput.h>
#include <havok/hkCollisionDispatcher.h>
#include <havok/hkShapeType.h>
#include <havok/hkCdBody.h>
#include <havok/hkCdPoint.h>
#include <havok/hkCdBodyPairCollector.h>
#include <havok/hkShapeRayCastInput.h>
#include <havok/hkTransform.h>
#include <havok/hkMonitorStream.h>
#include <havok/hkProcessCollisionOutput.h>
#include <havok/hkSymmetricAgentProcessCollision.h>

void hkMultiRayConvexAgent::registerAgent(hkCollisionDispatcher* dispatcher) {
    hkAgentFuncs symmetric;
    symmetric.create = (hkAgentFunc)createConvexMultiRayAgent;
    symmetric.staticGetPenetrations = (hkAgentFunc)hkSymmetricAgentLinearCast<hkMultiRayConvexAgent>::staticGetPenetrations;
    symmetric.staticGetClosestPoints = (hkAgentFunc)hkSymmetricAgentLinearCast<hkMultiRayConvexAgent>::staticGetClosestPoints;
    symmetric.staticLinearCast = (hkAgentFunc)hkSymmetricAgentLinearCast<hkMultiRayConvexAgent>::staticLinearCast;
    symmetric.symmetricA = 1;
    symmetric.symmetricB = 1;
    dispatcher->registerCollisionAgent(&symmetric, 1, HK_SHAPE_MULTI_RAY);

    hkAgentFuncs plain;
    plain.create = (hkAgentFunc)createMultiRayConvexAgent;
    plain.staticGetPenetrations = (hkAgentFunc)staticGetPenetrations;
    plain.staticGetClosestPoints = (hkAgentFunc)staticGetClosestPoints;
    plain.staticLinearCast = (hkAgentFunc)hkIterativeLinearCastAgent::staticLinearCast;
    plain.symmetricA = 0;
    plain.symmetricB = 1;
    dispatcher->registerCollisionAgent(&plain, HK_SHAPE_MULTI_RAY, 1);
}

// BYTES: the create functions call the constructor; without the pragma it is inlined into them.
#pragma push
#pragma auto_inline off
// One contact point id per ray of the multi-ray shape (body A), none held yet.
hkMultiRayConvexAgent::hkMultiRayConvexAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, hkCollisionInput& input, hkContactMgr* contactMgr)
    : hkIterativeLinearCastAgent((int)contactMgr) {
    const hkMultiRayShape* shape = (const hkMultiRayShape*)bodyA.m_shape;
    int numRays = shape->m_rays.getSize();
    m_contactPointIds.setSize(numRays);
    for (int i = 0; i < numRays; i++) {
        m_contactPointIds[i] = 0xFFFF;
    }
}
#pragma pop

// The allocation size is stored before the constructor runs; the convex x multi-ray agent is the
// symmetric variant (its vtable is stored after the constructor).
hkMultiRayConvexAgent* hkMultiRayConvexAgent::createConvexMultiRayAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, hkCollisionInput& input, hkContactMgr* contactMgr) {
    return new hkSymmetricAgent<hkMultiRayConvexAgent>(bodyB, bodyA, input, contactMgr);
}

hkMultiRayConvexAgent* hkMultiRayConvexAgent::createMultiRayConvexAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, hkCollisionInput& input, hkContactMgr* contactMgr) {
    return new hkMultiRayConvexAgent(bodyA, bodyB, input, contactMgr);
}

void hkMultiRayConvexAgent::cleanup() {
    int count = m_contactPointIds.getSize();
    for (int i = 0; i < count; i++) {
        u16 slot = m_contactPointIds[i];
        if (slot != 0xFFFF) {
            ((hkContactMgr*)unk8)->removeContactPoint(slot);
        }
    }
    delete this;
}

// Each ray is taken into the convex shape's frame (body B) and cast against it; a hit becomes a collision point
// in world space whose distance is the part of the ray beyond the hit, offset by the shape's penetration distance.
// The agent slot and the static function have the same body.

// MATCH-ONLY: _setTransformedPos with the components loaded x, y, z.
static inline void transformPosXYZ(hkVector4& o, const hkTransform& t, const hkVector4& v) {
    const hkRotation& r = t.m_rotation;
    hkReal vx = v.x, vy = v.y, vz = v.z;
    o.x = t.m_translation.x + (vx * r.m_col0.x + vy * r.m_col1.x + vz * r.m_col2.x);
    o.y = t.m_translation.y + (vx * r.m_col0.y + vy * r.m_col1.y + vz * r.m_col2.y);
    o.z = t.m_translation.z + (vx * r.m_col0.z + vy * r.m_col1.z + vz * r.m_col2.z);
    o.w = 0.0f;
}
void hkMultiRayConvexAgent::getClosestPoints(const hkCdBody& unk0, const hkCdBody& unk1, hkCollisionInput& unk2, void* unk3) {
    const hkCdBody& bodyA = unk0;
    const hkCdBody& bodyB = unk1;
    HK_TIMER_BEGIN("multiRay-cvx");
    const hkMultiRayShape* shape = (const hkMultiRayShape*)bodyA.m_shape;
    const hkShape* convex = bodyB.m_shape;
    hkTransform aTb;
    aTb.setMulInverseMul(*(const hkTransform*)bodyB.m_motion, *(const hkTransform*)bodyA.m_motion);
    s32 numRays = shape->m_rays.getSize();
    const hkMultiRayShape::Ray* ray = shape->m_rays.begin();
    hkCdPointCollector& collector = *(hkCdPointCollector*)unk3;
    hkCdPoint point;
    point.m_cdBodyA = &bodyA;
    point.m_cdBodyB = &bodyB;
    hkShapeRayCastInput rayInput;
    rayInput.unk20 = 0;
    rayInput.unk24 = 0;
    for (int i = 0; i < numRays; ray++, i++) {
        hkShapeRayCastOutput output;
        rayInput.m_from._setTransformedPos(aTb, ray->m_start);
        transformPosXYZ(rayInput.m_to, aTb, ray->m_end);
        if (convex->castRay(rayInput, output)) {
            const hkTransform& bTransform = *(const hkTransform*)bodyB.m_motion;
            hkVector4 hitPoint;
            hitPoint.setInterpolate4(rayInput.m_from, rayInput.m_to, output.m_hitFraction);
            point.m_contact.m_position._setTransformedPos(bTransform, hitPoint);
            point.m_contact.m_normal._setRotatedDir(bTransform.m_rotation, output.m_normal);
            hkReal pen = shape->m_rayPenetrationDistance;
            point.m_contact.m_normal.w = pen + (output.m_hitFraction - 1.0f) * ray->m_start.w;
            collector.addCdPoint(&point);
        }
    }
    HK_TIMER_END();
}

void hkMultiRayConvexAgent::staticGetClosestPoints(const hkCdBody& unk0, const hkCdBody& unk1, hkCollisionInput& unk2, void* unk3) {
    const hkCdBody& bodyA = unk0;
    const hkCdBody& bodyB = unk1;
    HK_TIMER_BEGIN("multiRay-cvx");
    const hkMultiRayShape* shape = (const hkMultiRayShape*)bodyA.m_shape;
    const hkShape* convex = bodyB.m_shape;
    hkTransform aTb;
    aTb.setMulInverseMul(*(const hkTransform*)bodyB.m_motion, *(const hkTransform*)bodyA.m_motion);
    s32 numRays = shape->m_rays.getSize();
    const hkMultiRayShape::Ray* ray = shape->m_rays.begin();
    hkCdPointCollector& collector = *(hkCdPointCollector*)unk3;
    hkCdPoint point;
    point.m_cdBodyA = &bodyA;
    point.m_cdBodyB = &bodyB;
    hkShapeRayCastInput rayInput;
    rayInput.unk20 = 0;
    rayInput.unk24 = 0;
    for (int i = 0; i < numRays; ray++, i++) {
        hkShapeRayCastOutput output;
        rayInput.m_from._setTransformedPos(aTb, ray->m_start);
        transformPosXYZ(rayInput.m_to, aTb, ray->m_end);
        if (convex->castRay(rayInput, output)) {
            const hkTransform& bTransform = *(const hkTransform*)bodyB.m_motion;
            hkVector4 hitPoint;
            hitPoint.setInterpolate4(rayInput.m_from, rayInput.m_to, output.m_hitFraction);
            point.m_contact.m_position._setTransformedPos(bTransform, hitPoint);
            point.m_contact.m_normal._setRotatedDir(bTransform.m_rotation, output.m_normal);
            hkReal pen = shape->m_rayPenetrationDistance;
            point.m_contact.m_normal.w = pen + (output.m_hitFraction - 1.0f) * ray->m_start.w;
            collector.addCdPoint(&point);
        }
    }
    HK_TIMER_END();
}

// Called out of line by the flipped wrapper below.
#pragma push
#pragma auto_inline off
void hkMultiRayConvexAgent::getPenetrations(const hkCdBody& unk0, const hkCdBody& unk1, hkCollisionInput& unk2, void* unk3) {
    staticGetPenetrations(unk0, unk1, unk2, unk3);
}
#pragma pop

// Reports the pair once for every ray that hits the convex shape, until the collector has seen enough.
void hkMultiRayConvexAgent::staticGetPenetrations(const hkCdBody& unk0, const hkCdBody& unk1, hkCollisionInput& unk2, void* unk3) {
    hkCdBodyPairCollector& collector = *(hkCdBodyPairCollector*)unk3;
    const hkCdBody& bodyA = unk0;
    const hkCdBody& bodyB = unk1;
    HK_TIMER_BEGIN("multiRay-cnvx-getPen");
    const hkMultiRayShape* shape = (const hkMultiRayShape*)bodyA.m_shape;
    const hkShape* convex = bodyB.m_shape;
    hkTransform aTb;
    aTb.setMulInverseMul(*(const hkTransform*)bodyB.m_motion, *(const hkTransform*)bodyA.m_motion);
    int numRays = shape->m_rays.getSize();
    const hkMultiRayShape::Ray* ray = shape->m_rays.begin();
    hkShapeRayCastInput rayInput;
    rayInput.unk20 = 0;
    rayInput.unk24 = 0;
    hkShapeRayCastOutput output;
    while ((numRays-- && !collector.m_earlyOut.m_bool) != 0) { // MATCH-ONLY: preserve the loop test order.
        transformPosXYZ(rayInput.m_from, aTb, ray->m_start);
        transformPosXYZ(rayInput.m_to, aTb, ray->m_end);
        if (convex->castRay(rayInput, output)) {
            collector.addCdBodyPair(bodyA, bodyB);
        }
        ray++;
    }
    HK_TIMER_END();
}

// The timer names of processCollision sit in .data/.sdata, outside the unit's string pool.
// HYPOTHESIS: the function was built with writable strings (it is the only one here that uses them).
extern "C" char lbl_80486DA0[]; // "TtmultiRay-cvx"
extern "C" char lbl_8059EF88[3]; // "Et"

// Casts every ray against the convex shape. A hit becomes a contact point in world space (the distance is the part
// of the ray beyond the hit, offset by the shape's penetration distance) that keeps the ray's contact point id,
// added through the contact manager the first time; a miss removes the ray's contact point.
// BYTES: the symmetric processCollision below inlines this whole body (the unit's auto-inline limit is raised for it).
#pragma push
#pragma inline_max_auto_size(2000)
// HYPOTHESIS: getter, the returned value is coloured before the named locals.
static inline hkProcessCdPoint* getFirstFreePoint(const hkProcessCollisionOutput& output) {
    return output.m_firstFreeContactPoint;
}
void hkMultiRayConvexAgent::processCollision(const hkCdBody& bodyA, const hkCdBody& bodyB, hkProcessCollisionInput& input, void* out) {
    HK_MONITOR_TIMER_COMMAND_END_FIRST(lbl_80486DA0);
    hkProcessCollisionOutput& output = *(hkProcessCollisionOutput*)out;
    const hkMultiRayShape* shape = (const hkMultiRayShape*)bodyA.m_shape;
    const hkShape* convex = bodyB.m_shape;
    hkTransform aTb;
    const hkTransform& aT = *(const hkTransform*)bodyA.m_motion;
    const hkTransform& bT = *(const hkTransform*)bodyB.m_motion;
    aTb.setMulInverseMul(bT, aT);
    int numRays = shape->m_rays.getSize();
    hkShapeRayCastInput rayInput;
    rayInput.unk20 = 0;
    rayInput.unk24 = 0;
    const hkMultiRayShape::Ray* ray = shape->m_rays.begin();
    for (int i = 0; i < numRays; ray++, i++) {
        // MATCH-ONLY: declared up front in this order (it decides which address the allocator gives up first).
        hkProcessCdPoint* point;
        const hkVector4* normal;
        const hkVector4& from = rayInput.m_from;
        rayInput.m_from._setTransformedPos(aTb, ray->m_start);
        rayInput.m_to._setTransformedPos(aTb, ray->m_end);
        hkShapeRayCastOutput rayOutput;
        if (convex->castRay(rayInput, rayOutput) == false) {
            if (m_contactPointIds[i] != 0xFFFF) {
                ((hkContactMgr*)unk8)->removeContactPoint(m_contactPointIds[i]);
                m_contactPointIds[i] = 0xFFFF;
            }
        } else {
            point = getFirstFreePoint(output);
            normal = &rayOutput.m_normal;
            hkVector4 hitPoint;
            hitPoint.setInterpolate4(from, rayInput.m_to, rayOutput.m_hitFraction);
            point->m_contact.m_position.setTransformedPos(*(const hkTransform*)bodyB.m_motion, hitPoint);
            point->m_contact.m_normal.setRotatedDir(((const hkTransform*)bodyB.m_motion)->m_rotation, *normal);
            hkReal pen = shape->m_rayPenetrationDistance;
            point->m_contact.m_normal.w = pen + (rayOutput.m_hitFraction - 1.0f) * ray->m_start.w;
            if (m_contactPointIds[i] == 0xFFFF) {
                m_contactPointIds[i] = ((hkContactMgr*)unk8)->addContactPoint(bodyA, bodyB, input, output, 0, point->m_contact);
            }
            if (m_contactPointIds[i] != 0xFFFF) {
                output.m_firstFreeContactPoint++;
                point->m_contactPointId = m_contactPointIds[i];
            }
        }
    }
    HK_MONITOR_TIMER_COMMAND_DECL(lbl_8059EF88);
}
#pragma pop
