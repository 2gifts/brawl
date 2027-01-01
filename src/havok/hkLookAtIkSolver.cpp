// Havok translation unit hkLookAtIkSolver.o (main.dol 0x8032DA40-0x8032E138). Names from the DebugMode map.
// Functions in address order:
//   0x8032DA40  1784  hkLookAtIkSolver::solve

#define HK_QUATERNION_SETMUL_REAL_REFS
#include <havok/hkQsTransform.h>
#include <havok/hkQuaternion.h>
#include <havok/hkMath.h>
#include <math.h>

// Turns one bone so that its forward axis points at a target, within a cone around a limit axis.
// HYPOTHESIS: the member names (the layout and the roles come from solve).
struct hkLookAtIkSolver {
    struct Setup {
        hkVector4 m_fwdLS;       // 0x00 forward axis of the bone, in its local space
        hkVector4 m_limitAxisMS; // 0x10 centre of the allowed cone, in model space
        hkReal m_limitAngle;     // 0x20 half angle of the cone
    };

    static hkBool solve(const Setup& setup, const hkVector4& targetMS, hkReal gain, hkQsTransform& boneModelSpace);
};

// The inlined clamped arc cosine (hkMath::acos is out of line elsewhere).
static inline hkReal hkLookAtIkSolver_acos(hkReal r) {
    if (hkAbsLane(r) >= 1.0f) {
        hkReal angle = r > 0.0f ? 0.0f : 3.14159265f;
        return angle;
    }
    return (hkReal)::acos(r);
}

// The clamp axis is normalized by a form that compares the squared length against the zero that becomes the result and
// rounds the estimate at once; the other two vectors use the header's normalize3. TODO: clean up: one shared header form.
static inline void hkLookAtIkSolver_normalize3(hkVector4& v) {
    hkReal lenSq = v.lengthSquared3();
    hkReal inv = 0.0f;
    if (lenSq != inv) {
        inv = hkVector4_sqrtInverse(lenSq);
    }
    v.mul4(inv);
}

hkBool hkLookAtIkSolver::solve(const Setup& setup, const hkVector4& targetMS, hkReal gain, hkQsTransform& boneModelSpace) {
    hkVector4 targetDir;
    targetDir.setSub4(targetMS, boneModelSpace.m_translation);
    targetDir.normalize3();

    hkBool withinLimits = true;
    const hkReal cosLimit = (hkReal)cos(setup.m_limitAngle);
    if (targetDir.dot3(setup.m_limitAxisMS) < cosLimit) {
        // clamp the target direction onto the cone
        hkVector4 clampAxis;
        clampAxis.setCross(setup.m_limitAxisMS, targetDir);
        hkLookAtIkSolver_normalize3(clampAxis);
        hkQuaternion clampRotation;
        clampRotation.setAxisAngle(clampAxis, setup.m_limitAngle);
        targetDir._setRotatedDir(clampRotation, setup.m_limitAxisMS);
        withinLimits = false;
    }

    hkVector4 fwdMS;
    fwdMS._setRotatedDir(boneModelSpace.m_rotation, setup.m_fwdLS);
    hkVector4 rotationAxis;
    rotationAxis.setCross(fwdMS, targetDir);
    rotationAxis.normalize3();
    const hkReal angle = hkLookAtIkSolver_acos(targetDir.dot3(fwdMS));

    hkQuaternion deltaRotation;
    deltaRotation.setAxisAngle(rotationAxis, gain * angle);
    hkQuaternion newRotation;
    newRotation.setMul(deltaRotation, boneModelSpace.m_rotation);
    boneModelSpace.m_rotation = newRotation;
    return withinLimits;
}
