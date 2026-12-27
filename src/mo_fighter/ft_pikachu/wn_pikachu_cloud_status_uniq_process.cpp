#define SO_STATUS_UNIQ_PROCESS_OUT_OF_LINE
#define SO_ARRAY_LINE_HIERARCHY_RENAMED // the unit also holds instance pools under that name
#define WN_PIKACHU_CLOUD_UNIT
#define FT_POOL_ROOT_NONPOLYMORPHIC // the class layouts of wn_pikachu_cloud.cpp
#define WN_WEAPON_BUILDER
#define FT_REL_LINK_EXTERN
#include <wn/wn_module_accesser_builder.h>
#include <wn/pikachu/wn_pikachu_cloud.h>
#include <so/so_module_accesser.h>
#include <so/status/so_status_module_impl.h>
#include <so/work/so_work_manage_module_impl.h>

void wnPikachuCloudStatusUniqProcessRegular::initStatus(soModuleAccesser* moduleAccesser) {
    dynamic_cast<wnPikachuCloud&>(moduleAccesser->getStageObject());
}

// Drops the next bolt once the interval of the bolts is over.
void wnPikachuCloudStatusUniqProcessRegular::execStatus(soModuleAccesser* moduleAccesser) {
    soWorkManageModule& workManage = moduleAccesser->getWorkManageModule();
    workManage.incInt(0x1000000B);
    int count = workManage.getInt(0x1000000B);
    if (count >= wnPikachuThunder::getThunderGenerateInterval()) {
        if (workManage.getInt(0x10000007) >= 1) {
            moduleAccesser->getGenerateArticleManageModule().generate(0, 0, false);
        }
        workManage.setInt(0, 0x1000000B);
    }
}

void wnPikachuCloudStatusUniqProcessRegular::execFixPos(soModuleAccesser* moduleAccesser) {
    dynamic_cast<wnPikachuCloud&>(moduleAccesser->getStageObject()).set_change_team();
}
