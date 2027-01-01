#include <havok/hkMultiSphereAgent.h>
#include <havok/hkCollisionInput.h>
#include <havok/hkSymmetricAgentFlipCollectors.h>
#include <havok/hkCollisionDispatcher.h>
#include <havok/hkShapeType.h>
#include <havok/hkMultiSphereShape.h>
#include <havok/hkSphereShape.h>
#include <havok/hkMotionState.h>
#include <havok/hkMonitorStream.h>
#include <havok/hkCdBody.h>
#include <havok/hkCdBodyPairCollector.h>
#include <havok/hkSymmetricAgentProcessCollision.h>

void hkMultiSphereAgent::registerAgent(hkCollisionDispatcher* dispatcher) {
    hkAgentFuncs listB;
    listB.create = (hkAgentFunc)createListBAgent;
    listB.staticGetPenetrations = (hkAgentFunc)hkSymmetricAgentLinearCast<hkMultiSphereAgent>::staticGetPenetrations;
    listB.staticGetClosestPoints = (hkAgentFunc)hkSymmetricAgentLinearCast<hkMultiSphereAgent>::staticGetClosestPoints;
    listB.staticLinearCast = (hkAgentFunc)hkSymmetricAgentLinearCast<hkMultiSphereAgent>::staticLinearCast;
    listB.symmetricA = 1;
    listB.symmetricB = 1;
    dispatcher->registerCollisionAgent(&listB, -1, HK_SHAPE_MULTI_SPHERE);

    hkAgentFuncs listA;
    listA.create = (hkAgentFunc)createListAAgent;
    listA.staticGetPenetrations = (hkAgentFunc)hkMultiSphereAgent::staticGetPenetrations;
    listA.staticGetClosestPoints = (hkAgentFunc)hkMultiSphereAgent::staticGetClosestPoints;
    listA.staticLinearCast = (hkAgentFunc)hkMultiSphereAgent::staticLinearCast;
    listA.symmetricA = 0;
    listA.symmetricB = 1;
    dispatcher->registerCollisionAgent(&listA, HK_SHAPE_MULTI_SPHERE, -1);
}

hkMultiSphereAgent* hkMultiSphereAgent::createListAAgent(void* unk0, void* unk1, void* unk2, hkContactMgr* contactMgr) {
    return new hkMultiSphereAgent(*static_cast<const hkCdBody*>(unk0), *static_cast<const hkCdBody*>(unk1),
                                  *static_cast<hkCollisionInput*>(unk2), contactMgr);
}

hkMultiSphereAgent* hkMultiSphereAgent::createListBAgent(void* unk0, void* unk1, void* unk2, hkContactMgr* contactMgr) {
    return new hkSymmetricAgent<hkMultiSphereAgent>(*(const hkCdBody*)unk1, *(const hkCdBody*)unk0,
                                                      *(hkCollisionInput*)unk2, contactMgr);
}

// Runs each child agent against one sphere of the shape: a sphere shape on the stack takes the sphere's radius and a
// copy of A's motion state the sphere's center (rotated into world space), so the child sees a plain sphere body.
static inline int getNumSpheres(const hkMultiSphereShape* shape) {
    return shape->m_numSpheres;
}

static inline const hkVector4& getSphere(const hkMultiSphereShape* shape, int i) {
    const hkVector4* spheres = shape->m_spheres;
    return spheres[i];
}

