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

// hkBallSocketChainBuildJacobian (map name): writes the chain schema, then for every link the 3x3 blocks of the
// chain's effective mass matrix (J M^-1 J^T: the diagonal block with cfm added, the block coupling it to the next
// link) and their block LU factors into the Jacobian buffer.
// TODO: clean up: raw float views of the blocks.
extern "C" void fn_8028FBC8(int numConstraints, const int* accumulatorOffsets, const char* accumulators,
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

    hkBallSocketChainMatrices* matrices = (hkBallSocketChainMatrices*)(hkJacobianElement*)out.m_jacobians;
    const int* offsets = schema->m_accumulatorOffsets;
    // TODO: clean up: declared in the target's stack order.
    hkMatrix3 correction;
    hkMatrix3 offDiagonal;
    hkMatrix3 diagonal;
    hkMatrix3 prevScaled;
    hkMatrix3 prevOffDiagonal;
    prevOffDiagonal.setZero();
    prevScaled.setZero();

    for (int i = 0; i < numConstraints; i++) {
        hkVector4* diagCol = &diagonal.m_col0;
        for (int a = 0; a < 3; a++) {
            const hkChainJacobianRow& ra = rows[i * 3 + a];
            for (int b = a; b < 3; b++) {
                const hkVelocityAccumulator* accA = (const hkVelocityAccumulator*)(accumulators + offsets[i]);
                const hkVelocityAccumulator* accB = (const hkVelocityAccumulator*)(accumulators + offsets[i + 1]);
                const hkChainJacobianRow& rb = rows[i * 3 + b];
                hkVector4 lin;
                lin.setMul4(ra.m_linear, rb.m_linear);
                hkVector4 angA;
                angA.setMul4(ra.m_angularA, rb.m_angularA);
                hkVector4 angB;
                angB.setMul4(ra.m_angularB, rb.m_angularB);
                hkVector4 invMassA;
                invMassA.setAll(accA->unk30.w);
                hkVector4 invMassB;
                invMassB.setAll(accB->unk30.w);
                hkVector4 linA;
                linA.setMul4(invMassA, lin);
                hkVector4 linB;
                linB.setMul4(invMassB, lin);
                linA.add4(linB);
                hkChain_mul4(angA, accA->unk30);
                hkChain_mul4(angB, accB->unk30);
                angA.add4(angB);
                angA.add4(linA);
                hkReal v = hkChain_horizontalAdd3(angA);
                ((hkReal*)&diagCol[b])[a] = v;
                ((hkReal*)&diagCol[a])[b] = v;
            }
            ((hkReal*)&diagCol[a])[a] += cfm;
        }

        if (i < numConstraints - 1) {
            offDiagonal.setZero();
            hkVector4* offCol = &offDiagonal.m_col0;
            for (int a = 0; a < 3; a++) {
                const hkChainJacobianRow& ra = rows[i * 3 + a];
                for (int b = 0; b < 3; b++) {
                    const hkVelocityAccumulator* acc = (const hkVelocityAccumulator*)(accumulators + offsets[i + 1]);
                    const hkChainJacobianRow& rb = rows[i * 3 + b + 3];
                    hkVector4 lin;
                    lin.setMul4(ra.m_linear, rb.m_linear);
                    hkVector4 ang;
                    ang.setMul4(ra.m_angularB, rb.m_angularA);
                    hkVector4 invMass;
                    invMass.setAll(acc->unk30.w);
                    hkVector4 linW;
                    linW.setMul4(invMass, lin);
                    hkChain_mul4(ang, acc->unk30);
                    ang.sub4(linW);
                    ((hkReal*)&offCol[b])[a] = hkChain_horizontalAdd3(ang);
                }
            }
        } else {
            offDiagonal.m_col0.setZero4();
            offDiagonal.m_col1.setZero4();
            offDiagonal.m_col2.setZero4();
        }

        hkBallSocketChainMatrices& m = matrices[i];
        {
            // The transpose of the previous link's coupling block (fourth lanes cleared).
            hkReal* d = &m.m_offDiagonalT.m_col0.x;
            const hkReal* s = &prevOffDiagonal.m_col0.x;
            hkReal zero = 0.0f;
            d[0] = s[0];
            d[5] = s[5];
            d[10] = s[10];
            d[3] = zero;
            d[7] = zero;
            d[11] = zero;
            d[1] = s[4];
            d[4] = s[1];
            d[2] = s[8];
            d[8] = s[2];
            d[6] = s[9];
            d[9] = s[6];
        }
        hkMatrix3_setMulMat3Mat3(&correction, &m.m_offDiagonalT, &prevScaled);
        m.m_inverseDiagonal = diagonal;
        m.m_inverseDiagonal.m_col0.sub4(correction.m_col0);
        m.m_inverseDiagonal.m_col1.sub4(correction.m_col1);
        m.m_inverseDiagonal.m_col2.sub4(correction.m_col2);
        m.m_inverseDiagonal.m_col0.x = hkChain_max2(m.m_inverseDiagonal.m_col0.x, 1.1920929e-07f);
        m.m_inverseDiagonal.m_col1.y = hkChain_max2(m.m_inverseDiagonal.m_col1.y, 1.1920929e-07f);
        m.m_inverseDiagonal.m_col2.z = hkChain_max2(m.m_inverseDiagonal.m_col2.z, 1.1920929e-07f);
        hkMatrix3_invertSymmetric(&m.m_inverseDiagonal);
        hkMatrix3_setMulMat3Mat3(&m.m_scaledOffDiagonal, &m.m_inverseDiagonal, &offDiagonal);
        prevOffDiagonal = offDiagonal;
        prevScaled = m.m_scaledOffDiagonal;
    }

    out.m_jacobians = (hkJacobianElement*)((char*)(hkJacobianElement*)out.m_jacobians +
                                           numConstraints * sizeof(hkBallSocketChainMatrices) + (numConstraints + 1) * 16);
    out.m_jacobianSchemas =
        (hkJacobianSchema*)((char*)(hkJacobianSchema*)out.m_jacobianSchemas + (schema->m_tag & 0xffff));
}
