// BYTES: getViewRangeRect scales and adds its corner rays in paired singles into fresh registers.
#define MT_VEC3F_ADD_FRESH_REGS
#define MT_VEC3F_ADD_FRESH_REGS_LEFT_FIRST // BYTES: updateMeleeFix loads both left halves of its sums first.
#define MT_VEC3F_SCALE_FRESH_REGS
#define MT_VEC3F_MUL_INLINE
#define MT_VEC3F_SUB_FRESH_REGS // BYTES: getEyeShiftNormal subtracts its two eye vectors with a register per half.
#include <cm/cm_camera_controller.h>
#include <cm/cm_controller_ai.h>
#include <cm/cm_subject.h>
#include <gf/gf_camera.h>
#include <gm/gm_global.h>
#include <math.h>
#include <mt/mt_matrix.h>
#include <nw4r/math/math_triangular.h>
#include <mt/mt_ps_minmax.h>
#include <nw4r/math/math_arithmetic.h>
#include <nw4r/ut/ut_LinkList.h>
#include <sr/sr_common.h>
#include <types.h>

extern const float lbl_805A1EA4;
extern const float lbl_805A1EB4;
extern const float lbl_805A1EBC;
extern const float lbl_805A1EC0;
extern nw4r::ut::LinkList<cmSubject, 0> lbl_8049DEDC;

cmAIController* g_cmAIController;

// HYPOTHESIS: one table holds both default blocks (the constructor addresses the second from the first).
static struct {
    cmAIController::DefaultParam m_param;
    cmAIController::DefaultParam2 m_param2;
} s_defaultParam = {
    { -30.0f, 5.0f, -7.0f, 17.5f, -17.5f, 0.0f, 0.0682f, 60.0f, 120.0f, 0.05f, 0.1f, 120.0f, 900.0f,
      0.15f, 30.0f, 0.1f, 0.2f, 60.0f, 0.1f, 0.001f, 0.1f, 1.0f, 1.0f, 0.6f, 0.6f },
    { 0.02f, 1.0f, 0.14f, 1200.0f, -0.2f, 1.2f },
};

// HYPOTHESIS: the angle (radians) that the horizontal middle of the range of the subjects demands; clamped between the limits.
float cmAIController::getXZAngle(const Range* range) {
    Vec3f center;
    if (unk138) {
        center.m_x = unk138->m_centerPos.m_x;
        center.m_y = unk138->m_centerPos.m_y;
        center.m_z = unk138->m_centerPos.m_z;
    } else {
        center.m_x = 0.0f;
        center.m_y = 0.0f;
        center.m_z = 0.0f;
    }
    Vec3f offset(m_devilOffset, 0.0f);
    float mid = 0.5f * (range->m_min.m_x + range->m_max.m_x);
    Vec3fAdd(&center, &center, &offset);
    float speed;
    if (unk138) {
        // HYPOTHESIS: the stage parameter header names this slot m_minZ; it scales the angle here.
        speed = unk138->m_minZ;
    } else {
        speed = 0.2f;
    }
    if (unk94_80) {
        speed = 0.0f;
    }
    float angle = -(lbl_805A1EA4 * (speed * (mid - center.m_x)));
    float low;
    float high;
    if (unk94_04) {
        high = unk184;
        low = -high;
    } else {
        low = lbl_805A1EA4 * unkBC.unk[4];
        high = lbl_805A1EA4 * unkBC.unk[3];
    }
    angle = nw4r::math::FSelect(angle - low, angle, low);
    return nw4r::math::FSelect(angle - high, high, angle);
}

