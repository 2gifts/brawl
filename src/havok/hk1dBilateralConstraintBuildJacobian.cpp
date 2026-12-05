#include <types.h>
// Havok translation unit hk1dBilateralConstraintBuildJacobian.o (main.dol 0x8028D8BC-0x8028F9AC): the
// one-dimensional Jacobian row builders the atom builders of hkBuildJacobianFromAtoms call, and the schema writers
// of the inverse-mass and velocity modifiers. Names from the DebugMode map. Functions in address order:
//   0x8028D8BC     4  hkLoadVelocityAccumulators
//   0x8028D8C0   988  hk1dAngularBilateralConstraintBuildJacobian
//   0x8028DC9C   996  hk1dAngularFrictionBuildJacobian
//   0x8028E080  1060  hk1dLinearFrictionBuildJacobian
//   0x8028E4A4  1092  hk1dLinearBilateralConstraintBuildJacobian
//   0x8028E8E8  1112  hk1dLinearBilateralConstraintUserTauBuildJacobian
//   0x8028ED40  1128  hk1dLinearLimitBuildJacobian
//   0x8028F1A8  1868  hkStabilizedBallSocketConstraintBuildJacobian
//   0x8028F8F4   108  hkSetInvMassBuildJacobian
//   0x8028F960    76  hkAddVelocityBuildJacobian

#include <havok/hkVector4.h>
#include <havok/hkConstraintQueryIn.h>

// Empty on this platform (the chain constraint datas still call it). HYPOTHESIS: parameters.
void hkLoadVelocityAccumulators(const hkConstraintQueryIn& in) {}

// Schema header word: the schema type in the top byte, the schema size in the low half.
struct hkModifierSchemaHeader {
    u32 m_tag; // 0x00
};

// Writes the inverse-mass modifier schema (type 0x10, size 4) and the two bodies' inverse-mass vectors into the
// Jacobian stream. HYPOTHESIS: parameter names; the query input is not read.
void hkSetInvMassBuildJacobian(const hkVector4& invMassA, const hkVector4& invMassB, const hkConstraintQueryIn& in,
                               hkConstraintQueryOut& out) {
    hkReal* jac = (hkReal*)(hkJacobianElement*)out.m_jacobians;
    hkModifierSchemaHeader* schema = (hkModifierSchemaHeader*)(hkJacobianSchema*)out.m_jacobianSchemas;
    schema->m_tag = 0x10050004;
    jac[0] = invMassA.x;
    jac[1] = invMassA.y;
    jac[2] = invMassA.z;
    jac[3] = invMassA.w;
    jac[4] = invMassB.x;
    jac[5] = invMassB.y;
    jac[6] = invMassB.z;
    jac[7] = invMassB.w;
    out.m_jacobianSchemas = (hkJacobianSchema*)(schema + 1);
    out.m_jacobians = (hkJacobianElement*)((char*)(hkJacobianElement*)out.m_jacobians + 0x20);
}

// Writes the velocity modifier schema (type 0x11, size 4) and the velocity to add into the Jacobian stream.
// HYPOTHESIS: parameter names; the query input is not read.
void hkAddVelocityBuildJacobian(const hkVector4& velocity, const hkConstraintQueryIn& in, hkConstraintQueryOut& out) {
    hkReal* jac = (hkReal*)(hkJacobianElement*)out.m_jacobians;
    hkModifierSchemaHeader* schema = (hkModifierSchemaHeader*)(hkJacobianSchema*)out.m_jacobianSchemas;
    schema->m_tag = 0x11040004;
    jac[0] = velocity.x;
    jac[1] = velocity.y;
    jac[2] = velocity.z;
    jac[3] = velocity.w;
    out.m_jacobianSchemas = (hkJacobianSchema*)(schema + 1);
    out.m_jacobians = (hkJacobianElement*)((char*)(hkJacobianElement*)out.m_jacobians + 0x10);
}

