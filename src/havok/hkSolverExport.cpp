#include <types.h>
// Havok translation unit hkSolverExport.o (main.dol 0x8029F334-0x802A0B88).
// Not yet decompiled. Functions in address order:
//   0x8029F334  2564  hkExportImpulsesAndRhs
//   0x8029FD38   848  integrateRhsPair
//   0x802A0088   404  integrateRhs
//   0x802A021C   188  integrateAngularRhs
//   0x802A02D8   532  integrateRhs2Lin2Ang
//   0x802A04EC  1692  hkSolveGetToiViolatingConstraintVelocity

// The helpers are defined after hkExportImpulsesAndRhs (address order).
namespace jj_8029FD38 {
struct B;
struct J;
extern "C" void fn_8029FD38(const B* a, const B* b, const J* j, float* out, float fa, float fb);
}
namespace jj_802A0088 {
struct B;
struct J;
extern "C" float fn_802A0088(const B* a, const B* b, const J* j, float fa, float fb);
}
namespace jj_802A021C {
struct B;
struct J;
extern "C" float fn_802A021C(const B* a, const B* b, const J* j, float fa, float fb);
}
namespace jj_802A02D8 {
struct B;
struct C;
extern "C" float fn_802A02D8(const B* a, const B* b, const C* c, float fa, float fb);
}
// Map name hkSolverExport__hkExportImpulsesAndRhs: walks the Jacobian schemas after the solver ran and writes, for
// every row, the accumulated impulse (from the solver temps) and the right hand side of the final velocities into
// the solver results of its constraint. Header schemas (type 1) select the bodies, the Jacobians and the results.
// HYPOTHESIS: the schema type meanings and the names; the layouts come from the loads.
// TODO: clean up (draft).
namespace jj_8029F334 {
struct hkSolverInfo;
struct SolverInfo {
    char pad0[0x50];
    float m_dampDivTau;         // 0x50
    float m_unk54;              // 0x54
    float m_dampDivFrictionTau; // 0x58
    char pad5C[0x124 - 0x5C];
    float m_unk124;             // 0x124
    float m_unk128;             // 0x128
    int m_unk12C;               // 0x12C
};
struct V { float x, y, z, w; } __attribute__((aligned(16)));
struct Acc {
    char pad[0x10];
    V unk10; // 0x10
    char pad20[0x20];
    V unk40; // 0x40
};
// One-linear, two-angular row (0x30 bytes).
struct Jac1Lin2Ang { V linear, angularA, angularB; };
struct Jac2Ang { V angularA, angularB; };
struct ChainTriple { float m[3]; };
struct StiffChainMatrices { V m[9]; };
struct PoweredChainMatrices { V m[60]; };
struct PoweredChainVelocity { V m[2]; };
struct Result {
    float m_impulse;
    float m_rhs;
};

// Same typedef as in hkVector4.h: a value of this type turns copy propagation off in the function.
typedef float hkSimdReal __attribute__((aligned(4)));
#define schemaType(s) (((SchemaHeader*)(s))->m_type)
#define schemaResults(s) (((SchemaHeader*)(s))->m_solverResults)
#define schemaSize(s) (((SchemaHeader*)(s))->m_size)

#define EXP_A ((const jj_8029FD38::B*)accA)
#define EXP_B ((const jj_8029FD38::B*)accB)

// First word of every schema.
struct SchemaHeader {
    int m_type : 8;
    int m_solverResults : 8; // HYPOTHESIS: 9, 12 and 13 stand for one, two and three solver temps
    unsigned m_size : 16;
};
extern "C" void fn_8029F334(const SolverInfo& info, char* schema, char* accumulators, char* jacobians,
                            const float* temps) {
    hkSimdReal dt;
    hkSimdReal iterD;
    hkSimdReal frictionTauD;
    hkSimdReal tauD;
    float motorFactor;
    V rhs9;
    V rhs8;
    V rhs4;
    dt = info.m_unk124;
    tauD = dt * info.m_dampDivTau;
    frictionTauD = dt * info.m_dampDivFrictionTau;
    iterD = dt * (float)info.m_unk12C;
    motorFactor = 1.5f;
    char* results;
    char* jac;
    char* accB;
    char* accA;
    int stride;
    goto header;
    for (;;) {
        int type = schemaType(schema);
        switch (type) {
        case 1:
        header:
            jac = jacobians + *(int*)(schema + 4);
            results = *(char**)(schema + 0x14);
            stride = *(int*)(schema + 0x10);
            accA = accumulators + *(int*)(schema + 8);
            accB = accumulators + *(int*)(schema + 0xC);
            schema += 0x18;
            if (results == 0) {
                // no results wanted: skip the rows of this constraint
                while (schemaType(schema) > 1 && schemaType(schema) < 0x14) {
                    if (schemaResults(schema) >= 9) {
                        temps++;
                        if (schemaResults(schema) >= 12) {
                            temps++;
                            if (schemaResults(schema) == 13) {
                                temps++;
                            }
                        }
                    }
                    schema += schemaSize(schema);
                }
            }
            break;
        case 19: {
            int n = *(u8*)(schema + 4);
            schema += schemaSize(schema);
            results += stride * n;
            break;
        }
        case 4: {
            jj_8029FD38::fn_8029FD38(EXP_A, EXP_B, (const jj_8029FD38::J*)jac, &rhs4.x, tauD, iterD);
            jac += 0x60;
            schema += 8;
            Result* r = (Result*)results;
            r->m_impulse = temps[0];
            r->m_rhs = rhs4.x;
            r = (Result*)((char*)r + stride);
            r->m_impulse = temps[1];
            r->m_rhs = rhs4.y;
            results = (char*)r + stride;
            temps += 2;
            break;
        }
        case 3:
        case 12:
        case 14:
        case 15:
            do {
                float rhs = jj_802A0088::fn_802A0088((const jj_802A0088::B*)accA, (const jj_802A0088::B*)accB,
                                                     (const jj_802A0088::J*)jac, tauD, iterD);
                ((Result*)results)->m_impulse = *temps++;
                jac += 0x30;
                ((Result*)results)->m_rhs = rhs;
                results += stride;
                schema += schemaSize(schema);
            } while (type == schemaType(schema));
            break;
        case 17: {
            Acc* a = (Acc*)accA;
            const V* v = (const V*)jac;
            a->unk10.x += v->x;
            a->unk10.y += v->y;
            a->unk10.z += v->z;
            a->unk10.w += v->w;
            a->unk40.x += v->x;
            a->unk40.y += v->y;
            a->unk40.z += v->z;
            a->unk40.w += v->w;
            jac += 0x10;
            schema += schemaSize(schema);
            break;
        }
        case 6:
        case 7: {
            float rhs = jj_802A0088::fn_802A0088((const jj_802A0088::B*)accA, (const jj_802A0088::B*)accB,
                                                 (const jj_802A0088::J*)jac, tauD, iterD);
            rhs = *(float*)(schema + 4) * rhs;
            jac += 0x30;
            ((Result*)results)->m_impulse = *temps++;
            ((Result*)results)->m_rhs = rhs;
            results += stride;
            schema += schemaSize(schema);
            break;
        }
        case 11:
        case 13:
            do {
                float rhs = jj_802A021C::fn_802A021C((const jj_802A021C::B*)accA, (const jj_802A021C::B*)accB,
                                                     (const jj_802A021C::J*)jac, dt, iterD);
                ((Result*)results)->m_impulse = *temps++;
                jac += 0x20;
                ((Result*)results)->m_rhs = rhs;
                results += stride;
                schema += schemaSize(schema);
            } while (type == schemaType(schema));
            break;
        case 5:
        case 10:
            do {
                float rhs = jj_802A021C::fn_802A021C((const jj_802A021C::B*)accA, (const jj_802A021C::B*)accB,
                                                     (const jj_802A021C::J*)jac, dt, iterD);
                rhs = *(float*)(schema + 4) * rhs;
                jac += 0x20;
                ((Result*)results)->m_impulse = *temps++;
                ((Result*)results)->m_rhs = rhs;
                results += stride;
                schema += schemaSize(schema);
            } while (type == schemaType(schema));
            break;
        case 18: {
            float rhs = jj_802A02D8::fn_802A02D8((const jj_802A02D8::B*)accA, (const jj_802A02D8::B*)accB,
                                                 (const jj_802A02D8::C*)jac, tauD, iterD);
            ((Result*)results)->m_impulse = *temps++;
            jac += 0x40;
            ((Result*)results)->m_rhs = rhs;
            results += stride;
            schema += schemaSize(schema);
            break;
        }
        case 8: {
            // friction pair: the results go to the friction slots of the schema
            Result* r = *(Result**)(schema + 4);
            jj_8029FD38::fn_8029FD38(EXP_A, EXP_B, (const jj_8029FD38::J*)jac, &rhs8.x, frictionTauD, iterD);
            float s = *(float*)(schema + 0x10);
            jac += 0x60;
            rhs8.x *= s;
            rhs8.y *= s;
            rhs8.z *= s;
            rhs8.w *= s;
            r->m_impulse = temps[0];
            r->m_rhs = rhs8.x;
            int st = *(int*)(schema + 0x14);
            schema += 0x18;
            r = (Result*)((char*)r + st);
            r->m_impulse = temps[1];
            r->m_rhs = rhs8.y;
            temps += 2;
            break;
        }
        case 9: {
            // friction pair and the angular friction row
            Result* r = *(Result**)(schema + 4);
            jj_8029FD38::fn_8029FD38(EXP_A, EXP_B, (const jj_8029FD38::J*)jac, &rhs9.x, frictionTauD, iterD);
            float s = *(float*)(schema + 0x10);
            rhs9.x *= s;
            rhs9.y *= s;
            rhs9.z *= s;
            rhs9.w *= s;
            float rhs2 = jj_802A021C::fn_802A021C((const jj_802A021C::B*)accA, (const jj_802A021C::B*)accB,
                                                  (const jj_802A021C::J*)(jac + 0x60), frictionTauD, iterD);
            jac += 0x80;
            rhs2 = *(float*)(schema + 0x10) * rhs2;
            r->m_impulse = temps[0];
            r->m_rhs = rhs9.x;
            r = (Result*)((char*)r + *(int*)(schema + 0x14));
            r->m_impulse = temps[1];
            r->m_rhs = rhs9.y;
            r = (Result*)((char*)r + *(int*)(schema + 0x14));
            schema += 0x1C;
            r->m_impulse = temps[2];
            r->m_rhs = rhs2;
            temps += 3;
            break;
        }
        case 22: {
            // ball socket chain: one linear row per link
            char* j = jac;
            if (results) {
                const int* idx = (int*)(schema + 0x10);
                for (int i = 0; i < *(int*)(schema + 4); i++) {
                    float rhs = jj_802A0088::fn_802A0088((const jj_802A0088::B*)(accumulators + idx[i]),
                                                         (const jj_802A0088::B*)(accumulators + idx[i + 1]),
                                                         (const jj_802A0088::J*)j, dt, iterD);
                    j += 0x30;
                    ((Result*)results)->m_impulse = *temps++;
                    ((Result*)results)->m_rhs = rhs;
                    results += stride;
                }
            } else {
                temps += *(int*)(schema + 4);
            }
            int n = *(int*)(schema + 4);
            char* end = (char*)((Jac1Lin2Ang*)jac + n);
            end = (char*)((ChainTriple*)end + n);
            end = (char*)((float*)end + (n + 1));
            jac = (char*)(((u32)end + 0xF) & ~0xF);
            schema += schemaSize(schema);
            break;
        }
        case 23: {
            // stiff spring chain: three linear rows per link
            char* j = jac;
            if (results) {
                const int* idx = (int*)(schema + 0x10);
                for (int i = 0; i < *(int*)(schema + 4) * 3; i++) {
                    float rhs = jj_802A0088::fn_802A0088((const jj_802A0088::B*)(accumulators + idx[i]),
                                                         (const jj_802A0088::B*)(accumulators + idx[i + 1]),
                                                         (const jj_802A0088::J*)j, dt, iterD);
                    j += 0x30;
                    ((Result*)results)->m_impulse = *temps++;
                    ((Result*)results)->m_rhs = rhs;
                    results += stride;
                }
            } else {
                temps += *(int*)(schema + 4) * 3;
            }
            int n = *(int*)(schema + 4);
            Jac1Lin2Ang* rows = (Jac1Lin2Ang*)jac + n * 3;
            StiffChainMatrices* matrices = (StiffChainMatrices*)rows + n;
            jac = (char*)((V*)matrices + (n + 1));
            schema += schemaSize(schema);
            break;
        }
        case 24: {
            // powered chain: three linear and three angular rows per link, the angular ones clipped by the motors
            const int* idx = (const int*)(schema + 0x18);
            for (int i = 0; i < *(int*)(schema + 8); i++) {
                const u8* motors = (const u8*)(idx + *(int*)(schema + 8) + 1);
                (*(u8**)(schema + 4))[i] = motors[i * 0x4C];
            }
            int n = *(int*)(schema + 8);
            char* lin = jac;
            char* ang = (char*)((Jac1Lin2Ang*)jac + n * 3);
            if (results) {
                int step = stride * 6;
                const int* idx = (const int*)(schema + 0x18);
                for (int i = 0; i < *(int*)(schema + 8); i++) {
                    char* a = accumulators + idx[i];
                    char* b = accumulators + idx[i + 1];
                    for (int k = 0; k < 3; k++) {
                        float rhs = jj_802A0088::fn_802A0088((const jj_802A0088::B*)a, (const jj_802A0088::B*)b,
                                                             (const jj_802A0088::J*)(lin + k * 0x30), dt, iterD);
                        ((Result*)results)[k].m_impulse = temps[k];
                        ((Result*)results)[k].m_rhs = rhs;
                        rhs = jj_802A021C::fn_802A021C((const jj_802A021C::B*)a, (const jj_802A021C::B*)b,
                                                       (const jj_802A021C::J*)(ang + k * 0x20), dt, iterD);
                        ((Result*)results)[k + 3].m_impulse = temps[k + 3];
                        ((Result*)results)[k + 3].m_rhs = rhs;
                        const u8* motors = (const u8*)(idx + *(int*)(schema + 8) + 1);
                        const u8* m = motors + i * 0x4C;
                        if (((motors[i * 0x4C] >> (k * 2)) & 3) == 3) {
                            const float* mk = (const float*)(m + k * 0x18);
                            float lim = motorFactor *
                                        (mk[3] / ((const float*)(ang + k * 0x20))[3] * info.m_unk124 / mk[5]);
                            rhs = rhs > lim ? rhs : lim;
                            ((Result*)results)[k + 3].m_rhs = rhs;
                        }
                        if (((m[0] >> (k * 2)) & 3) == 1) {
                            const float* mk = (const float*)(m + k * 0x18);
                            float lim = motorFactor *
                                        (mk[2] / ((const float*)(ang + k * 0x20))[3] * info.m_unk124 / mk[5]);
                            rhs = rhs < lim ? rhs : lim;
                            ((Result*)results)[k + 3].m_rhs = rhs;
                        }
                    }
                    temps += 6;
                    lin += 0x90;
                    ang += 0x60;
                    results += step;
                }
            } else {
                temps += n * 6;
            }
            {
                int numLinks = *(int*)(schema + 8);
                schema += schemaSize(schema);
                Jac1Lin2Ang* linear = (Jac1Lin2Ang*)jac + numLinks * 3;
                Jac2Ang* angular = (Jac2Ang*)linear + numLinks * 3;
                PoweredChainMatrices* matrices = (PoweredChainMatrices*)angular + numLinks;
                PoweredChainVelocity* velocities = (PoweredChainVelocity*)matrices + (numLinks + 1);
                jac = (char*)(velocities + numLinks);
            }
            break;
        }
        case 16:
            jac += 0x20;
            schema += schemaSize(schema);
            break;
        case 2:
            schema += schemaSize(schema);
            break;
        case 0:
            return;
        case 21:
            schema += *(int*)(schema + 4);
            break;
        }
    }
}
#undef schemaResults
#undef schemaType
#undef schemaSize
#undef EXP_A
#undef EXP_B
}