void cmAIController::getAtShiftNormal(cmCameraParam* param, void* range, float rate) {
    const RangeInfo* info = static_cast<const RangeInfo*>(range);
    float span;
    if (info->m_valid != 0) {
        Vec2f size;
        size = info->m_range.m_max - info->m_range.m_min;
        span = psMax(size.m_x, size.m_y);
        if (unk94_40) {
            CameraController* controller = CameraController::getInstance();
            float width = controller->m_stageCameraBounds.m_right - controller->m_stageCameraBounds.m_left;
            float height = controller->m_stageCameraBounds.m_up - controller->m_stageCameraBounds.m_down;
            span = psMin(span, psMin(width, height));
        }
    } else {
        span = 99999.0f;
    }
    Vec2f toTarget;
    toTarget.m_x = param->m_targetPos.m_x - param->m_pos.m_x;
    toTarget.m_y = param->m_targetPos.m_y - param->m_pos.m_y;
    float shiftRate;
    if (span > unkBC.unk[12]) {
        shiftRate = unkBC.unk[10];
    } else if (span < unkBC.unk[11]) {
        shiftRate = unkBC.unk[9];
    } else {
        shiftRate = unkBC.unk[9] + (unkBC.unk[10] - unkBC.unk[9]) * ((span - unkBC.unk[11]) / (unkBC.unk[12] - unkBC.unk[11]));
    }
    float factor = shiftRate * rate;
    factor = nw4r::math::FSelect(factor - 0.0001f, factor, 0.0001f);
    factor = nw4r::math::FSelect(factor - 1.0f, 1.0f, factor);
    param->m_pos.m_x += toTarget.m_x * factor;
    param->m_pos.m_y += toTarget.m_y * factor;
}

void cmAIController::getEyeShiftNormal(cmCameraParam* param, void* state, float rate) {
    EyeShiftState* shift = static_cast<EyeShiftState*>(state);
    Vec3f delta;
    delta = param->m_targetEye - param->m_eye;
    Vec3f step;
    if (unk94_80 == 1) {
        float factor = unkBC.unk[13] * rate;
        if (factor > 1.0f) {
            factor = 1.0f;
        }
        float diff = param->m_targetEye.m_z - param->m_eye.m_z;
        param->m_eye.m_z += diff * factor;
        param->m_eye.m_x = param->m_pos.m_x + (param->m_targetEye.m_x - param->m_targetPos.m_x);
        param->m_eye.m_y = param->m_pos.m_y + (param->m_targetEye.m_y - param->m_targetPos.m_y);
        return;
    }
    float speedScale = unk95_80 ? 0.2f : 1.0f;
    u32 limit = unk95_80 ? 30 : 0;
    if (delta.m_z < 0.0f) {
        switch (shift->m_mode) {
        case 1:
            shift->m_mode = 2;
            shift->m_count = 0;
            break;
        case 2:
            shift->m_count++;
            if (shift->m_count > limit) {
                shift->m_mode = 0;
            }
            break;
        }
    } else {
        shift->m_mode = 1;
    }
    if (shift->m_mode != 2) {
        shift->m_count = 0;
        if (shift->m_mode == 0) {
            rate = rate * speedScale;
        }
        float factor = unkBC.unk[13] * rate;
        if (factor > 1.0f) {
            factor = 1.0f;
        }
        Vec3fAdd(&param->m_eye, &param->m_eye, &(delta * factor));
    } else {
        float factor = unkBC.unk[13] * (rate * speedScale);
        if (factor > 1.0f) {
            factor = 1.0f;
        }
        step = delta * factor;
        if (limit != shift->m_count) {
            step.m_z *= 1.0f / (float)(30 - shift->m_count);
        }
        Vec3fAdd(&param->m_eye, &param->m_eye, &step);
    }
}

