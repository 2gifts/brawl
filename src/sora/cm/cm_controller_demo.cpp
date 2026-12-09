#include <cm/cm_controller_demo.h>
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
