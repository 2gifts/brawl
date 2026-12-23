// Havok translation unit hkTwoJointsIkSolver.o (main.dol 0x8032E138-0x8032E740). Names from the DebugMode map.
// Functions in address order:
//   0x8032E138  1080  hkTwoJointsIkSolver::solve
//   0x8032E570   464  hkQuaternion::setShortestRotationDamped (weak copy)
// The unit is compiled without inlining: every accessor and vector helper is called out of line.

#include <havok/hkPose.h>
#include <havok/hkQsTransform.h>
#include <havok/hkQuaternion.h>
#include <havok/hkMath.h>
#include <havok/hkMonitorStream.h>

// Two-bone IK: bends the second joint so the end bone reaches the target distance, then turns the first joint
// towards the target. HYPOTHESIS: the member names (the layout and the roles come from solve).
struct hkTwoJointsIkSolver {
    struct Setup {
        s16 m_firstJointIdx;          // 0x00
        s16 m_secondJointIdx;         // 0x02
        s16 m_endBoneIdx;             // 0x04
        u8 unk06[0x10 - 0x06];
        hkVector4 m_hingeAxisLS;      // 0x10 hinge axis of the second joint, in its local space
        hkReal m_cosineMinHingeAngle; // 0x20 lower clamp of the hinge cosine
        hkReal m_cosineMaxHingeAngle; // 0x24 upper clamp of the hinge cosine
        hkReal m_firstJointIkGain;    // 0x28
        hkReal m_secondJointIkGain;   // 0x2C
        hkVector4 m_endTargetMS;      // 0x30 target of the end bone, in model space
    };

    static hkBool solve(const Setup& setup, hkPose& pose);
};

#pragma push
#pragma dont_inline on

hkBool hkTwoJointsIkSolver::solve(const Setup& setup, hkPose& pose) {
    HK_TIMER_BEGIN_LIST_ACCESSORS("TWOJOINTSOLVER", "INIT");
    HK_TIMER_SPLIT_LIST_ACCESSORS("FIXLENGTH");
    {
        const hkVector4& firstPos = pose.getBoneModelSpace(setup.m_firstJointIdx)->getTranslation();
        const hkVector4& secondPos = pose.getBoneModelSpace(setup.m_secondJointIdx)->getTranslation();
        const hkVector4& endPos = pose.getBoneModelSpace(setup.m_endBoneIdx)->getTranslation();

        hkVector4 firstToSecond;
        firstToSecond.setSub4(secondPos, firstPos);
        hkVector4 secondToEnd;
        secondToEnd.setSub4(endPos, secondPos);
        hkVector4 firstToTarget;
        firstToTarget.setSub4(setup.m_endTargetMS, firstPos);

        const hkReal distToTargetSq = firstToTarget.lengthSquared3();
        const hkReal firstLenSq = firstToSecond.lengthSquared3();
        const hkReal secondLenSq = secondToEnd.lengthSquared3();
        const hkReal firstLen = hkMath::sqrt(firstLenSq);
        const hkReal secondLen = hkMath::sqrt(secondLenSq);

        // law of cosines for the hinge angle that puts the end bone at the target distance, clamped
        const hkReal cosAngle = hkMath::max2f(setup.m_cosineMinHingeAngle,
            hkMath::min2(setup.m_cosineMaxHingeAngle,
                         (distToTargetSq - firstLenSq - secondLenSq) / (-2.0f * firstLen * secondLen)));
        const hkReal desiredAngle = hkMath::acos(cosAngle);

        firstToSecond.normalize3();
        firstToSecond.setNeg3(firstToSecond);
        secondToEnd.normalize3();
        const hkReal currentAngle = hkMath::acos(firstToSecond.dot3(secondToEnd));
        const hkReal diffAngle = desiredAngle - currentAngle;

        hkQsTransform* secondJoint = pose.accessBoneModelSpace(setup.m_secondJointIdx, 1);
        hkQuaternion secondRotation(secondJoint->getRotation());
        hkVector4 hingeAxisMS;
        hingeAxisMS.setRotatedDir(secondRotation, setup.m_hingeAxisLS);
        hkQuaternion hingeRotation(hingeAxisMS, diffAngle * setup.m_secondJointIkGain);
        secondJoint->m_rotation.setMul(hingeRotation, secondRotation);
        secondJoint->m_rotation.normalize();
    }
    HK_TIMER_SPLIT_LIST_ACCESSORS("FIXDIRECTION");
    {
        const hkVector4& firstPos = pose.getBoneModelSpace(setup.m_firstJointIdx)->getTranslation();
        const hkVector4& endPos = pose.getBoneModelSpace(setup.m_endBoneIdx)->getTranslation();

        hkVector4 toEnd;
        toEnd.setSub4(endPos, firstPos);
        toEnd.normalize3();
        hkVector4 toTarget;
        toTarget.setSub4(setup.m_endTargetMS, firstPos);
        toTarget.normalize3();

        hkQuaternion fixRotation;
        fixRotation.setShortestRotationDamped(setup.m_firstJointIkGain, toEnd, toTarget);

        hkQsTransform* firstJoint = pose.accessBoneModelSpace(setup.m_firstJointIdx, 1);
        hkQuaternion firstRotation(firstJoint->getRotation());
        firstJoint->m_rotation.setMul(fixRotation, firstRotation);
        firstJoint->m_rotation.normalize();
    }
    HK_TIMER_END_LIST_ACCESSORS();
    return true;
}