// HYPOTHESIS: the angle (radians) that the eye y position demands to keep the range of the subjects in view.
float cmAIController::getYAngle(const Range* range, int disabled) {
    if (disabled != 0) {
        return 0.0f;
    }
    cmStageParam* stage = unk138;
    float base = 0.0f;
    if (stage) {
        base = stage->m_fighterBubbleBufferMultiplier;
    }
    if (unk94_20) {
        return base;
    }
    if (unk94_80) {
        base = 0.0f;
    }
    Vec3f center;
    if (stage) {
        center.m_x = stage->m_centerPos.m_x;
        center.m_y = stage->m_centerPos.m_y;
        center.m_z = stage->m_centerPos.m_z;
    } else {
        center.m_x = 0.0f;
        center.m_y = 0.0f;
        center.m_z = 0.0f;
    }
    Vec2f size;
    size = range->m_max - range->m_min;
    Vec3f offset(m_devilOffset, 0.0f);
    float span = psMax(size.m_x, size.m_y);
    Vec3fAdd(&center, &center, &offset);
    float scale;
    if (unk138) {
        scale = unk138->m_maxZ;
    } else {
        scale = 0.15f;
    }
    if (unk94_80) {
        scale = 0.0f;
    }
    float t;
    if (span >= unkBC.unk[8]) {
        t = unkBC.unk[6];
    } else if (span <= unkBC.unk[7]) {
        t = unkBC.unk[5];
    } else {
        t = unkBC.unk[5] + (unkBC.unk[6] - unkBC.unk[5]) * ((span - unkBC.unk[7]) / (unkBC.unk[8] - unkBC.unk[7]));
    }
    float center_y = center.m_y;
    float low = lbl_805A1EA4 * unkBC.unk[2];
    float mid = center_y + ((range->m_min.m_y - center_y) + (range->m_max.m_y - center_y)) * (0.5f - t) + unkBC.unk[0];
    float high = lbl_805A1EA4 * unkBC.unk[1];
    float angle = -(lbl_805A1EA4 * (scale * mid));
    angle = nw4r::math::FSelect(angle - low, angle, low);
    angle = nw4r::math::FSelect(angle - high, high, angle);
    return angle + base;
}

// HYPOTHESIS: the camera distance the eye is kept from at least: the stage's value (or 260) and the user's minimum.
inline float cmAIController::getMinDistance() const {
    float distance = 260.0f;
    if (!unk94_80 && unk138) {
        distance = unk138->m_verticalRotationFactor;
    }
    if (distance < m_userDistMin) {
        distance = m_userDistMin;
    }
    return distance;
}

// HYPOTHESIS: places the target of the position and of the eye so that the range of the subjects fills the view
// (aspect, xScale and yScale are the screen shape factors of the callers).
void cmAIController::getEyeAtTargetNormal(float aspect, float xScale, float yScale, cmCameraParam* param,
                                          const Range* range, const Rect2D* bounds) {
    CameraController* controller = CameraController::getInstance();
    float yAngle = getYAngle(range, controller->unk44 & 1);
    float halfFov = param->m_fovy * lbl_805A1EA4 * 0.5f;
    float lower = halfFov - yAngle;
    float upper = halfFov + yAngle;
    float above = yScale * (float)tan(upper);
    float height = above + yScale * (float)tan(lower);
    float ratioY = (range->m_max.m_y - range->m_min.m_y) / height;
    float boundsRatio = (bounds->m_up - bounds->m_down) / height;
    float offsetY = yScale * (ratioY * (float)tan(yAngle));
    param->m_targetPos.m_y = offsetY + (range->m_max.m_y - ratioY * above);
    float xzAngle = getXZAngle(range);
    halfFov = param->m_fovy * lbl_805A1EA4 * 0.5f;
    float leftAngle = halfFov - xzAngle;
    float right = halfFov + xzAngle;
    float left = xScale * (aspect * (float)tan(leftAngle));
    float width = left + xScale * (aspect * (float)tan(right));
    float ratioX = (range->m_max.m_x - range->m_min.m_x) / width;
    float maxX = range->m_max.m_x;
    param->m_targetPos.m_z = 0.0f;
    float offsetX = xScale * (aspect * (ratioX * (float)tan(xzAngle)));
    param->m_targetPos.m_x = (maxX - ratioX * left) - offsetX;
    float distance = ratioX;
    if (ratioX < ratioY) {
        distance = ratioY;
    }
    if (distance < getMinDistance()) {
        distance = getMinDistance();
    }
    // HYPOTHESIS: the stage parameter header names this slot m_horizontalRotationFactor; it limits the distance here.
    float maxDistance = unk138->m_horizontalRotationFactor;
    if (maxDistance < distance) {
        distance = maxDistance;
    }
    if (ratioY < distance) {
        if (boundsRatio < 0.0f) {
            boundsRatio = distance;
        }
        offsetY = yScale * (boundsRatio * (float)tan(yAngle));
    }
    if (unk94_80) {
        param->m_targetEye.m_x = param->m_targetPos.m_x;
        param->m_targetEye.m_z = param->m_targetPos.m_z + distance;
        if (!unk94_20) {
            param->m_targetEye.m_y = param->m_targetPos.m_y;
        } else {
            param->m_targetEye.m_y = param->m_targetPos.m_y - offsetY;
        }
    } else {
        param->m_targetEye.m_x = param->m_targetPos.m_x + offsetX;
        param->m_targetEye.m_y = param->m_targetPos.m_y - offsetY;
        param->m_targetEye.m_z = param->m_targetPos.m_z + distance;
    }
}