// TODO: clean up (auto_inline off keeps hkExportImpulsesAndRhs calling the helpers).
#pragma push
#pragma auto_inline off
// TODO: clean up, give variables real names
// TODO: clean up, give variables real names (shape of integrateRhs2Lin2Ang below)
// TODO: clean up, give variables real names (shape of integrateRhs2Lin2Ang below)
namespace jj_8029FD38 {
#pragma fp_contract on

struct V { float x, y, z, w; } __attribute__((aligned(16)));
struct B { char pad[0x40]; V linear, angular; };
struct J { V linear, angularA, angularB; };
struct L { V angularA, linear, angularB; };

// Map name hkSolverExport__integrateRhsPair: integrateRhs for two consecutive 1Lin2Ang rows.
static inline float integrateRow(L& l, const B* a, const B* b, const J* j, float fa, float fb) {
    l.angularA.y = a->angular.y * j->angularA.y;
    l.angularA.x = a->angular.x * j->angularA.x;
    l.angularA.z = a->angular.z * j->angularA.z;
    l.linear.x = a->linear.x - b->linear.x;
    l.angularA.w = a->angular.w * j->angularA.w;
    l.linear.y = a->linear.y - b->linear.y;
    l.linear.z = a->linear.z - b->linear.z;
    l.linear.w = a->linear.w - b->linear.w;
    l.angularB.y = b->angular.y * j->angularB.y;
    l.angularB.x = b->angular.x * j->angularB.x;
    l.angularB.z = b->angular.z * j->angularB.z;
    l.angularB.w = b->angular.w * j->angularB.w;
    l.linear.x *= j->linear.x;
    l.linear.y *= j->linear.y;
    l.linear.z *= j->linear.z;
    l.linear.w *= j->linear.w;
    l.angularA.x += l.angularB.x;
    l.angularA.y += l.angularB.y;
    l.angularA.z += l.angularB.z;
    l.angularA.w += l.angularB.w;
    l.angularA.x += l.linear.x;
    l.angularA.y += l.linear.y;
    l.angularA.z += l.linear.z;
    l.angularA.w += l.linear.w;
    float d = l.angularA.z + (l.angularA.x + l.angularA.y);
    float f = d * fb;
    float s = fa * j->linear.w;
    return s - f;
}

extern "C" void fn_8029FD38(const B* a, const B* b, const J* j, float* out, float fa, float fb) {
    L l1;
    L l0;
    out[0] = integrateRow(l0, a, b, &j[0], fa, fb);
    out[1] = integrateRow(l1, a, b, &j[1], fa, fb);
}
}

