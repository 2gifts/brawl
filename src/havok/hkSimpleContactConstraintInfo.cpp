// Havok translation unit hkSimpleContactConstraintInfo.o (main.dol 0x80293CBC-0x802951A0).
// Contact row builders and helpers in address order:
//   0x80293CBC  1720  hkSimpleContactConstraintDataBuildJacobian
//   0x80294374    12  getContactPoints
//   0x80294380    24  getContactPointProperties
//   0x80294398    24  setZero4
//   0x802943B0    36  initHeader
//   0x802943D4     8  hkGetByteOffset
//   0x802943DC     4  initBuilder
//   0x802943E0     4  as1Lin2Ang
//   0x802943E4   860  buildLinearBegin
//   0x80294740    36  __as
//   0x80294764    68  setSub4
//   0x802947A8    72  setCross
//   0x802947F0     4  getPosition
//   0x802947F4     8  getNormal
//   0x802947FC     8  getFriction8_8
//   0x80294804   116  calculateRhs
//   0x80294878     8  getDistance
//   0x80294880    12  buildLinearEnd
//   0x8029488C   132  addLastPosition
//   0x80294910     4  copyJacRegToJac1Reg
//   0x80294914    16  initSingleContact
//   0x80294924   772  getInvJac01Optimized
//   0x80294C28    20  initPairContact
//   0x80294C3C    28  lengthSquared3
//   0x80294C58    40  dot3
//   0x80294C80   156  normalize3
//   0x80294D1C    52  mul4
//   0x80294D50    12  getColumn
//   0x80294D5C    12  getIdentity
//   0x80294D68    68  setAbs4
//   0x80294DAC    40  init2dFriction
//   0x80294DD4   660  buildAngularBegin
//   0x80295068    20  initAngular
//   0x8029507C    12  buildAngularEnd
//   0x80295088    16  mulInvJacDiag
//   0x80295098   108  length3
//   0x80295104     4  exitBuilder
//   0x80295108    64  hkPadSpu conversions and assignments
//   0x80295148    20  fn_80295148
//   0x8029515C    68  hkInitHeader

#define HK_VECTOR4_LENGTH_SQUARED_DOT3
#define HK_JACOBIAN_BUILDER_INLINE
#include <havok/hkSimpleContactConstraintInfo.h>
#include <havok/hkSimpleContactConstraintAtom.h>
#include <havok/hkContactPoint.h>
#include <havok/hkContactPointMaterial.h>
#include <havok/hkJacobianHeaderSchema.h>
#include <havok/hkJacobianBuilder.h>
#include <havok/hkJacobianElement.h>
#include <havok/hkJacobianSingleContactSchema.h>
#include <havok/hkJacobianPairContactSchema.h>
#include <havok/hkJacobian3dFrictionSchema.h>
#include <havok/hkJacobian2dFrictionSchema.h>
#include <havok/hkConstraintQueryIn.h>
#include <havok/hkTransform.h>

// BYTES: the contact builder calls these inline methods out of line in first-use order.
inline void hkJacobianHeaderSchema::initHeader(u32 a, u32 b, u32 c, u32 d, u32 e) {
    m_tag = 0x01010018;
    unk04 = c;
    unk08 = a;
    unk0C = b;
    unk14 = d;
    unk10 = e;
}

inline int hkSimpleContactConstraintInfo::hkGetByteOffset(const void* base, const void* ptr) {
    return (u8*)ptr - (u8*)base;
}

inline void hkJacobianBuilder::initBuilder(const hkVelocityAccumulator* bodyA, const hkVelocityAccumulator* bodyB,
                                           hkReal invDeltaTime) {}

inline hkJacobianBuilder* hkJacobianElement::as1Lin2Ang() {
    return (hkJacobianBuilder*)this;
}

inline const hkVector4& hkContactPoint::getPosition() const {
    return m_position;
}

inline const hkVector4& hkContactPoint::getNormal() const {
    return m_normal;
}

inline void hkJacobianBuilder::exitBuilder() {}

inline int hkContactPointMaterial::getFriction8_8() {
    return m_friction;
}

