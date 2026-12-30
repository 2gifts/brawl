#include <gf/gf_pad_system.h>
#include <cm/cm_controller_fig_disp1.h>
#include <gf/gf_camera.h>
#include <gf/gf_pad_status.h>
#include <math.h>
#include <mt/mt_trig.h>
#include <nw4r/math/math_arithmetic.h>
#include <types.h>

// The static initializer converts both angles to radians.
float lbl_805A0298 = mtConvDegToRad(-23.0f);
float lbl_805A029C = mtConvDegToRad(-10.0f);

cmFigDisp1Controller::cmFigDisp1Controller() : gfCameraController() {
    unk3C = 0;
    setCamParamByObjWidth(26.0f);
}

static inline float s_clamp(float v, float lo, float hi) {
    v = nw4r::math::FSelect(v - lo, v, lo);
    return nw4r::math::FSelect(v - hi, hi, v);
}

void cmFigDisp1Controller::setCamParamByObjWidth(float width) {
    float objWidth;
    float minAngle = 0.040142573f;
    objWidth = s_clamp(width, 26.0f, 500.0f);
    unk8 = 0.0f;
    unkC = 265.0f;
    unk10 = 825.0f;
    float pitch = -unkC / unk10;
    unk14 = atan(pitch);
    unk18 = 0.0f;
    float angle = atan((objWidth / 3.5f) / (unk10 - objWidth / 2.0f));
    unk24 = angle;
    unk20 = -angle;
    angle = atan((objWidth / 8.0f) / (unk10 - objWidth / 2.0f));
    unk2C = unk14 + angle;
    unk28 = unk14 - angle;
    unk34 = 2.0f * (float)atan((objWidth / 2.0f) / unk10);
    if (unk34 < minAngle) {
        unk34 = minAngle;
    }
    unk30 = minAngle;
    unk38 = width;
    unk1C = minAngle + 0.8f * (unk34 - minAngle);
}

// HYPOTHESIS: the unknown floats are the pose of the figure display camera: the centre (unk8, unkC, unk10), the
// pitch and yaw (unk14, unk18) with their limits, and the field of view (unk1C) with its limits (unk30, unk34).
// unk3C tells whether the field of view shrank (1), grew (2) or stayed (0) in this frame.
void cmFigDisp1Controller::update(float) {
    Control input;
    Control control;
    getControl(&control, this);
    input = control;
    if (input.buttonMask & 4) {
        setCamParamByObjWidth(unk38);
    }
    float scale = unk1C / 0.2617994f;
    float fov = unk1C;
    float addYaw = -input.x * mtConvDegToRad(0.5f);
    float addPitch = input.y * mtConvDegToRad(0.5f);
    unk18 += scale * addYaw;
    unk14 += scale * addPitch;
    unk18 = s_clamp(unk18, unk20, unk24);
    unk14 = s_clamp(unk14, unk28, unk2C);
    if (input.buttonMask & 1) {
        unk1C = fov - scale * mtConvDegToRad(0.2f);
        if (unk1C < unk30) {
            unk1C = unk30;
        }
    }
    if (input.buttonMask & 2) {
        unk1C = unk1C + scale * mtConvDegToRad(0.2f);
        if (unk1C > unk34) {
            unk1C = unk34;
        }
    }
    if (unk1C == fov) {
        unk3C = 0;
    } else if (unk1C < fov) {
        unk3C = 1;
    } else {
        unk3C = 2;
    }
    gfCamera* camera = &m_cameraManager->m_cameras[0];
    camera->unkD0 = unk1C;
    camera->m_centerPos.m_x = unk8;
    camera->m_centerPos.m_y = unkC;
    camera->m_centerPos.m_z = unk10;
    camera->m_rot.m_x = unk14;
    camera->m_rot.m_y = unk18;
    camera->m_rot.m_z = 0.0f;
    u16 mask = camera->unkFA.m_mask;
    camera->unkCC = 10.0f;
    camera->unkFA.m_mask = mask | 0xC0;
    camera->m_transformFlag.m_mask = 0xE2;
    camera->calc();
}