namespace jj_802A0088 {
#pragma fp_contract on

struct V { float x, y, z, w; } __attribute__((aligned(16)));
struct B { char pad[0x40]; V linear, angular; };
struct J { V linear, angularA, angularB; };
struct L { V angularB, linear, angularA; };

extern "C" float fn_802A0088(const B* a, const B* b, const J* j, float fa, float fb) {
    L l;
    l.angularB.x = b->angular.x * j->angularB.x;
    l.angularB.y = b->angular.y * j->angularB.y;
    l.angularB.z = b->angular.z * j->angularB.z;
    l.angularB.w = b->angular.w * j->angularB.w;
    l.linear.x = a->linear.x - b->linear.x;
    l.linear.y = a->linear.y - b->linear.y;
    l.linear.z = a->linear.z - b->linear.z;
    l.linear.w = a->linear.w - b->linear.w;
    l.angularA.x = a->angular.x * j->angularA.x;
    l.angularA.y = a->angular.y * j->angularA.y;
    l.angularA.z = a->angular.z * j->angularA.z;
    l.linear.x *= j->linear.x;
    l.linear.y *= j->linear.y;
    l.angularA.w = a->angular.w * j->angularA.w;
    l.linear.z *= j->linear.z;
    l.angularA.x += l.angularB.x;
    l.angularA.y += l.angularB.y;
    l.linear.w *= j->linear.w;
    l.angularA.z += l.angularB.z;
    l.angularA.w += l.angularB.w;
    l.angularA.x += l.linear.x;
    l.angularA.y += l.linear.y;
    l.angularA.z += l.linear.z;
    l.angularA.w += l.linear.w;
    float d = l.angularA.z + (l.angularA.x + l.angularA.y);
    float f = d * fb;
    float s = fa * j->linear.w;
    return s - f;
}
}

