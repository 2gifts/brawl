#include <types.h>
#include <mt/mt_vector.h>
#include <mt/mt_matrix.h>
#include <gf/gf_3d_scene.h>
#include <nw4r/g3d/g3d_camera.h>
#include <nw4r/g3d/g3d_scnroot.h>

namespace nw4r { namespace math {
VEC3* VEC3TransformCoord(VEC3* out, const MTX44* matrix, const VEC3* position);
} }

nw4r::math::MTX34 lbl_8049E030;
nw4r::math::MTX44 lbl_8049E060;
// The original addresses E030/E060/E0A0 from one base register, so this unit owns all three (if_player.cpp refers to E0A0).
nw4r::math::MTX34 lbl_8049E0A0;

// HYPOTHESIS: untyped placeholders for the zero-initialized .sbss of this unit, sizes and order from the original layout.
// HYPOTHESIS: a camera handle with no data, constructed at startup (the original .sbss slot is 8 bytes).
nw4r::g3d::Camera lbl_805A02B0(NULL);
float lbl_805A02B8[2] = { 0 };
float lbl_805A02C0[2] = { 0 };
unsigned char lbl_805A02C8[0x8] __attribute__((aligned(4))) = { 0 };

Vec3f Vec3f::IfCommon_exchangeStageObjPosToInfoPos(const Vec3f* position, int unk1) {
    nw4r::g3d::ScnRoot* infoScene = g_gfSceneRoot->unk44;
    nw4r::g3d::Camera stageCamera = g_gfSceneRoot->unk40->GetCamera(0);
    nw4r::math::VEC3 projected;
    stageCamera.Project(&projected, *reinterpret_cast<const nw4r::math::VEC3*>(position));
    nw4r::g3d::Camera infoCamera = infoScene->GetCamera(0);
    nw4r::g3d::CameraData& infoData = infoCamera.ref();
    nw4r::math::VEC3 cameraPosition;
    infoCamera.GetPosition(&cameraPosition);
    Vec3f out;
    out.m_x = infoData.projAspect * (0.07432901114225388f * (projected.x - 320.0f));
    out.m_y = 0.1036885678768158f * ((480.0f - projected.y) - 240.0f);
    out.m_z = 0.0f;
    if (static_cast<int>(g_gfSceneRoot->m_transformFlag.m_mask) >> 24) {
        out.m_x = -out.m_x;
    }
    return out;
}

extern "C" nw4r::g3d::Camera GetCurrentCamera__Q34nw4r3g3d7ScnRootFv(nw4r::g3d::ScnRoot* root);
extern "C" double tan(double);
extern "C" double fabs(double);

// Refreshes the matrices of the stage camera (camera matrix, projection and the twist of the camera as a rotation) and the scale
// that turns a position of the info scene into the units of the info camera. HYPOTHESIS: the name of the function (no map name).
extern "C" void fn_800DB444() {
    lbl_805A02B0 = GetCurrentCamera__Q34nw4r3g3d7ScnRootFv(g_gfSceneRoot->unk40);
    lbl_805A02B0.GetCameraMtx(&lbl_8049E030);
    lbl_805A02B0.GetProjectionMtx(&lbl_8049E060);
    nw4r::g3d::Camera::PostureInfo posture;
    lbl_805A02B0.GetPosture(&posture);
    float twist;
    switch (posture.tp) {
    case nw4r::g3d::Camera::POSTURE_LOOKAT:
        twist = 0.0f;
        break;
    case nw4r::g3d::Camera::POSTURE_ROTATE:
        twist = posture.cameraRotate.z;
        break;
    case nw4r::g3d::Camera::POSTURE_AIM:
        twist = posture.cameraTwist;
        break;
    default:
        twist = 0.0f;
        break;
    }
    float angle = -1.0f * (0.017453292f * twist);
    *reinterpret_cast<float*>(&lbl_805A02C8) = angle;
    if (angle != 0.0f && -6.2831855f <= angle && angle <= 6.2831855f) {
        nw4r::math::MTX34RotXYZFIdx(&lbl_8049E0A0, 0.0f, 0.0f, 40.743664f * angle);
    } else {
        *reinterpret_cast<float*>(&lbl_805A02C8) = 0.0f;
        PSMTXIdentity(lbl_8049E0A0);
    }
    nw4r::g3d::Camera infoCamera = GetCurrentCamera__Q34nw4r3g3d7ScnRootFv(g_gfSceneRoot->unk44);
    nw4r::g3d::CameraData& data = infoCamera.ref();
    nw4r::math::VEC3 position;
    infoCamera.GetPosition(&position);
    float height = static_cast<float>(fabs(position.z)) * static_cast<float>(tan(0.5f * (0.017453292f * data.projFovy)));
    lbl_805A02B8[1] = height;
    lbl_805A02B8[0] = height * data.projAspect;
    if (static_cast<int>(g_gfSceneRoot->m_transformFlag.m_mask) >> 24) {
        lbl_805A02B8[0] *= -1.0f;
    }
    lbl_805A02C0[0] = data.viewportSize.x * lbl_805A02B8[0];
    lbl_805A02C0[1] = data.viewportSize.y * lbl_805A02B8[1];
}

void Vec3f::IfCommon_exchangeStageObjPosToInfoPosFastCursor(const Vec3f* position, Vec3f* out) {
    nw4r::math::VEC3 cameraPosition;
    nw4r::math::VEC3 projected;
    PSMTXMultVec(lbl_8049E030, reinterpret_cast<const Vec*>(position), cameraPosition);
    nw4r::math::VEC3TransformCoord(&projected, &lbl_8049E060, &cameraPosition);
    out->m_x = projected.x * lbl_805A02B8[0];
    out->m_y = projected.y * lbl_805A02B8[1];
    out->m_z = 0.0f;
}

// Turns a stage position into the HUD matrix of a player locator: the rotation of the camera twist with the HUD position of
// the point as translation. HYPOTHESIS: the name of the function (no map name); the caller is IfPlayerObjCallback::updateMatrix.
extern "C" void fn_800DB674(const nw4r::math::VEC3* position, Matrix* out) {
    nw4r::math::VEC3 cameraPosition;
    nw4r::math::VEC3 projected;
    nw4r::math::VEC3 hud;
    PSMTXMultVec(lbl_8049E030, reinterpret_cast<const Vec*>(position), cameraPosition);
    nw4r::math::VEC3TransformCoord(&projected, &lbl_8049E060, &cameraPosition);
    hud.x = projected.x * lbl_805A02B8[0];
    hud.y = projected.y * lbl_805A02B8[1];
    hud.z = 0.0f;
    reinterpret_cast<const Matrix*>(&lbl_8049E0A0)->copy(out);
    out->m[0][3] = hud.x;
    out->m[1][3] = hud.y;
    out->m[2][3] = hud.z;
}

Vec3f Vec3f::IfCommon_exchangeStageObjPosToInfoPosFastLoupe(const Vec3f* position) {
    nw4r::math::VEC3 cameraPosition;
    nw4r::math::VEC3 projected;
    PSMTXMultVec(lbl_8049E030, reinterpret_cast<const Vec*>(position), cameraPosition);
    cameraPosition.z = -40.0f;
    nw4r::math::VEC3TransformCoord(&projected, &lbl_8049E060, &cameraPosition);
    Vec3f out;
    out.m_x = projected.x * lbl_805A02C0[0];
    out.m_y = projected.y * lbl_805A02C0[1];
    out.m_z = 0.0f;
    return out;
}
