#pragma once

#include <havok/hkVector4.h>

struct hkVelocityAccumulator;

// One linear and two angular Jacobian rows as the contact Jacobian builder fills them (0x30 bytes). The builder
// starts with a 4-float vector (the last position, its w at 0x0C is a scale factor) and has a second vector at
// 0x10 (w at 0x1C). The static members are the builder steps hkSimpleContactConstraintDataBuildJacobian calls;
// the map names all of them hkJacobianBuilder. HYPOTHESIS: parameter names and the meaning of the float arguments.
struct hkJacobianBuilder {
    hkVector4 m_lastPosition; // 0x00 HYPOTHESIS: name
    hkVector4 unk10;          // 0x10
    hkVector4 unk20;          // 0x20

    static void initBuilder(const hkVelocityAccumulator* bodyA, const hkVelocityAccumulator* bodyB, hkReal invDeltaTime);
    static void exitBuilder();
    static void copyJacRegToJac1Reg();
    // Out-of-line (weak) copies in hkSimpleContactConstraintInfo.o: buildLinearBegin 0x802943E4, getInvJac01Optimized
    // 0x80294924, buildAngularBegin 0x80294DD4; the first and last come from the inline bodies below.
    static void buildLinearBegin(const hkVelocityAccumulator* bodyA, const hkVelocityAccumulator* bodyB,
                                 const hkVector4& position, const hkVector4& direction, hkJacobianBuilder* jac,
                                 hkReal tau);
    static hkReal getInvJac01Optimized(const hkVelocityAccumulator* bodyA, const hkVelocityAccumulator* bodyB,
                                       hkJacobianBuilder* jacs, hkReal tau, hkReal coupling);
    static void buildAngularBegin(const hkVelocityAccumulator* bodyA, const hkVelocityAccumulator* bodyB,
                                  const hkVector4& direction, hkJacobianBuilder* jac, hkReal tau);
    void mulInvJacDiag(float s);
    void buildLinearEnd(float a, float b);
    void buildAngularEnd(float a, float b);
    // posSum += position, normalSum += normal.
    static void addLastPosition(const hkVector4* position, const hkVector4* normal, hkVector4* posSum,
                                hkVector4* normalSum);
};

// Opt-in inline forms of the builder steps for the units whose image inlines them (hk1dBilateralConstraintBuildJacobian.o).
// The out-of-line copies stay in hkSimpleContactConstraintInfo.cpp (buildAngularBegin is its weak copy fn_80294DD4,
// asm-verified against this body). HYPOTHESIS: the local names; HK_REAL_EPSILON is the 1.1920929e-07f constant.
#ifdef HK_JACOBIAN_BUILDER_INLINE
#include <havok/hkRotation.h>
#include <havok/hkVelocityAccumulator.h>
#include <havok/hkJacobianRowUtil.h>

// Angular rows of a two-angular Jacobian: the direction rotated into each body's core frame (negated for body B),
// and tau over the effective inverse inertia along it in the first row's w.
inline void hkJacobianBuilder::buildAngularBegin(const hkVelocityAccumulator* bodyA, const hkVelocityAccumulator* bodyB,
                                                 const hkVector4& direction, hkJacobianBuilder* jac, hkReal tau) {
    if (bodyA->m_matrixIsIdentity) {
        jac->m_lastPosition = direction;
    } else {
        jac->m_lastPosition._setRotatedDir(*(const hkRotation*)&bodyA->unk50, direction);
    }
    if (bodyB->m_matrixIsIdentity) {
        jac->unk10.setNeg4(direction);
    } else {
        hkVector4 neg;
        neg.setNeg4(direction);
        jac->unk10._setRotatedDir(*(const hkRotation*)&bodyB->unk50, neg);
    }
    hkSimdReal invVirtMass;
#ifdef HK_JACOBIAN_ANGULAR_EPSILON_REFERENCE
    // MATCH-ONLY: the reference gives the epsilon its register ahead of the sum's; opt-in for hk1dAngularLimit.
    const hkReal& eps = 1.1920929e-07f;
#else
    hkSimdReal sum;
    hkSimdReal eps = 1.1920929e-07f;
#endif
    hkVector4 tmpB;
    hkVector4 tmpA;
    tmpA.setMul4(jac->m_lastPosition, jac->m_lastPosition);
    tmpB.setMul4(jac->unk10, jac->unk10);
    tmpA.setMul4(tmpA, bodyA->unk30);
    tmpB.setMul4(tmpB, bodyB->unk30);
    tmpA.add4(tmpB);
#ifdef HK_JACOBIAN_ANGULAR_EPSILON_REFERENCE
    invVirtMass = tmpA.x + tmpA.y + tmpA.z;
    invVirtMass += eps;
#else
    sum = tmpA.x + tmpA.y + tmpA.z;
    invVirtMass = sum + eps;
#endif
    jac->m_lastPosition.w = tau / invVirtMass;
}

// One-linear two-angular row through one point: the direction, the lever arms crossed with it in the bodies' core
// frames, the diagonal in the second angular part's w and tau over it in the first's.
inline void hkJacobianBuilder::buildLinearBegin(const hkVelocityAccumulator* bodyA, const hkVelocityAccumulator* bodyB,
                                                const hkVector4& position, const hkVector4& direction,
                                                hkJacobianBuilder* jac, hkReal tau) {
    hk1Lin2AngJacobianRow* row = (hk1Lin2AngJacobianRow*)jac;
    hkVector4 relA;
    hkVector4 relB;
    hkVector4 crossA;
    hkVector4 crossB;
    row->m_linear0 = direction;
    relA.setSub4(position, bodyA->unk40);
    relB.setSub4(position, bodyB->unk40);
#ifdef HK_JACOBIAN_LINEAR_CROSS_IN_PLACE
    // MATCH-ONLY: the same product without the helper; opt-in for hk1dLinearVelocityMotorBeginJacobian.
    hkReal nx = relA(1) * direction(2) - relA(2) * direction(1);
    hkReal ny = relA(2) * direction(0) - relA(0) * direction(2);
    hkReal nz = relA(0) * direction(1) - relA(1) * direction(0);
    crossA.set(nx, ny, nz, 0.0f);
#else
    hkSetCrossByIndex(crossA, relA, direction);
#endif
    if (bodyA->m_matrixIsIdentity) {
        row->m_angular[0] = crossA;
    } else {
        row->m_angular[0]._setRotatedDir(hkCoreFromWorld(bodyA), crossA);
    }
    crossB.setCross(direction, relB);
    if (bodyB->m_matrixIsIdentity) {
        row->m_angular[1] = crossB;
    } else {
        row->m_angular[1]._setRotatedDir(hkCoreFromWorld(bodyB), crossB);
    }
    hkVector4 b;
    hkVector4 a;
    a.setMul4(row->m_angular[0], row->m_angular[0]);
    b.setMul4(row->m_angular[1], row->m_angular[1]);
    a.setMul4(a, bodyA->unk30);
    b.setMul4(b, bodyB->unk30);
    a.add4(b);
    hkSimdReal diag;
    hkSimdReal angular;
    hkSimdReal massInv = 1.1920929e-07f + (bodyA->unk30(3) + bodyB->unk30(3));
    angular = a.z + (a.x + a.y);
    diag = angular + massInv;
    row->m_angular[1].w = diag;
    row->m_angular[0].w = tau / diag;
}

inline void hkJacobianBuilder::buildAngularEnd(float a, float b) {
    unk10.w = a * b;
}
#endif