namespace jj_802A021C {
#pragma fp_contract on

struct V { float x, y, z, w; } __attribute__((aligned(16)));
struct B { char pad[0x50]; V angular; };
struct J { V angularA, angularB; };

extern "C" float fn_802A021C(const B* a, const B* b, const J* j, float fa, float fb) {
    V sum;
    V tb;
    sum.x = a->angular.x * j->angularA.x;
    sum.z = a->angular.z * j->angularA.z;
    sum.y = a->angular.y * j->angularA.y;
    sum.w = a->angular.w * j->angularA.w;
    tb.x = b->angular.x * j->angularB.x;
    tb.y = b->angular.y * j->angularB.y;
    tb.z = j->angularB.z * b->angular.z;
    tb.w = j->angularB.w * b->angular.w;
    sum.x += tb.x;
    sum.y += tb.y;
    sum.z += tb.z;
    sum.w += tb.w;
    float d = sum.z + (sum.x + sum.y);
    float f = d * fb;
    return fa * j->angularB.w - f;
}
}

namespace jj_802A02D8 {
#pragma fp_contract on

struct V { float x, y, z, w; } __attribute__((aligned(16)));
struct B { char pad[0x40]; V linear, angular; };
struct C { V linearA, linearB, angularA, angularB; };
struct L { V linearB, linearA, angularB, angularA; };

extern "C" float fn_802A02D8(const B* a, const B* b, const C* c, float fa, float fb) {
    L l;
    l.angularA.x = a->angular.x * c->angularA.x;
    l.angularA.y = a->angular.y * c->angularA.y;
    l.angularA.z = a->angular.z * c->angularA.z;
    l.angularA.w = a->angular.w * c->angularA.w;
    l.angularB.x = b->angular.x * c->angularB.x;
    l.angularB.y = b->angular.y * c->angularB.y;
    l.angularB.z = b->angular.z * c->angularB.z;
    l.angularB.w = b->angular.w * c->angularB.w;
    l.linearA.x = a->linear.x * c->linearA.x;
    l.linearA.y = a->linear.y * c->linearA.y;
    l.linearA.z = a->linear.z * c->linearA.z;
    l.linearA.w = a->linear.w * c->linearA.w;
    l.linearB.x = b->linear.x * c->linearB.x;
    l.linearB.y = b->linear.y * c->linearB.y;
    l.linearB.z = b->linear.z * c->linearB.z;
    l.linearB.w = b->linear.w * c->linearB.w;
    l.angularA.x += l.angularB.x;
    l.angularA.y += l.angularB.y;
    l.angularA.z += l.angularB.z;
    l.angularA.w += l.angularB.w;
    l.linearA.x -= l.linearB.x;
    l.linearA.y -= l.linearB.y;
    l.linearA.z -= l.linearB.z;
    l.linearA.w -= l.linearB.w;
    l.angularA.x += l.linearA.x;
    l.angularA.y += l.linearA.y;
    l.angularA.z += l.linearA.z;
    l.angularA.w += l.linearA.w;
    float d = l.angularA.z + (l.angularA.x + l.angularA.y);
    float f = d * fb;
    float s = fa * c->linearA.w;
    return s - f;
}
}
#pragma pop

