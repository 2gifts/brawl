#pragma once

#include <havok/hkBase.h>
#include <havok/hkVector4.h>

// Solver settings of the world (hkWorld 0x180; hkConstraintSolverSetup::solve takes them). hkSimulation's
// collideInternal and integrateInternal derive the per-step values from the step. The name is the map's (its
// debug printer sits in hkSolver.o); offsets in the comments are within the struct (world offset in brackets).
struct hkSolverInfo {
    // Per deactivation class thresholds (0x20 bytes; hkWorld's constructor fills the six entries from the gravity).
    // HYPOTHESIS: the names (Havok's hkSolverInfo::DeactivationInfo); only the first five words are written.
    struct DeactivationInfo {
        hkReal m_linearVelocityThresholdInv;     // 0x00
        hkReal m_angularVelocityThresholdInv;    // 0x04
        hkReal m_slowObjectVelocityMultiplier;   // 0x08
        hkReal m_relativeSleepVelocityThreshold; // 0x0C
        int m_stepsToDeactivate;                 // 0x10
        u8 m_unk14[0x20 - 0x14];                 // 0x14 not recovered
    };
    enum {
        DEACTIVATION_CLASSES_END = 6,
    };

    hkReal m_one;              // 0x00 [0x180] 1.0
    hkReal m_unk04;            // 0x04 [0x184] tau
    hkReal m_unk08;            // 0x08 [0x188] damping
    hkReal m_frictionTau;      // 0x0C [0x18C] tau / 2
    hkVector4 m_unk10;         // 0x10 [0x190] gravity * m_unk124
    hkVector4 m_unk20;         // 0x20 [0x1A0] gravity * step delta time (applied to single objects)
    hkVector4 m_integrateVelocityFactor;    // 0x30 [0x1B0] tau / damping in every lane
    hkVector4 m_invIntegrateVelocityFactor; // 0x40 [0x1C0] damping / tau in every lane
    hkReal m_dampDivTau;       // 0x50 [0x1D0]
    hkReal m_unk54;            // 0x54 [0x1D4] tau / damping
    hkReal m_dampDivFrictionTau; // 0x58 [0x1D8]
    hkReal m_unk5C;            // 0x5C [0x1DC] friction tau / damping
    hkReal m_contactRestingVelocity; // 0x60 [0x1E0]
    DeactivationInfo m_deactivationInfo[DEACTIVATION_CLASSES_END]; // 0x64 [0x1E4]
    hkReal m_unk124;           // 0x124 [0x2A4] step delta time * m_unk138
    hkReal m_unk128;           // 0x128 [0x2A8] inverse step delta time * m_unk12C
    int m_unk12C;              // 0x12C [0x2AC] number of solver iterations
    int m_unk130;              // 0x130 [0x2B0] number of micro steps
    hkReal m_unk134;           // 0x134 [0x2B4] 1 / micro steps
    hkReal m_unk138;           // 0x138 [0x2B8] 1 / iterations

    // HYPOTHESIS: Havok's inline setTauAndDamping (hkWorld's constructor).
    void setTauAndDamping(hkReal tau, hkReal damping) {
        m_unk04 = tau;
        m_frictionTau = 0.5f * tau;
        m_unk08 = damping;
        m_dampDivTau = damping / tau;
        m_unk54 = tau / damping;
        m_invIntegrateVelocityFactor.setAll(m_dampDivTau);
        m_integrateVelocityFactor.setAll(m_unk54);
        m_dampDivFrictionTau = damping / m_frictionTau;
        m_unk5C = m_frictionTau / damping;
    }
};

struct hkVelocityAccumulator;
// Debug printer of the accumulators, empty in the original (hkSolver.o); hkSolveConstraints calls it with the step
// (99 after the last one), the solver info and the accumulators.
// BYTES: never inlined (the calls stay although the body is empty and defined first).
void hkDebugPrintfAccumulators(int step, const hkSolverInfo& info, hkVelocityAccumulator* accumulators)
    __attribute__((never_inline));
