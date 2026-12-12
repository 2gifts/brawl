#pragma once

#include <havok/hkVector4.h>

// Two-joint IK solver (map class phIkTwoJointSolver). Offsets come from the asm of
// src/sora/ph/ph_ik_two_joint_solver.cpp. Names are HYPOTHESIS; unkNN marks fields not yet seen in the asm.
class phIkTwoJointSolver {
public:
    // Setup block (map class phIkTwoJointSolver::SetupInfo), filled by init().
    class SetupInfo {
    public:
        void init();

        s32 unk00;      // 0x00, set to -1
        s16 unk04[4];   // 0x04, set to -1
        f32 unk0C;      // 0x0C, not written by init
        hkVector4 unk10; // 0x10
        f32 unk20[4];   // 0x20
        hkVector4 unk30; // 0x30, copy of the static Havok zero vector
        hkVector4 unk40; // 0x40, same vector
        f32 unk50[2];   // 0x50, pi
        f32 unk58[2];   // 0x58, 5.0
    };

    void init();

    void setSolverParamData(const f32* param);
    bool isHaveNodeFromhkIndex(int hkIndex) const;
    void savedParam();
    void applyParam();

    u8 unk00;          // 0x00
    u8 m_enable;       // 0x01, written by phIkController::setEnable
    u8 unk02[0x02];    // 0x02
    u8 m_inReach;      // 0x04, cleared by update when the target is farther than the leg reaches (HYPOTHESIS)
    u8 unk05;          // 0x05
    u8 m_useStepDir;   // 0x06, nonzero: updateToeInsideCurve takes m_insideStepDir as is (HYPOTHESIS: name)
    u8 unk07[0x09];    // 0x07
    s32 m_stepDirMode; // 0x10, 1 flips the inside step direction (HYPOTHESIS: name)
    s16 m_hkIndex[4];  // 0x14, Havok node indices (HYPOTHESIS: the four nodes this solver drives)
    u8 unk1C[0x14];    // 0x1C
    f32 m_cosAngle0;   // 0x30, cos of param[0] in degrees
    f32 m_cosAngle1;   // 0x34, cos of param[1] in degrees
    f32 unk38;         // 0x38, set to 1.0 by setSolverParamData
    f32 unk3C;         // 0x3C, set to 1.0 by setSolverParamData
    u8 unk40[0x20];    // 0x40
    f32 m_param[2];    // 0x60, param[6..7] scaled from degrees to radians
    f32 m_param68[2];  // 0x68, param[4..5]
    u8 unk70[0x50];    // 0x70
    f32 m_savedParam[2]; // 0xC0, copy of m_param (see savedParam/applyParam)
    u8 unkC8[0x08];    // 0xC8
    hkVector4 m_normal; // 0xD0, normalized by phIkController::setNormal
    f32 m_stressRef[3]; // 0xE0, stress reference point written by phIkController::setStressReferencePoint
    u8 unkEC[0x04];    // 0xEC
    hkVector4 m_endPosition; // 0xF0, model-space translation of node m_hkIndex[2], copied by update
    hkVector4 m_insideStepDir; // 0x100, the node's model-space y axis, written by updateInsideStepDir
    f32 m_reachScale;  // 0x110, scales m_param68[0] into the reach limit used by update (HYPOTHESIS: name)
};