// HYPOTHESIS: puts the internal camera back to the stage's start view (the Kumite stage setup calls it): the eye is
// the stage's camera centre and the position sits where the field of view reaches the stage depth.
void cmAIController::resetInternalCameraParam() {
    CameraController* controller = CameraController::getInstance();
    m_internalParam.clear();
    if (CameraController::getInstance()->m_currentControllerKind == CameraController::MeleeFixed) {
        cmStageParamFixed* fixed = &controller->m_stageCameraParamFixed;
        if (fixed) {
            float verticalAngle = fixed->m_verticalAngle;
            float vertical = lbl_805A1EA4 * verticalAngle;
            float horizontalAngle = fixed->m_horizontalAngle;
            float horizontal = lbl_805A1EA4 * horizontalAngle;
            Vec3f center;
            center = fixed->m_centerPos;
            float depth = center.m_z;
            float shiftX = depth * (nw4r::math::SinRad(horizontal) / nw4r::math::CosRad(horizontal));
            float shiftY = -1.0f * (depth * (nw4r::math::SinRad(vertical) / nw4r::math::CosRad(vertical)));
            m_internalParam.m_pos = center + Vec3f(-shiftX, -shiftY, -depth);
            m_internalParam.m_eye = center;
            m_internalParam.m_fovy = fixed->m_fov;
        }
    } else {
        cmStageParam* stage = &controller->m_stageCameraParam;
        if (stage) {
            float angle;
            float distance = stage->m_verticalRotationFactor;
            angle = stage->m_fighterBubbleBufferMultiplier;
            if (unk8 != 1) {
                distance *= 4.0f;
            }
            float shift = -1.0f * (distance * (nw4r::math::SinRad(angle) / nw4r::math::CosRad(angle)));
            Vec3f center;
            center = stage->m_centerPos;
            m_internalParam.m_pos = center;
            m_internalParam.m_eye = center + Vec3f(0.0f, shift, distance);
            float fov = stage->m_48;
            m_internalParam.m_fovy = lbl_805A1EB4 * fov;
        }
    }
    m_internalParam.m_targetPos = m_internalParam.m_pos;
    m_internalParam.m_targetEye = m_internalParam.m_eye;
    m_internalParam.m_targetFovy = m_internalParam.m_fovy;
}

extern "C" cmQuake* fn_8009D2DC();

static inline Vec2f cmQuakeShake(cmQuake* quake) {
    Vec2f shake(quake->unk0 * quake->unk8, quake->unk4 * quake->unk8);
    return shake;
}

// HYPOTHESIS: puts the shake of the current quake, scaled to the world size of a screen pixel at the given
// distance, in the camera's second offset. atFlag set uses the middle of the stage blend instead of the distance.
void cmAIController::setQuakeAtOffset(float distance, float fov, int atFlag) {
    cmQuake* quake = fn_8009D2DC();
    if ((static_cast<s32>(quake->unk10) >> 24) == 0) {
        m_cameraManager->m_cameras[0].m_0x9C = Vec3f(0.0f, 0.0f, 0.0f);
        return;
    }
    Vec2f shake = cmQuakeShake(quake);
    float shakeY = shake.m_y;
    float shakeX = shake.m_x;
    float t = distance * (float)tan(0.5f * (lbl_805A1EA4 * fov));
    float unitX = t / 320.0f;
    float unitY = t / 240.0f;
    float scaledX = unitX * m_aspect;
    float blend;
    if (atFlag != 0) {
        blend = 0.5f;
    } else {
        float range = unk138->m_horizontalRotationFactor - getMinDistance();
        if (range < 0.001f) {
            blend = 0.875f;
        } else {
            blend = (distance - getMinDistance()) / range;
        }
    }
    float low = nw4r::math::FSelect(blend - 0.0f, blend, 0.0f);
    float high = nw4r::math::FSelect(low - 1.0f, 1.0f, low);
    float x = (unkBC.unk[22] + high * (unkBC.unk[24] - unkBC.unk[22])) * (shakeX * scaledX);
    float y = (unkBC.unk[21] + high * (unkBC.unk[23] - unkBC.unk[21])) * (shakeY * unitY);
    m_cameraManager->m_cameras[0].m_0x9C = Vec3f(x, y, 0.0f);
}

