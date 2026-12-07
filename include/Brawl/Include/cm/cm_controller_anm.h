#pragma once

#include <StaticAssert.h>
#include <gf/gf_camera_controller.h>
#include <nw4r/g3d/g3d_anmscn.h>
namespace nw4r {
namespace g3d {
class ScnRoot;
}
}
#include <types.h>

class cmAnimationController : public gfCameraController {
    char _8[4];
    nw4r::g3d::ScnRoot* m_scnRoot;
    nw4r::g3d::AnmScnRes* m_anmScnRes;
    char _14[8];
    u32 m_unk1C;
    u32 m_unk20;

public:
    virtual void update(float);

    bool setScnAnmRes(nw4r::g3d::ResAnmScn, u32);
    void releaseScnAnmRes();
};
static_assert(sizeof(cmAnimationController) == 0x24, "Class is wrong size!");
