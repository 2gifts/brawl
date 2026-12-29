#include <gf/gf_pad_system.h>
#include <cm/cm_controller_fig_disp1.h>
#include <gf/gf_camera.h>
#include <gf/gf_pad_status.h>
#include <math.h>
#include <mt/mt_trig.h>
#include <nw4r/math/math_arithmetic.h>
#include <types.h>

// HYPOTHESIS: untyped placeholders for the zero-initialized .sbss of this unit, sizes and order from the original layout.
// TODO: clean up - names unknown; two angles set up by the static initializer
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
    unk8 = 0.0f;
    unkC = 265.0f;
    unk10 = 825.0f;
    float pitch = -unkC / unk10;
    objWidth = s_clamp(width, 26.0f, 500.0f);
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

// TODO: clean up, give variables real names
namespace jj_800A9AD4 {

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

extern const PadMatchEntry lbl_804079C0[3];
extern const f32 lbl_805A20FC;
extern const f32 lbl_805A212C;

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

// TODO: clean up, give variables real names
inline u8 getPadMask(const gfPadStatus* pad) {
    u8 mask = 0;
    u32 current;
    u32 pressed;
    pressed = pad->m_buttonsPressedThisFrame.bits;
    current = pad->m_buttonsCurrentFrame2.bits;
    u32 controllerOffset = pad->m_controllerType * 8;
    const PadMatchEntry* entry;
    const PadMatchEntry* mapping;
    mapping = lbl_804079C0;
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
    f32 threshold = jj_800A9AD4::lbl_805A212C;
    output->y = jj_800A9AD4::lbl_805A20FC;
    output->x = jj_800A9AD4::lbl_805A20FC;

    for (int i = 0; i < 8; i++) {
        gfPadStatus pad;
        g_gfPadSystem->getSysPadStatus(i, &pad);

        if (pad.m_error == 0) {
            if (jj_800A9AD4::isStickEmpty(output, threshold)) {
                cmFigDisp1Controller::StickResult result = self->getCameraRotControl(pad);
                output->x = result.x;
                output->y = result.y;
            }

            output->buttonMask |= jj_800A9AD4::getPadMask(&pad);
        }
    }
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
    float addPitch;
    float yaw;
    float scale;
    float fov;
    float pitch;
    float addYaw;
    scale = unk1C / 0.2617994f;
    addYaw = -input.x * 0.008726646f;
    addPitch = input.y * 0.008726646f;
    fov = unk1C;
    yaw = unk18 + scale * addYaw;
    pitch = unk14 + scale * addPitch;
    pitch = nw4r::math::FSelect(pitch - unk28, pitch, unk28);
    yaw = nw4r::math::FSelect(yaw - unk20, yaw, unk20);
    unk14 = nw4r::math::FSelect(pitch - unk2C, unk2C, pitch);
    unk18 = nw4r::math::FSelect(yaw - unk24, unk24, yaw);
    if (input.buttonMask & 1) {
        unk1C = fov - scale * 0.0034906585f;
        if (unk1C < unk30) {
            unk1C = unk30;
        }
    }
    if (input.buttonMask & 2) {
        unk1C = unk1C + scale * 0.0034906585f;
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
    camera->unkCC = 10.0f;
    camera->unkFA.m_mask |= 0xC0;
    camera->m_transformFlag.m_mask = 0xE2;
    camera->calc();
}