cmAIController* cmAIController::create() {
    if (!g_cmAIController) {
        g_cmAIController = new (Heaps::System) cmAIController();
    }
    return g_cmAIController;
}

cmAIController::cmAIController() {
    unk8 = 0;
    unk94_80 = false;
    unk94_40 = false;
    unk94_20 = false;
    unk94_10 = true;
    unk94_08 = true;
    unk94_04 = false;
    unk94_02 = false;
    unk94_01 = true;
    unk95_80 = true;
    m_devilOffset.m_x = 0.0f;
    m_devilOffset.m_y = 0.0f;
    unk17C = 0.0f;
    unk180 = 1.0f;
    unk184 = 0.0f;
    unk88 = 0;
    unk84 = 0;
    unk90 = 0;
    unk8C = 0;
    unkBC = s_defaultParam.m_param;
    unk120 = s_defaultParam.m_param2;
    unk138 = nullptr;
    unk13C = nullptr;
    unk140 = nullptr;
    m_aspect = gfCameraManager::getManager()->m_aspectRatio;
    m_param.clear();
    m_internalParam.clear();
    m_userRot.m_z = 0.0f;
    m_userRot.m_y = 0.0f;
    m_userRot.m_x = 0.0f;
    m_userPos.m_y = 0.0f;
    m_userPos.m_x = 0.0f;
    unk15C.m_left = -10.0f;
    unk15C.m_right = 10.0f;
    unk15C.m_up = 20.0f;
    unk15C.m_down = -20.0f;
    unk16C.m_left = -10.0f;
    unk16C.m_right = 10.0f;
    unk16C.m_up = 20.0f;
    unk16C.m_down = -20.0f;
    m_userDistMin = 0.0f;
    unk188.m_left = -3.4028235e38f;
    unk188.m_right = 3.4028235e38f;
    unk188.m_up = 3.4028235e38f;
    unk188.m_down = -3.4028235e38f;
}

cmAIController::~cmAIController() {
    g_cmAIController = NULL;
}

void cmAIController::reset() {
    unk88 = 0;
    unk8 = 0;
    unk84 = 0;
    unk90 = 0;
    unk8C = 0;
    unk17C = 0.0f;
    unk180 = 1.0f;
    unk184 = 0.0f;
    unk94_80 = false;
    unk94_10 = true;
    unk94_08 = true;
    unk94_40 = false;
    unk94_20 = false;
    unk94_04 = false;
    unk94_02 = false;
    unk94_01 = true;
    unk95_80 = true;
    m_devilOffset.m_x = 0.0f;
    m_devilOffset.m_y = 0.0f;
    m_userRot.m_z = 0.0f;
    m_userRot.m_y = 0.0f;
    m_userRot.m_x = 0.0f;
    m_userPos.m_y = 0.0f;
    m_userPos.m_x = 0.0f;
    m_userDistMin = 0.0f;
    m_param.clear();
    m_internalParam.clear();
    unk15C.m_left = -10.0f;
    unk15C.m_right = 10.0f;
    unk15C.m_up = 20.0f;
    unk15C.m_down = -20.0f;
    unk16C.m_left = -10.0f;
    unk16C.m_right = 10.0f;
    unk16C.m_up = 20.0f;
    unk16C.m_down = -20.0f;
    unk188.m_left = -3.4028235e38f;
    unk188.m_right = 3.4028235e38f;
    unk188.m_up = 3.4028235e38f;
    unk188.m_down = -3.4028235e38f;
    gfCamera* camera = &m_cameraManager->m_cameras[0];
    if (camera) {
        camera->init();
    }
    camera = gfCameraManager::getManager()->getCamera(1);
    if (camera) {
        camera->init();
        camera->m_aspect = 1.4848485f;
    }
}

