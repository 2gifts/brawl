#include <mt/mt_prng.h>
#include <so/damage/so_damage_value_accesser.h>
#include <so/so_kinetic_energy_normal.h>
#include <so/so_module_accesser.h>
#include <so/so_value_accesser.h>
#include <types.h>
#include <wn/dedede/wn_dedede_follower.h>
#include <wn/dedede/wn_dedede_follower_status_uniq_process.h>
#include <so/so_slow.h>

void wnDededeFollowerStatusUniqProcessFinal::initStatus(soModuleAccesser* moduleAccesser) {
    soParamAccesser* params = (soParamAccesser*)moduleAccesser->getWorkManageModule().getParamAccesser();
    switch (moduleAccesser->getStatusModule().getStatusKind()) {
    case 0x13:
        moduleAccesser->getPostureModule().reverseLr();
        moduleAccesser->getWorkManageModule().setFloat(params->getParamFloat(moduleAccesser, 0xFB8, 0), 0x21000007);
        break;
    case 0x14:
        moduleAccesser->getWorkManageModule().offFlag(0x22000003);
        break;
    case 0x15:
        moduleAccesser->getWorkManageModule().setInt(params->getParamInt(moduleAccesser, 0x5DCD, 0), 0x20000005);
        break;
    case 0x16: {
        float chance = params->getParamFloat(moduleAccesser, 0xFBA, 0);
        if (randf() < chance) {
            Vec3f pos = moduleAccesser->getPostureModule().getPos();
            if (pos.m_x * moduleAccesser->getPostureModule().getLr() > 0.0f) {
                moduleAccesser->getWorkManageModule().onFlag(0x22000008);
            }
        }
        break;
    }
    case 0x17:
        if (!moduleAccesser->getWorkManageModule().isFlag(0x22000004)) {
            float damage = moduleAccesser->getWorkManageModule().getFloat(0x21000000);
            moduleAccesser->getWorkManageModule().addFloat(damage, 0x21000004);
            if (moduleAccesser->getWorkManageModule().getFloat(0x21000004) >= params->getParamFloat(moduleAccesser, 0xFAB, 0)) {
                moduleAccesser->getWorkManageModule().onFlag(0x22000004);
            }
        }
        break;
    }
}

void wnDededeFollowerStatusUniqProcessFinal::execStatus(soModuleAccesser* moduleAccesser) {
    if (moduleAccesser->getWorkManageModule().getInt(0x20000004) != 2) {
        updateJumpCheckCount(moduleAccesser);
        switch (moduleAccesser->getStatusModule().getStatusKind()) {
        case 0x12:
        case 0x13:
        case 0x16:
            checkJump(moduleAccesser);
            break;
        case 0x17:
            if (moduleAccesser->getWorkManageModule().getFloat(0x21000001) > 0.0f) {
                moduleAccesser->getWorkManageModule().subFloat(1.0f, 0x21000001);
            }
            break;
        }
    }
    if (moduleAccesser->getWorkManageModule().getInt(0x10000004) > 0) {
        moduleAccesser->getWorkManageModule().subInt(1, 0x10000004);
        if (moduleAccesser->getWorkManageModule().getInt(0x10000004) == 0) {
            moduleAccesser->getWorkManageModule().onFlag(0x22000004);
        }
    }
}

void wnDededeFollowerStatusUniqProcessFinal::execStop(soModuleAccesser* moduleAccesser) {
    if (moduleAccesser->getWorkManageModule().getInt(0x20000004) == 2 && moduleAccesser->getPostureModule().getLr() == -1.0f) {
        moduleAccesser->getModelModule().setNodeRotateY(4, 180.0f);
    }
}

