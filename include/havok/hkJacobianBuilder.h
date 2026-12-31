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
    // 0x80294924 (fn_80294924), buildAngularBegin 0x80294DD4; the first and last come from the inline bodies below.
    static void buildLinearBegin(const hkVelocityAccumulator* bodyA, const hkVelocityAccumulator* bodyB,
                                 const hkVector4& position, const hkVector4& direction, hkJacobianBuilder* jac,
                                 hkReal tau);
    static hkReal getInvJac01Optimized(const hkVelocityAccumulator* bodyA, const hkVelocityAccumulator* bodyB,
                                       const hkJacobianBuilder* jacs, hkReal tau, hkReal coupling);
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
    hkSimdReal eps = 1.1920929e-07f;
    hkVector4 tmpB;
    hkVector4 tmpA;
    tmpA.setMul4(jac->m_lastPosition, jac->m_lastPosition);
    tmpB.setMul4(jac->unk10, jac->unk10);
    tmpA.setMul4(tmpA, bodyA->unk30);
    tmpB.setMul4(tmpB, bodyB->unk30);
    tmpA.add4(tmpB);
    invVirtMass = tmpA.x + tmpA.y + tmpA.z;
    invVirtMass = invVirtMass + eps;
    jac->m_lastPosition.w = tau / invVirtMass;
}

#ifdef HK_JACOBIAN_BUILDER_LANES_BY_INDEX
// HYPOTHESIS: the lane product of buildLinearBegin's diagonal, the lanes read through operator()(int).
inline void hkSetProductByIndex(hkVector4& out, const hkVector4& a, const hkVector4& b) {
    out.x = a(0) * b(0);
    out.y = a(1) * b(1);
    out.z = a(2) * b(2);
    out.w = a(3) * b(3);
}
#endif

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
#ifdef HK_JACOBIAN_BUILDER_LANES_BY_INDEX
    crossA.setCross(relA, direction);
#else
    crossA.setCrossLegacy(relA, direction);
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
#ifdef HK_JACOBIAN_BUILDER_LANES_BY_INDEX
    // MATCH-ONLY: the form inlined in hk1dBilateralConstraintBuildJacobian (same diagonal; opt-in per unit).
    hkSetProductByIndex(a, row->m_angular[0], row->m_angular[0]);
    hkSetProductByIndex(b, row->m_angular[1], row->m_angular[1]);
    hkSetProductByIndex(a, a, bodyA->unk30);
    hkSetProductByIndex(b, b, bodyB->unk30);
    a.add4(b);
    hkSimdReal massInv = bodyA->unk30.w + bodyB->unk30.w;
    hkSimdReal angular = a.z + (a.x + a.y);
    hkSimdReal diag = angular + (1.1920929e-07f + massInv);
#else
    a.setMul4(row->m_angular[0], row->m_angular[0]);
    b.setMul4(row->m_angular[1], row->m_angular[1]);
    a.setMul4(a, bodyA->unk30);
    b.setMul4(b, bodyB->unk30);
    a.add4(b);
    hkSimdReal eps = 1.1920929e-07f;
    hkSimdReal massInv = bodyA->unk30.w + bodyB->unk30.w;
    massInv += eps;
    hkSimdReal angular = a.x + a.y + a.z;
    hkSimdReal diag = angular + massInv;
#endif
    row->m_angular[1].w = diag;
    row->m_angular[0].w = tau / diag;
}

inline void hkJacobianBuilder::buildAngularEnd(float a, float b) {
    unk10.w = a * b;
}
#endif
