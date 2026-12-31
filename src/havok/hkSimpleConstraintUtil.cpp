// Havok translation unit hkSimpleConstraintUtil.o (main.dol 0x80295788-0x80296734).
// Functions in address order:
//   0x80295788  1884  hkSimpleConstraintUtil_InitInfo
//   0x80295EE4   604  hkSimpleConstraintUtil_applyImpulse
//   0x80296140   512  hkSimpleConstraintUtil_getPointVelocity
//   0x80296340  1012  hkSimpleConstraintUtil_Collide

#include <havok/hkSimpleConstraintUtil.h>

// Collide calls applyImpulse and getPointVelocity out of line.
#pragma auto_inline off

// Same body as hkMatrix3::transpose.
static inline void transposeInPlace(hkMatrix3& matrix) {
    float* m = &matrix.m_col0.x;
    float value4 = m[4];
    m[4] = m[1];
    m[1] = value4;
    float value8 = m[8];
    m[8] = m[2];
    m[2] = value8;
    float value9 = m[9];
    m[9] = m[6];
    m[6] = value9;
}

static inline void addMatrix(hkMatrix3& m, const hkMatrix3& other) {
    m.m_col0.add4(other.m_col0);
    m.m_col1.add4(other.m_col1);
    m.m_col2.add4(other.m_col2);
}

// r = a x b, w = 0.
static inline void crossInto(hkVector4& r, const hkVector4& a, const hkVector4& b) {
    hkReal bx = b.x;
    hkReal by = b.y;
    hkReal bz = b.z;
    hkReal ax = a.x;
    hkReal ay = a.y;
    hkReal az = a.z;
    r.set(ay * bz - az * by, az * bx - ax * bz, ax * by - ay * bx, 0.0f);
}

// inverse = m^-1 (m is symmetric); the w lanes of m get 1 / m00 and 1 / det of the y/z block.
static inline void setInverseMass(hkMatrix3& m, hkMatrix3& inverse) {
    hkVector4 r0;
    crossInto(r0, m.m_col1, m.m_col2);
    hkVector4 r1;
    crossInto(r1, m.m_col2, m.m_col0);
    hkVector4 r2;
    crossInto(r2, m.m_col0, m.m_col1);
    hkSimdReal det = m.m_col0.dot3(r0);
    hkReal invDet = 1.0f / (1.6940659e-21f + det);
    m.m_col0.w = 1.0f / (1.1920929e-07f + m.m_col0.x);
    m.m_col1.w = 1.0f / (1.1920929e-07f + (m.m_col1.y * m.m_col2.z - m.m_col2.y * m.m_col1.z));
    inverse.m_col0.setMul4(invDet, r0);
    inverse.m_col1.setMul4(invDet, r1);
    inverse.m_col2.setMul4(invDet, r2);
}

// dst = lhs * rhs, one column at a time: the product written through the columns lets the sums that follow read the
// stored lanes back from registers (hkMatrix3::_setMul writes through a float pointer).
static inline void setProduct(hkMatrix3& dst, const hkMatrix3& lhs, const hkMatrix3& rhs) {
    const hkRotation m = *(const hkRotation*)&lhs;
    for (int i = 0; i < 3; i++) {
        dst.getColumn(i)._setRotatedDir(m, rhs.getColumn(i));
    }
}

// Map name hkSimpleConstraintUtil_InitInfo: the Jacobians of both bodies for the constraint frame `base`, the inverse
// mass matrix in that frame (m_invMassMatrix, with 1 / m00 in col0.w and 1 / det of the y/z block in col1.w) and its
// inverse (m_massMatrix).
void hkSimpleConstraintUtil_InitInfo(const hkSimpleConstraintInfoInitInput& inA, const hkSimpleConstraintInfoInitInput& inB,
                                     const hkMatrix3& base, hkSimpleConstraintInfo& info) {
    hkReal invMassSum = inA.m_invMass + inB.m_invMass;
    info.m_invMassMatrix.setDiagonal(invMassSum, invMassSum, invMassSum);
    info.m_base = *(const hkRotation*)&base;
    const hkSimpleConstraintInfoInitInput* in = &inA;
    for (int i = 0; i < 2; i++) {
        hkSimpleConstraintInfoBodyInfo& bi = info.m_bodyInfo[i];
        bi.m_jacT.m_col0.setCross(in->m_massRelPos, base.m_col0);
        bi.m_jacT.m_col1.setCross(in->m_massRelPos, base.m_col1);
        bi.m_jacT.m_col2.setCross(in->m_massRelPos, base.m_col2);
        setProduct(bi.m_invIjac, in->m_invInertia, bi.m_jacT);
        transposeInPlace(bi.m_jacT);
        hkMatrix3 tmp;
        setProduct(tmp, bi.m_jacT, bi.m_invIjac);
        addMatrix(info.m_invMassMatrix, tmp);
        hkReal invMass = in->m_invMass;
        bi.m_invMass = invMass;
        bi.m_mass = 1.0f / (1.1920929e-07f + invMass);
        in = &inB;
    }
    setInverseMass(info.m_invMassMatrix, info.m_massMatrix);
}

