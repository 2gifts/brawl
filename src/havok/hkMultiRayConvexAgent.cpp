// Havok translation unit hkMultiRayConvexAgent.o (main.dol 0x802B8E78-0x802BAB24).
// Not yet decompiled. Functions in address order:
//   0x802B8E78   204  registerAgent
//   0x802B8F44   404  __ct
//   0x802B9168   132  createConvexMultiRayAgent
//   0x802B91EC   152  __dt
//   0x802B9284   124  createMultiRayConvexAgent
//   0x802B9300   164  cleanup
//   0x802B93A4  1012  getClosestPoints
//   0x802B9798  1012  staticGetClosestPoints
//   0x802B9B8C    20  getPenetrations
//   0x802B9BA0   664  staticGetPenetrations
//   0x802B9E38   972  processCollision

#include <havok/hkMultiRayConvexAgent.h>
#include <havok/hkCollisionDispatcher.h>
#include <havok/hkShapeType.h>
#include <havok/hkCdBody.h>
#include <havok/hkCdPoint.h>
#include <havok/hkCdBodyPairCollector.h>
#include <havok/hkShapeRayCastInput.h>
#include <havok/hkTransform.h>
#include <havok/hkMonitorStream.h>
#include <havok/hkProcessCollisionOutput.h>

// Stand-in for hkIterativeLinearCastAgent::staticLinearCast (other unit).
namespace {

// Layout of the table handed to the dispatcher (stack copy in registerAgent).
} // namespace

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

hkMultiRayConvexAgent::~hkMultiRayConvexAgent() {}

