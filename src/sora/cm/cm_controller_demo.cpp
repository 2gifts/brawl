#include <cm/cm_camera_controller.h>
#include <cm/cm_controller_ai.h>
#include <cm/cm_controller_demo.h>
#include <mt/mt_prng.h>
#include <cm/cm_quake.h>
#include <cm/cm_subject.h>
#include <nw4r/ut.h>
#include <types.h>

extern nw4r::ut::LinkList<cmSubject, 0> lbl_8049DEDC;

cmDemoController::cmDemoController() : gfCameraController() {
    m_targetType = 0;
    unkC = 0.0f;
    Rect2D range = { -1.0f, 1.0f, 1.0f, -1.0f };
    unk20.m_left = range.m_left;
    unk20.m_right = range.m_right;
    unk20.m_up = range.m_up;
    unk20.m_down = range.m_down;
    unk14 = 0.0f;
    unk18 = 0.0f;
    unk4C = -1;
    unk50 = -1;
    unk54 = 30.0f;
    unk58 = 1.0f;
    unk48 = 1.0471976f;
    unk10 = 0;
}

cmDemoController::~cmDemoController() { }

extern "C" void fn_8009FCF4(cmAIController* controller, float frames);

// HYPOTHESIS: type 0 is the default camera of the AI controller, 1-4 look at the fighter of that player from a random
// side, 5-8 frame the fighter of that player (or the middle of the camera when he is out of reach), 9 keeps the view.
void cmDemoController::setTargetType(int type) {
    gfCameraManager* manager = m_cameraManager;
    m_targetType = type;
    unkC = 0.0f;
    if (manager != NULL && (type < 5 || type > 9)) {
        manager->m_cameras[0].m_0x9C = Vec3f(0.0f, 0.0f, 0.0f);
        manager->m_cameras[0].m_rotationOffset = Vec3f(0.0f, 0.0f, 0.0f);
    }
    switch (type) {
    case 0:
        if (!g_cmAIController->unk94_10) {
            g_cmAIController->unk94_10 = true;
        }
        fn_8009FCF4(g_cmAIController, 10.0f);
        break;
    case 1:
    case 2:
    case 3:
    case 4: {
        if (unk10 == 0) {
            unk18 = (randf() * 2.0f - 1.0f) * 0.6108652f;
            unk14 = -(randf() * 0.2617994f);
        } else {
            unk14 = 0.0f;
            unk18 = 0.0f;
        }
        cmSubject* subject = getFighterSubject(type - 1);
        float distance;
        if (subject == NULL) {
            distance = 35.0f;
        } else {
            distance = subject->unk6C;
        }
        unk1C = distance;
        break;
    }
    case 5:
    case 6:
    case 7:
    case 8: {
        cmSubject* subject = getFighterSubject(type - 5);
        Vec2f position;
        if (subject == NULL || !subject->m_isLoupeTarget) {
            position.m_x = 0.0f;
            position.m_y = 0.0f;
        } else {
            position.m_x = subject->m_pos.m_x;
            position.m_y = subject->m_pos.m_y;
        }
        Rect2D range = { -10.0f, 10.0f, 10.0f, -10.0f };
        if (subject != NULL) {
            range = subject->unk74;
        }
        unk30 = range;
        bool inside = false;
        if (subject != NULL && subject->m_isLoupeTarget) {
            CameraController* controller = CameraController::getInstance();
            if (!(position.m_x < controller->m_stageCameraBounds.m_left ||
                  controller->m_stageCameraBounds.m_right < position.m_x ||
                  controller->m_stageCameraBounds.m_up < position.m_y ||
                  position.m_y < controller->m_stageCameraBounds.m_down)) {
                inside = true;
            }
        }
        if (!inside) {
            position.m_x = manager->m_cameras[0].m_targetPos.m_x;
            position.m_y = manager->m_cameras[0].m_targetPos.m_y;
        }
        unk40 = position.m_x;
        unk44 = position.m_y;
        unk18 = 0.0f;
        unk14 = -0.17453292f;
        float fov = 1.047198f;
        CameraController* controller = CameraController::getInstance();
        if (&controller->m_stageCameraParam != NULL) {
            fov = controller->m_stageCameraParam.m_48;
        }
        unk48 = fov;
        break;
    }
    case 9: {
        float fov = 1.047198f;
        CameraController* controller = CameraController::getInstance();
        if (&controller->m_stageCameraParam != NULL) {
            fov = controller->m_stageCameraParam.m_48;
        }
        unk48 = fov;
        break;
    }
    }
}

// BYTES: setTargetType calls this out of line.
#pragma push
#pragma auto_inline off
cmSubject* cmDemoController::getFighterSubject(int playerNo) {
    if (playerNo < 0) {
        return NULL;
    }
    nw4r::ut::LinkList<cmSubject, 0>* list = &lbl_8049DEDC;
    if (!list->IsEmpty()) {
        for (nw4r::ut::LinkList<cmSubject, 0>::Iterator it = list->GetBeginIter(); it != list->GetEndIter(); ++it) {
            if ((u8)(it->m_stateB + 0xFE) <= 1 && playerNo == (int)it->m_playerNo) {
                return &*it;
            }
        }
    }
    return NULL;
}

#pragma pop

bool cmDemoController::isForceCamControl3D() {
    return m_targetType == 9;
}

extern "C" cmQuake* fn_8009D2DC();
extern "C" double tan(double);

static inline Vec2f cmQuakeShake(cmQuake* quake) {
    Vec2f shake(quake->unk0 * quake->unk8, quake->unk4 * quake->unk8);
    return shake;
}

static inline Vec2f cmQuakeScaled(const Vec2f& v) {
    Vec2f out = v;
    return out;
}

Vec3f cmDemoController::calcQuakeOffset(float fov, float widthScale, float distance, float strength) {
    cmQuake* quake = fn_8009D2DC();
    if ((static_cast<s32>(quake->unk10) >> 24) == 0) {
        return Vec3f(0.0f, 0.0f, 0.0f);
    }
    Vec2f shake = cmQuakeShake(quake);
    float t = distance * (float)tan(0.5f * fov);
    float unitX = t / 320.0f;
    float unitY = t / 240.0f;
    return Vec3f(strength * (shake.m_x * (unitX * widthScale)), strength * (shake.m_y * unitY), 0.0f);
}
