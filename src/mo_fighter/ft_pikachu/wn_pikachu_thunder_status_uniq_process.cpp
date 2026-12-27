#define WN_PIKACHU_THUNDER_UNIT
#define WN_WEAPON_BUILDER
#define FT_REL_LINK_EXTERN
#include <wn/wn_module_accesser_builder.h>
#include <wn/pikachu/wn_pikachu_thunder.h>
#include <so/so_module_accesser.h>
#include <so/work/so_work_manage_module_impl.h>
#include <so/status/so_status_module_impl.h>
#include <so/ground/so_ground_module_impl.h>
#include <so/kinetic/so_kinetic_module_impl.h>
#include <so/posture/so_posture_module_simple.h>
#include <so/so_value_accesser.h>
#include <ft/ft_common_data_accesser.h>
#include <math.h>

void wnPikachuThunderStatusUniqProcessRegular::initStatus(soModuleAccesser* moduleAccesser) {
    moduleAccesser->getWorkManageModule().offFlag(0x12000004);
}

// The bolt falls with the speed of its kinetic energy: its upper end follows it, its lower end follows once it is long enough.
// When it reaches the ground, the end position of the chain is recorded and the effect of the cloud is called.
// HYPOTHESIS: work flag 0x12000004 is set once the bolt left its start; the work float 0x11000005 is the fallen length.
void wnPikachuThunderStatusUniqProcessRegular::execMapCorrection(soModuleAccesser* moduleAccesser) {
    bool deactivate = false;
    wnPikachuThunder& thunder = dynamic_cast<wnPikachuThunder&>(moduleAccesser->getStageObject());
    soGroundModule& ground = moduleAccesser->getGroundModule();
    soPostureModule& posture = moduleAccesser->getPostureModule();
    soWorkManageModule& workManage = moduleAccesser->getWorkManageModule();
    float direction = workManage.getFloat(0x11000004);
    float modelSize = wnPikachuThunder::getThunderModelSize();
    if (workManage.isFlag(0x12000004) && !workManage.isFlag(0x12000003)) {
        if ((direction >= 0.0f && ground.isTouch(8, 0)) || (direction < 0.0f && ground.isTouch(1, 0))) {
            Vec2f touchPos;
            if (direction >= 0.0f) {
                touchPos = ground.getTouchPos(8, 0);
            } else {
                touchPos = ground.getTouchPos(1, 0);
            }
            thunder.rec_end_pos(touchPos.m_y);
            ground.setCorrect(soGroundShapeImpl::Correct_None, 0);
            wnPikachuCloud* cloud = thunder.get_cloud();
            if (cloud) {
                float z = ground.getZ();
                float y = touchPos.m_y;
                Vec3f hitPos;
                hitPos.m_x = touchPos.m_x;
                hitPos.m_y = y;
                hitPos.m_z = z;
                cloud->call_ground_hit_effect(&hitPos);
            }
        }
    }
    bool isLast = workManage.isFlag(0x12000003);
    float endPos = workManage.getFloat(0x11000003);
    float top = workManage.getFloat(0x11000001);
    float bottom = workManage.getFloat(0x11000002);
    float speedY = moduleAccesser->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(-1)).m_y;
    top += speedY;
    if (isLast) {
        if (direction >= 0.0f && top < endPos) {
            top = endPos;
        } else if (direction < 0.0f && top > endPos) {
            top = endPos;
        }
    }
    float fallen = workManage.getFloat(0x11000005) + (float)fabs(speedY);
    workManage.setFloat(fallen, 0x11000005);
    if (fallen >= modelSize) {
        bottom += speedY;
    }
    if (isLast) {
        if (direction >= 0.0f) {
            if (top < endPos) {
                top = endPos;
            }
            if (bottom < endPos) {
                bottom = endPos;
            }
            if (!(top < bottom)) {
                deactivate = true;
            }
        } else {
            if (top > endPos) {
                top = endPos;
            }
            if (bottom > endPos) {
                bottom = endPos;
            }
            if (!(top > bottom)) {
                deactivate = true;
            }
        }
    }
    workManage.setFloat(top, 0x11000001);
    workManage.setFloat(bottom, 0x11000002);
    Vec3f position = posture.getPos();
    position.m_y = top;
    posture.setPos(&position);
    if (!workManage.isFlag(0x12000004)) {
        const float* param = *(const float* const*)((const u8*)g_ftCommonDataAccesser.getData(Fighter_Pikachu) + 0x88);
        if (fallen >= (float)fabs(param[0] * param[1])) {
            workManage.onFlag(0x12000004);
            ground.setCorrect(soGroundShapeImpl::Correct_Air, 0);
        }
    }
    if (deactivate) {
        thunder.deactivate(false);
    }
}