// HYPOTHESIS: the motion state assignment of these queries copies the transform through four vector temporaries (the
// target keeps their dead stack copies, col0 at the top and the translation lowest). Kept local to this unit: an
// hkTransform::operator= of this form costs hkSweptTransformUtil::warpTo 30%.
static inline void hkMultiSphereAgent_copyMotionState(hkMotionState& out, const hkMotionState& src) {
    hkMotionState* dst = &out;
    hkVector4 tr;
    hkRotation rot; // TODO: clean up: unused; MATCH-ONLY with the references below (stack layout and scheduling)
    hkVector4 c2;
    hkVector4 c1;
    hkVector4 c0;
    c0 = src.m_transform.m_rotation.m_col0;
    c1 = src.m_transform.m_rotation.m_col1;
    c2 = src.m_transform.m_rotation.m_col2;
    tr = src.m_transform.m_translation;
    const hkVector4& r0 = c0;
    const hkVector4& r1 = c1;
    const hkVector4& r2 = c2;
    const hkVector4& r3 = tr;
    dst->m_transform.m_rotation.m_col0 = r0;
    dst->m_transform.m_rotation.m_col1 = r1;
    dst->m_transform.m_rotation.m_col2 = r2;
    dst->m_transform.m_translation = r3;
    dst->m_sweptTransform = src.m_sweptTransform;
    dst->m_deltaAngle = src.m_deltaAngle;
    dst->m_objectRadius = src.m_objectRadius;
    dst->m_maxLinearVelocity = src.m_maxLinearVelocity;
    dst->m_maxAngularVelocity = src.m_maxAngularVelocity;
    dst->m_linearDamping = src.m_linearDamping;
    dst->m_angularDamping = src.m_angularDamping;
    dst->m_deactivationClass = src.m_deactivationClass;
    dst->m_deactivationCounter = src.m_deactivationCounter;
}

// The child bodies share one sphere shape and one copy of A's motion state on the stack; for each sphere the copy is moved
// by the sphere's center (rotated into world space) and the dispatcher picks the child agent.
// The parameters are const references (the Havok form; the map gives no signature): with void* parameters and casts the
// target's hkCollisionAgent vtable store is lost (it needs the motion state copy, which stores an hkSimdReal into the
// stack, to read through a const source; see TIPS).
// BYTES: the create functions call the constructor, so it is not auto-inlined into them.
#pragma push
#pragma auto_inline off
hkMultiSphereAgent::hkMultiSphereAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, hkCollisionInput& input,
                                       hkContactMgr* contactMgr)
    : hkCollisionAgent((int)contactMgr) {
    const hkMultiSphereShape* shape = (const hkMultiSphereShape*)bodyA.m_shape;
    int numSpheres = shape->m_numSpheres;
    m_entries.reserveSmart(numSpheres);
    hkSphereShape sphere(0.0f);
    hkMotionState motion;
    hkMotionState* childMotion = &motion;
    hkMultiSphereAgent_copyMotionState(motion, *(const hkMotionState*)bodyA.m_motion);
    hkCdBody childBody(&bodyA, childMotion);
    const hkVector4* s = shape->m_spheres;
    for (int i = 0; i < numSpheres; i++) {
        hkVector4 center;
        center._setRotatedDir(motion.m_transform.m_rotation, *s);
        const hkMotionState* src = (const hkMotionState*)bodyA.m_motion;
        motion.m_transform.m_translation.x = src->m_transform.m_translation.x + center.x;
        motion.m_transform.m_translation.y = src->m_transform.m_translation.y + center.y;
        motion.m_transform.m_translation.z = src->m_transform.m_translation.z + center.z;
        motion.m_transform.m_translation.w = src->m_transform.m_translation.w + center.w;
        motion.m_sweptTransform.m_centerOfMass0.x = src->m_sweptTransform.m_centerOfMass0.x + center.x;
        motion.m_sweptTransform.m_centerOfMass0.y = src->m_sweptTransform.m_centerOfMass0.y + center.y;
        motion.m_sweptTransform.m_centerOfMass0.z = src->m_sweptTransform.m_centerOfMass0.z + center.z;
        motion.m_sweptTransform.m_centerOfMass0.w = src->m_sweptTransform.m_centerOfMass0.w + center.w;
        motion.m_sweptTransform.m_centerOfMass1.x = src->m_sweptTransform.m_centerOfMass1.x + center.x;
        motion.m_sweptTransform.m_centerOfMass1.y = src->m_sweptTransform.m_centerOfMass1.y + center.y;
        motion.m_sweptTransform.m_centerOfMass1.z = src->m_sweptTransform.m_centerOfMass1.z + center.z;
        motion.m_sweptTransform.m_centerOfMass1.w = src->m_sweptTransform.m_centerOfMass1.w + center.w;
        sphere.m_radius = s->w;
        childBody.m_shape = &sphere;
        childBody.m_shapeKey = i;
        hkMultiSphereAgentEntry* entry = m_entries.expandByUnchecked(1);
        entry->agent = input.m_dispatcher->getNewCollisionAgent(childBody, bodyB, input, contactMgr);
        entry->unk0 = i;
        s++;
    }
}
#pragma pop