void wnDededeFollowerStatusUniqProcessFinal::execFixPos(soModuleAccesser* moduleAccesser) {
    if (moduleAccesser->getWorkManageModule().getInt(0x20000004) != 2) {
        switch (moduleAccesser->getStatusModule().getStatusKind()) {
        case 0x17:
            if (moduleAccesser->getWorkManageModule().getFloat(0x21000001) <= 0.0f) {
                moduleAccesser->getWorkManageModule().onFlag(0x2200000B);
                moduleAccesser->getStatusModule().changeStatusRequest(0x15, moduleAccesser);
            }
            break;
        }
        if (moduleAccesser->getGroundModule().isTouch(grCollStatus::TouchMask(6), 0)) {
            switch (moduleAccesser->getStatusModule().getStatusKind()) {
            case 0x12:
                moduleAccesser->getStatusModule().changeStatusRequest(0x13, moduleAccesser);
                moduleAccesser->getWorkManageModule().addInt(1, 0x20000002);
                break;
            case 0x14:
                moduleAccesser->getWorkManageModule().onFlag(0x22000007);
                break;
            }
            if (moduleAccesser->getStatusModule().getStatusKind() != 0x12) {
                soKineticEnergyNormal& energy = dynamic_cast<soKineticEnergyNormal&>(*moduleAccesser->getKineticModule().getEnergy(0));
                energy.m_speed = Vec2f(0.0f, energy.getSpeed().m_y);
            }
            moduleAccesser->getWorkManageModule().onFlag(0x22000009);
            moduleAccesser->getWorkManageModule().subInt(1, 0x20000006);
            if (moduleAccesser->getWorkManageModule().getInt(0x20000006) <= 0) {
                moduleAccesser->getWorkManageModule().onFlag(0x22000004);
            }
        }
    } else if (moduleAccesser->getPostureModule().getLr() == -1.0f) {
        moduleAccesser->getModelModule().setNodeRotateY(4, 180.0f);
    }
}

void wnDededeFollowerStatusUniqProcessFinal::exitStatus(soModuleAccesser* moduleAccesser, int nextStatus) {
    if (moduleAccesser->getStatusModule().getStatusKind() != 0x14) {
        moduleAccesser->getWorkManageModule().offFlag(0x22000007);
    }
    if (moduleAccesser->getStatusModule().getStatusKind() != 0x16) {
        moduleAccesser->getWorkManageModule().offFlag(0x22000008);
    }
    moduleAccesser->getWorkManageModule().offFlag(0x22000009);
    if (nextStatus != 0x15) {
        moduleAccesser->getWorkManageModule().offFlag(0x2200000B);
    }
}

void wnDededeFollowerStatusUniqProcessFinal::updateJumpCheckCount(soModuleAccesser* moduleAccesser) {
    soParamAccesser* params = (soParamAccesser*)moduleAccesser->getWorkManageModule().getParamAccesser();
    moduleAccesser->getWorkManageModule().subInt(1, 0x20000005);
    if (moduleAccesser->getWorkManageModule().getInt(0x20000005) <= 0) {
        moduleAccesser->getWorkManageModule().onFlag(0x22000006);
        moduleAccesser->getWorkManageModule().setInt(params->getParamInt(moduleAccesser, 0x5DCD, 0), 0x20000005);
        if (moduleAccesser->getWorkManageModule().getInt(0x20000003) == 4) {
            moduleAccesser->getWorkManageModule().setInt(0, 0x20000003);
        }
    }
}

void wnDededeFollowerStatusUniqProcessFinal::checkJump(soModuleAccesser* moduleAccesser) {
    soParamAccesser* params = (soParamAccesser*)moduleAccesser->getWorkManageModule().getParamAccesser();
    if (moduleAccesser->getWorkManageModule().isFlag(0x22000006)) {
        float chance = params->getParamFloat(moduleAccesser, 0xFB9, 0);
        if (randf() < chance) {
            moduleAccesser->getWorkManageModule().setInt(4, 0x20000003);
        }
        moduleAccesser->getWorkManageModule().offFlag(0x22000006);
    }
}

wnDededeFollowerStatusUniqProcessFinal g_wnDededeFollowerStatusUniqProcessFinal;
