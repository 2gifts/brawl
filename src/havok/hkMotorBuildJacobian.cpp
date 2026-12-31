// Havok translation unit hkMotorBuildJacobian.o (main.dol 0x802951A0-0x80295788).
// Not yet decompiled. Functions in address order:
//   0x802951A0   468  hkCalcMotorData
//   0x80295374   928  hk1dLinearVelocityMotorBeginJacobian
//   0x80295714   116  hk1dLinearVelocityMotorCommitJacobian

#include <havok/hkMotorBuildJacobian.h>
#include <havok/hkConstraintMotor.h>
#include <havok/hkConstraintQueryIn.h>
#include <havok/hk1dConstraintInfo.h>
#include <havok/hkJacobianBuilder.h>
#include <havok/hkJacobianRowUtil.h>

// Raw field access, for the input reads the typed members do not reproduce.
static inline float hkMotorLdF(const u8* base, u32 off) { return *(const float*)(base + off); }

// The three motor types hkCalcMotorData reads (layout of the Havok classes; no header declares them yet).
struct hkLimitedForceConstraintMotor : hkConstraintMotor {
    hkReal m_minForce; // 0x0C
    hkReal m_maxForce; // 0x10
};
struct hkPositionConstraintMotor : hkLimitedForceConstraintMotor {
    hkReal m_tau;                          // 0x14
    hkReal m_damping;                      // 0x18
    hkReal m_proportionalRecoveryVelocity; // 0x1C
    hkReal m_constantRecoveryVelocity;     // 0x20
};
struct hkVelocityConstraintMotor : hkLimitedForceConstraintMotor {
    hkReal m_tau;                                  // 0x14
    hkReal m_velocityTarget;                       // 0x18
    hkBool m_useVelocityTargetFromConstraintTargets; // 0x1C
};
struct hkSpringDamperConstraintMotor : hkLimitedForceConstraintMotor {
    hkReal m_springConstant; // 0x14
    hkReal m_springDamping;  // 0x18
};

static inline float hkMotorAbs(float v) { return (float)fabs((double)v); }

static inline float hkMotorClamp(float v, float lo, float hi) { return v < lo ? lo : (v > hi ? hi : v); }

#pragma push
#pragma scheduling 7400
void hkMotorBuildJacobian::hkCalcMotorData(const u8* in, float* out) {
    float o0;
    float o3;
    float o2;
    float o1;
    float o5;
    float o4;
    switch (((const hkConstraintMotor*)this)->m_type) {
    case hkConstraintMotor::TYPE_POSITION: {
        float g;
        float d;
        const hkConstraintQueryIn* p;
        float in10;
        float t;
        float hi;
        float r;
        float lo;
        float a;
        float v;
        float c;
        p = ((const hkConstraintMotorInput*)in)->m_stepInfo;
        a = ((const hkConstraintMotorInput*)in)->m_positionError;
        v = a * ((const hkPositionConstraintMotor*)this)->m_proportionalRecoveryVelocity * p->m_rhsParam;
        t = ((const hkPositionConstraintMotor*)this)->m_constantRecoveryVelocity * p->m_rhsParam;
        d = a - v;
        in10 = ((const hkConstraintMotorInput*)in)->m_deltaTarget;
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
        o1 = (in10 + r) * p->unk10;
        o0 = hkMotorLdF(in, 0x0C);
        o2 = ((const hkPositionConstraintMotor*)this)->m_maxForce;
        o3 = -((const hkPositionConstraintMotor*)this)->m_maxForce;
        o4 = ((const hkPositionConstraintMotor*)this)->m_tau;
        o5 = ((const hkPositionConstraintMotor*)this)->m_damping;
        break;
    }
    case hkConstraintMotor::TYPE_VELOCITY: {
        if (((const hkVelocityConstraintMotor*)this)->m_useVelocityTargetFromConstraintTargets) {
            const hkConstraintQueryIn* p = ((const hkConstraintMotorInput*)in)->m_stepInfo;
            o1 = (((const hkConstraintMotorInput*)in)->m_deltaTarget + ((const hkConstraintMotorInput*)in)->m_positionError) * p->unk10;
        } else {
            o1 = ((const hkVelocityConstraintMotor*)this)->m_velocityTarget;
        }
        o4 = ((const hkVelocityConstraintMotor*)this)->m_tau;
        o0 = ((const hkConstraintMotorInput*)in)->m_lastResults.m_internalSolverData;
        o5 = o4;
        o2 = ((const hkVelocityConstraintMotor*)this)->m_maxForce;
        o3 = ((const hkVelocityConstraintMotor*)this)->m_minForce;
        break;
    }
    case hkConstraintMotor::TYPE_SPRING_DAMPER: {
        float w;
        float q;
        float p0;
        const float* p;
        float inv;
        p = (const float*)((const hkConstraintMotorInput*)in)->m_stepInfo;
        inv = 1.0f / ((const hkConstraintMotorInput*)in)->unk00;
        p0 = p[0];
        q = ((const hkSpringDamperConstraintMotor*)this)->m_springConstant * p0;
        o1 = 0.0f;
        float deltaTarget = ((const hkConstraintMotorInput*)in)->m_deltaTarget;
        o0 = deltaTarget + hkMotorLdF(in, 0x14);
        q = p0 * q;
        q = inv * q;
        o4 = hkMotorClamp(q, 0.0f, 1.0f);
        w = ((const hkSpringDamperConstraintMotor*)this)->m_springDamping;
        w *= p0;
        w = inv * w;
        o5 = hkMotorClamp(w, 0.0f, 1.0f);
        o2 = ((const hkSpringDamperConstraintMotor*)this)->m_maxForce;
        o3 = ((const hkSpringDamperConstraintMotor*)this)->m_minForce;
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
static inline void hk1dLinearVelocityMotorBuildRow(const hkVector4& dir, const hkVector4& pivot, const hkConstraintQueryIn& in,
                                                   hkJacobianElement* jacElem, hkConstraintMotorInput* motorInput) {
    hk1Lin2AngJacobianRow* jac = (hk1Lin2AngJacobianRow*)jacElem;
    const hkVelocityAccumulator* bodyA = in.m_bodyA;
    const hkVelocityAccumulator* bodyB = in.m_bodyB;
    HK_1LIN2ANG_SET_JACOBIAN(jac, pivot, pivot, dir, bodyA, bodyB, setCross);
    hkSimdReal eps = 1.1920929e-07f;
    hkSimdReal diag = hkGetAngularDiag(jac->m_angular[0], jac->m_angular[1], bodyA, bodyB) + (bodyA->unk30.w + bodyB->unk30.w) + eps;
    jac->m_angular[1].w = diag;
    hkReal inv = 1.0f / diag;
    jac->m_angular[0].w = inv;
    motorInput->unk00 = inv;
}

// NEAR-MISS (92.4%): known behavior difference. The original adds eps to the mass sum first and the angular part after
// that; hk1dLinearVelocityMotorBuildRow adds eps last, so the rounding of the diagonal can differ. The forms with the
// original order that were tried score lower (90.6% at best) because of the vector register order.
extern "C" void fn_80295374(const hkVector4& dir, const hkVector4& pivot, const hkConstraintQueryIn& in,
                            hkJacobianElement* jacElem, hkConstraintMotorInput* motorInput) {
    hk1dLinearVelocityMotorBuildRow(dir, pivot, in, jacElem, motorInput);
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
