// BYTES: the view offset scales its two directions in paired singles, as the camera controllers of this unit family do.
#define MT_VEC3F_MUL_INLINE
#define CM_PSMINMAX_IN_PLACE
#define MT_VEC3F_ADD_ASSIGN_IN_PLACE
#define MT_VEC3F_ADD_FRESH_REGS
#define MT_VEC3F_SCALE_FRESH_REGS
#include <cm/cm_controller_fighter_target.h>
#include <cm/cm_subject.h>
#include <gf/gf_camera.h>
#include <mt/mt_matrix.h>
#include <mt/mt_ps_minmax.h>
#include <nw4r/ut.h>
#include <gf/gf_pad_system.h>
#include <types.h>

extern nw4r::ut::LinkList<cmSubject, 0> lbl_8049DEDC;

cmFighterTargetController::cmFighterTargetController() : gfCameraController() {
    unk8 = 0;
    m_targetIndex = 0;
    unk90 = 1.0f;
    unk10[0].unk0.m_x = unk10[0].unk0.m_y = unk10[0].unk0.m_z = 0.0f;
    unk10[0].unkC.m_x = unk10[0].unkC.m_y = 0.0f;
    unk10[0].unk14.m_x = unk10[0].unk14.m_y = 0.0f;
    unk10[0].unk1C = 200.0f;
    unk10[1].unk0.m_x = unk10[1].unk0.m_y = unk10[1].unk0.m_z = 0.0f;
    unk10[1].unkC.m_x = unk10[1].unkC.m_y = 0.0f;
    unk10[1].unk14.m_x = unk10[1].unk14.m_y = 0.0f;
    unk10[1].unk1C = 200.0f;
    unk10[2].unk0.m_x = unk10[2].unk0.m_y = unk10[2].unk0.m_z = 0.0f;
    unk10[2].unkC.m_x = unk10[2].unkC.m_y = 0.0f;
    unk10[2].unk14.m_x = unk10[2].unk14.m_y = 0.0f;
    unk10[2].unk1C = 200.0f;
    unk10[3].unk0.m_x = unk10[3].unk0.m_y = unk10[3].unk0.m_z = 0.0f;
    unk10[3].unkC.m_x = unk10[3].unkC.m_y = 0.0f;
    unk10[3].unk14.m_x = unk10[3].unk14.m_y = 0.0f;
    unk10[3].unk1C = 200.0f;
}

Vec3f cmFighterTargetController::getFighterPos() {
    u32 index = 0;
    bool foundFirst = false;
    cmSubject* target = NULL;
    cmSubject* first = NULL;
    nw4r::ut::LinkList<cmSubject, 0>* list = &lbl_8049DEDC;
    if (!list->IsEmpty()) {
        for (nw4r::ut::LinkList<cmSubject, 0>::Iterator it = list->GetBeginIter(); it != list->GetEndIter(); ++it) {
            if ((u8)(it->m_stateB + 0xFE) <= 1) {
                if (!foundFirst) {
                    first = &*it;
                    foundFirst = true;
                }
                if (index == m_targetIndex) {
                    target = &*it;
                    break;
                }
                index++;
            }
        }
    }
    if (target) {
        return target->m_pos;
    }
    m_targetIndex = 0;
    if (first) {
        return first->m_pos;
    }
    return Vec3f(0.0f, 0.0f, 0.0f);
}

void cmFighterTargetController::resetTarget() {
    for (int padNum = 0; padNum < 8; padNum++) {
        gfPadStatus status;
        g_gfPadSystem->getDebugPadStatus(padNum, &status);
        if (status.m_buttonsCurrentFrame2.bits & GF_PAD_BUTTON_BIT_DPAD_UP) {
            m_targetIndex = padNum;
            break;
        }
    }
    gfCamera* camera = m_cameraManager->m_cameras;
    camera->unkCC = unk10[m_targetIndex].unk1C;
    camera->unkFA.m_mask |= 0x80;
}

extern "C" void fn_8003EA9C(Matrix*, float);

