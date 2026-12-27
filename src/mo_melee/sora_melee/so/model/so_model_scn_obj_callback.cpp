#include <so/model/so_model_module_impl.h>
#include <so/model/so_model_scn_obj_callback.h>
#include <types.h>

void ScnObj_EnableCallbackTiming(nw4r::g3d::ScnObj* obj, u32 timing);
void ScnObj_EnableCallbackExecOp(nw4r::g3d::ScnObj* obj, u32 flag);

soModelModuleScnObjCallback::soModelModuleScnObjCallback(soModelModuleImpl* modelModule) : m_modelModule(modelModule) { }

soModelModuleScnObjCallback::~soModelModuleScnObjCallback() { }

void soModelModuleScnObjCallback::SetCallbackCondition(nw4r::g3d::ScnObj* obj) {
    ScnObj_EnableCallbackTiming(obj, nw4r::g3d::ScnObj::CALLBACK_TIMING_C);
    ScnObj_EnableCallbackExecOp(obj, 1);
    ScnObj_EnableCallbackExecOp(obj, 4);
}

void soModelModuleScnObjCallback::ExecCallback_CALC_VIEW(nw4r::g3d::ScnObj::Timing timing, nw4r::g3d::ScnObj* obj, u32 param, void* info) {
    switch (timing) {
        case nw4r::g3d::ScnObj::CALLBACK_TIMING_A:
            m_modelModule->calcViewCallbackPre(static_cast<nw4r::math::MTX34*>(info));
            break;
        case nw4r::g3d::ScnObj::CALLBACK_TIMING_C:
            m_modelModule->calcViewCallbackPost(static_cast<nw4r::math::MTX34*>(info));
            break;
    }
}