inline hkReal hkContactPoint::getDistance() const {
    return m_normal.w;
}

inline void hkJacobianBuilder::copyJacRegToJac1Reg() {}

inline void hkJacobianSingleContactSchema::initSingleContact() {
    m_tag = 0x03090004;
}

inline void hkJacobianPairContactSchema::initPairContact(float f) {
    unk04 = f;
    m_tag = 0x040C0008;
}

inline void hkJacobian3dFrictionSchema::initAngular(float f) {
    unk18 = f;
    m_tag = 0x090D001C;
}

inline void hkJacobianBuilder::mulInvJacDiag(float s) {
    m_lastPosition.w = s * m_lastPosition.w;
}

inline void hkJacobianBuilder::buildLinearEnd(float a, float b) {
    m_lastPosition.w = a * b;
}

inline void hkJacobianBuilder::addLastPosition(const hkVector4* position, const hkVector4* normal, hkVector4* posSum,
                                               hkVector4* normalSum) {
    posSum->x += position->x;
    posSum->y += position->y;
    posSum->z += position->z;
    posSum->w += position->w;
    normalSum->x += normal->x;
    normalSum->y += normal->y;
    normalSum->z += normal->z;
    normalSum->w += normal->w;
}

inline void hkJacobian2dFrictionSchema::init2dFriction(u32 a, u32 b, float c, float d) {
    unk08 = d;
    m_tag = 0x080C0018;
    unk0C = c;
    unk04 = a;
    unk10 = 1.0f;
    unk14 = b;
}

extern "C" {
extern float lbl_8059EF50;
extern float lbl_8059EF54;
}

static inline hkReal minReal(hkReal a, hkReal b) { return a < b ? a : b; }

// Update the accumulated contact correction and return the remaining distance term.
inline hkReal hkContactPoint::calculateRhs(hkContactPointProperties* props, int* unused, hkReal distance,
                                          hkReal deltaTime) const {
    hkReal adjustment, updated, delta, correction, previous, limit, rhs;

    previous = props->m_internalDataA;
    delta = distance - previous;
    correction = -props->m_internalSolverData;
    correction -= delta;
    limit = deltaTime * lbl_8059EF50;
    adjustment = previous * -lbl_8059EF54;
    adjustment = minReal(adjustment, limit);
    updated = previous + adjustment;
    rhs = delta - adjustment;
    if (correction > (2.0f * adjustment + limit)) {
        updated -= correction;
        rhs += correction;
    }
    updated = minReal(updated, 0.0f);
    props->m_internalDataA = updated;
    return rhs;
}