void hkMultiSphereAgent::cleanup() {
    for (int i = 0; i < m_entries.m_size; i++) {
        m_entries.begin()[i].agent->cleanup();
    }
    delete this;
}

// Runs every child agent's processCollision against its sphere. The child motion state copy is moved by the
// sphere's center in the transform and both swept centers of mass.
void hkMultiSphereAgent::processCollision(const hkCdBody& a, const hkCdBody& b, hkProcessCollisionInput& c, void* d) {
    HK_TIMER_BEGIN("MultiSphere");
    const hkCdBody* bodyA = &a;
    const hkMultiSphereShape* shape = (const hkMultiSphereShape*)bodyA->m_shape;
    hkMotionState motion;
    hkMultiSphereAgent_copyMotionState(motion, *(const hkMotionState*)bodyA->m_motion);
    hkSphereShape sphere(0.0f);
    const hkVector4* spheres = shape->m_spheres;
    hkCdBody childBody(bodyA, &motion);
    hkMultiSphereAgentEntry* entry = m_entries.begin();
    for (int i = m_entries.m_size - 1; i >= 0; i--) {
        const hkMotionState* src; // TODO: clean up (declared first for the register order)
        const hkVector4& s = spheres[entry->unk0];
        hkVector4 center;
        center._setRotatedDir(motion.m_transform.m_rotation, s);
        src = (const hkMotionState*)bodyA->m_motion;
        motion.m_transform.m_translation.x = src->m_transform.m_translation.x + center.x;
        motion.m_transform.m_translation.y = src->m_transform.m_translation.y + center.y;
        motion.m_transform.m_translation.z = src->m_transform.m_translation.z + center.z;
        motion.m_transform.m_translation.w = src->m_transform.m_translation.w + center.w;
        motion.m_sweptTransform.m_centerOfMass0.x = src->m_sweptTransform.m_centerOfMass0.x + center.x;
        motion.m_sweptTransform.m_centerOfMass0.y = src->m_sweptTransform.m_centerOfMass0.y + center.y;
        motion.m_sweptTransform.m_centerOfMass0.z = src->m_sweptTransform.m_centerOfMass0.z + center.z;
        motion.m_sweptTransform.m_centerOfMass0.w = src->m_sweptTransform.m_centerOfMass0.w + center.w;
        motion.m_sweptTransform.m_centerOfMass1.x = src->m_sweptTransform.m_centerOfMass1.x + center.x;
        motion.m_sweptTransform.m_centerOfMass1.y = src->m_sweptTransform.m_centerOfMass1.y + center.y;
        motion.m_sweptTransform.m_centerOfMass1.z = src->m_sweptTransform.m_centerOfMass1.z + center.z;
        motion.m_sweptTransform.m_centerOfMass1.w = src->m_sweptTransform.m_centerOfMass1.w + center.w;
        sphere.m_radius = s.w;
        childBody.m_shape = &sphere;
        childBody.m_shapeKey = i;
        entry->agent->processCollision(childBody, b, c, d);
        entry++;
    }
    HK_TIMER_END();
}

void hkMultiSphereAgent::getClosestPoints(const hkCdBody& a, const hkCdBody& b, hkCollisionInput& c, void* target) {
    HK_TIMER_BEGIN("MultiSphere");
    const hkCdBody* bodyA = &a;
    const hkMultiSphereShape* shape = (const hkMultiSphereShape*)bodyA->m_shape;
    hkMotionState motion;
    hkMultiSphereAgent_copyMotionState(motion, *(const hkMotionState*)bodyA->m_motion);
    hkSphereShape sphere(0.0f);
    const hkVector4* spheres = shape->m_spheres;
    hkCdBody childBody(bodyA, &motion);
    hkMultiSphereAgentEntry* entry = m_entries.begin();
    for (int i = m_entries.m_size - 1; i >= 0; i--) {
        const hkVector4& s = spheres[entry->unk0];
        hkVector4 center;
        center._setRotatedDir(motion.m_transform.m_rotation, s);
        const hkVector4& pos = ((const hkMotionState*)bodyA->m_motion)->m_transform.m_translation;
        motion.m_transform.m_translation.x = pos.x + center.x;
        motion.m_transform.m_translation.y = pos.y + center.y;
        motion.m_transform.m_translation.z = pos.z + center.z;
        motion.m_transform.m_translation.w = pos.w + center.w;
        sphere.m_radius = s.w;
        childBody.m_shape = &sphere;
        childBody.m_shapeKey = i;
        entry->agent->getClosestPoints(childBody, b, c, target);
        entry++;
    }
    HK_TIMER_END();
}

