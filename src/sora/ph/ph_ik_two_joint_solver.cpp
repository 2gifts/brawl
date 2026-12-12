// Brawl physics wrapper translation unit ph_ik_two_joint_solver.o (main.dol 0x800985D8-0x80099978).
// Not yet decompiled. Functions in address order with their map names:
//   0x800985D8   208  init
//   0x800986A8     4  init
//   0x800986AC   576  update
//   0x800988EC  1320  updateToeInsideCurve
//   0x80098E14  2336  updateToeCurve
//   0x80099734   156  setSolverParamData
//   0x800997D0    64  isHaveNodeFromhkIndex
//   0x80099810    20  savedParam
//   0x80099824    20  applyParam
//   0x80099838   320  updateInsideStepDir (fn_80099838)
#include <math.h>
#include <ph/phIkTwoJointSolver.h>
#include <havok/hkMatrix4.h>
#include <havok/hkPose.h>

// HYPOTHESIS: the static zero vector of hkVector4.o (copied there during static initialisation).
extern hkVector4 lbl_80532550;

void phIkTwoJointSolver::SetupInfo::init() {
    unk00 = -1;
    unk04[0] = -1;
    unk04[1] = -1;
    unk04[2] = -1;
    unk04[3] = -1;
    unk10 = hkVector4(-1.0f, 0.0f, 0.0f, 0.0f);
    unk20[0] = -1.0f;
    unk20[1] = 1.0f;
    unk20[2] = 1.0f;
    unk20[3] = 1.0f;
    unk30 = lbl_80532550;
    unk40 = lbl_80532550;
    unk50[0] = 3.1415927f;
    unk50[1] = 3.1415927f;
    unk58[0] = 5.0f;
    unk58[1] = 5.0f;
}

void phIkTwoJointSolver::init() {}

void phIkTwoJointSolver::setSolverParamData(const f32* param) {
    f32 cos0 = cos(0.017453292f * param[0]);
    f32 angle1 = 0.017453292f * param[1];
    m_cosAngle0 = cos0;
    m_cosAngle1 = cos(angle1);
    unk38 = 1.0f;
    unk3C = 1.0f;
    m_param68[0] = param[4];
    m_param68[1] = param[5];
    m_param[0] = 0.017453292f * param[6];
    m_param[1] = 0.017453292f * param[7];
}

bool phIkTwoJointSolver::isHaveNodeFromhkIndex(int hkIndex) const {
    if (hkIndex == m_hkIndex[0] || hkIndex == m_hkIndex[1] || hkIndex == m_hkIndex[2] || hkIndex == m_hkIndex[3]) {
        return true;
    }
    return false;
}

void phIkTwoJointSolver::savedParam() {
    m_savedParam[0] = m_param[0];
    m_savedParam[1] = m_param[1];
}

void phIkTwoJointSolver::applyParam() {
    m_param[0] = m_savedParam[0];
    m_param[1] = m_savedParam[1];
}

// Reciprocal square root (estimate plus one Newton step, +infinity for x <= 0) in the order the ph units use.
static inline hkReal phIkSqrtInverse(hkReal x) {
    if (x <= 0.0f) {
        u32 bits = 0x7f800000;
        return *(hkReal*)&bits;
    }
    hkReal r = (hkReal)__frsqrte(x);
    return (0.5f * r) * (3.0f - r * (x * r));
}

// updateInsideStepDir: the y axis of node m_hkIndex[2] in model space, normalized, flipped in mode 1.
extern "C" void fn_80099838(phIkTwoJointSolver* self, hkPose* pose) {
    hkMatrix4 matrix;
    hkReal transform[16];
    hkArray<hkQsTransform>& modelSpace = pose->accessPoseModelSpace();
    modelSpace[self->m_hkIndex[2]].get4x4ColumnMajor(transform);
    matrix.set4x4ColumnMajor(transform);
    self->m_insideStepDir = matrix.m_col1;
    hkReal lenSq = self->m_insideStepDir.lengthSquared3();
    hkReal inv = 0.0f;
    if (lenSq != inv) { // TODO: clean up: compared with inv (not 0.0f) for the fcmpu operand order
        inv = phIkSqrtInverse(lenSq);
    }
    self->m_insideStepDir.mul4(inv);
    if (self->m_stepDirMode == 1) {
        self->m_insideStepDir.setNeg4(self->m_insideStepDir);
    }
}