void hkMultiRayConvexAgent::registerAgent(hkCollisionDispatcher* dispatcher) {
    hkAgentFuncs symmetric;
    symmetric.create = (hkAgentFunc)createConvexMultiRayAgent;
    symmetric.staticGetPenetrations = (hkAgentFunc)hkSymmetricAgentLinearCast_21hkMultiRayConvexAgent_::staticGetPenetrations;
    symmetric.staticGetClosestPoints = (hkAgentFunc)hkSymmetricAgentLinearCast_21hkMultiRayConvexAgent_::staticGetClosestPoints;
    symmetric.staticLinearCast = (hkAgentFunc)hkSymmetricAgentLinearCast_21hkMultiRayConvexAgent_::staticLinearCast;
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

// The allocation size is stored before the constructor runs; the convex x multi-ray agent is the
// symmetric variant (its vtable is stored after the constructor).
hkMultiRayConvexAgent* hkMultiRayConvexAgent::createConvexMultiRayAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, hkCollisionInput& input, hkContactMgr* contactMgr) {
    return new hkSymmetricAgentLinearCast_21hkMultiRayConvexAgent_(bodyB, bodyA, input, contactMgr);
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

void hkMultiRayConvexAgent::getClosestPoints(const hkCdBody& unk0, const hkCdBody& unk1, hkCollisionInput& unk2, void* unk3) {
    const hkCdBody& bodyA = unk0;
    const hkCdBody& bodyB = unk1;
    HK_TIMER_BEGIN("multiRay-cvx");
    const hkMultiRayShape* shape = (const hkMultiRayShape*)bodyA.m_shape;
    const hkShape* convex = bodyB.m_shape;
    hkTransform aTb;
    aTb.setMulInverseMul(*(const hkTransform*)bodyB.m_motion, *(const hkTransform*)bodyA.m_motion);
    int numRays = shape->m_rays.getSize();
    const hkMultiRayShape::Ray* ray = shape->m_rays.begin();
    hkCdPointCollector& collector = *(hkCdPointCollector*)unk3;
    hkCdPoint point;
    point.m_cdBodyA = &bodyA;
    point.m_cdBodyB = &bodyB;
    hkShapeRayCastInput rayInput;
    rayInput.unk20 = 0;
    rayInput.unk24 = 0;
    int i = 0; // TODO: clean up (match-only guarded do-while)
    if (numRays > 0) do {
        hkShapeRayCastOutput output;
        rayInput.m_from._setTransformedPos(aTb, ray->m_start);
        rayInput.m_to._setTransformedPos(aTb, ray->m_end);
        if (convex->castRay(rayInput, output)) {
            const hkTransform& bTransform = *(const hkTransform*)bodyB.m_motion;
            hkVector4 hitPoint;
            hitPoint.setInterpolate4(rayInput.m_from, rayInput.m_to, output.m_hitFraction);
            point.m_contact.m_position._setTransformedPos(bTransform, hitPoint);
            point.m_contact.m_normal._setRotatedDir(bTransform.m_rotation, output.m_normal);
            point.m_contact.m_normal.w =
                (output.m_hitFraction - 1.0f) * ray->m_start.w + shape->m_rayPenetrationDistance;
            collector.addCdPoint(&point);
        }
        ray++;
    } while (++i < numRays);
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
    int numRays = shape->m_rays.getSize();
    const hkMultiRayShape::Ray* ray = shape->m_rays.begin();
    hkCdPointCollector& collector = *(hkCdPointCollector*)unk3;
    hkCdPoint point;
    point.m_cdBodyA = &bodyA;
    point.m_cdBodyB = &bodyB;
    hkShapeRayCastInput rayInput;
    rayInput.unk20 = 0;
    rayInput.unk24 = 0;
    int i = 0; // TODO: clean up (match-only guarded do-while)
    if (numRays > 0) do {
        hkShapeRayCastOutput output;
        rayInput.m_from._setTransformedPos(aTb, ray->m_start);
        rayInput.m_to._setTransformedPos(aTb, ray->m_end);
        if (convex->castRay(rayInput, output)) {
            const hkTransform& bTransform = *(const hkTransform*)bodyB.m_motion;
            hkVector4 hitPoint;
            hitPoint.setInterpolate4(rayInput.m_from, rayInput.m_to, output.m_hitFraction);
            point.m_contact.m_position._setTransformedPos(bTransform, hitPoint);
            point.m_contact.m_normal._setRotatedDir(bTransform.m_rotation, output.m_normal);
            point.m_contact.m_normal.w =
                (output.m_hitFraction - 1.0f) * ray->m_start.w + shape->m_rayPenetrationDistance;
            collector.addCdPoint(&point);
        }
        ray++;
    } while (++i < numRays);
    HK_TIMER_END();
}

// The timer names of processCollision sit in .data/.sdata, outside the unit's string pool.
// HYPOTHESIS: the function was built with writable strings (it is the only one here that uses them).
extern "C" char lbl_80486DA0[]; // "TtmultiRay-cvx"
extern "C" char lbl_8059EF88[3]; // "Et"

// Casts every ray against the convex shape. A hit becomes a contact point in world space (the distance is the part
// of the ray beyond the hit, offset by the shape's penetration distance) that keeps the ray's contact point id,
// added through the contact manager the first time; a miss removes the ray's contact point.
static inline void hkMultiRayConvexAgent_processCollision(hkMultiRayConvexAgent* agent, const hkCdBody& bodyA, const hkCdBody& bodyB,
                                                          hkProcessCollisionInput& input, void* out) {
    hkProcessCollisionOutput& output = *(hkProcessCollisionOutput*)out;
    HK_MONITOR_TIMER_COMMAND(lbl_80486DA0);
    const hkMultiRayShape* shape = (const hkMultiRayShape*)bodyA.m_shape;
    const hkShape* convex = bodyB.m_shape;
    hkTransform aTb;
    aTb.setMulInverseMul(*(const hkTransform*)bodyB.m_motion, *(const hkTransform*)bodyA.m_motion);
    int numRays = shape->m_rays.getSize();
    hkShapeRayCastInput rayInput;
    rayInput.unk20 = 0;
    rayInput.unk24 = 0;
    const hkMultiRayShape::Ray* ray = shape->m_rays.begin();
    if (numRays > 0) for (int i = 0; i < numRays; ray++, i++) {
        rayInput.m_from._setTransformedPos(aTb, ray->m_start);
        rayInput.m_to._setTransformedPos(aTb, ray->m_end);
        hkShapeRayCastOutput rayOutput;
        if (!convex->castRay(rayInput, rayOutput).m_bool) {
            if (agent->m_contactPointIds[i] != 0xFFFF) {
                ((hkContactMgr*)agent->unk8)->removeContactPoint(agent->m_contactPointIds[i]);
                agent->m_contactPointIds[i] = 0xFFFF;
            }
        } else {
            hkVector4 hitPoint;
            hitPoint.setInterpolate4(rayInput.m_from, rayInput.m_to, rayOutput.m_hitFraction);
            hkProcessCdPoint& point = *output.m_firstFreeContactPoint;
            point.m_contact.m_position.setTransformedPos(*(const hkTransform*)bodyB.m_motion, hitPoint);
            point.m_contact.m_normal.setRotatedDir(((const hkTransform*)bodyB.m_motion)->m_rotation, rayOutput.m_normal);
            point.m_contact.m_normal.w = shape->m_rayPenetrationDistance + (rayOutput.m_hitFraction - 1.0f) * ray->m_start.w;
            if (agent->m_contactPointIds[i] == 0xFFFF) {
                agent->m_contactPointIds[i] = ((hkContactMgr*)agent->unk8)->addContactPoint(bodyA, bodyB, input, output, 0, point.m_contact);
            }
            if (agent->m_contactPointIds[i] != 0xFFFF) {
                output.m_firstFreeContactPoint++;
                point.m_contactPointId = agent->m_contactPointIds[i];
            }
        }
    }
    HK_MONITOR_TIMER_COMMAND(lbl_8059EF88);
}

void hkMultiRayConvexAgent::processCollision(const hkCdBody& bodyA, const hkCdBody& bodyB, hkProcessCollisionInput& input, void* out) {
    hkMultiRayConvexAgent_processCollision(this, bodyA, bodyB, input, out);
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
    while ((numRays-- && !collector.m_earlyOut.m_bool) != 0) { // TODO: clean up (match-only loop test form)
        rayInput.m_from._setTransformedPos(aTb, ray->m_start);
        rayInput.m_to._setTransformedPos(aTb, ray->m_end);
        if (convex->castRay(rayInput, output)) {
            collector.addCdBodyPair(bodyA, bodyB);
        }
        ray++;
    }
    HK_TIMER_END();
}

#include <havok/hkMultiRayConvexAgent.h>
#include <havok/hkCollisionInput.h>
#include <havok/hkSymmetricAgentProcessCollision.h>

// The linear cast with the bodies swapped: the path is negated and each collector is wrapped in one that turns
// the points back.
void hkSymmetricAgent_21hkMultiRayConvexAgent_::linearCast(const hkCdBody& unk0, const hkCdBody& unk1, hkLinearCastCollisionInput& unk2, void* unk3, void* unk4) {
    const hkLinearCastCollisionInput& input = unk2;
    hkLinearCastCollisionInput flippedInput = input;
    flippedInput.m_path.setNeg4(input.m_path);
    hkSymmetricAgentFlipCastCollector flipped(input.m_path, unk3);
    if (unk4 != 0) {
        hkSymmetricAgentFlipCastCollector flippedStart(input.m_path, unk4);
        hkMultiRayConvexAgent::linearCast(unk1, unk0, flippedInput, &flipped, &flippedStart);
    } else {
        hkMultiRayConvexAgent::linearCast(unk1, unk0, flippedInput, &flipped, 0);
    }
}

// Symmetric wrappers: the shapes are swapped and the collector is replaced by a flipping collector on the stack.
void hkSymmetricAgentLinearCast_21hkMultiRayConvexAgent_::getPenetrations(const hkCdBody& unk0, const hkCdBody& unk1, hkCollisionInput& unk2, void* unk3) {
    hkSymmetricAgentFlipBodyCollector flip(unk3);
    hkMultiRayConvexAgent::getPenetrations(unk1, unk0, unk2, &flip);
}

void hkSymmetricAgentLinearCast_21hkMultiRayConvexAgent_::staticGetPenetrations(const hkCdBody& unk0, const hkCdBody& unk1, hkCollisionInput& unk2, void* unk3) {
    hkSymmetricAgentFlipBodyCollector flip(unk3);
    hkMultiRayConvexAgent::staticGetPenetrations(unk1, unk0, unk2, &flip);
}

void hkSymmetricAgentLinearCast_21hkMultiRayConvexAgent_::getClosestPoints(const hkCdBody& unk0, const hkCdBody& unk1, hkCollisionInput& unk2, void* unk3) {
    hkSymmetricAgentFlipCollector flip(unk3);
    hkMultiRayConvexAgent::getClosestPoints(unk1, unk0, unk2, &flip);
}

void hkSymmetricAgentLinearCast_21hkMultiRayConvexAgent_::staticGetClosestPoints(const hkCdBody& unk0, const hkCdBody& unk1, hkCollisionInput& unk2, void* unk3) {
    hkSymmetricAgentFlipCollector flip(unk3);
    hkMultiRayConvexAgent::staticGetClosestPoints(unk1, unk0, unk2, &flip);
}

void hkSymmetricAgentLinearCast_21hkMultiRayConvexAgent_::staticLinearCast(const hkCdBody& unk0, const hkCdBody& unk1, hkLinearCastCollisionInput& unk2, void* unk3,
                                                                          void* unk4) {
    const hkLinearCastCollisionInput& input = unk2;
    hkLinearCastCollisionInput flippedInput = input;
    flippedInput.m_path.setNeg4(input.m_path);
    hkSymmetricAgentFlipCastCollector flipped(input.m_path, unk3);
    if (unk4 != 0) {
        hkSymmetricAgentFlipCastCollector flippedStart(input.m_path, unk4);
        hkIterativeLinearCastAgent::staticLinearCast(unk1, unk0, flippedInput, &flipped, &flippedStart);
    } else {
        hkIterativeLinearCastAgent::staticLinearCast(unk1, unk0, flippedInput, &flipped, 0);
    }
}

// The symmetric processCollision (see hkSymmetricAgentProcessCollision.h) with the ray casts inlined.
void hkSymmetricAgentLinearCast_21hkMultiRayConvexAgent_::processCollision(const hkCdBody& a, const hkCdBody& b, hkProcessCollisionInput& c, void* d) {
    hkProcessCollisionOutput* output = (hkProcessCollisionOutput*)d;
    hkProcessCdPoint* cp = output->m_firstFreeContactPoint;
    hkReal toiTime = output->m_toi.m_time;
    hkMultiRayConvexAgent_processCollision(this, b, a, c, d);
    for (; cp < output->m_firstFreeContactPoint; cp++) {
        hkVector4 dist;
        dist.setAll(cp->m_contact.m_normal.w);
        cp->m_contact.m_position.x += cp->m_contact.m_normal.x * dist.x;
        cp->m_contact.m_position.y += cp->m_contact.m_normal.y * dist.y;
        cp->m_contact.m_position.z += cp->m_contact.m_normal.z * dist.z;
        cp->m_contact.m_position.w += cp->m_contact.m_normal.w * dist.w;
        cp->m_contact.m_normal.x = -cp->m_contact.m_normal.x;
        cp->m_contact.m_normal.y = -cp->m_contact.m_normal.y;
        cp->m_contact.m_normal.z = -cp->m_contact.m_normal.z;
    }
    if (toiTime != output->m_toi.m_time) {
        output->m_toi.m_contact.m_normal.x = -output->m_toi.m_contact.m_normal.x;
        output->m_toi.m_contact.m_normal.y = -output->m_toi.m_contact.m_normal.y;
        output->m_toi.m_contact.m_normal.z = -output->m_toi.m_contact.m_normal.z;
        output->m_toi.m_gskCache.flip();
    }
}

void hkSymmetricAgentLinearCast_21hkMultiRayConvexAgent_::updateShapeCollectionFilter(const hkCdBody& unk0, const hkCdBody& unk1, hkCollisionInput& unk2) {}

hkSymmetricAgentLinearCast_21hkMultiRayConvexAgent_::~hkSymmetricAgentLinearCast_21hkMultiRayConvexAgent_() {}
hkSymmetricAgent_21hkMultiRayConvexAgent_::~hkSymmetricAgent_21hkMultiRayConvexAgent_() {}