#include <havok/hkRotation.h>
#include <havok/hkVelocityAccumulator.h>
#include <havok/hk1dConstraintInfo.h>
#include <havok/hkJacobianSchema.h>

// Two-angular Jacobian row (0x20 bytes): the angular parts for body A and B; the w lanes hold the inverse of the
// Jacobian diagonal and the right-hand side. HYPOTHESIS: member names (Havok 4 hk2AngJacobian).
struct hk2AngJacobianRow {
    hkVector4 m_angular[2]; // 0x00

    hkReal& getInvJacDiag() { return m_angular[0].w; }
    hkReal& getRhs() { return m_angular[1].w; }
};

static inline const hkRotation& hkCoreFromWorld(const hkVelocityAccumulator* acc) {
    return *(const hkRotation*)&acc->unk50;
}

// Squared angular parts weighted by the bodies' inverse inertias, summed over x, y and z.
static inline hkSimdReal hkGetAngularDiag(const hkVector4& angA, const hkVector4& angB, const hkVelocityAccumulator* bodyA,
                                      const hkVelocityAccumulator* bodyB) {
    hkVector4 a;
    a.setMul4(angA, angA);
    hkVector4 b;
    b.setMul4(angB, angB);
    a.setMul4(a, bodyA->unk30);
    b.setMul4(b, bodyB->unk30);
    a.add4(b);
    return a.z + (a.x + a.y);
}

void hk1dAngularBilateralConstraintBuildJacobian(const hk1dAngularBilateralInfo& info, const hkConstraintQueryIn& in,
                                                 hkConstraintQueryOut& out) {
    hk2AngJacobianRow* jac = (hk2AngJacobianRow*)(hkJacobianElement*)out.m_jacobians;
    hkReal tau = in.m_tau;
    const hkVelocityAccumulator* bodyA = in.m_bodyA;
    const hkVelocityAccumulator* bodyB = in.m_bodyB;
    if (bodyA->m_matrixIsIdentity) {
        jac->m_angular[0] = info.m_perpZeroErrorAxisAinW;
    } else {
        jac->m_angular[0]._setRotatedDir(hkCoreFromWorld(bodyA), info.m_perpZeroErrorAxisAinW);
    }
    if (bodyB->m_matrixIsIdentity) {
        jac->m_angular[1].setNeg4(info.m_perpZeroErrorAxisAinW);
    } else {
        hkVector4 neg;
        neg.setNeg4(info.m_perpZeroErrorAxisAinW);
        jac->m_angular[1]._setRotatedDir(hkCoreFromWorld(bodyB), neg);
    }
    hkSimdReal diag = hkGetAngularDiag(jac->m_angular[0], jac->m_angular[1], bodyA, bodyB) + 1.1920929e-07f;
    jac->getInvJacDiag() = tau / diag;
    hkReal err = info.m_zeroErrorAxisAinW.dot3(info.m_constrainedDofBinW);
    hkJacobianSchema* schema = out.m_jacobianSchemas;
    schema->m_tag = 0x0D0A0004;
    out.m_jacobians = (hkJacobianElement*)(jac + 1);
    out.m_jacobianSchemas = schema + 1;
    jac->getRhs() = -err * in.m_contactRhsScale;
}

// Friction schema of the angular friction rows (0x0C bytes). HYPOTHESIS: member names.
struct hk1dAngularFrictionSchemaData {
    u32 m_tag;                  // 0x00
    hkReal m_virtMassFactor;    // 0x04
    hkReal m_maxFrictionTorque; // 0x08
};

