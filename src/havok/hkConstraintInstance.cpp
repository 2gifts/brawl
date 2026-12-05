// Havok translation unit hkConstraintInstance.o (main.dol 0x802DEA84-0x802DF6E4). Map names
// hkSimpleCollisionResponse::solveSingleContact / solveSingleContact2.
// Functions in address order:
//   0x802DEA84  1544  hkSimpleCollisionResponse::solveSingleContact
//   0x802DF08C  1624  solveSingleContact2 (not yet decompiled)

#include <havok/hkContactPoint.h>
#include <havok/hkDynamicsContactMgr.h>
#include <havok/hkMotion.h>
#include <havok/hkSimpleConstraintUtil.h>

// Collision response of one contact point at the time of impact (TOI handling). HYPOTHESIS: the class and output names.
struct hkSimpleCollisionResponse {
    struct SolveSingleOutput {
        hkReal m_impulse;            // 0x00
        hkReal m_velocityKeyframedA; // 0x04 normal velocity of A's swept motion against B after the response
        hkReal m_velocityKeyframedB; // 0x08
    };

    static void solveSingleContact(const hkContactPoint& cp, hkReal time, hkSimpleConstraintUtilCollideParams& params,
                                   hkMotion* bodyA, hkMotion* bodyB, hkDynamicsContactMgr* contactMgr,
                                   SolveSingleOutput& output);
};

// Reciprocal square root through a double estimate (the target keeps the frsqrte result in its own register).
// TODO: clean up: same value as hkVector4_sqrtInverse.
static inline hkReal hkSimpleCollisionResponse_sqrtInverse(hkReal x) {
    if (x <= 0.0f) {
        u32 bits = 0x7f800000;
        return *(hkReal*)&bits;
    }
    double estimate = __frsqrte(x);
    hkReal r = (hkReal)estimate;
    return (0.5f * r) * -(r * (x * r) - 3.0f);
}

// Center of mass of the swept transform at `time` (w = base time and inverse delta time of the step).
static inline void hkSweptTransform_getCenterOfMass(const hkSweptTransform& st, hkReal time, hkVector4& com) {
    hkReal t = (time - st.m_centerOfMass0.w) * st.m_centerOfMass1.w;
    com.setInterpolate4(st.m_centerOfMass0, st.m_centerOfMass1, t);
}

void hkSimpleCollisionResponse::solveSingleContact(const hkContactPoint& cp, hkReal time, hkSimpleConstraintUtilCollideParams& params,
                                                   hkMotion* bodyA, hkMotion* bodyB, hkDynamicsContactMgr* contactMgr,
                                                   SolveSingleOutput& output) {
    hkSimpleConstraintInfoInitInput inA;
    {
        inA.m_invMass = bodyA->m_inertiaAndMassInv.w;
        hkVector4 com;
        hkSweptTransform_getCenterOfMass(bodyA->m_motionState.m_sweptTransform, time, com);
        inA.m_massRelPos.setSub4(cp.m_position, com);
        bodyA->getInertiaInvWorld(inA.m_invInertia);
    }
    hkSimpleConstraintInfoInitInput inB;
    {
        inB.m_invMass = bodyB->m_inertiaAndMassInv.w;
        hkVector4 com;
        hkSweptTransform_getCenterOfMass(bodyB->m_motionState.m_sweptTransform, time, com);
        inB.m_massRelPos.setSub4(cp.m_position, com);
        bodyB->getInertiaInvWorld(inB.m_invInertia);
    }

    hkBodyVelocity velA;
    velA.m_linear = bodyA->m_linearVelocity;
    velA.m_angular = bodyA->m_angularVelocity;
    hkBodyVelocity velB;
    velB.m_linear = bodyB->m_linearVelocity;
    velB.m_angular = bodyB->m_angularVelocity;

    hkBodyVelocity sweptVelA;
    {
        const hkSweptTransform& st = bodyA->m_motionState.m_sweptTransform;
        sweptVelA.m_linear.setSub4(st.m_centerOfMass1, st.m_centerOfMass0);
        sweptVelA.m_linear.mul4(st.m_centerOfMass1.w);
        sweptVelA.m_angular.setMul4(st.m_centerOfMass1.w, bodyA->m_motionState.m_deltaAngle);
    }
    hkBodyVelocity sweptVelB;
    {
        const hkSweptTransform& st = bodyB->m_motionState.m_sweptTransform;
        sweptVelB.m_linear.setSub4(st.m_centerOfMass1, st.m_centerOfMass0);
        sweptVelB.m_linear.mul4(st.m_centerOfMass1.w);
        sweptVelB.m_angular.setMul4(st.m_centerOfMass1.w, bodyB->m_motionState.m_deltaAngle);
    }

    hkSimpleConstraintInfo info;

    // Constraint frame: x = contact normal, y = a unit vector perpendicular to it, z = x cross y.
    hkMatrix3 base;
    {
        const hkVector4& n = cp.m_normal;
        hkReal ax = (hkReal)fabs(n.x);
        hkReal ay = (hkReal)fabs(n.y);
        hkReal az = (hkReal)fabs(n.z);
        base.m_col0 = n;
        int i0 = 0;
        int i1 = 1;
        int i2 = 2;
        if (ay < ax) {
            ax = ay;
            i1 = 0;
            i0 = 1;
        }
        if (az < ax) {
            i2 = i0;
            i0 = 2;
        }
        hkVector4& perp = base.m_col1;
        (&perp.x)[i0] = 0.0f;
        perp.w = 0.0f;
        (&perp.x)[i1] = (&n.x)[i2];
        (&perp.x)[i2] = -(&n.x)[i1];
        hkReal lenSq = perp.lengthSquared3();
        hkReal invLen = 0.0f;
        if (lenSq != 0.0f) {
            invLen = hkSimpleCollisionResponse_sqrtInverse(lenSq);
        }
        perp.mul4(invLen);
        base.m_col2.setCross(n, perp);
    }

    contactMgr->toiCollisionResponseBeginCallback(cp, inA, velA, inB, velB);
    hkSimpleConstraintUtil_InitInfo(inA, inB, base, info);
    output.m_impulse = hkSimpleConstraintUtil_Collide(info, params, velA, velB);
    contactMgr->toiCollisionResponseEndCallback(cp, output.m_impulse, inA, velA, inB, velB);

    hkVector4 velKeyA;
    hkSimpleConstraintUtil_getPointVelocity(info, sweptVelA, velB, velKeyA);
    hkVector4 velKeyB;
    hkSimpleConstraintUtil_getPointVelocity(info, velA, sweptVelB, velKeyB);
    output.m_velocityKeyframedA = velKeyA.x;
    output.m_velocityKeyframedB = velKeyB.x;

    bodyA->setLinearVelocity(velA.m_linear);
    bodyA->setAngularVelocity(velA.m_angular);
    bodyB->setLinearVelocity(velB.m_linear);
    bodyB->setAngularVelocity(velB.m_angular);
}
