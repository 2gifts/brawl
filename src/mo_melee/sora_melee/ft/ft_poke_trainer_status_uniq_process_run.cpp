#include <so/motion/so_motion_change_param.h>
#include <so/kinetic/so_kinetic_module_impl.h>
#include <so/link/so_link_module_impl.h>
#include <so/so_external_value_accesser.h>
#include <so/so_value_accesser.h>
#include <so/motion/so_motion_module_impl.h>
#include <so/so_module_accesser.h>
#include <so/work/so_work_manage_module_impl.h>
#include <so/status/so_status_module_impl.h>
#include <types.h>

static inline float runAbs(float x) { double r = __fabs(x); return r; }

class ftPokeTrainerStatusUniqProcessRun : public soStatusUniqProcess {
public:
    virtual ~ftPokeTrainerStatusUniqProcessRun() { }
    virtual void initStatus(soModuleAccesser* moduleAccesser);
    virtual void execStatus(soModuleAccesser* moduleAccesser);
    virtual void execFixPos(soModuleAccesser* moduleAccesser);
    virtual void exitStatus(soModuleAccesser* moduleAccesser, int);
};

ftPokeTrainerStatusUniqProcessRun g_ftPokeTrainerStatusUniqProcessRun;

// Constants from module rodata (lbl_27_rodata_7C48).
static const float kRunTable[3] = { -1.0f, 1.0f, 0.0f };

void ftPokeTrainerStatusUniqProcessRun::initStatus(soModuleAccesser* moduleAccesser) {
    const float* table = kRunTable;
    float value = moduleAccesser->getWorkManageModule().getFloat(0x11000016);
    float choice = (value < table[2]) ? table[0] : table[1];
    moduleAccesser->getWorkManageModule().setFloat(choice, 0x11000019);

    soMotionChangeParam param;
    param.m_kind = (table[0] == choice) ? 0x1d7 : 0x1d6;
    param.m_frame = table[2];
    param.m_rate = table[1];
    param._12 = 0;
    param._13 = 0;
    param._14 = 0;
    param._15 = 0;
    moduleAccesser->getMotionModule().changeMotionRequest(&param);

    moduleAccesser->getWorkManageModule().setFloat(table[2], 0x11000018);
}

void ftPokeTrainerStatusUniqProcessRun::execStatus(soModuleAccesser* moduleAccesser) {
}

// Stops the run (status 0x120) when the trainer has reached the point to turn around or wait.
void ftPokeTrainerStatusUniqProcessRun::execFixPos(soModuleAccesser* moduleAccesser) {
    float lr = moduleAccesser->getWorkManageModule().getFloat(0x11000019);
    float distance = moduleAccesser->getWorkManageModule().getFloat(0x1100001b);
    float direction = moduleAccesser->getWorkManageModule().getFloat(0x11000016);
    float wallDistance = moduleAccesser->getWorkManageModule().getFloat(0x1100001e);
    bool stop = false;
    if (runAbs(distance) < soValueAccesser::getConstantFloat(moduleAccesser, 4005, 0)) {
        stop = true;
    }
    if (direction * lr < 0.0f) {
        stop = true;
    }
    if (stop == true) {
        if (runAbs(distance) < moduleAccesser->getWorkManageModule().getFloat(0x11000020)) {
            StageObject* parent = moduleAccesser->getLinkModule().getParent(6);
            if (parent != nullptr) {
                Vec2f parentSpeed =
                    soExternalValueAccesser::getKineticModule(parent)->getSumSpeed(soKineticEnergy::AttributeFlag(1));
                if (parentSpeed.m_x * parentSpeed.m_x + parentSpeed.m_y * parentSpeed.m_y > 0.25f) {
                    Vec2f speed = moduleAccesser->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(1));
                    if (speed.m_x * parentSpeed.m_x > 0.0f) {
                        stop = false;
                    }
                }
            }
        }
    }
    if (runAbs(wallDistance) < soValueAccesser::getConstantFloat(moduleAccesser, 4005, 0)) {
        if (lr == moduleAccesser->getWorkManageModule().getFloat(0x1100001f)) {
            stop = true;
        }
    } else {
        float range = soValueAccesser::getConstantFloat(moduleAccesser, 4005, 0);
        if (moduleAccesser->getGroundModule().isNearCliff(lr, range, 0) == true) {
            stop = true;
        }
    }
    if (stop == true) {
        moduleAccesser->getStatusModule().changeStatusRequest(0x120, moduleAccesser);
    }
}

void ftPokeTrainerStatusUniqProcessRun::exitStatus(soModuleAccesser* moduleAccesser, int) {
    moduleAccesser->getPostureModule().setLr(0.0f);
}
