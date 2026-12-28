// Save normal draw priority and activate the Final Smash photo and depth-scale policy.
#define SO_STATUS_UNIQ_PROCESS_OUT_OF_LINE
#include <ft/snake/ft_snake_builder.h> // before the headers that use the builder's arrays
#include <ft/snake/ft_snake_status_uniq_process_final.h>
#include <nw4r/g3d/g3d_scnmdl.h>
#include <so/so_module_accesser.h>
#include <so/so_value_accesser.h>
#include <so/posture/so_posture_module_impl.h>
#include <so/work/so_work_manage_module_impl.h>

ftSnakeStatusUniqProcessFinalEntry g_ftSnakeStatusUniqProcessFinalEntry;
void ftSnakeStatusUniqProcessFinalEntry::initStatus(soModuleAccesser* acc) {
    acc->getPostureModule().setScale(1.0f);
    ftSnake* snake = dynamic_cast<ftSnake*>(&acc->getStageObject());
    if (snake) {
        snake->addCallback();
        acc->getModelModule().setScaleZ(1.0f);
        acc->getEffectModule().ignoreScaleZ(true);
        nw4r::g3d::ScnObj* node =
            acc->getModelModule().getScnMdl(false);
        if (node) {
            acc->getWorkManageModule().setInt(node->m_priorityDrawOpa, 0x10000041);
            node->SetPriorityDrawOpa(0xFF);
        }
        acc->getModelModule().resetLayerType(gfSceneRoot::Layer_Effect_Fighter);
    }
}
void ftSnakeStatusUniqProcessFinalEntry::execFixPosCounter(soModuleAccesser* acc) {
    acc->getWorkManageModule().incInt(0x20000002);
}
void ftSnakeStatusUniqProcessFinalEntry::execFixPos(soModuleAccesser* acc) {
    soWorkManageModule& entryWork = acc->getWorkManageModule();
    int maximum = soValueAccesser::getConstantInt(acc, 24000, 0);
    int count = entryWork.getInt(0x20000002);
    if (count <= maximum) {
        soWorkManageModule& work = acc->getWorkManageModule();
        float duration = static_cast<float>(soValueAccesser::getConstantInt(acc, 24000, 0));
        float elapsed = static_cast<float>(work.getInt(0x20000002));
        float cameraScale = elapsed / duration;
        ftSnakeStatusUniqProcessFinalCommon::setCameraOffsetZ(acc, cameraScale);
    }
}
void ftSnakeStatusUniqProcessFinalEntry::exitStatus(soModuleAccesser* acc, int next) {
    ftSnakeStatusUniqProcessFinalCommon::exitStatusCommon(acc, next);
}