void hk1dAngularFrictionBuildJacobian(const hk1dAngularFrictionInfo& info, const hkConstraintQueryIn& in,
                                      hkConstraintQueryOut& out) {
    hk2AngJacobianRow* jac = (hk2AngJacobianRow*)(hkJacobianElement*)out.m_jacobians;
    hk1dAngularFrictionSchemaData* schema = (hk1dAngularFrictionSchemaData*)(hkJacobianSchema*)out.m_jacobianSchemas;
    const hkVector4* dof = info.m_constrainedDofW;
    const hkSolverResults* results = (const hkSolverResults*)info.m_solverResults;
    for (int i = info.m_numFriction - 1; i >= 0; i--) {
        const hkVelocityAccumulator* bodyA = in.m_bodyA;
        const hkVelocityAccumulator* bodyB = in.m_bodyB;
        if (bodyA->m_matrixIsIdentity) {
            jac->m_angular[0] = *dof;
        } else {
            jac->m_angular[0]._setRotatedDir(hkCoreFromWorld(bodyA), *dof);
        }
        if (bodyB->m_matrixIsIdentity) {
            jac->m_angular[1].setNeg4(*dof);
        } else {
            hkVector4 neg;
            neg.setNeg4(*dof);
            jac->m_angular[1]._setRotatedDir(hkCoreFromWorld(bodyB), neg);
        }
        dof++;
        hkSimdReal diag = hkGetAngularDiag(jac->m_angular[0], jac->m_angular[1], bodyA, bodyB) + 1.1920929e-07f;
        jac->getInvJacDiag() = 1.0f / diag;
        schema->m_tag = 0x0A0A000C;
        schema->m_maxFrictionTorque = info.m_maxFrictionTorque * in.unk04;
        schema->m_virtMassFactor = 1.0f;
        schema++;
        jac->getRhs() = results->m_internalSolverData * in.m_builderParam;
        results++;
        jac++;
    }
    out.m_jacobians = (hkJacobianElement*)jac;
    out.m_jacobianSchemas = (hkJacobianSchema*)schema;
}

// One-linear two-angular Jacobian row (0x30 bytes): the linear part (w: the right-hand side), the angular parts
// of body A (w: the inverse of the Jacobian diagonal) and body B (w: the diagonal). HYPOTHESIS: member names
// (Havok 4 hk1Lin2AngJacobian).
struct hk1Lin2AngJacobianRow {
    hkVector4 m_linear0;    // 0x00
    hkVector4 m_angular[2]; // 0x10
};

// Fills the linear part with the constrained direction and the angular parts with the lever arms (pivot minus
// the bodies' centers of mass, 0x40 of the accumulators) crossed with it, in the bodies' core frames.
static inline void hk1Lin2AngSetJacobian(hk1Lin2AngJacobianRow* jac, const hkVector4& pivot, const hkVector4& dof,
                                         const hkVelocityAccumulator* bodyA, const hkVelocityAccumulator* bodyB) {
    jac->m_linear0 = dof;
    hkVector4 relA;
    relA.setSub4(pivot, bodyA->unk40);
    hkVector4 relB;
    relB.setSub4(pivot, bodyB->unk40);
    hkVector4 crossA;
    crossA.setCross(relA, dof);
    if (bodyA->m_matrixIsIdentity) {
        jac->m_angular[0] = crossA;
    } else {
        jac->m_angular[0]._setRotatedDir(hkCoreFromWorld(bodyA), crossA);
    }
    hkVector4 crossB;
    crossB.setCross(dof, relB);
    if (bodyB->m_matrixIsIdentity) {
        jac->m_angular[1] = crossB;
    } else {
        jac->m_angular[1]._setRotatedDir(hkCoreFromWorld(bodyB), crossB);
    }
}

// The Jacobian diagonal: the angular parts squared and weighted by the inverse inertias, plus both inverse masses.
static inline hkSimdReal hk1Lin2AngGetDiag(const hk1Lin2AngJacobianRow* jac, const hkVelocityAccumulator* bodyA,
                                           const hkVelocityAccumulator* bodyB) {
    hkVector4 a;
    a.setMul4(jac->m_angular[0], jac->m_angular[0]);
    hkVector4 b;
    b.setMul4(jac->m_angular[1], jac->m_angular[1]);
    a.setMul4(a, bodyA->unk30);
    b.setMul4(b, bodyB->unk30);
    a.add4(b);
    return a.z + (a.x + a.y) + (1.1920929e-07f + (bodyA->unk30.w + bodyB->unk30.w));
}