void cmAIController::setUserOffset(const Vec3f& rot, const Vec2f& pos) {
    m_userRot = rot;
    m_userPos = pos;
}

void cmAIController::updateCameraPosTarget() {
    gfCamera* camera = &m_cameraManager->m_cameras[0];
    m_param.m_pos = camera->m_targetPos;
    m_param.m_eye = camera->m_centerPos;
    m_internalParam.m_pos = m_param.m_pos;
    m_internalParam.m_eye = m_param.m_eye;
}

void cmAIController::resetDevilOffset() {
    m_devilOffset.m_y = 0.0f;
    m_devilOffset.m_x = 0.0f;
}

void cmAIController::accDevilOffset(Vec2f* offset) {
    m_devilOffset.m_x += offset->m_x;
    m_devilOffset.m_y += offset->m_y;
}

void cmAIController::setUserDistMin(float distance) {
    m_userDistMin = distance;
}

void cmAIController::setCameraParam(const float* param) {
    float value24;
    float value23;
    float value22;
    float value21;
    float value20;
    float value19;
    float value18;
    float value17;
    float value16;
    float value15;
    float value14;
    float value13;
    float value12;
    float value11;
    float value10;
    float value9;
    float value8;
    float value7;
    float value6;
    float value5;
    float value4;
    float value3;
    float value2;
    float value1;
    float value0;
    value0 = param[4];
    value1 = param[0];
    value2 = param[1];
    value3 = param[2];
    value4 = param[3];
    value5 = param[5];
    value6 = param[6];
    value7 = param[7];
    value8 = param[8];
    value9 = param[9];
    value10 = param[10];
    value11 = param[11];
    value12 = param[12];
    value13 = param[13];
    value14 = 38.0f;
    value15 = param[14];
    value16 = param[15];
    value17 = param[16];
    value18 = lbl_805A1EBC;
    value19 = param[17];
    value20 = param[18];
    value21 = param[19];
    value22 = param[20];
    value23 = param[21];
    value24 = param[22];
    unkBC.unk[0] = value0;
    unkBC.unk[1] = value1;
    unkBC.unk[2] = value2;
    unkBC.unk[3] = value3;
    unkBC.unk[4] = value4;
    unkBC.unk[5] = value5;
    unkBC.unk[6] = value6;
    unkBC.unk[7] = value7;
    unkBC.unk[8] = value8;
    unkBC.unk[9] = value9;
    unkBC.unk[10] = value10;
    unkBC.unk[11] = value11;
    unkBC.unk[12] = value12;
    unkBC.unk[13] = value13;
    unkBC.unk[14] = value14;
    unkBC.unk[15] = value15;
    unkBC.unk[16] = value16;
    unkBC.unk[17] = value17;
    unkBC.unk[18] = value18;
    unkBC.unk[19] = value19;
    unkBC.unk[20] = value20;
    unkBC.unk[21] = value21;
    unkBC.unk[22] = value22;
    unkBC.unk[23] = value23;
    unkBC.unk[24] = value24;
}

void cmAIController::normalUpdate(void* range, cmCameraParam* param, void* state, float aspect, float rate) {
    float speed = 1.0f;
    if (unk138) speed = unk138->m_speed;
    speed *= rate;
    getAtShiftNormal(param, range, speed);
    getEyeShiftNormal(param, state, speed);
    if (unk94_01) {
        CameraController* controller = CameraController::getInstance();
        Rect2D bounds;
        __memcpy(&bounds, &controller->unk158, sizeof(bounds));
        if (unk94_80) {
            float x = m_devilOffset.m_x;
            float y = m_devilOffset.m_y;
            bounds.m_left -= x;
            bounds.m_right -= x;
            bounds.m_up -= y;
            bounds.m_down -= y;
        }
        correctRangeEyeAt(&param->m_eye, &param->m_pos, &bounds, lbl_805A1EA4 * param->m_fovy, aspect, 1.0f, 1.0f);
    }
}