// The two rows share a 2x2 effective mass matrix. Store both diagonal entries of the inverse
// back in the rows and return the off-diagonal entry for the pair schema.
inline hkReal hkJacobianBuilder::getInvJac01Optimized(const hkVelocityAccumulator* bodyA,
                                                      const hkVelocityAccumulator* bodyB, hkJacobianBuilder* jacs,
                                                      hkReal tau, hkReal coupling) {
    struct Products {
        hkVector4 linear, angularA, angularB;
        hkVector4 weightA, weightB, linearA, linearB;
    } products;
    // BYTES: using setMul4 for the first three products changes the instruction order.
    products.linear.x = jacs[1].m_lastPosition.x * jacs[0].m_lastPosition.x;
    products.linear.y = jacs[1].m_lastPosition.y * jacs[0].m_lastPosition.y;
    products.linear.z = jacs[1].m_lastPosition.z * jacs[0].m_lastPosition.z;
    products.linear.w = jacs[1].m_lastPosition.w * jacs[0].m_lastPosition.w;
    products.angularA.x = jacs[1].unk10.x * jacs[0].unk10.x;
    products.angularA.y = jacs[1].unk10.y * jacs[0].unk10.y;
    products.angularA.z = jacs[1].unk10.z * jacs[0].unk10.z;
    products.angularA.w = jacs[1].unk10.w * jacs[0].unk10.w;
    products.angularB.x = jacs[1].unk20.x * jacs[0].unk20.x;
    products.angularB.y = jacs[1].unk20.y * jacs[0].unk20.y;
    products.angularB.z = jacs[1].unk20.z * jacs[0].unk20.z;
    products.angularB.w = jacs[1].unk20.w * jacs[0].unk20.w;

    hkReal wb = bodyB->unk30.w;
    hkReal wa = bodyA->unk30.w;
    products.weightA.setAll(wa);
    products.weightB.setAll(wb);
    products.linearA.setMul4(products.weightA, products.linear);
    products.linearB.setMul4(products.weightB, products.linear);
    products.angularA.x *= bodyA->unk30.x;
    products.angularA.y *= bodyA->unk30.y;
    products.angularA.z *= bodyA->unk30.z;
    products.angularA.w *= products.weightA.w;
    products.angularB.x *= bodyB->unk30.x;
    products.angularB.y *= bodyB->unk30.y;
    products.angularB.z *= bodyB->unk30.z;
    products.angularB.w *= products.weightB.w;

    products.linearA.add4(products.linearB);
    products.angularA.add4(products.angularB);
    products.angularA.add4(products.linearA);
    hkReal dot = products.angularA.z + (products.angularA.x + products.angularA.y);
    hkReal offDiagonal = dot * coupling;
    hkReal m0 = jacs[0].unk20.w;
    hkReal m1 = jacs[1].unk20.w;
    hkReal inv = tau / (m0 * m1 - offDiagonal * offDiagonal);
    jacs[0].unk20.w = m1 * inv;
    jacs[1].unk20.w = m0 * inv;
    return -offDiagonal * inv;
}

// MATCH-ONLY: the target builds this function's vector locals without calling the empty hkVector4 constructor,
// which every other Havok function compiled without inlining does call; untyped aligned storage reproduces it.
// The original declaration of these locals is unknown. Inside the function each name below stands for its storage.
struct hkVector4Storage {
    hkReal v[4];
} __attribute__((aligned(16)));
#define posSum (*(hkVector4*)&posSumStorage)
#define normalSum (*(hkVector4*)&normalSumStorage)
#define axis (*(hkVector4*)&axisStorage)
#define perp (*(hkVector4*)&perpStorage)
#define absNormal (*(hkVector4*)&absNormalStorage)
#define arm (*(hkVector4*)&armStorage)

