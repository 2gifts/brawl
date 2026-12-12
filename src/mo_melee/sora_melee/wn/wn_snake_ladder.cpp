#define MT_VEC3F_IMPLICIT_ASSIGN
#include <ft/builder/ft_builder_animcmd.h>
#include <so/article/so_article_mediator_null.h>
#include <wn/snake/wn_snake_ladder.h>
#include <wn/wn_activate_desc.h>
#include <so/so_module_accesser.h>
#include <so/model/so_model_module_impl.h>
#include <so/effect/so_effect_module_impl.h>
#include <nw4r/g3d/g3d_scnmdl.h>

void wnSnakeLadder::activate(int founderTaskId, int finalResourceId) {
    Vec3f position(0.0f, 0.0f, 0.0f);
    wnActivateDesc desc(founderTaskId, finalResourceId, finalResourceId, finalResourceId, -1, -1, 0, 0, position, 0.0f, -1, 0,
                        2, 0x80, 0, 0x35F, 0);
    desc.flagBit7 = 1;
    desc.flagBit6 = 1;
    desc.flagsMidPair = 0;
    desc.flagsBit3 = 1;
    desc.flagsLow = 0;
    desc.unk4DHigh = 0;
    Weapon::activate(&desc);
    nw4r::g3d::ScnMdl* scnMdl = m_moduleAccesser->getModelModule().getScnMdl(false);
    if (scnMdl != NULL) {
        scnMdl->SetPriorityDrawOpa(0xFF);
    }
    m_moduleAccesser->getModelModule().resetLayerType(gfSceneRoot::Layer_Effect_Fighter);
    m_moduleAccesser->getModelModule().setScaleZ(1.0f);
    m_moduleAccesser->getEffectModule().ignoreScaleZ(true);
}

void wnSnakeLadder::processFixCamera() {
    Weapon::processFixCamera();
}

// TODO: clean up, give variables real names
namespace jj_3B6C3C {
extern "C" {

void __dl__FPv(void*);

void* __dt__26wnSnakeLadderParamAccesserFv(void* a, int b) {
    if (a != 0 && b > 0)
        __dl__FPv(a);
    return a;
}

}
}

// TODO: clean up, give variables real names
namespace jj_3B6C7C {
extern "C" void* fn_27_3B6C7C(void* self) {
    return reinterpret_cast<u8*>(self) + 0x7f8;
}
}

// TODO: clean up, give variables real names
namespace jj_3B9268 {
extern "C" void fn_27_3B69C8(void*);

extern "C" void fn_27_3B9268(void* self) {
    fn_27_3B69C8(reinterpret_cast<u8*>(self) - 0x40);
}
}

// TODO: clean up, give variables real names
namespace jj_3B9270 {
extern "C" void fn_27_3B69C8(void*);

extern "C" void fn_27_3B9270(void* self) {
    fn_27_3B69C8(reinterpret_cast<u8*>(self) - 0x90);
}
}

// TODO: clean up, give variables real names
namespace jj_3B9278 {
extern "C" void fn_27_3B69C8(void*);

extern "C" void fn_27_3B9278(void* self) {
    fn_27_3B69C8(reinterpret_cast<u8*>(self) - 0x88);
}
}

// TODO: clean up, give variables real names
// The thunk calls the builder function out of line; without this the call is inlined into it.
#pragma auto_inline off
namespace jj_3B9290 {
extern "C" void fn_27_3B91BC(void*);

extern "C" void fn_27_3B9290(void* self) {
    fn_27_3B91BC(reinterpret_cast<u8*>(self) - 0x88);
}

// HYPOTHESIS: the builder's deactivateDescendantForce ignores the builder and calls deactivate() on the shared null article mediator.
extern "C" void fn_27_3B91BC(void*) {
    soSingletonHolder<soArticleMediatorNull>::getInstance()->deactivate();
}
}
#pragma auto_inline on

