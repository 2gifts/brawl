// Havok translation unit hkChainBuildJacobian.o (main.dol 0x8028FBC8-0x80290594).
// Functions in address order:
//   0x8028FBC8  2508  hkBallSocketChainBuildJacobian
#include <types.h>
#include <havok/hkVector4.h>
#include <havok/hkMatrix3.h>
#include <havok/hkVelocityAccumulator.h>
#include <havok/hkConstraintQueryIn.h>

// One Jacobian row of a chain link (one per constrained axis, three per link). HYPOTHESIS: names.
struct hkChainJacobianRow {
    hkVector4 m_linear;   // 0x00
    hkVector4 m_angularA; // 0x10
    hkVector4 m_angularB; // 0x20
};

// The chain's schema (tag 0x17, 0x07, then its size), followed by the accumulator offsets of the chained bodies.
struct hkBallSocketChainSchema {
    u32 m_tag;                   // 0x00
    int m_numConstraints;        // 0x04
    hkReal m_tau;                // 0x08
    hkReal m_damping;            // 0x0c
    int m_accumulatorOffsets[1]; // 0x10
};

// Per link: the transposed off-diagonal block of the previous link, the inverted (Schur complement) diagonal block
// and that inverse times this link's off-diagonal block (the block tridiagonal LU factors). HYPOTHESIS: names.
struct hkBallSocketChainMatrices {
    hkMatrix3 m_offDiagonalT;       // 0x00
    hkMatrix3 m_inverseDiagonal;    // 0x30
    hkMatrix3 m_scaledOffDiagonal;  // 0x60
};

static inline void hkChain_mul4(hkVector4& v, const hkVector4& a) {
    v.x *= a.x;
    v.y *= a.y;
    v.z *= a.z;
    v.w *= a.w;
}

static inline hkReal hkChain_horizontalAdd3(const hkVector4& v) {
    return v.z + (v.x + v.y);
}

static inline hkReal hkChain_max2(hkReal a, hkReal b) {
    return a > b ? a : b;
}

// HYPOTHESIS: accessors of the two angular parts of a row.
static inline const hkVector4& hkRowAngA(const hkChainJacobianRow& r) { return r.m_angularA; }
static inline const hkVector4& hkRowAngB(const hkChainJacobianRow& r) { return r.m_angularB; }

// HYPOTHESIS: J M^-1 J^T of two rows of the same link: both bodies contribute.
static inline hkReal hkChain_getDiagonalEntry(const hkChainJacobianRow& ra, const hkChainJacobianRow& rb, const hkVelocityAccumulator* accA,
    const hkVelocityAccumulator* accB) {
    hkVector4 lin = ra.m_linear;
    hkChain_mul4(lin, rb.m_linear);
    hkVector4 angA = hkRowAngA(ra);
    hkChain_mul4(angA, hkRowAngA(rb));
    hkVector4 angB = hkRowAngB(ra);
    hkChain_mul4(angB, hkRowAngB(rb));
    hkVector4 invMassA;
    invMassA.setAll(accA->unk30.w);
    hkVector4 invMassB;
    invMassB.setAll(accB->unk30.w);
    hkVector4 linA = lin;
    hkChain_mul4(linA, invMassA);
    hkVector4 linB = lin;
    hkChain_mul4(linB, invMassB);
    hkChain_mul4(angA, accA->unk30);
    hkChain_mul4(angB, accB->unk30);
    angA.add4(angB);
    linA.add4(linB);
    angA.add4(linA);
    return hkChain_horizontalAdd3(angA);
}

// HYPOTHESIS: J M^-1 J^T of a row of one link and a row of the next one, through the body they share.
static inline hkReal hkChain_getCouplingEntry(const hkChainJacobianRow& ra, const hkChainJacobianRow& rb, const hkVelocityAccumulator* acc) {
    hkVector4 lin;
    lin.setMul4(ra.m_linear, rb.m_linear);
    hkVector4 ang;
    ang.setMul4(hkRowAngB(ra), hkRowAngA(rb));
    hkVector4 invMass;
    invMass.setAll(acc->unk30.w);
    hkVector4 linW;
    linW.setMul4(invMass, lin);
    hkChain_mul4(ang, acc->unk30);
    ang.sub4(linW);
    return hkChain_horizontalAdd3(ang);
}

// HYPOTHESIS: the symmetric 3x3 block of link i, cfm added on its diagonal.
static inline void hkChain_calcDiagonal(hkMatrix3& diagonal, int i, const hkChainJacobianRow* rows, const char* accumulators,
                                       const int* offsets, hkReal cfm) {
    for (int a = 0; a < 3; a++) {
        for (int b = a; b < 3; b++) {
            const hkChainJacobianRow& ra = rows[i * 3 + a];
            const hkChainJacobianRow& rb = rows[i * 3 + b];
            const hkVelocityAccumulator* accA = (const hkVelocityAccumulator*)(accumulators + offsets[i]);
            const hkVelocityAccumulator* accB = (const hkVelocityAccumulator*)(accumulators + offsets[i + 1]);
            hkReal v = hkChain_getDiagonalEntry(ra, rb, accA, accB);
            diagonal(a, b) = v;
            diagonal(b, a) = v;
        }
        diagonal.getColumn(a)(a) += cfm;
    }
}