// Builds the Jacobians of a simple contact atom: one row per contact point (pairs of points flagged in their
// material share a pair schema), then, when the summed friction is positive, two linear friction rows through the
// centre of the points and, for more than one point, an angular friction row around the averaged normal.
// Compiled without inlining (every vector accessor is an out-of-line call).
#pragma push
#pragma dont_inline on
void hkSimpleContactConstraintDataBuildJacobian(hkSimpleContactConstraintAtom* atom, const hkConstraintQueryIn& in,
                                                hkConstraintQueryOut& out) {
    u8* schema;
    hkContactPoint* contactPoints;
    int numPoints;
    const hkVelocityAccumulator* bodyA;
    const hkVelocityAccumulator* bodyB;
    hkContactPointProperties* props;
    int unused = 0; // HYPOTHESIS: only its address is passed to calculateRhs
    contactPoints = atom->getContactPoints();
    numPoints = atom->m_numContactPoints;
    props = atom->getContactPointProperties();

    hkVector4Storage posSumStorage;
    posSum.setZero4();
    hkVector4Storage normalSumStorage;
    normalSum.setZero4();
    hkReal impulseSum = 0.0f;
    hkReal invNumPoints = 1.0f / numPoints;

    hkJacobianHeaderSchema* header = (hkJacobianHeaderSchema*)(hkJacobianSchema*)out.m_jacobianSchemas;
    bodyA = in.m_bodyA;
    bodyB = in.m_bodyB;
    header->initHeader(in.m_accumulatorAOffset, in.m_accumulatorBOffset,
                     hkSimpleContactConstraintInfo::hkGetByteOffset((hkJacobianElement*)out.m_jacobiansBase,
                                                                  (hkJacobianElement*)out.m_jacobians),
                     (u32)props, sizeof(hkContactPointProperties));
    schema = (u8*)(header + 1);
    hkJacobianBuilder::initBuilder(bodyA, bodyB, in.m_builderParam);

    {
    hkJacobianBuilder* jac = out.m_jacobians->as1Lin2Ang();
    const hkContactPoint* cp = contactPoints;
    int frictionSum = 0;
    hkReal pairCoupling = 0.99f; // HYPOTHESIS: name (kept in a register across the loop)
    {
        for (int i = numPoints - 1; i >= 0; cp++, i--, props++) {
            hkJacobianBuilder::buildLinearBegin(bodyA, bodyB, cp->getPosition(), cp->getNormal(), jac, in.m_tau);
            frictionSum += props->getFriction8_8();
            impulseSum += props->m_impulseApplied;
            hkReal rhs = -cp->calculateRhs(props, &unused, cp->getDistance(), in.m_rhsParam);
            jac->buildLinearEnd(rhs, in.m_contactRhsScale);
            hkJacobianBuilder::addLastPosition(&cp->getPosition(), &cp->getNormal(), &posSum, &normalSum);
            if (!(props->m_flags & 2)) {
                hkJacobianBuilder::copyJacRegToJac1Reg();
                ((hkJacobianSingleContactSchema*)schema)->initSingleContact();
                schema += sizeof(hkJacobianSingleContactSchema);
                jac++;
            } else {
                // The previous point's single schema becomes a pair schema.
                hkJacobianPairContactSchema* pair =
                    (hkJacobianPairContactSchema*)(schema - sizeof(hkJacobianSingleContactSchema));
                hkReal invJac = hkJacobianBuilder::getInvJac01Optimized(bodyA, bodyB, jac - 1, in.m_tau, pairCoupling);
                pair->initPairContact(invJac);
                schema = (u8*)(pair + 1);
                jac++;
            }
        }
    }
    out.m_jacobians = (hkJacobianElement*)jac;

    hkReal maxFriction = invNumPoints * (impulseSum * ((1.0f / 256.0f) * frictionSum));
    if (maxFriction > 0.0f) {
        hkReal invNumPoints2 = invNumPoints * invNumPoints;
        hkSimdReal lenSq = normalSum.lengthSquared3();
        if (lenSq * invNumPoints2 > 0.9999f) {
            normalSum = contactPoints->getNormal();
        } else if (lenSq > 0.1f) {
            normalSum.normalize3();
        } else {
            normalSum = contactPoints->getNormal();
            if (normalSum.dot3(normalSum) < 0.9f) {
                maxFriction = 0.0f;
                normalSum.setZero4();
                normalSum(1) = 1.0f;
            }
        }

        hkVector4Storage axisStorage;
        hkVector4Storage perpStorage;
        for (;;) {
            axis = hkTransform::getIdentity().getColumn(atom->m_info.m_index);
            perp.setCross(axis, normalSum);
            bool ok = perp.dot3(perp) > 0.1f;
            if (ok) {
                perp.normalize3();
                break;
            }
            // The axis is (nearly) parallel to the normal: switch to the axis of the smallest normal component.
            hkVector4Storage absNormalStorage;
            absNormal.setAbs4(normalSum);
            if (absNormal(0) < absNormal(1)) {
                atom->m_info.m_index = absNormal(0) < absNormal(2) ? 0 : 2;
            } else {
                atom->m_info.m_index = absNormal(1) < absNormal(2) ? 1 : 2;
            }
            atom->m_info.m_frictionRhs0 = 0.0f;
            atom->m_info.m_frictionRhs1 = 0.0f;
        }
        axis.setCross(normalSum, perp);
        posSum.mul4(invNumPoints);

        hkJacobianBuilder* frictionJac = out.m_jacobians->as1Lin2Ang();
        hkJacobianBuilder::buildLinearBegin(bodyA, bodyB, posSum, axis, frictionJac, in.m_tau);
        hkReal rhs0 = atom->m_info.m_frictionRhs0;
        frictionJac->buildLinearEnd(rhs0, in.m_frictionRhsScale);
        hkJacobianBuilder::copyJacRegToJac1Reg();
        hkJacobianBuilder::buildLinearBegin(bodyA, bodyB, posSum, perp, frictionJac + 1, in.m_tau);
        hkReal rhs1 = atom->m_info.m_frictionRhs1;
        (frictionJac + 1)->buildLinearEnd(rhs1, in.m_frictionRhsScale);
        frictionJac += 2;
        hkJacobian2dFrictionSchema* friction = (hkJacobian2dFrictionSchema*)schema;
        hkReal invJac = hkJacobianBuilder::getInvJac01Optimized(bodyA, bodyB, frictionJac - 2, in.m_tau, 1.0f);
        friction->init2dFriction((u32)&atom->m_info.m_data0C, 8, maxFriction * in.m_frictionScale, invJac);
        schema += sizeof(hkJacobian2dFrictionSchema);

        if (numPoints > 1) {
            for (;;) {
                if (!(atom->m_info.m_flags & 4)) {
                    hkJacobianBuilder::buildAngularBegin(bodyA, bodyB, normalSum, frictionJac, in.m_tau);
                    hkReal invRadius = 1.0f / atom->m_info.m_contactRadius;
                    ((hkJacobian3dFrictionSchema*)friction)->initAngular(atom->m_info.m_contactRadius);
                    schema = (u8*)friction + sizeof(hkJacobian3dFrictionSchema);
                    frictionJac->buildAngularEnd(atom->m_info.m_angularRhs, in.m_frictionRhsScale);
                    frictionJac->mulInvJacDiag(invRadius);
                    // The angular row has the two angular parts only (0x20 bytes).
                    frictionJac = (hkJacobianBuilder*)((u8*)frictionJac + 0x20);
                    break;
                }
                atom->m_info.m_contactRadius = 0.0f;
                {
                    const hkContactPoint* cp = contactPoints;
                    for (int i = numPoints - 1; i >= 0; i--, cp++) {
                        hkVector4Storage armStorage;
                        arm.setSub4(cp->getPosition(), posSum);
                        atom->m_info.m_contactRadius += arm.length3();
                    }
                }
                atom->m_info.m_contactRadius *= invNumPoints;
                if (atom->m_info.m_contactRadius < 1e-6f) {
                    break;
                }
                atom->m_info.m_flags &= ~4;
            }
        }
        out.m_jacobians = (hkJacobianElement*)frictionJac;
    }
    }
    out.m_jacobianSchemas = (hkJacobianSchema*)schema;
    hkJacobianBuilder::exitBuilder();
}
#pragma pop
#undef posSum
#undef normalSum
#undef axis
#undef perp
#undef absNormal
#undef arm