static inline void hk1dLinearBilateralImpl(const hk1dLinearBilateralInfo& info, const hkConstraintQueryIn& in,
                                           hkConstraintQueryOut& out) {
    hk1Lin2AngJacobianRow* jac = (hk1Lin2AngJacobianRow*)(hkJacobianElement*)out.m_jacobians;
    hkJacobianSchema* schema = out.m_jacobianSchemas;
    const hkVelocityAccumulator* bodyA = in.m_bodyA;
    const hkVelocityAccumulator* bodyB = in.m_bodyB;
    hk1Lin2AngSetJacobian(jac, info.m_pivotA, info.m_constrainedDofW, bodyA, bodyB);
    // TODO: clean up: an unused pivot difference (pivotA - pivotA) the target computes and spills.
    hkVector4 unused;
    unused.setSub4(info.m_pivotA, info.m_pivotA);
    hkSimdReal diag = hk1Lin2AngGetDiag(jac, bodyA, bodyB);
    jac->m_angular[1].w = diag;
    jac->m_angular[0].w = in.m_tau / diag;
    hkVector4 sep;
    sep.setSub4(info.m_pivotB, info.m_pivotA);
    jac->m_linear0.w = sep.dot3(info.m_constrainedDofW) * in.m_contactRhsScale;
    schema->m_tag = 0x0E090004;
    out.m_jacobians = (hkJacobianElement*)(jac + 1);
    out.m_jacobianSchemas = schema + 1;
}

// Schema of the linear friction row (0x0C bytes). HYPOTHESIS: member names.
struct hk1dLinearFrictionSchemaData {
    u32 m_tag;                 // 0x00
    hkReal m_virtMassFactor;   // 0x04
    hkReal m_maxFrictionForce; // 0x08
};

// hk1dLinearFrictionBuildJacobian (map name). TODO: clean up: rename once the callers use the C++ declaration.
extern "C" void fn_8028E080(const hk1dLinearFrictionInfo& info, const hkConstraintQueryIn& in,
                            hkConstraintQueryOut& out) {
    hk1Lin2AngJacobianRow* jac = (hk1Lin2AngJacobianRow*)(hkJacobianElement*)out.m_jacobians;
    const hkVelocityAccumulator* bodyA = in.m_bodyA;
    const hkVelocityAccumulator* bodyB = in.m_bodyB;
    hk1Lin2AngSetJacobian(jac, info.m_pivot, info.m_constrainedDofW, bodyA, bodyB);
    hkSimdReal diag = hk1Lin2AngGetDiag(jac, bodyA, bodyB);
    jac->m_angular[1].w = diag;
    jac->m_angular[0].w = in.m_tau / diag;
    hk1dLinearFrictionSchemaData* schema = (hk1dLinearFrictionSchemaData*)(hkJacobianSchema*)out.m_jacobianSchemas;
    schema->m_tag = 0x0709000C;
    schema->m_maxFrictionForce = info.m_maxFrictionForce * in.unk04;
    schema->m_virtMassFactor = 1.0f;
    out.m_jacobians = (hkJacobianElement*)(jac + 1);
    out.m_jacobianSchemas = (hkJacobianSchema*)(schema + 1);
    jac->m_linear0.w = ((const hkSolverResults*)info.m_solverResults)->m_internalSolverData * in.m_contactRhsScale;
}

void hk1dLinearBilateralConstraintBuildJacobian(const hk1dLinearBilateralInfo& info, const hkConstraintQueryIn& in,
                                                hkConstraintQueryOut& out) {
    hk1dLinearBilateralImpl(info, in, out);
}