void hkMultiSphereAgent::staticGetClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, hkCollisionInput& input, void* target) {
    HK_TIMER_BEGIN("MultiSphere");
    const hkMultiSphereShape* shape = (const hkMultiSphereShape*)bodyA.m_shape;
    hkMotionState motion;
    hkMultiSphereAgent_copyMotionState(motion, *(const hkMotionState*)bodyA.m_motion);
    hkSphereShape sphere(0.0f);
    hkCdBody childBody(&bodyA, &motion);
    int typeB = bodyB.m_shape->getType();
    for (int i = 0; i < getNumSpheres(shape); i++) {
        const hkVector4& s = getSphere(shape, i);
        hkVector4 center;
        center._setRotatedDir(motion.m_transform.m_rotation, s);
        const hkVector4& pos = ((const hkMotionState*)bodyA.m_motion)->m_transform.m_translation;
        motion.m_transform.m_translation.x = pos.x + center.x;
        motion.m_transform.m_translation.y = pos.y + center.y;
        motion.m_transform.m_translation.z = pos.z + center.z;
        motion.m_transform.m_translation.w = pos.w + center.w;
        sphere.m_radius = s.w;
        childBody.m_shape = &sphere;
        childBody.m_shapeKey = i;
        typedef void (*QueryFunc)(void*, void*, void*, void*);
        ((QueryFunc)input.m_dispatcher->getGetClosestPointsFunc(sphere.getType(), typeB))(&childBody, (void*)&bodyB, (void*)&input, target);
    }
    HK_TIMER_END();
}

void hkMultiSphereAgent::linearCast(const hkCdBody& a, const hkCdBody& b, hkLinearCastCollisionInput& c, void* target, void* d) {
    HK_TIMER_BEGIN("MultiSphere");
    const hkCdBody* bodyA = &a;
    hkMotionState motion;
    const hkMultiSphereShape* shape = (const hkMultiSphereShape*)bodyA->m_shape;
    hkMultiSphereAgent_copyMotionState(motion, *(const hkMotionState*)bodyA->m_motion);
    hkSphereShape sphere(0.0f);
    const hkVector4* spheres = shape->m_spheres;
    hkCdBody childBody(bodyA, &motion);
    hkMultiSphereAgentEntry* entry = m_entries.begin();
    for (int i = m_entries.m_size - 1; i >= 0; i--) {
        const hkVector4& s = spheres[i];
        hkVector4 center;
        center._setRotatedDir(motion.m_transform.m_rotation, s);
        const hkVector4& pos = ((const hkMotionState*)bodyA->m_motion)->m_transform.m_translation;
        motion.m_transform.m_translation.x = pos.x + center.x;
        motion.m_transform.m_translation.y = pos.y + center.y;
        motion.m_transform.m_translation.z = pos.z + center.z;
        motion.m_transform.m_translation.w = pos.w + center.w;
        sphere.m_radius = s.w;
        childBody.m_shape = &sphere;
        childBody.m_shapeKey = i;
        entry->agent->linearCast(childBody, b, c, target, d);
    }
    HK_TIMER_END();
}