// Map name hkSolverExport__hkSolveGetToiViolatingConstraintVelocity: walks the schemas of one constraint (from its
// header) and writes the relative velocity of every contact row (clipped to approaching, non-positive values for
// the plain contact rows) to out, at most maxResults of them. Returns how many were written.
// HYPOTHESIS: the parameter meanings and the names; the accumulator layout comes from the loads.
// TODO: clean up (draft).
namespace jj_802A04EC {
struct V { float x, y, z, w; } __attribute__((aligned(16)));
struct B { char pad[0x10]; V linear, angular; };
struct J { V linear, angularA, angularB; };
struct L { V angularA, linear, angularB; };

#define schemaWord(s) (*(int*)(s))
#define schemaType(s) (schemaWord(s) >> 24)
#define schemaSize(s) (schemaWord(s) & 0xFFFF)

static inline char* nextSchema(char* s) { return s + schemaSize(s); }
static inline float rowVelocity(L& l, const B* a, const B* b, const J* j) {
    l.angularA.x = a->angular.x * j->angularA.x;
    l.angularA.y = a->angular.y * j->angularA.y;
    l.angularA.z = a->angular.z * j->angularA.z;
    l.angularA.w = a->angular.w * j->angularA.w;
    l.linear.x = a->linear.x - b->linear.x;
    l.linear.y = a->linear.y - b->linear.y;
    l.linear.z = a->linear.z - b->linear.z;
    l.linear.w = a->linear.w - b->linear.w;
    l.angularB.x = b->angular.x * j->angularB.x;
    l.angularB.y = b->angular.y * j->angularB.y;
    l.angularB.z = b->angular.z * j->angularB.z;
    l.angularB.w = b->angular.w * j->angularB.w;
    l.linear.x *= j->linear.x;
    l.linear.y *= j->linear.y;
    l.linear.z *= j->linear.z;
    l.linear.w *= j->linear.w;
    l.angularA.x += l.angularB.x;
    l.angularA.y += l.angularB.y;
    l.angularA.z += l.angularB.z;
    l.angularA.w += l.angularB.w;
    l.angularA.x += l.linear.x;
    l.angularA.y += l.linear.y;
    l.angularA.z += l.linear.z;
    l.angularA.w += l.linear.w;
    return l.angularA.z + (l.angularA.x + l.angularA.y);
}

extern "C" int fn_802A04EC(const void* info, char* header, char* accumulators, char* jacobians, int maxResults,
                           float* out) {
    char* schema = header + 0x18;
    char* jac;
    const B* accA = (const B*)(accumulators + *(int*)(header + 8));
    const B* accB = (const B*)(accumulators + *(int*)(header + 0xC));
    int count = 0;
    jac = jacobians + *(int*)(header + 4);
    for (;;) {
        int type = schemaType(schema);
        switch (type) {
        case 5:
        case 10:
        case 11:
            for (;;) {
                jac += 0x20;
                char* next = nextSchema(schema);
                int t = schemaType(next);
                schema = next;
                if (type != t) {
                    break;
                }
            }
            break;
        case 6:
        case 7:
        case 12:
            for (;;) {
                jac += 0x30;
                char* next = nextSchema(schema);
                int t = schemaType(next);
                schema = next;
                if (type != t) {
                    break;
                }
            }
            break;
        case 2:
            schema = nextSchema(schema);
            break;
        case 16:
            jac += 0x20;
            schema = nextSchema(schema);
            break;
        case 17:
            jac += 0x10;
            schema = nextSchema(schema);
            break;
        case 21:
            schema += *(int*)(schema + 4);
            break;
        case 0:
        case 1:
            return count;
        case 9:
            return count;
        case 8:
            return count;
        case 3: {
            if (count + 1 > maxResults) {
                return count;
            }
            count++;
            L l;
            float v = rowVelocity(l, accA, accB, (const J*)jac);
            out[0] = (0.0f < v) ? 0.0f : v;
            out++;
            jac += 0x30;
            schema = nextSchema(schema);
            break;
        }
        case 4: {
            if (count + 2 > maxResults) {
                return count;
            }
            count += 2;
            L l0;
            float v0 = rowVelocity(l0, accA, accB, (const J*)jac);
            out[0] = (0.0f < v0) ? 0.0f : v0;
            L l1;
            float v1 = rowVelocity(l1, accA, accB, (const J*)jac + 1);
            out[1] = (0.0f < v1) ? 0.0f : v1;
            out += 2;
            jac += 0x60;
            schema = nextSchema(schema);
            break;
        }
        case 13:
            jac += 0x20;
            schema = nextSchema(schema);
            break;
        case 14:
        case 15: {
            if (count + 1 > maxResults) {
                return count;
            }
            count++;
            L l;
            out[0] = rowVelocity(l, accA, accB, (const J*)jac);
            out++;
            jac += 0x30;
            schema = nextSchema(schema);
            break;
        }
        case 19:
            schema = nextSchema(schema);
            break;
        }
    }
}
#undef schemaWord
#undef schemaType
#undef schemaSize
}