// Input of the soft linear row: the bilateral input plus the user tau and damping (0x38 bytes). HYPOTHESIS: names.
struct hk1dLinearBilateralUserTauInfo : hk1dLinearBilateralInfo {
    hkReal m_tau;     // 0x30
    hkReal m_damping; // 0x34
};

// Schema of the soft linear row (0x0C bytes). HYPOTHESIS: member names.
struct hk1dLinearUserTauSchemaData {
    u32 m_tag;        // 0x00
    hkReal m_tau;     // 0x04
    hkReal m_damping; // 0x08
};

// hk1dLinearBilateralConstraintUserTauBuildJacobian (map name). TODO: clean up: rename once the caller uses the
// C++ declaration.
extern "C" void fn_8028E8E8(const hk1dLinearBilateralUserTauInfo& info, const hkConstraintQueryIn& in,
                            hkConstraintQueryOut& out) {
    hk1Lin2AngJacobianRow* jac = (hk1Lin2AngJacobianRow*)(hkJacobianElement*)out.m_jacobians;
    hk1dLinearUserTauSchemaData* schema = (hk1dLinearUserTauSchemaData*)(hkJacobianSchema*)out.m_jacobianSchemas;
    const hkVelocityAccumulator* bodyA = in.m_bodyA;
    const hkVelocityAccumulator* bodyB = in.m_bodyB;
    hk1Lin2AngSetJacobian(jac, info.m_pivotA, info.m_constrainedDofW, bodyA, bodyB);
    hkVector4 sep;
    hkSimdReal diag = hk1Lin2AngGetDiag(jac, bodyA, bodyB);
    jac->m_angular[1].w = diag;
    jac->m_angular[0].w = in.m_tau / diag;
    sep.setSub4(info.m_pivotB, info.m_pivotA);
    jac->m_linear0.w = in.m_contactRhsScale * sep.dot3(info.m_constrainedDofW);
    schema->m_tag = 0x0F09000C;
    schema->m_tau = info.m_tau;
    schema->m_damping = info.m_damping;
    out.m_jacobians = (hkJacobianElement*)(jac + 1);
    out.m_jacobianSchemas = (hkJacobianSchema*)(schema + 1);
}

// Schema of the linear limit row (0x0C bytes). HYPOTHESIS: member names.
struct hk1dLinearLimitSchemaData {
    u32 m_tag;     // 0x00
    hkReal m_min;  // 0x04
    hkReal m_max;  // 0x08
};

void hk1dLinearLimitBuildJacobian(const hk1dLinearLimitInfo& info, const hkConstraintQueryIn& in,
                                  hkConstraintQueryOut& out) {
    hk1Lin2AngJacobianRow* jac = (hk1Lin2AngJacobianRow*)(hkJacobianElement*)out.m_jacobians;
    const hkVelocityAccumulator* bodyA = in.m_bodyA;
    const hkVelocityAccumulator* bodyB = in.m_bodyB;
    hk1Lin2AngSetJacobian(jac, info.m_pivotA, info.m_constrainedDofW, bodyA, bodyB);
    hkVector4 sep;
    hkSimdReal diag = hk1Lin2AngGetDiag(jac, bodyA, bodyB);
    jac->m_angular[1].w = diag;
    jac->m_angular[0].w = in.m_tau / diag;
    sep.setSub4(info.m_pivotB, info.m_pivotA);
    hkReal factor = in.m_contactRhsScale;
    jac->m_linear0.w = factor * sep.dot3(info.m_constrainedDofW);
    hk1dLinearLimitSchemaData* schema = (hk1dLinearLimitSchemaData*)(hkJacobianSchema*)out.m_jacobianSchemas;
    schema->m_tag = 0x0C09000C;
    schema->m_min = info.m_min * -factor;
    schema->m_max = info.m_max * -factor;
    out.m_jacobians = (hkJacobianElement*)(jac + 1);
    out.m_jacobianSchemas = (hkJacobianSchema*)(schema + 1);
}
