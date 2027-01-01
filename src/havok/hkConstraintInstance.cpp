// Havok translation unit hkConstraintInstance.o (main.dol 0x802DEA84-0x802DF6E4). Map names
// hkSimpleCollisionResponse::solveSingleContact / solveSingleContact2.
// Functions in address order:
//   0x802DEA84  1544  hkSimpleCollisionResponse::solveSingleContact
//   0x802DF08C  1624  hkSimpleCollisionResponse::solveSingleContact2

#include <havok/hkContactPoint.h>
#include <havok/hkDynamicsContactMgr.h>
#include <havok/hkEntity.h>
#include <havok/hkSimpleContactConstraintData.h>
#include <havok/hkVelocityAccumulator.h>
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
    // The same response on the solver's velocity accumulators (written back to the accumulators and the entities'
    // motions). HYPOTHESIS: the argument names.
    static void solveSingleContact2(hkSimpleContactConstraintData* data, const hkContactPoint& cp,
                                    hkSimpleConstraintUtilCollideParams& params, hkEntity* bodyA, hkEntity* bodyB,
                                    hkVelocityAccumulator* accA, hkVelocityAccumulator* accB, hkReal& impulseOut);
};

// The accumulator's frame at 0x50 (identity when m_matrixIsIdentity is set).
// TODO: clean up: give hkVelocityAccumulator a hkRotation member instead of unk50 / unk60.
static inline const hkRotation& hkVelocityAccumulator_getRotation(const hkVelocityAccumulator* acc) {
    return *(const hkRotation*)&acc->unk50;
}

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

// Contact frame: x = normal, y = a unit vector perpendicular to it, z = x cross y.
static inline void hkSimpleCollisionResponse_calcContactFrame(const hkContactPoint& cp, hkMatrix3& base) {
    hkVector4& perp = base.m_col1;
    int i2;
    int i1;
    int i0;
    const hkVector4& n = cp.m_normal;
    base.m_col0 = n;
    i0 = 0;
    i1 = 1;
    i2 = 2;
    hkReal ax = hkAbsLane(n(0));
    hkReal ay = hkAbsLane(n(1));
    hkReal az = hkAbsLane(n(2));
    if (ay < ax) {
        i1 = 0;
        i0 = 1;
        ax = ay;
    }
    if (az < ax) {
        i2 = i0;
        i0 = 2;
    }
    perp(i0) = 0.0f;
    perp.w = 0.0f;
    perp(i1) = n(i2);
    perp(i2) = -n(i1);
    hkSimdReal lenSq = perp.lengthSquared3();
    hkReal invLen = 0.0f;
    if (lenSq != invLen) {
        invLen = hkSimpleCollisionResponse_sqrtInverse(lenSq);
    }
    perp.mul4(invLen);
    base.m_col2.setCross(n, perp);
}

// Center of mass of the swept transform at `time` (w = base time and inverse delta time of the step).
static inline void hkSweptTransform_getCenterOfMass(const hkSweptTransform& st, hkReal time, hkVector4& com) {
    hkReal t0 = st.m_centerOfMass0.w;
    hkReal invDt = st.m_centerOfMass1.w;
    hkReal dt = time - t0;
    hkReal t = dt * invDt;
    com.setInterpolate4(st.m_centerOfMass0, st.m_centerOfMass1, t);
}