void hkMultiSphereAgent::staticLinearCast(const hkCdBody& bodyA, const hkCdBody& bodyB, hkCollisionInput& input, void* target, void* d) {
    HK_TIMER_BEGIN("MultiSphere");
    const hkMultiSphereShape* shape = (const hkMultiSphereShape*)bodyA.m_shape;
    hkMotionState motion;
    hkMotionState* childMotion = &motion;
    hkMultiSphereAgent_copyMotionState(motion, *(const hkMotionState*)bodyA.m_motion);
    hkSphereShape sphere(0.0f);
    hkCdBody childBody(&bodyA, childMotion);
    int typeB = bodyB.m_shape->getType();
    const hkVector4* spheres = shape->m_spheres;
    for (int i = 0; i < getNumSpheres(shape); i++) {
        const hkVector4& s = spheres[i];
        hkVector4 center;
        center._setRotatedDir(motion.m_transform.m_rotation, s);
        const hkVector4& pos = bodyA.getTransform().m_translation;
        motion.m_transform.m_translation.x = pos.x + center.x;
        motion.m_transform.m_translation.y = pos.y + center.y;
        motion.m_transform.m_translation.z = pos.z + center.z;
        motion.m_transform.m_translation.w = pos.w + center.w;
        sphere.m_radius = s.w;
        childBody.m_shape = &sphere;
        childBody.m_shapeKey = i;
        typedef void (*QueryFunc)(void*, void*, void*, void*, void*);
        ((QueryFunc)input.m_dispatcher->getLinearCastFunc(sphere.getType(), typeB))(&childBody, (void*)&bodyB, (void*)&input, target, d);
    }
    HK_TIMER_END();
}

void hkMultiSphereAgent::getPenetrations(const hkCdBody& a, const hkCdBody& b, hkCollisionInput& c, void* target) {
    HK_TIMER_BEGIN("MultiSphere");
    const hkCdBody* bodyA = &a;
    const hkMultiSphereShape* shape = (const hkMultiSphereShape*)bodyA->m_shape;
    hkMotionState motion;
    hkMultiSphereAgent_copyMotionState(motion, *(const hkMotionState*)bodyA->m_motion);
    hkSphereShape sphere(0.0f);
    const hkVector4* spheres = shape->m_spheres;
    hkCdBody childBody(bodyA, &motion);
    hkMultiSphereAgentEntry* entry = m_entries.begin();
    for (int i = m_entries.m_size - 1; i >= 0; i--) {
        const hkVector4& s = spheres[entry->unk0];
        hkVector4 center;
        center._setRotatedDir(motion.m_transform.m_rotation, s);
        const hkVector4& pos = ((const hkMotionState*)bodyA->m_motion)->m_transform.m_translation;
        motion.m_transform.m_translation.x = pos.x + center.x;
        motion.m_transform.m_translation.y = pos.y + center.y;
        motion.m_transform.m_translation.z = pos.z + center.z;
        motion.m_transform.m_translation.w = pos.w + center.w;
        sphere.m_radius = s.w;
        childBody.m_shape = &sphere;
        childBody.m_shapeKey = i;
        entry->agent->getPenetrations(childBody, b, c, target);
        if (((hkCdBodyPairCollector*)target)->m_earlyOut) {
            break;
        }
        entry++;
    }
    HK_TIMER_END();
}

void hkMultiSphereAgent::staticGetPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, hkCollisionInput& input, void* target) {
    HK_TIMER_BEGIN("MultiSphere");
    const hkMultiSphereShape* shape = (const hkMultiSphereShape*)bodyA.m_shape;
    hkMotionState motion;
    hkMotionState* childMotion = &motion;
    hkMultiSphereAgent_copyMotionState(motion, *(const hkMotionState*)bodyA.m_motion);
    hkSphereShape sphere(0.0f);
    hkCdBody childBody(&bodyA);
    childBody.m_motion = (hkMotion*)childMotion;
    int typeB = bodyB.m_shape->getType();
    const hkVector4* spheres = shape->m_spheres;
    for (int i = 0; i < shape->m_numSpheres; i++) {
        const hkVector4& s = spheres[i];
        hkVector4 center;
        center._setRotatedDir(motion.m_transform.m_rotation, s);
        const hkVector4& pos = ((const hkMotionState*)bodyA.m_motion)->m_transform.m_translation;
        motion.m_transform.m_translation.x = pos.x + center.x;
        motion.m_transform.m_translation.y = pos.y + center.y;
        motion.m_transform.m_translation.z = pos.z + center.z;
        motion.m_transform.m_translation.w = pos.w + center.w;
        sphere.m_radius = s.w;
        childBody.m_shape = &sphere;
        childBody.m_shapeKey = i;
        typedef void (*QueryFunc)(void*, void*, void*, void*);
        ((QueryFunc)input.m_dispatcher->getGetPenetrationsFunc(sphere.getType(), typeB))(&childBody, (void*)&bodyB, (void*)&input, target);
        if (((hkCdBodyPairCollector*)target)->m_earlyOut) {
            break;
        }
    }
    HK_TIMER_END();
}
