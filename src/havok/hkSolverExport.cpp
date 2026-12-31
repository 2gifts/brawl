#include <havok/hkSolverInfo.h>
#include <havok/hkVelocityAccumulator.h>
#include <havok/hkVector4.h>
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
struct V { float x, y, z, w; } __attribute__((aligned(16)));
struct Acc {
    char pad[0x10];
    hkVector4 unk10; // 0x10
    char pad20[0x20];
    hkVector4 unk40; // 0x40
};
// HYPOTHESIS: the schema tag as bit fields (type, sub type, size); the target reads the sub type as one.
struct Tag {
    int m_type : 8;
    int m_subType : 8;
    unsigned int m_size : 16;
};
// One-linear, two-angular row (0x30 bytes).
struct Jac1Lin2Ang { V linear, angularA, angularB; };
// HYPOTHESIS: the motor limit names. Same 0x4C layout as the input of fn_80292B24.
struct MotorEntry {
    hkReal m_unk00;
    hkReal m_minImpulse;
    hkReal m_maxImpulse;
    hkReal m_unk0C;
    hkReal m_unk10;
    hkReal m_unk14;
};
struct MotorInput {
    u8 m_flags;
    u8 m_pad[3];
    MotorEntry m_entries[3];
};
struct Result {
    float m_impulse;
    float m_rhs;
};

#define schemaWord(s) (*(int*)(s))
#define schemaType(s) (schemaWord(s) >> 24)
#define schemaSize(s) (schemaWord(s) & 0xFFFF)

#define EXP_A ((const jj_8029FD38::B*)accA)
#define EXP_B ((const jj_8029FD38::B*)accB)

// HYPOTHESIS: small inline steps over the schema data (Havok's hkAddByteOffset; the offsets and motors follow the schema).
static inline char* addByteOffset(void* base, int offset) { return (char*)base + offset; }
static inline char* getOffsetsBase(char* schema) { return schema + 0x18; }
static inline char* getMotorsBase(char* schema) {
    return getOffsetsBase(schema) + *(int*)(schema + 8) * 4 + 4;
}
static inline int getOffset(const int* offsets, int i) { return *(const int*)((const char*)offsets + i * sizeof(int)); }

