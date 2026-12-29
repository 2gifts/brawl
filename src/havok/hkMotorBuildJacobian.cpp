// Havok translation unit hkMotorBuildJacobian.o (main.dol 0x802951A0-0x80295788).
// Not yet decompiled. Functions in address order:
//   0x802951A0   468  hkCalcMotorData
//   0x80295374   928  hk1dLinearVelocityMotorBeginJacobian
//   0x80295714   116  hk1dLinearVelocityMotorCommitJacobian

#include <havok/hkMotorBuildJacobian.h>
#include <havok/hkConstraintQueryIn.h>
#include <havok/hk1dConstraintInfo.h>
#include <havok/hkJacobianBuilder.h>
#include <havok/hkJacobianRowUtil.h>

// Raw field access: the motor record and the input record are read at fixed byte offsets (the same byte can be a
// float in one mode and a flag in another).
static inline float hkMotorLdF(const u8* base, u32 off) { return *(const float*)(base + off); }

static inline float hkMotorAbs(float v) { return (float)fabs((double)v); }

static inline float hkMotorClamp(float v, float lo, float hi) { return v < lo ? lo : (v > hi ? hi : v); }

#pragma push
#pragma scheduling 7400
void hkMotorBuildJacobian::hkCalcMotorData(const u8* in, float* out) {
    u8* self = (u8*)this;
    float o0;
    float o3;
    float o2;
    float o1;
    float o5;
    float o4;
    switch (*(s8*)(self + 0x08)) {
    case 1: {
        float g;
        float d;
        const float* p;
        float in10;
        float t;
        float hi;
        float r;
        float lo;
        float a;
        float v;
        float c;
        p = *(const float* const*)(in + 0x04);
        a = *(const float*)(in + 0x14);
        v = a * hkMotorLdF(self, 0x1c) * p[3];
        t = hkMotorLdF(self, 0x20) * p[3];
        d = a - v;
        in10 = hkMotorLdF(in, 0x10);
        if (hkMotorAbs(d) > t) {
            v += (d > 0.0f ? t : -t);
        } else {
            v = a;
        }
        c = hkMotorLdF(in, 0x0C);
        g = hkMotorAbs(a);
        hi = g - c;
        lo = -g - c;
        if (v < lo) {
            r = lo;
        } else if (v > hi) {
            r = hi;
        } else {
            r = v;
        }
        o1 = (in10 + r) * hkMotorLdF((const u8*)p, 0x10);
        o0 = hkMotorLdF(in, 0x0C);
        o2 = hkMotorLdF(self, 0x10);
        o3 = -hkMotorLdF(self, 0x10);
        o4 = hkMotorLdF(self, 0x14);
        o5 = hkMotorLdF(self, 0x18);
        break;
    }
    case 2: {
        if (*(s8*)(self + 0x1c) != 0) {
            const float* p = *(const float* const*)(in + 0x04);
            o1 = (hkMotorLdF(in, 0x10) + hkMotorLdF(in, 0x14)) * hkMotorLdF((const u8*)p, 0x10);
        } else {
            o1 = hkMotorLdF(self, 0x18);
        }
        o4 = hkMotorLdF(self, 0x14);
        o0 = hkMotorLdF(in, 0x0C);
        o5 = o4;
        o2 = hkMotorLdF(self, 0x10);
        o3 = hkMotorLdF(self, 0x0C);
        break;
    }
    case 3: {
        float w;
        float q;
        float p0;
        const float* p;
        float inv;
        p = *(const float* const*)(in + 0x04);
        inv = 1.0f / *(const float*)in;
        p0 = p[0];
        q = hkMotorLdF(self, 0x14) * p0;
        o1 = 0.0f;
        o0 = hkMotorLdF(in, 0x10) + hkMotorLdF(in, 0x14);
        q = p0 * q;
        q = inv * q;
        o4 = hkMotorClamp(q, 0.0f, 1.0f);
        w = hkMotorLdF(self, 0x18) * p0;
        w = inv * w;
        o5 = hkMotorClamp(w, 0.0f, 1.0f);
        o2 = hkMotorLdF(self, 0x10);
        o3 = hkMotorLdF(self, 0x0C);
        break;
    }
    default:
        return;
    }
    out[1] = o1;
    out[0] = o0;
    out[2] = o2;
    out[3] = o3;
    out[4] = o4;
    out[5] = o5;
}
#pragma pop

// hk1dLinearVelocityMotorBeginJacobian (map name): the linear row of a motor along `dir` through one pivot for both
// bodies; the inverse of the Jacobian diagonal also goes to the motor input. TODO: clean up: C++ linkage.
extern "C" void fn_80295374(const hkVector4& dir, const hkVector4& pivot, const hkConstraintQueryIn& in,
                            hkJacobianElement* jacElem, hkConstraintMotorInput* motorInput) {
    hk1Lin2AngJacobianRow* jac = (hk1Lin2AngJacobianRow*)jacElem;
    const hkVelocityAccumulator* bodyA = in.m_bodyA;
    const hkVelocityAccumulator* bodyB = in.m_bodyB;
    hkVector4 a;
    hkVector4 b;
    hkVector4 crossB;
    hkVector4 crossA;
    hkVector4 relB;
    hkVector4 relA;
    jac->m_linear0 = dir;
    relA.setSub4(pivot, bodyA->unk40);
    relB.setSub4(pivot, bodyB->unk40);
    crossA.setCross(relA, dir);
    if (bodyA->m_matrixIsIdentity) {
        jac->m_angular[0] = crossA;
    } else {
        jac->m_angular[0]._setRotatedDir(hkCoreFromWorld(bodyA), crossA);
    }
    crossB.setCrossLegacy(dir, relB);
    if (bodyB->m_matrixIsIdentity) {
        jac->m_angular[1] = crossB;
    } else {
        jac->m_angular[1]._setRotatedDir(hkCoreFromWorld(bodyB), crossB);
    }
    a.setMul4(jac->m_angular[0], jac->m_angular[0]);
    b.setMul4(jac->m_angular[1], jac->m_angular[1]);
    a.setMul4(a, bodyA->unk30);
    b.setMul4(b, bodyB->unk30);
    a.add4(b);
    hkSimdReal diag = a.z + (a.x + a.y) + (1.1920929e-07f + (bodyA->unk30.w + bodyB->unk30.w));
    jac->m_angular[1].w = diag;
    hkReal inv = 1.0f / diag;
    jac->m_angular[0].w = inv;
    motorInput->unk00 = inv;
}

void hkMotorBuildJacobian::hk1dLinearVelocityMotorCommitJacobian(const hkVector4* v, hkMotorJacobianCursor* c) {
    u8* elem = c->m_elem;
    float* sch = (float*)c->m_schema;
    float vy = v->y;
    sch[2] = unk08 * vy;
    sch[3] = unk0C * vy;
    sch[4] = unk04;
    sch[1] = 1.0f;
    sch[5] = unk10;
    sch[6] = unk14;
    *(u32*)sch = 0x0609001C;
    float vz = v->z;
    ((float*)elem)[3] = unk00 * vz;
    c->m_elem = elem + 0x30;
    c->m_schema = (u8*)sch + 0x1c;
}
