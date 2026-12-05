// Havok translation unit hkSimpleConstraintUtil.o (main.dol 0x80295788-0x80296734).
// Functions in address order:
//   0x80295788  1884  hkSimpleConstraintUtil_InitInfo (not yet decompiled)
//   0x80295EE4   604  hkSimpleConstraintUtil_applyImpulse
//   0x80296140   512  hkSimpleConstraintUtil_getPointVelocity
//   0x80296340  1012  hkSimpleConstraintUtil_Collide

#include <havok/hkSimpleConstraintUtil.h>

// Collide calls applyImpulse and getPointVelocity out of line.
#pragma auto_inline off

// Map name hkSimpleConstraintUtil_applyImpulse. The impulse is given in the constraint frame (m_base).
void hkSimpleConstraintUtil_applyImpulse(const hkSimpleConstraintInfo& info, const hkVector4& impulse, hkBodyVelocity& bodyA,
                                         hkBodyVelocity& bodyB) {
    hkVector4 worldImpulse;
    worldImpulse._setRotatedDir(info.m_base, impulse);
    hkVector4 angA;
    angA._setRotatedDir(info.m_bodyInfo[0].m_invIjac, impulse);
    bodyA.m_linear.addMul4(info.m_bodyInfo[0].m_invMass, worldImpulse);
    bodyB.m_linear.subMul4(info.m_bodyInfo[1].m_invMass, worldImpulse);
    bodyA.m_angular.add4(angA);
    hkVector4 angB;
    angB._setRotatedDir(info.m_bodyInfo[1].m_invIjac, impulse);
    bodyB.m_angular.sub4(angB);
    bodyA.m_angular.w = 0.0f;
    bodyB.m_angular.w = 0.0f;
    bodyA.m_linear.w = 0.0f;
    bodyB.m_linear.w = 0.0f;
}

// Map name hkSimpleConstraintUtil_getPointVelocity: relative velocity of the two bodies at the constraint point, in the
// constraint frame.
void hkSimpleConstraintUtil_getPointVelocity(const hkSimpleConstraintInfo& info, hkBodyVelocity& bodyA, hkBodyVelocity& bodyB,
                                             hkVector4& out) {
    hkVector4 angular;
    angular._setRotatedDir(info.m_bodyInfo[0].m_jacT, bodyA.m_angular);
    hkVector4 angB;
    angB._setRotatedDir(info.m_bodyInfo[1].m_jacT, bodyB.m_angular);
    angular.sub4(angB);
    hkVector4 linear;
    linear.setSub4(bodyA.m_linear, bodyB.m_linear);
    linear.set(linear.dot3(info.m_base.m_col0), linear.dot3(info.m_base.m_col1), linear.dot3(info.m_base.m_col2), 0.0f);
    out.setAdd4(linear, angular);
}

// Map name hkSimpleConstraintUtil_Collide: one collision response along the constraint frame's x axis (normal) with a
// friction cone on y / z. Returns the normal impulse applied.
hkReal hkSimpleConstraintUtil_Collide(const hkSimpleConstraintInfo& info, hkSimpleConstraintUtilCollideParams& params,
                                      hkBodyVelocity& bodyA, hkBodyVelocity& bodyB) {
    hkVector4 vel;
    hkSimpleConstraintUtil_getPointVelocity(info, bodyA, bodyB, vel);
    if (vel.x > params.m_maxApproachSpeed) {
        vel.x = params.m_maxApproachSpeed;
        if (vel.x >= params.m_extraSeparatingVelocity) {
            return 0.0f;
        }
    }
    vel.set(-vel.x * (1.0f + params.m_restitution) + params.m_extraSeparatingVelocity, -vel.y, -vel.z, -vel.w);
    hkReal velSq = vel.y * vel.y + vel.z * vel.z;
    hkVector4 impulse;
    impulse._setRotatedDir(*(const hkRotation*)&info.m_massMatrix, vel);
    hkVector4 sq;
    sq.setMul4(impulse, impulse);
    if (sq.y + sq.z > params.m_friction * params.m_friction * sq.x) {
        hkReal t = info.m_invMassMatrix.m_col0.w * vel.x;
        vel.subMul4(t, info.m_invMassMatrix.m_col0);
        impulse.setZero4();
        impulse.x += t;
        hkReal maxImpulse = params.m_friction * impulse.x;
        hkReal y = info.m_invMassMatrix.m_col1.w * (vel.y * info.m_invMassMatrix.m_col1.y - vel.z * info.m_invMassMatrix.m_col2.y);
        hkReal z = info.m_invMassMatrix.m_col1.w * (vel.z * info.m_invMassMatrix.m_col2.z - vel.z * info.m_invMassMatrix.m_col2.y);
        hkReal maxSq = maxImpulse * maxImpulse;
        hkReal lenSq = y * y + z * z;
        if (lenSq > maxSq) {
            hkReal f = 1.0f / hkVector4_sqrtInverse(maxSq / lenSq);
            y *= f;
            z *= f;
        }
        vel.subMul4(y, info.m_invMassMatrix.m_col1);
        vel.subMul4(z, info.m_invMassMatrix.m_col2);
        impulse.y = y;
        impulse.z = z;
        hkReal t2 = info.m_invMassMatrix.m_col0.w * vel.x;
        t2 = (t2 >= 0.0f) ? t2 : 0.0f;
        vel.subMul4(t2, info.m_invMassMatrix.m_col0);
        impulse.x += t2;
        hkReal r = vel.y * vel.y + vel.z * vel.z;
        if (r >= velSq) {
            r = velSq;
        }
        impulse.x += params.m_rollingFriction * (info.m_invMassMatrix.m_col0.w * (1.0f / hkVector4_sqrtInverse(r)));
    }
    hkSimpleConstraintUtil_applyImpulse(info, impulse, bodyA, bodyB);
    return impulse.x;
}