// The contact atom reset clears the three friction terms.
extern "C" void fn_80295148(hkSimpleContactConstraintDataInfo* info) {
    info->m_frictionRhs0 = 0.0f;
    info->m_frictionRhs1 = 0.0f;
    info->m_angularRhs = 0.0f;
}

// Writes the header schema of a constraint (map name hkInitHeader; the modifier builders of hkBuildJacobianFromAtoms
// call it). Same body as hkBuildJacobianFromAtoms' _hkBeginConstraints with the output last. HYPOTHESIS: the
// parameter names.
void hkInitHeader(const hkConstraintQueryIn& in, void* solverResults, int solverResultStride, hkConstraintQueryOut& out) {
    hkJacobianHeaderSchema* h = (hkJacobianHeaderSchema*)(hkJacobianSchema*)out.m_jacobianSchemas;
    int offset = (char*)(hkJacobianElement*)out.m_jacobians - (char*)(hkJacobianElement*)out.m_jacobiansBase;
    u32 accA = in.m_accumulatorAOffset;
    h->m_tag = 0x01010018;
    h->unk04 = offset;
    h->unk08 = accA;
    h->unk0C = in.m_accumulatorBOffset;
    h->unk14 = (u32)solverResults;
    h->unk10 = solverResultStride;
    out.m_jacobianSchemas = (hkJacobianSchema*)(h + 1);
}
