#include <mt/mt_prng.h>
#include <so/damage/so_damage_value_accesser.h>
#include <so/so_kinetic_energy_normal.h>
#include <so/so_module_accesser.h>
#include <so/so_value_accesser.h>
#include <types.h>
#include <wn/dedede/wn_dedede_follower.h>
#include <wn/dedede/wn_dedede_follower_status_uniq_process.h>
#include <so/so_slow.h>

void wnDededeFollowerStatusUniqProcess::initStatus(soModuleAccesser* moduleAccesser) {
    soParamAccesser* params = (soParamAccesser*)moduleAccesser->getWorkManageModule().getParamAccesser();
    switch (moduleAccesser->getStatusModule().getStatusKind()) {
    case 0:
        moduleAccesser->getWorkManageModule().setFloat(0.0f, 0x21000004);
    case 1: {
        int count = params->getParamInt(moduleAccesser, 0x5DC8, 0) + randi(params->getParamInt(moduleAccesser, 0x5DC9, 0));
        setChangeStatusCount(moduleAccesser, count);
        break;
    }
    case 6:
        moduleAccesser->getPostureModule().reverseLr();
        break;
    case 11:
    case 14:
        moduleAccesser->getWorkManageModule().offFlag(0x22000003);
        break;
    case 17:
        moduleAccesser->getWorkManageModule().setInt(0, 0x20000009);
        moduleAccesser->getWorkManageModule().offFlag(0x2200000E);
        moduleAccesser->getWorkManageModule().setFloat(params->getParamFloat(moduleAccesser, 0xFA6, 0), 0x21000009);
        moduleAccesser->getWorkManageModule().setFloat(params->getParamFloat(moduleAccesser, 0xFA7, 0), 0x2100000A);
        break;
    case 7:
        if (!moduleAccesser->getWorkManageModule().isFlag(0x22000004)) {
            float add = moduleAccesser->getWorkManageModule().getFloat(0x21000000);
            moduleAccesser->getWorkManageModule().addFloat(add, 0x21000004);
            if (moduleAccesser->getWorkManageModule().getFloat(0x21000004) >= params->getParamFloat(moduleAccesser, 0xFAB, 0)) {
                moduleAccesser->getWorkManageModule().onFlag(0x22000004);
            }
        }
        break;
    }
}

void wnDededeFollowerStatusUniqProcess::execStatus(soModuleAccesser* moduleAccesser) {
    if (moduleAccesser->getWorkManageModule().getInt(0x20000004) == 2) {
        return;
    }
    soParamAccesser* params = (soParamAccesser*)moduleAccesser->getWorkManageModule().getParamAccesser();
    switch (moduleAccesser->getStatusModule().getStatusKind()) {
    case 5: {
        if (moduleAccesser->getWorkManageModule().getInt(0x20000000) >= moduleAccesser->getWorkManageModule().getInt(0x20000001)) {
            changeStatus(moduleAccesser);
        }
        moduleAccesser->getWorkManageModule().addInt(1, 0x20000000);
        break;
    }
    case 17:
        if (moduleAccesser->getWorkManageModule().isFlag(0x2200000E)) {
            if (moduleAccesser->getWorkManageModule().getInt(0x20000009) < params->getParamInt(moduleAccesser, 0x5DC3, 0)) {
                moduleAccesser->getWorkManageModule().subInt(1, 0x2000000A);
                if (moduleAccesser->getWorkManageModule().getInt(0x2000000A) <= 0) {
                    float value = params->getParamFloat(moduleAccesser, 0xFA4, 0) +
                                  params->getParamFloat(moduleAccesser, 0xFA5, 0) * moduleAccesser->getWorkManageModule().getInt(0x20000009);
                    moduleAccesser->getWorkManageModule().setFloat(value, 0x21000008);
                    moduleAccesser->getWorkManageModule().onFlag(0x2200000D);
                    moduleAccesser->getWorkManageModule().addInt(1, 0x20000009);
                    moduleAccesser->getWorkManageModule().setInt(params->getParamInt(moduleAccesser, 0x5DC4, 0), 0x2000000A);
                }
            }
        }
        break;
    case 7:
        if (moduleAccesser->getWorkManageModule().getFloat(0x21000001) > 0.0f) {
            moduleAccesser->getWorkManageModule().subFloat(1.0f, 0x21000001);
        }
        break;
    }
    if (moduleAccesser->getWorkManageModule().getInt(0x10000004) > 0) {
        moduleAccesser->getWorkManageModule().subInt(1, 0x10000004);
        if (moduleAccesser->getWorkManageModule().getInt(0x10000004) == 0) {
            moduleAccesser->getWorkManageModule().onFlag(0x22000004);
        }
    }
}

void wnDededeFollowerStatusUniqProcess::execStop(soModuleAccesser* moduleAccesser) {
    if (moduleAccesser->getWorkManageModule().getInt(0x20000004) == 2 && moduleAccesser->getPostureModule().getLr() == -1.0f) {
        moduleAccesser->getModelModule().setNodeRotateY(4, 180.0f);
    }
}

