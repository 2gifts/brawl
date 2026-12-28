// Shared Final Smash camera distance and restoration of the fighter render state.
#define SO_STATUS_UNIQ_PROCESS_OUT_OF_LINE
#include <ft/ft_event_unit_instance.h> // before the event system headers (ft/ft_manager.h is included below)
#include <ft/snake/ft_snake_builder.h> // before the headers that use the builder's arrays
#include <ft/snake/ft_snake_status_uniq_process_final.h>
#include <cm/cm_camera_controller.h>
#include <cm/cm_controller_ai.h>
#include <ft/ft_manager.h>
#include <ft/ft_owner.h>
#include <gf/gf_camera.h>
#include <nw4r/g3d/g3d_scnmdl.h>
#include <so/effect/so_effect_module_impl.h>
#include <so/so_module_accesser.h>
#include <so/so_value_accesser.h>
#include <so/so_world.h>
#include <math.h>

extern float g_referenceFovDeg; // The field of view (30 degrees) the camera offsets were made for (HYPOTHESIS name).

void ftSnakeStatusUniqProcessFinalCommon::setCameraOffsetZ(
    soModuleAccesser* acc, float scale) {
    cmAIController* ai = g_cmAIController;
    gfCamera* camera = CameraController::getInstance()->getCameraInternal();
    if (ai || camera) {
        scale *= soValueAccesser::getConstantFloat(acc, 0xFB1, 0);
        float reference = static_cast<float>(tan(0.017453292f * g_referenceFovDeg));
        float tangent = static_cast<float>(tan(camera->unkD0));
        float correction = tangent <= 0.0f ? 1.0f : reference / tangent;
        scale *= correction;
        ai->setUserDistMin(scale);
    }
}

void ftSnakeStatusUniqProcessFinalCommon::exitStatusCommon(
    soModuleAccesser* acc, int next) {
    if (next < 0x133 && next >= 0x131) return;
    nw4r::g3d::ScnObj* node = acc->getModelModule().getScnMdl(false);
    if (node)
        node->SetPriorityDrawOpa(acc->getWorkManageModule().getInt(0x10000041));
    int ownerId = acc->getWorkManageModule().getInt(0x10000000);
    ftOwner* owner = ftManager::getInstance()->getOwner(ownerId);
    bool spycloak = owner->getSpycloak();
    soModelModule& model = acc->getModelModule();
    model.resetLayerType(spycloak == true
        ? gfSceneRoot::Layer_Effect_Fighter : gfSceneRoot::Layer_Ground_And_Chara);
    ftSnake* snake = dynamic_cast<ftSnake*>(&acc->getStageObject());
    if (snake) {
        snake->removeCallBack();
        float scaleZ = g_soWorld->m_8;
        acc->getModelModule().setScaleZ(scaleZ);
        acc->getEffectModule().ignoreScaleZ(false);
    }
}