bool cmAIController::getViewRangeRect(Rect2D* rect, gfCamera* camera) {
    if (!camera) return false;
    float w = camera->m_tanHalfFovX;
    float h = camera->m_tanHalfFovY;
    Vec3f dirs[4] = {
        Vec3f(w, h, -1.0f),
        Vec3f(-w, h, -1.0f),
        Vec3f(w, -h, -1.0f),
        Vec3f(-w, -h, -1.0f),
    };
    for (u32 i = 0; i < 4; i++) {
        dirs[i].normalize();
    }
    Matrix view(true);
    Vec3f dir;
    Range range;
    Vec3f eye;
    Vec3f pos;
    static_cast<nw4r::math::_MTX34&>(view) = camera->m_inverseViewMatrix;
    eye.m_x = 0.0f;
    eye.m_y = 0.0f;
    eye.m_z = 0.0f;
    view.mulPos(&eye, &eye);
    bool first = true;
    for (u32 i = 0; i < 4; i++) {
        view.mulVec(&dirs[i], &dir);
        if (dir.m_z < 0.0f) {
            double absolute = __fabs(dir.m_z);
            float absZ = absolute;
            float t = eye.m_z / absZ;
            pos = eye + dir * t;
            if (first) {
                range.m_min.m_x = pos.m_x;
                first = false;
                range.m_min.m_y = pos.m_y;
                range.m_max.m_x = pos.m_x;
                range.m_max.m_y = pos.m_y;
            } else {
                if (range.m_min.m_x > pos.m_x) range.m_min.m_x = pos.m_x;
                if (range.m_max.m_x < pos.m_x) range.m_max.m_x = pos.m_x;
                if (range.m_min.m_y > pos.m_y) range.m_min.m_y = pos.m_y;
                if (range.m_max.m_y < pos.m_y) range.m_max.m_y = pos.m_y;
            }
        }
    }
    if (first) return false;
    rect->m_left = range.m_min.m_x;
    rect->m_right = range.m_max.m_x;
    rect->m_up = range.m_max.m_y;
    rect->m_down = range.m_min.m_y;
    return true;
}