void hkSimpleCollisionResponse::solveSingleContact(const hkContactPoint& cp, hkReal time, hkSimpleConstraintUtilCollideParams& params,
                                                   hkMotion* bodyA, hkMotion* bodyB, hkDynamicsContactMgr* contactMgr,
                                                   SolveSingleOutput& output) {
    hkSimpleConstraintInfoInitInput inA;
    {
        inA.m_invMass = bodyA->getMassInv();
        hkVector4 com;
        hkSweptTransform_getCenterOfMass(bodyA->getSweptTransform(), time, com);
        inA.m_massRelPos.setSub4(cp.m_position, com);
        bodyA->getInertiaInvWorld(inA.m_invInertia);
    }
    hkSimpleConstraintInfoInitInput inB;
    {
        inB.m_invMass = bodyB->getMassInv();
        hkVector4 com;
        hkSweptTransform_getCenterOfMass(bodyB->getSweptTransform(), time, com);
        inB.m_massRelPos.setSub4(cp.m_position, com);
        bodyB->getInertiaInvWorld(inB.m_invInertia);
    }

    hkBodyVelocity velA;
    velA.m_linear = bodyA->getLinearVelocity();
    velA.m_angular = bodyA->getAngularVelocity();
    hkBodyVelocity velB;
    velB.m_linear = bodyB->getLinearVelocity();
    velB.m_angular = bodyB->getAngularVelocity();

    hkBodyVelocity sweptVelA;
    {
        sweptVelA.m_linear.setSub4(bodyA->getSweptTransform().m_centerOfMass1, bodyA->getSweptTransform().m_centerOfMass0);
        sweptVelA.m_linear.mul4(bodyA->getSweptTransform().m_centerOfMass1.w);
        sweptVelA.m_angular.setMul4(bodyA->getSweptTransform().m_centerOfMass1.w, bodyA->m_motionState.m_deltaAngle);
    }
    hkBodyVelocity sweptVelB;
    {
        sweptVelB.m_linear.setSub4(bodyB->getSweptTransform().m_centerOfMass1, bodyB->getSweptTransform().m_centerOfMass0);
        sweptVelB.m_linear.mul4(bodyB->getSweptTransform().m_centerOfMass1.w);
        sweptVelB.m_angular.setMul4(bodyB->getSweptTransform().m_centerOfMass1.w, bodyB->m_motionState.m_deltaAngle);
    }

    hkSimpleConstraintInfo info;

    // Constraint frame: x = contact normal, y = a unit vector perpendicular to it, z = x cross y.
    hkMatrix3 base;
    hkSimpleCollisionResponse_calcContactFrame(cp, base);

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

void hkSimpleCollisionResponse::solveSingleContact2(hkSimpleContactConstraintData* data, const hkContactPoint& cp,
                                                    hkSimpleConstraintUtilCollideParams& params, hkEntity* bodyA, hkEntity* bodyB,
                                                    hkVelocityAccumulator* accA, hkVelocityAccumulator* accB, hkReal& impulseOut) {
    hkSimpleConstraintInfoInitInput in[2];
    hkBodyVelocity vel[2];
    const hkVelocityAccumulator* acc = accA;
    for (int i = 0; i < 2; i++) {
        hkSimpleConstraintInfoInitInput& input = in[i];
        hkBodyVelocity& v = vel[i];
        input.m_invMass = acc->unk30.w;
        input.m_massRelPos.setSub4(cp.m_position, acc->unk40);
        v.m_linear = acc->m_linearVel;
        if (acc->m_matrixIsIdentity) {
            v.m_angular = acc->m_angularVel;
            input.m_invInertia.setDiagonal(acc->unk30.x, acc->unk30.y, acc->unk30.z);
        } else {
            const hkRotation& r = hkVelocityAccumulator_getRotation(acc);
            v.m_angular._setRotatedInverseDir(r, acc->m_angularVel);
            hkVector4 ix;
            ix.setAll(acc->unk30.x);
            hkVector4 iy;
            iy.setAll(acc->unk30.y);
            hkVector4 iz;
            iz.setAll(acc->unk30.z);
            hkMatrix3 m;
            m.m_col0.setMul4(ix, r.m_col0);
            m.m_col1.setMul4(iy, r.m_col1);
            m.m_col2.setMul4(iz, r.m_col2);
            input.m_invInertia.setMulInverse(m, r);
            input.m_invInertia.transpose();
        }
        acc = accB;
    }

    hkSimpleConstraintInfo info;

    // Constraint frame: x = contact normal, y = a unit vector perpendicular to it, z = x cross y.
    hkMatrix3 base;
    hkSimpleCollisionResponse_calcContactFrame(cp, base);

    data->collisionResponseBeginCallback(cp, in[0], vel[0], in[1], vel[1]);
    hkSimpleConstraintUtil_InitInfo(in[0], in[1], base, info);
    impulseOut = hkSimpleConstraintUtil_Collide(info, params, vel[0], vel[1]);
    data->collisionResponseEndCallback(cp, impulseOut, in[0], vel[0], in[1], vel[1]);

    accA->m_linearVel = vel[0].m_linear;
    bodyA->getMotion()->m_linearVelocity = vel[0].m_linear;
    bodyA->getMotion()->m_angularVelocity = vel[0].m_angular;
    accB->m_linearVel = vel[1].m_linear;
    bodyB->getMotion()->m_linearVelocity = vel[1].m_linear;
    bodyB->getMotion()->m_angularVelocity = vel[1].m_angular;

    hkVelocityAccumulator* a = accA;
    for (int i = 0; i < 2; i++) {
        hkBodyVelocity& v = vel[i];
        if (a->m_matrixIsIdentity) {
            a->m_angularVel = v.m_angular;
        } else {
            a->m_angularVel._setRotatedDir(hkVelocityAccumulator_getRotation(a), v.m_angular);
        }
        a = accB;
    }
}