namespace {

struct PadMatchSub {
    u32 mask;
    u8 flags;
    u8 padding[3];
};

struct PadMatchEntry {
    u8 typeFlag;
    u8 resultMask;
    u8 pad[2];
    PadMatchSub sub[4];
};

// Each row selects its button mask by controller type.
static const PadMatchEntry s_padMatches[3] = {
    {0, 1, {}, {{0x420}, {0x420}, {0x200000}, {0x20000}}},
    {0, 2, {}, {{0x840}, {0x840}, {0x400000}, {0x10000}}},
    {1, 4, {}, {{0x10}, {0xC000}, {0x80000}, {0x10}}},
};

inline bool matchesPad(u32 source, const PadMatchSub& sub) {
    u32 matchedBits = source & sub.mask;
    if (((sub.flags >> 7) & 1) == 0) {
        if (matchedBits != 0) {
            return true;
        }
    } else if (matchedBits == sub.mask) {
        return true;
    }
    return false;
}

inline u8 getPadMask(const gfPadStatus* pad) {
    u8 mask = 0;
    u32 current;
    u32 pressed;
    pressed = pad->m_buttonsPressedThisFrame.bits;
    current = pad->m_buttonsCurrentFrame2.bits;
    // BYTES: compute the byte offset once before scanning the rows.
    u32 controllerOffset = pad->m_controllerType * sizeof(PadMatchSub);
    const PadMatchEntry* entry;
    const PadMatchEntry* mapping;
    mapping = s_padMatches;
    entry = mapping;

    for (int j = 0; j < 3; j++, mapping++, entry++) {
        const PadMatchSub& sub =
            *(const PadMatchSub*)((const char*)mapping + controllerOffset + 4);
        u32 source = current;

        if (entry->typeFlag != 0) {
            source = pressed;
        }

        if (matchesPad(source, sub)) {
            mask |= entry->resultMask;
        }
    }

    return mask;
}

inline int isStickEmpty(cmFigDisp1Controller::Control* self, f32 threshold) {
    int update = 0;
    int test = 0;

    if ((f32)(double)nw4r::math::FAbs(self->x) < threshold) {
        test = 1;
    }

    if (test != 0) {
        int secondTest = 0;
        if ((f32)(double)nw4r::math::FAbs(self->y) < threshold) {
            secondTest = 1;
        }
        if (secondTest != 0) {
            update = 1;
        }
    }

    return update;
}

}

void cmFigDisp1Controller::getControl(Control* output, cmFigDisp1Controller* self) {
    output->buttonMask = 0;
    f32 threshold = 0.00001f;
    output->y = 0.0f;
    output->x = 0.0f;

    for (int i = 0; i < 8; i++) {
        gfPadStatus pad;
        g_gfPadSystem->getSysPadStatus(i, &pad);

        if (pad.m_error == 0) {
            if (isStickEmpty(output, threshold)) {
                cmFigDisp1Controller::StickResult result = self->getCameraRotControl(pad);
                output->x = result.x;
                output->y = result.y;
            }

            output->buttonMask |= getPadMask(&pad);
        }
    }
}

cmFigDisp1Controller::StickResult cmFigDisp1Controller::getCameraRotControl(const gfPadStatus& status) {
    StickResult rotation;
    if (status.m_controllerType == gfPadType::WIIMOTE) {
        rotation.y = 0.0f;
        rotation.x = 0.0f;
        if (status.m_buttonsCurrentFrame2.bits & 2) rotation.x = 0.4f;
        if (status.m_buttonsCurrentFrame2.bits & 1) rotation.x = -0.4f;
        if (status.m_buttonsCurrentFrame2.bits & 8) rotation.y = 0.4f;
        if (status.m_buttonsCurrentFrame2.bits & 4) rotation.y = -0.4f;
    } else {
        s8 magnitudeX = status.m_stickX < 0 ? -status.m_stickX : status.m_stickX;
        if (magnitudeX <= 30) rotation.x = 0.0f;
        else {
            rotation.x = (magnitudeX - 30) / 98.0f;
            if (status.m_stickX < 0) rotation.x = -rotation.x;
        }
        s8 magnitudeY = status.m_stickY < 0 ? -status.m_stickY : status.m_stickY;
        if (magnitudeY <= 30) rotation.y = 0.0f;
        else {
            rotation.y = (magnitudeY - 30) / 98.0f;
            if (status.m_stickY < 0) rotation.y = -rotation.y;
        }
    }
    return rotation;
}