void wnDededeFollowerStatusUniqProcess::execFixPos(soModuleAccesser* moduleAccesser) {
    switch (moduleAccesser->getStatusModule().getStatusKind()) {
    case 5:
        if (moduleAccesser->getGroundModule().isTouch(grCollStatus::TouchMask(6), 0)) {
            moduleAccesser->getStatusModule().changeStatusRequest(6, moduleAccesser);
            moduleAccesser->getWorkManageModule().addInt(1, 0x20000002);
        }
        break;
    case 7:
        if (moduleAccesser->getWorkManageModule().getFloat(0x21000001) <= 0.0f) {
            moduleAccesser->getStatusModule().changeStatusRequest(0x10, moduleAccesser);
        }
        break;
    }
    if (moduleAccesser->getWorkManageModule().getInt(0x20000004) == 2 && moduleAccesser->getPostureModule().getLr() == -1.0f) {
        moduleAccesser->getModelModule().setNodeRotateY(4, 180.0f);
    }
}

void wnDededeFollowerStatusUniqProcess::exitStatus(soModuleAccesser* moduleAccesser, int) {
    if (moduleAccesser->getWorkManageModule().getInt(0x20000004) != 2) {
        switch (moduleAccesser->getStatusModule().getStatusKind()) {
        case 6:
            soParamAccesser* params = (soParamAccesser*)moduleAccesser->getWorkManageModule().getParamAccesser();
            if (moduleAccesser->getWorkManageModule().getInt(0x20000002) >= params->getParamInt(moduleAccesser, 0x5DCA, 0)) {
                moduleAccesser->getWorkManageModule().onFlag(0x22000004);
            }
            break;
        }
    }
}

void wnDededeFollowerStatusUniqProcess::changeStatus(soModuleAccesser* moduleAccesser) {
    if (moduleAccesser->getWorkManageModule().getInt(0x20000004) == 0) {
        changeStatusWaddledee(moduleAccesser);
    } else if (moduleAccesser->getWorkManageModule().getInt(0x20000004) == 1) {
        changeStatusWaddledoo(moduleAccesser);
    }
}

void wnDededeFollowerStatusUniqProcess::changeStatusWaddledee(soModuleAccesser* moduleAccesser) {
    soParamAccesser* params = (soParamAccesser*)moduleAccesser->getWorkManageModule().getParamAccesser();
    int rate1 = params->getParamInt(moduleAccesser, 0x5DCB, 0);
    int rate2 = params->getParamInt(moduleAccesser, 0x5DC0, 0);
    int rate3 = params->getParamInt(moduleAccesser, 0x5DC1, 0);
    int rate4 = params->getParamInt(moduleAccesser, 0x5DCC, 0);
    int rate5 = params->getParamInt(moduleAccesser, 0x5DC2, 0);
    int value = randi(rate1 + rate2 + rate3 + rate4 + rate5);
    int status;
    if (value < rate1) {
        status = 1;
    } else if (value < rate1 + rate2) {
        status = 2;
    } else if (value < rate1 + rate2 + rate3) {
        status = 3;
    } else if (value < rate1 + rate2 + rate3 + rate4) {
        status = 4;
    } else {
        status = 5;
    }
    moduleAccesser->getWorkManageModule().setInt(status, 0x20000003);
    int count = params->getParamInt(moduleAccesser, 0x5DC8, 0) + randi(params->getParamInt(moduleAccesser, 0x5DC9, 0));
    setChangeStatusCount(moduleAccesser, count);
}

void wnDededeFollowerStatusUniqProcess::changeStatusWaddledoo(soModuleAccesser* moduleAccesser) {
    soParamAccesser* params = (soParamAccesser*)moduleAccesser->getWorkManageModule().getParamAccesser();
    int rate1 = params->getParamInt(moduleAccesser, 0x5DCB, 0);
    int rate4 = params->getParamInt(moduleAccesser, 0x5DCC, 0);
    int rate6 = params->getParamInt(moduleAccesser, 0x5DC5, 0);
    int value = randi(rate1 + rate4 + rate6);
    int status;
    if (value < rate1) {
        status = 1;
    } else if (value < rate1 + rate4) {
        status = 4;
    } else {
        status = 6;
    }
    moduleAccesser->getWorkManageModule().setInt(status, 0x20000003);
    int count = params->getParamInt(moduleAccesser, 0x5DC8, 0) + randi(params->getParamInt(moduleAccesser, 0x5DC9, 0));
    setChangeStatusCount(moduleAccesser, count);
}

void wnDededeFollowerStatusUniqProcess::setChangeStatusCount(soModuleAccesser* moduleAccesser, int count) {
    moduleAccesser->getWorkManageModule().setInt(count, 0x20000001);
    moduleAccesser->getWorkManageModule().setInt(0, 0x20000000);
}

wnDededeFollowerStatusUniqProcess g_wnDededeFollowerStatusUniqProcess;