// HYPOTHESIS: a debug camera that follows one fighter subject: the D-pad cycles through the subjects, the stick turns
// the view around the subject, pans it (R held with the stick) or zooms (L held with the stick); R and Z together reset.
void cmFighterTargetController::update(float) {
    gfPadStatus status;
    gfPadStatus extra;
    for (int padNum = 0; padNum < 4; padNum++) {
        g_gfPadSystem->getDebugPadStatus(padNum, &status);
        status.clamp();
        if ((status.m_buttonsPressedThisFrame.bits & 4) != 0 && (status.m_buttonsCurrentFrame2.bits & 0x400) == 0 &&
            (status.m_buttonsCurrentFrame2.bits & 0x800) == 0 && status.m_subStickY == 0 && status.m_subStickX == 0) {
            u32 count = 0;
            m_targetIndex++;
            nw4r::ut::LinkList<cmSubject, 0>* list = &lbl_8049DEDC;
            if (!list->IsEmpty()) {
                for (nw4r::ut::LinkList<cmSubject, 0>::Iterator it = list->GetBeginIter(); it != list->GetEndIter(); ++it) {
                    if ((u8)(it->m_stateB + 0xFE) <= 1) {
                        count++;
                    }
                }
            }
            if (m_targetIndex >= count) {
                m_targetIndex = 0;
            }
            break;
        }
    }
    if ((s32)unk8 == 1) {
        g_gfPadSystem->getDebugPadStatus(3, &extra);
        extra.clamp();
    }
    cmFighterTargetControllerWork* slot = &unk10[m_targetIndex];
    Matrix rotation(true);
    Vec3f direction;
    Vec3f up;
    Vec3f offset;
    Vec3f right;
    Vec3f center = getFighterPos();
    Vec3f forward;
    gfCamera* camera = m_cameraManager->m_cameras;
    float scale = 0.4f * unk90;
    up.m_x = 0.0f;
    up.m_y = 1.0f;
    up.m_z = 0.0f;
    forward.m_x = 0.0f;
    forward.m_y = 0.0f;
    forward.m_z = -1.0f;
    rotation.setRotateY(slot->unk14.m_y);
    fn_8003EA9C(&rotation, slot->unk14.m_x);
    rotation.mulVec(&forward, &direction);
    right.m_x = direction.m_y * up.m_z - direction.m_z * up.m_y;
    right.m_y = direction.m_z * up.m_x - direction.m_x * up.m_z;
    right.m_z = direction.m_x * up.m_y - direction.m_y * up.m_x;
    right.normalize();
    up.m_x = right.m_y * direction.m_z - right.m_z * direction.m_y;
    up.m_y = right.m_z * direction.m_x - right.m_x * direction.m_z;
    up.m_z = right.m_x * direction.m_y - right.m_y * direction.m_x;
    up.normalize();
    for (int padNum = 0; padNum < 4; padNum++) {
        g_gfPadSystem->getDebugPadStatus(padNum, &status);
        status.clamp();
        if ((s32)unk8 == 1) {
            if (extra.m_stickX != 0) {
                status.m_subStickX = extra.m_stickX;
            }
            if (extra.m_stickY != 0) {
                status.m_subStickY = extra.m_stickY;
            }
        }
        if ((status.m_buttonsCurrentFrame2.bits & 0x20) != 0 && (status.m_buttonsPressedThisFrame.bits & 0x10) != 0) {
            slot->unk0 = center;
            slot->unkC.m_y = 0.0f;
            slot->unkC.m_x = 0.0f;
            slot->unk14.m_y = 0.0f;
            slot->unk14.m_x = 0.0f;
        } else if ((status.m_buttonsCurrentFrame2.bits & 1) != 0) {
            slot->unk1C = slot->unk1C * (1.0f - 0.001f * (float)status.m_subStickY * scale);
        } else if ((status.m_buttonsCurrentFrame2.bits & 2) != 0) {
            float zoom = psMax(slot->unk1C / 100.0f, 1.0f);
            slot->unkC.m_x += 0.1f * (float)status.m_subStickX * (scale * zoom);
            slot->unkC.m_y += 0.05f * (float)status.m_subStickY * (scale * zoom);
        } else {
            Vec2f delta;
            delta.m_y = 0.1f * (float)status.m_subStickX * scale;
            delta.m_x = 0.1f * (float)-status.m_subStickY * scale;
            slot->unk14 += delta * 0.02f * scale;
        }
    }
    // BYTES: the original clears the offset first; the store to m_y survives in the shipped code.
    offset.m_x = offset.m_y = offset.m_z = 0.0f;
    offset = up * slot->unkC.m_y;
    offset += right * slot->unkC.m_x;
    slot->unk0 = center + offset;
    camera->m_targetPos.m_x = slot->unk0.m_x;
    camera->m_targetPos.m_y = slot->unk0.m_y;
    camera->m_targetPos.m_z = slot->unk0.m_z;
    camera->unkFA.m_mask |= 2;
    camera->m_rot.m_x = slot->unk14.m_x;
    camera->m_rot.m_y = slot->unk14.m_y;
    camera->unkCC = slot->unk1C;
    camera->unkFA.m_mask |= 0x82;
    camera->m_transformFlag.m_mask = 0xE1;
    camera->calc();
}
