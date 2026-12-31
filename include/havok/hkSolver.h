#pragma once

#include <havok/hkBase.h>
#include <havok/hkVector8.h>
#include <havok/hkVelocityAccumulator.h>
#include <havok/hkSolverInfo.h>

typedef float hkReal;

// Constraint solver. Most members are empty in the original (the stage hooks are no-ops here).
struct hkSolver {
    static void hkSolveUpload();
    static void loadVelocityAccumulators(hkVelocityAccumulator* a, hkVelocityAccumulator* b);
    static void popVelocityAccumulators();
    static void storeVelocityAccumulators(hkVelocityAccumulator* a, hkVelocityAccumulator* b);
    static void prefetchVelocityAccumulators(hkVelocityAccumulator* a, hkVelocityAccumulator* b);
    static void storeDelayedResult(int result);
    static void loadFixedRegisters();
    void applyVelField(hkVector4* vel, u8* rec);
    static void applyAngularImpulse(hkReal impulse, const hkVector8* jac, hkVelocityAccumulator* a, hkVelocityAccumulator* b, hkReal* sum);
};