// hkBallSocketChainBuildJacobian (map name): writes the chain schema, then for every link the 3x3 blocks of the
// chain's effective mass matrix (J M^-1 J^T: the diagonal block with cfm added, the block coupling it to the next
// link) and their block LU factors into the Jacobian buffer.
// TODO: clean up: raw float views of the blocks.
static inline void hkBallSocketChainBuildJacobianImpl(int numConstraints, const int* accumulatorOffsets, const char* accumulators,
                            const hkChainJacobianRow* rows, const hkConstraintQueryIn& in, hkConstraintQueryOut& out,
                            hkReal tau, hkReal damping, hkReal cfm) {
    hkBallSocketChainSchema* schema = (hkBallSocketChainSchema*)(hkJacobianSchema*)out.m_jacobianSchemas;
    schema->m_numConstraints = numConstraints;
    schema->m_tau = tau;
    schema->m_damping = damping;
    int numOffsets = numConstraints + 1;
    schema->m_tag = 0x17070000 | (numOffsets * 4 + 0x10);
    {
        int* dst = schema->m_accumulatorOffsets;
        while (numOffsets-- > 0) {
            *dst++ = *accumulatorOffsets++;
        }
    }

    const int matricesSize = numConstraints * sizeof(hkBallSocketChainMatrices);
    hkBallSocketChainMatrices* matrices = (hkBallSocketChainMatrices*)(hkJacobianElement*)out.m_jacobians;
    const int* offsets = schema->m_accumulatorOffsets;
    hkMatrix3 prevOffDiagonal;
    hkMatrix3 prevScaled;
    prevOffDiagonal.setZero();
    prevScaled.setZero();

    for (int i = 0; i < numConstraints; i++) {
        hkMatrix3 diagonal;
        hkChain_calcDiagonal(diagonal, i, rows, accumulators, offsets, cfm);

        hkMatrix3 offDiagonal;
        offDiagonal.setZero();
        if (i < numConstraints - 1) {
            for (int a = 0; a < 3; a++) {
                for (int b = 0; b < 3; b++) {
                    const hkChainJacobianRow& ra = rows[i * 3 + a];
                    const hkChainJacobianRow& rb = rows[(i + 1) * 3 + b];
                    const hkVelocityAccumulator* acc = (const hkVelocityAccumulator*)(accumulators + offsets[i + 1]);
                    offDiagonal(a, b) = hkChain_getCouplingEntry(ra, rb, acc);
                }
            }
        } else {
            offDiagonal.m_col0.setZero4();
            offDiagonal.m_col1.setZero4();
            offDiagonal.m_col2.setZero4();
        }

        {
            // The transpose of the previous link's coupling block (fourth lanes cleared).
            hkReal* d = &matrices[i].m_offDiagonalT.m_col0.x;
            const hkReal* s = &prevOffDiagonal.m_col0.x;
            d[0] = s[0];
            d[5] = s[5];
            d[10] = s[10];
            d[3] = 0.0f;
            d[7] = 0.0f;
            d[11] = 0.0f;
            d[1] = s[4];
            d[4] = s[1];
            d[2] = s[8];
            d[8] = s[2];
            d[6] = s[9];
            d[9] = s[6];
        }
        hkMatrix3 correction;
        hkMatrix3_setMulMat3Mat3(&correction, &matrices[i].m_offDiagonalT, &prevScaled);
        matrices[i].m_inverseDiagonal = diagonal;
        for (int c = 0; c < 3; c++) {
            matrices[i].m_inverseDiagonal.getColumn(c).sub4(correction.getColumn(c));
        }
        for (int d = 0; d < 3; d++) {
            matrices[i].m_inverseDiagonal.getColumn(d)(d) = hkChain_max2(matrices[i].m_inverseDiagonal.getColumn(d)(d), 1.1920929e-07f);
        }
        hkMatrix3_invertSymmetric(&matrices[i].m_inverseDiagonal);
        hkMatrix3_setMulMat3Mat3(&matrices[i].m_scaledOffDiagonal, &matrices[i].m_inverseDiagonal, &offDiagonal);
        prevOffDiagonal = offDiagonal;
        prevScaled = matrices[i].m_scaledOffDiagonal;
    }

    out.m_jacobians = (hkJacobianElement*)((char*)(hkJacobianElement*)out.m_jacobians +
                                           matricesSize + (numConstraints + 1) * 16);
    out.m_jacobianSchemas =
        (hkJacobianSchema*)((char*)(hkJacobianSchema*)out.m_jacobianSchemas + (schema->m_tag & 0xffff));
}

// HYPOTHESIS: the exported function only wraps the inline body (the stack order of the target asks for one more level).
extern "C" void fn_8028FBC8(int numConstraints, const int* accumulatorOffsets, const char* accumulators,
                            const hkChainJacobianRow* rows, const hkConstraintQueryIn& in, hkConstraintQueryOut& out,
                            hkReal tau, hkReal damping, hkReal cfm) {
    hkBallSocketChainBuildJacobianImpl(numConstraints, accumulatorOffsets, accumulators, rows, in, out, tau, damping, cfm);
}