// Map name hkSimpleConstraintUtil_applyImpulse. The impulse is given in the constraint frame (m_base).
void hkSimpleConstraintUtil_applyImpulse(const hkSimpleConstraintInfo& info, const hkVector4& impulse, hkBodyVelocity& bodyA,
                                         hkBodyVelocity& bodyB) {
    hkVector4 worldImpulse;
    worldImpulse._setMul3(info.m_base, impulse);
    bodyA.m_linear.addMul4(info.m_bodyInfo[0].m_invMass, worldImpulse);
    hkVector4 angA;
    angA._setMul3(info.m_bodyInfo[0].m_invIjac, impulse);
    bodyB.m_linear.subMul4(info.m_bodyInfo[1].m_invMass, worldImpulse);
    bodyA.m_angular.add4(angA);
    hkVector4 angB;
    angB._setMul3(info.m_bodyInfo[1].m_invIjac, impulse);
    bodyB.m_angular.sub4(angB);
    bodyA.m_angular.w = 0.0f;
    bodyB.m_angular.w = 0.0f;
    bodyA.m_linear.w = 0.0f;
    bodyB.m_linear.w = 0.0f;
}

static inline void rot(hkVector4& o, const hkRotation& r, const hkVector4& v) {
    o.x = v.x * r.m_col0.x + v.y * r.m_col1.x + v.z * r.m_col2.x;
    o.y = v.x * r.m_col0.y + v.y * r.m_col1.y + v.z * r.m_col2.y;
    o.z = v.x * r.m_col0.z + v.y * r.m_col1.z + v.z * r.m_col2.z;
    o.w = 0.0f;
}

// Map name hkSimpleConstraintUtil_getPointVelocity: relative velocity of the two bodies at the constraint point, in the
// constraint frame.
void hkSimpleConstraintUtil_getPointVelocity(const hkSimpleConstraintInfo& info, hkBodyVelocity& bodyA, hkBodyVelocity& bodyB,
                                             hkVector4& out) {
    hkVector4 angular;
    rot(angular, info.m_bodyInfo[0].m_jacT, bodyA.m_angular);
    hkVector4 angB;
    rot(angB, info.m_bodyInfo[1].m_jacT, bodyB.m_angular);
    hkVector4 linear;
    angular.sub4(angB);
    linear.setSub4(bodyA.m_linear, bodyB.m_linear);
    linear.set(linear.dot3(info.m_base.m_col0), linear.dot3(info.m_base.m_col1), linear.dot3(info.m_base.m_col2), 0.0f);
    out.setAdd4(angular, linear);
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
    hkReal scale = 1.0f + params.m_restitution;
    hkReal extra = params.m_extraSeparatingVelocity;
    vel.setNeg4(vel);
    vel.x *= scale;
    vel.x += extra;
    hkVector4 impulse;
    const hkMatrix3& mass = info.m_massMatrix;
    impulse.set(vel.x * mass.m_col0.x + vel.y * mass.m_col1.x + vel.z * mass.m_col2.x,
                vel.x * mass.m_col0.y + vel.y * mass.m_col1.y + vel.z * mass.m_col2.y,
                vel.x * mass.m_col0.z + vel.y * mass.m_col1.z + vel.z * mass.m_col2.z, 0.0f);
    hkVector4 sq;
    sq.setMul4(impulse, impulse);
    hkReal friction = params.m_friction;
    if (sq.y + sq.z > friction * friction * sq.x) {
        hkReal velSq = vel.y * vel.y + vel.z * vel.z;
        hkReal t = info.m_invMassMatrix.m_col0.w * vel.x;
        impulse.setZero4();
        vel.subMul4(t, info.m_invMassMatrix.m_col0);
        impulse.x += t;
        hkReal maxImpulse = friction * impulse.x;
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
        t2 = (0.0f > t2) ? 0.0f : t2;
        vel.subMul4(t2, info.m_invMassMatrix.m_col0);
        impulse.x += t2;
        hkReal r = vel.y * vel.y + vel.z * vel.z;
        r = (r < velSq) ? r : velSq;
        impulse.x += params.m_rollingFriction * (info.m_invMassMatrix.m_col0.w * (1.0f / hkVector4_sqrtInverse(r)));
    }
    hkSimpleConstraintUtil_applyImpulse(info, impulse, bodyA, bodyB);
    return impulse.x;
}