// HYPOTHESIS: keeps the camera on the stage's fixed view: places the camera and its internal copy (which always uses the 4:3
// scale), blends in the user's offsets and reads the world rectangles both see.
void cmAIController::updateMeleeFix(float p1) {
    CameraController* controller = CameraController::getInstance();
    unk138 = &controller->m_stageCameraParam;
    unk13C = &controller->m_stageCameraParamPaused;
    unk140 = &controller->m_stageCameraParamFixed;
    if (unk94_80) {
        controller->setRangeOffset(&m_devilOffset);
    } else {
        Vec2f offset(0.0f, 0.0f);
        controller->setRangeOffset(&offset);
    }
    if (unk94_10) {
        gfCamera* camera = &m_cameraManager->m_cameras[0];
        m_aspect = camera->m_aspect;
        float scale = g_GameGlobal->getGlobalRecordMenuDatap()->m_isWidescreen ? 1.0f : 1.1666666f;
        cmStageParamFixed* fixed = static_cast<cmStageParamFixed*>(unk140);
        float scale2 = 1.1666666f;
        float verticalAngle = fixed->m_verticalAngle;
        float vertical = lbl_805A1EA4 * verticalAngle;
        float horizontalAngle = fixed->m_horizontalAngle;
        float horizontal = lbl_805A1EA4 * horizontalAngle;
        // BYTES: a 24-byte local whose last word receives the distance. HYPOTHESIS: its type is unresolved.
        float work[6];
        Vec3f center;
        center = fixed->m_centerPos;
        float depth = center.m_z;
        float shiftX = depth * (nw4r::math::SinRad(horizontal) / nw4r::math::CosRad(horizontal));
        float shiftY = -1.0f * (depth * (nw4r::math::SinRad(vertical) / nw4r::math::CosRad(vertical)));
        Vec3f pos = center + Vec3f(-shiftX, -shiftY, -depth);
        work[5] = depth * scale;
        m_internalParam.m_pos = pos;
        m_param.m_pos = pos;
        m_param.m_eye = pos + Vec3f(shiftX * scale, shiftY * scale, work[5]);
        m_internalParam.m_eye = pos + Vec3f(shiftX * scale2, shiftY * scale2, depth * scale2);
        m_param.m_fovy = m_internalParam.m_fovy = static_cast<cmStageParamFixed*>(unk140)->m_fov;
        setQuakeAtOffset(work[5], m_param.m_fovy, 1);
        float diff;
        float step;
        float target;
        float value;
        value = camera->m_fovScale;
        target = 1.0f;
        step = lbl_805A1EC0 * p1;
        diff = target - value;
        if ((float)__fabs(diff) > step) {
            if (diff > 0.0f) {
                target = value + step;
            } else {
                target = value - step;
            }
        }
        camera->m_fovScale = target;
        Vec3f shift = m_userRot + Vec3f(m_devilOffset, 0.0f);
        const Vec3f& userRot = Vec3f(m_userPos, 0.0f);
        Vec3f rot = userRot;
        if (unk17C > 0.0f) {
            unk180 += p1 / unk17C;
            if (unk180 >= 1.0f) {
                unk17C = 0.0f;
                unk180 = 1.0f;
            } else {
                float angleX = rot.m_x;
                if ((float)__fabs(angleX) > 3.1415927f) {
                    int count = angleX / 3.1415927f;
                    if (angleX < 0.0f) {
                        count--;
                    } else {
                        count++;
                    }
                    angleX -= 6.2831855f * (count / 2);
                }
                rot.m_x = angleX;
                float angleY = rot.m_y;
                if ((float)__fabs(angleY) > 3.1415927f) {
                    int count = angleY / 3.1415927f;
                    if (angleY < 0.0f) {
                        count--;
                    } else {
                        count++;
                    }
                    angleY -= 6.2831855f * (count / 2);
                }
                rot.m_y = angleY;
                shift *= unk180;
                rot *= unk180;
            }
        }
        camera->m_0x9C = camera->m_0x9C + shift;
        camera->m_rotationOffset = rot;
        float cameraFovy = m_param.m_fovy;
        camera->unkD0 = lbl_805A1EA4 * cameraFovy;
        camera->m_centerPos = m_param.m_eye;
        camera->m_targetPos = m_param.m_pos;
        camera->unkFA.m_mask |= 2;
        camera->m_transformFlag.m_mask = 0x43;
        camera->calc();
        gfCamera* internal = gfCameraManager::getManager()->getCamera(1);
        internal->m_aspect = 1.4848485f;
        internal->m_0x9C = shift;
        internal->m_rotationOffset = rot;
        float internalFovy = m_internalParam.m_fovy;
        internal->unkD0 = lbl_805A1EA4 * internalFovy;
        internal->m_centerPos = m_internalParam.m_eye;
        internal->m_targetPos = m_internalParam.m_pos;
        internal->unkFA.m_mask |= 2;
        internal->m_transformFlag.m_mask = 0x43;
        internal->calc();
        getViewRangeRect(&unk16C, internal);
        getViewRangeRect(&unk15C, camera);
    }
}

void cmAIController::draw() {
    for (nw4r::ut::LinkList<cmSubject, 0>::Iterator it = lbl_8049DEDC.GetBeginIter();
         it != lbl_8049DEDC.GetEndIter(); ++it) {
        if (it->m_isLoupeTarget) it->draw(1.0f);
    }
}

// TODO: clean up, give variables real names
namespace jj_8009FCF4 {
extern "C" float lbl_805A1E80;

extern "C" void fn_8009FCF4(char *arg0, float farg0)
{
    float c = lbl_805A1E80;
    *(float *)(arg0 + 0x17C) = farg0;
    *(float *)(arg0 + 0x180) = c;
}
}

