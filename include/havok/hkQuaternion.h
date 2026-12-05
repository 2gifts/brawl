#pragma once

#include <havok/hkVector4.h>

// Unit quaternion stored as (x, y, z, w) in m_vec.
struct hkQuaternion {
    hkVector4 m_vec; // 0x00

    hkQuaternion() {}
    hkQuaternion(hkReal x, hkReal y, hkReal z, hkReal w) { m_vec.set(x, y, z, w); }
    // Out of line (hkSimulation.o): rotation by angle around axis.
    hkQuaternion(const hkVector4& axis, hkReal angle);

    void setIdentity() { m_vec.set(0.0f, 0.0f, 0.0f, 1.0f); }
    void setAxisAngle(const hkVector4& axis, hkReal angle);
    // Builds the quaternion from a rotation matrix (calls hkQuadReal::quaternionFromRotatation).
    void set(const hkRotation& r);
    void setFlippedRotation(const hkQuaternion& q);
    // The shortest rotation from "from" to "to", scaled down by gain (weak copy in hkTwoJointsIkSolver.o).
    void setShortestRotationDamped(hkReal gain, const hkVector4& from, const hkVector4& to);
    // this = conjugate(q0) * q1 (out of line in hkSimulation.o).
    void setInverseMul(const hkQuaternion& q0, const hkQuaternion& q1);
    // Scales to unit length; defined in src/havok/hkFootPlacementIkSolver.cpp.
    void normalize();
    // Quaternion product this = q0 * q1: imaginary part q0 x q1 + q0.w * q1 + q1.w * q0, real part
    // q0.w * q1.w - q0 . q1. HYPOTHESIS: the exact statement form. The dead w lane of the temporary comes from
    // hkTransformAgent::processCollision; the reference views and the late real-part locals from the weak copy in
    // hkPoweredChainData (82.8; left: the 0.0f load before the real parts).
    void setMul(const hkQuaternion& q0, const hkQuaternion& q1) {
        const hkVector4& rI = q0.m_vec;
        const hkVector4& qI = q1.m_vec;
        hkVector4 vec;
        vec.setCross(rI, qI);
        const hkReal rR = q0.m_vec.w;
        const hkReal qR = q1.m_vec.w;
        vec.addMul4(rR, qI);
        vec.addMul4(qR, rI);
        const hkReal w = rR * qR - rI.dot3(qI);
        m_vec = vec;
        m_vec.w = w;
    }
};

// Helper class from the symbol names (hkQuadReal__quaternionFromRotatation).
struct hkQuadReal {
    static void quaternionFromRotatation(hkQuaternion* out, const hkRotation& r);
};