#pragma pop

// TODO: clean up (named half/scale temporaries, the cross product
// through hoisted locals and the double frsqrte temporaries pick the float registers).
// Out-of-line weak copy (inlined helpers, unlike solve): from.dot3(to) blended towards 1 by the gain, identity
// when nearly parallel, the flipped rotation when nearly opposite, otherwise half the damped angle around from x to.
// hkVector4_sqrtInverse with the frsqrte result kept in a double first
static inline hkReal ssrSqrtInverse(hkReal x, u32& bits) {
    if (x <= 0.0f) {
        bits = 0x7f800000;
        return *(hkReal*)&bits;
    }
    double d = __frsqrte(x);
    hkReal r = (hkReal)d;
    return (0.5f * r) * -(r * (x * r) - 3.0f);
}

void hkQuaternion::setShortestRotationDamped(hkReal gain, const hkVector4& from, const hkVector4& to) {
    const hkReal dampedDot = 1.0f - gain + gain * (from.x * to.x + from.y * to.y + from.z * to.z);
    const hkReal nearlyOne = 1.0f - 1e-5f;
    if (dampedDot > nearlyOne) {
        setIdentity();
    } else if (dampedDot < -nearlyOne) {
        setFlippedRotation(reinterpret_cast<const hkQuaternion&>(from));
    } else {
        hkReal half = 0.5f * (1.0f + dampedDot);
        // MATCH-ONLY: a caller-scope infinity word takes the target's stack slot
        u32 halfInfinity;
        const hkReal cosHalfTheta = 1.0f / ssrSqrtInverse(half, halfInfinity);
        hkQuaternion q;
        hkReal inv = 0.0f;
        hkReal cx;
        hkReal cy;
        hkReal cz;
        cx = from.y * to.z - from.z * to.y;
        cy = from.z * to.x - from.x * to.z;
        cz = from.x * to.y - from.y * to.x;
        q.m_vec.set(cx, cy, cz, 0.0f);
        hkReal scale = 0.5f * gain / cosHalfTheta;
        q.m_vec.mul4(scale);
        q.m_vec.w = cosHalfTheta;
        // the inlined hkQuaternion::normalize
        hkReal len2 = q.m_vec.x * q.m_vec.x + q.m_vec.y * q.m_vec.y + q.m_vec.z * q.m_vec.z + q.m_vec.w * q.m_vec.w;
        if (len2 != inv) {
            // the same reciprocal square root, spelled out here (the helper gives other registers)
            if (len2 <= 0.0f) {
                u32 bits = 0x7f800000;
                inv = *(hkReal*)&bits;
            } else {
                double d = __frsqrte(len2);
                hkReal r = (hkReal)d;
                inv = (0.5f * r) * -(r * (len2 * r) - 3.0f);
            }
        }
        q.m_vec.x *= inv;
        q.m_vec.y *= inv;
        q.m_vec.z *= inv;
        q.m_vec.w *= inv;
        *this = q;
    }
}