extern "C" void fn_8029F334(const hkSolverInfo& info, void* schemas, hkVelocityAccumulator* accumulators,
                            void* jacobians, const float* temps) {
    float dt;
    float iterD;
    float frictionTauD;
    float tauD;
    float motorFactor;
    hkVector4 rhs9;
    hkVector4 rhs8;
    hkVector4 rhs4;
    dt = info.m_unk124;
    tauD = dt * info.m_dampDivTau;
    frictionTauD = dt * info.m_dampDivFrictionTau;
    iterD = dt * (float)info.m_unk12C;
    motorFactor = 1.5f;
    char* lin;
    char* ang;
    char* a;
    char* b;
    int k;
    char* results;
    char* jac;
    char* schema = (char*)schemas;
    int stride;
    char* accA;
    char* accB;
    goto header;
    for (;;) {
        int type = schemaType(schema);
        switch (type) {
        case 1:
        header:
            jac = (char*)jacobians + *(int*)(schema + 4);
            results = *(char**)(schema + 0x14);
            stride = *(int*)(schema + 0x10);
            accA = (char*)accumulators + *(int*)(schema + 8);
            accB = (char*)accumulators + *(int*)(schema + 0xC);
            schema += 0x18;
            if (results == 0) {
                // no results wanted: skip the rows of this constraint
                while (schemaType(schema) > 1 && schemaType(schema) < 0x14) {
                    if (((const Tag*)schema)->m_subType >= 9) {
                        temps++;
                        if (((const Tag*)schema)->m_subType >= 12) {
                            temps++;
                            if (((const Tag*)schema)->m_subType == 13) {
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
                // BYTES: hkSimdReal (not float) keeps the compiler from merging the repeated loads and products here.
                hkSimdReal rhs = jj_802A0088::fn_802A0088((const jj_802A0088::B*)accA, (const jj_802A0088::B*)accB,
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
            const hkVector4& v = *(const hkVector4*)jac;
            a->unk10.add4(v);
            a->unk40.add4(v);
            jac += 0x10;
            schema += schemaSize(schema);
            break;
        }
        case 6:
        case 7: {
            hkSimdReal rhs = jj_802A0088::fn_802A0088((const jj_802A0088::B*)accA, (const jj_802A0088::B*)accB,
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
                hkSimdReal rhs = jj_802A021C::fn_802A021C((const jj_802A021C::B*)accA, (const jj_802A021C::B*)accB,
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
                hkSimdReal rhs = jj_802A021C::fn_802A021C((const jj_802A021C::B*)accA, (const jj_802A021C::B*)accB,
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
            hkSimdReal rhs = jj_802A02D8::fn_802A02D8((const jj_802A02D8::B*)accA, (const jj_802A02D8::B*)accB,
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
            rhs8.mul4(s);
            r->m_impulse = temps[0];
            r->m_rhs = rhs8.x;
            int st = *(int*)(schema + 0x14);
            schema += 0x18;
            r = (Result*)addByteOffset(r, st);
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
            rhs9.mul4(s);
            float rhs2 = jj_802A021C::fn_802A021C((const jj_802A021C::B*)accA, (const jj_802A021C::B*)accB,
                                                  (const jj_802A021C::J*)(jac + 0x60), frictionTauD, iterD);
            jac += 0x80;
            rhs2 = *(float*)(schema + 0x10) * rhs2;
            r->m_impulse = temps[0];
            r->m_rhs = rhs9.x;
            r = (Result*)addByteOffset(r, *(int*)(schema + 0x14));
            r->m_impulse = temps[1];
            r->m_rhs = rhs9.y;
            r = (Result*)addByteOffset(r, *(int*)(schema + 0x14));
            schema += 0x1C;
            r->m_impulse = temps[2];
            r->m_rhs = rhs2;
            temps += 3;
            break;
        }
        case 22: {
            // Stiff spring chain with one linear row per link.
            char* j = jac;
            if (results) {
                const int* idx = (int*)(schema + 0x10);
                for (int i = 0; i < *(int*)(schema + 4); i++) {
                    hkSimdReal rhs = jj_802A0088::fn_802A0088((const jj_802A0088::B*)((char*)accumulators + getOffset(idx, i)),
                                                         (const jj_802A0088::B*)((char*)accumulators + getOffset(idx, i + 1)),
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
            jac = (char*)(((u32)(jac + n * 0x30 + n * 0xC + (n + 1) * 4) + 0xF) & ~0xF);
            schema += schemaSize(schema);
            break;
        }
        case 23: {
            // Ball socket chain with three linear rows per link.
            char* j = jac;
            if (results) {
                const int* idx = (int*)(schema + 0x10);
                for (int i = 0; i < *(int*)(schema + 4) * 3; i++) {
                    hkSimdReal rhs = jj_802A0088::fn_802A0088((const jj_802A0088::B*)((char*)accumulators + getOffset(idx, i)),
                                                         (const jj_802A0088::B*)((char*)accumulators + getOffset(idx, i + 1)),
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
            int rows = n * 3;
            jac = jac + rows * 0x30 + n * 0x90 + (n + 1) * 0x10;
            schema += schemaSize(schema);
            break;
        }
        case 24: {
            // powered chain: three linear and three angular rows per link, the angular ones clipped by the motors
            for (int i = 0; i < *(int*)(schema + 8); i++) {
                (*(u8**)(schema + 4))[i] = ((const MotorInput*)getMotorsBase(schema))[i].m_flags;
            }
            int n = *(int*)(schema + 8);
            ang = (char*)((Jac1Lin2Ang*)jac + n * 3);
            lin = jac;
            if (results) {
                int step = stride * 6;
                int rec = 0;
                for (int i = 0; i < *(int*)(schema + 8); i++) {
                    a = (char*)accumulators + getOffset((const int*)getOffsetsBase(schema), i);
                    b = (char*)accumulators + getOffset((const int*)getOffsetsBase(schema), i + 1);
                    for (k = 0; k < 3; k++) {
                        hkSimdReal rhs = jj_802A0088::fn_802A0088((const jj_802A0088::B*)a, (const jj_802A0088::B*)b,
                                                             (const jj_802A0088::J*)(lin + k * 0x30), dt, iterD);
                        ((Result*)results)[k].m_impulse = temps[k];
                        ((Result*)results)[k].m_rhs = rhs;
                        rhs = jj_802A021C::fn_802A021C((const jj_802A021C::B*)a, (const jj_802A021C::B*)b,
                                                       (const jj_802A021C::J*)(ang + k * 0x20), dt, iterD);
                        ((Result*)results)[k + 3].m_impulse = temps[k + 3];
                        ((Result*)results)[k + 3].m_rhs = rhs;
                        const u8* motors = (const u8*)getMotorsBase(schema);
                        // The minimum check reads the flags again after a possible result write.
                        const u8 flags = motors[rec];
                        const MotorInput& motor = *(const MotorInput*)(motors + rec);
                        if (((flags >> (k * 2)) & 3) == 3) {
                            const MotorEntry& mk = motor.m_entries[k];
                            float angularInvMass = ((const float*)addByteOffset(ang, k * 0x20))[3];
                            const float limitRatio = mk.m_maxImpulse / angularInvMass;
                            float lim = motorFactor * (limitRatio * info.m_unk124 / mk.m_unk10);
                            rhs = rhs > lim ? rhs : lim;
                            ((Result*)results)[k + 3].m_rhs = rhs;
                        }
                        if (((motor.m_flags >> (k * 2)) & 3) == 1) {
                            const MotorEntry& mk = motor.m_entries[k];
                            float angularInvMass = ((const float*)addByteOffset(ang, k * 0x20))[3];
                            const float limitRatio = mk.m_minImpulse / angularInvMass;
                            float lim = motorFactor * (limitRatio * info.m_unk124 / mk.m_unk10);
                            rhs = rhs < lim ? rhs : lim;
                            ((Result*)results)[k + 3].m_rhs = rhs;
                        }
                    }
                    temps += 6;
                    lin += 0x90;
                    ang += 0x60;
                    results += step;
                    rec += sizeof(MotorInput);
                }
            } else {
                temps += n * 6;
            }
            n = *(int*)(schema + 8);
            schema += schemaSize(schema);
            int rows = n * 3;
            jac = jac + rows * 0x30 + rows * 0x20 + n * 0x3C0 + (n + 1) * 0x20 + n * 0x20;
            break;
        }
        case 16:
            jac += 0x20;
            schema += schemaSize(schema);
            break;
        case 2:
            schema += schemaSize(schema);
            break;
        case 21:
            schema += *(int*)(schema + 4);
            break;
        case 0:
            return;
        }
    }
}
#undef schemaWord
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

struct B {
    u8 pad[0x40];
    hkVector4 linear;  // 0x40
    hkVector4 angular; // 0x50
    const hkVector4& getSumLinearVel() const { return linear; }
    const hkVector4& getSumAngularVel() const { return angular; }
};
struct J {
    hkVector4 linear;
    hkVector4 angularA;
    hkVector4 angularB;
    const hkVector4& getLinear() const { return linear; }
    const hkVector4& getAngularA() const { return angularA; }
    const hkVector4& getAngularB() const { return angularB; }
};

// HYPOTHESIS: Havok's inline hkSolverExport integrateRhs, once per 1Lin2Ang row: the row's target velocity times the
// tau factor minus the velocity (from the summed velocities at 0x40 / 0x50) times the velocity factor.
static inline hkReal integrateRow(const B* a, const B* b, const J* j, hkReal fa, hkReal fb) {
    hkVector4 projA;
    hkVector4 lin;
    hkVector4 projB;
    projA.setMul4(a->getSumAngularVel(), j->getAngularA());
    lin.setSub4(a->getSumLinearVel(), b->getSumLinearVel());
    projB.setMul4(b->getSumAngularVel(), j->getAngularB());
    lin.setMul4(lin, j->getLinear());
    projA.add4(projB);
    projA.add4(lin);
    hkReal dot = (projA.x + projA.y) + projA.z;
    hkReal rhs = fa * j->linear.w;
    hkReal v = dot * fb;
    return rhs - v;
}

// Map name hkSolverExport__integrateRhsPair: integrateRhs for two consecutive 1Lin2Ang rows.
extern "C" void fn_8029FD38(const B* a, const B* b, const J* j, float* out, float fa, float fb) {
    const J* second = j + 1;
    out[0] = integrateRow(a, b, j, fa, fb);
    out[1] = integrateRow(a, b, second, fa, fb);
}
}

namespace jj_802A0088 {
#pragma fp_contract on

struct B {
    u8 pad[0x40];
    hkVector4 linear;  // 0x40
    hkVector4 angular; // 0x50
};
struct J {
    hkVector4 linear;
    hkVector4 angularA;
    hkVector4 angularB;
};

// Map name hkSolverExport__integrateRhs: the target velocity term minus the velocity term of one 1Lin2Ang row.
extern "C" float fn_802A0088(const B* a, const B* b, const J* j, float fa, float fb) {
    hkVector4 projA;
    hkVector4 lin;
    hkVector4 projB;
    projA.setMul4(a->angular, j->angularA);
    lin.setSub4(a->linear, b->linear);
    projB.setMul4(b->angular, j->angularB);
    lin.setMul4(lin, j->linear);
    projA.add4(projB);
    projA.add4(lin);
    hkReal rhs = fa * j->linear(3);
    hkSimdReal dot = projA.horizontalAdd3();
    hkSimdReal vel = dot * fb;
    return rhs - vel;
}
}

namespace jj_802A021C {
#pragma fp_contract on

struct B {
    u8 pad[0x50];
    hkVector4 angular; // 0x50
    const hkVector4& getAngular() const { return angular; }
};
struct J {
    hkVector4 angularA;
    hkVector4 angularB;
    const hkVector4& getAngularA() const { return angularA; }
    const hkVector4& getAngularB() const { return angularB; }
};

extern "C" float fn_802A021C(const B* a, const B* b, const J* j, float fa, float fb) {
    hkVector4 projA;
    hkVector4 projB;
    projA.setMul4(a->getAngular(), j->getAngularA());
    projB.setMul4(b->getAngular(), j->getAngularB());
    projA.add4(projB);
    hkReal dot = (projA.x + projA.y) + projA.z;
    return fa * j->angularB.w - dot * fb;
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
static inline int getType(const char* s) { int type = schemaWord(s) >> 24; return type; }
#define schemaSize(s) (schemaWord(s) & 0xFFFF)
static inline int getSize(const char* s) { int size = schemaWord(s) & 0xFFFF; return size; }

static inline const B* bodyA(const char* header, const char* accumulators) { return (const B*)(accumulators + *(int*)(header + 8)); }
static inline const B* bodyB(const char* header, const char* accumulators) { return (const B*)(accumulators + *(int*)(header + 0xC)); }
static inline char* nextSchema(char* s) { return s + getSize(s); }
// BYTES: returning hkSimdReal (not float) turns copy propagation off in fn_802A04EC, as the target's registers need.
static inline hkSimdReal rowVelocity(L& l, const B* a, const B* b, const J* j) {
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
    const B* accA = bodyA(header, accumulators);
    const B* accB = bodyB(header, accumulators);
    int count = 0;
    jac = jacobians + *(int*)(header + 4);
    for (;;) {
        int type = getType(schema);
        switch (type) {
        case 5:
        case 10:
        case 11:
            do {
                jac += 0x20;
                schema = nextSchema(schema);
            } while (type == getType(schema));
            break;
        case 6:
        case 7:
        case 12:
            do {
                jac += 0x30;
                schema = nextSchema(schema);
            } while (type == getType(schema));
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
