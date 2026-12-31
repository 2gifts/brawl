#pragma once

#include <havok/hkBase.h>
#include <havok/hkConstraintAtom.h>
#include <havok/hkRotation.h>
#include <havok/hkVector4.h>

// Per-body part of hkSimpleConstraintInfo (0x70 bytes; the second body starts at 0x70).
// HYPOTHESIS: the names. m_jacT maps the angular velocity into the constraint frame (getPointVelocity), m_invIjac
// maps a constraint-frame impulse to an angular velocity change and m_invMass scales the world impulse (applyImpulse).
struct hkSimpleConstraintInfoBodyInfo {
    hkRotation m_jacT;    // 0x00
    hkRotation m_invIjac; // 0x30
    hkReal m_invMass;     // 0x60
    hkReal m_mass;        // 0x64 1 / (m_invMass + epsilon)
    u8 unk68[0x8];        // 0x68
};

// Filled by hkSimpleConstraintUtil_InitInfo. m_base is the constraint frame (its columns are the constraint axes).
struct hkSimpleConstraintInfo {
    hkSimpleConstraintInfoBodyInfo m_bodyInfo[2]; // 0x000
    hkRotation m_base;                            // 0x0E0
    hkMatrix3 m_invMassMatrix; // 0x110 diagonal starts as invMassA + invMassB; the w lanes of col0 / col1 hold scales
    hkMatrix3 m_massMatrix;    // 0x140 maps the target velocity change to the impulse
};

// Input of hkSimpleConstraintUtil_Collide (fields from 0x10). HYPOTHESIS: all names; m_friction bounds the tangential
// impulse, m_restitution scales the approach velocity, m_maxApproachSpeed clamps it.
struct hkSimpleConstraintUtilCollideParams {
    u8 unk00[0x10];             // 0x00
    hkReal m_friction;          // 0x10
    hkReal m_restitution;       // 0x14
    hkReal m_maxApproachSpeed;  // 0x18
    hkReal m_extraSeparatingVelocity; // 0x1C
    hkReal m_rollingFriction;   // 0x20
};

void hkSimpleConstraintUtil_InitInfo(const hkSimpleConstraintInfoInitInput& inA, const hkSimpleConstraintInfoInitInput& inB,
                                     const hkMatrix3& base, hkSimpleConstraintInfo& info);
void hkSimpleConstraintUtil_applyImpulse(const hkSimpleConstraintInfo& info, const hkVector4& impulse, hkBodyVelocity& bodyA,
                                         hkBodyVelocity& bodyB);
void hkSimpleConstraintUtil_getPointVelocity(const hkSimpleConstraintInfo& info, hkBodyVelocity& bodyA, hkBodyVelocity& bodyB,
                                             hkVector4& out);
// HYPOTHESIS: params is const (the target moves vel.x stores across reads of params, which needs a const reference).
hkReal hkSimpleConstraintUtil_Collide(const hkSimpleConstraintInfo& info, const hkSimpleConstraintUtilCollideParams& params,
                                      hkBodyVelocity& bodyA, hkBodyVelocity& bodyB);
