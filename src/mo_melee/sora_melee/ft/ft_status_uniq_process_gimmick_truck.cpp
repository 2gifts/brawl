#define SO_STATUS_UNIQ_PROCESS_OUT_OF_LINE
#include <ft/ft_status_uniq_process_gimmick.h>
#include <so/kinetic/so_kinetic_module_impl.h>
#include <so/posture/so_posture_module_simple.h>
#include <so/so_kinetic_energy_normal.h>
#include <so/so_module_accesser.h>
#include <so/so_value_accesser.h>
#include <so/status/so_status_module_impl.h>
#include <so/work/so_work_manage_module_impl.h>
#include <types.h>

void ftStatusUniqProcessGimmickTruck::initStatus(soModuleAccesser* moduleAccesser) {
    ftStatusUniqProcessGimmick::initStatus(moduleAccesser);
    Vec3f pos = moduleAccesser->getPostureModule().getPos();
    soGimmickTruckEventArgs_In args(pos);
    presentEvent(&args, moduleAccesser);
    pos.set(args.m_pos.m_x, args.m_pos.m_y, pos.m_z);
    moduleAccesser->getPostureModule().setPos(&pos);
    moduleAccesser->getWorkManageModule().onFlag(0x1200003C);
    float value = soValueAccesser::getConstantFloat(moduleAccesser, 0xD2E, 0);
    moduleAccesser->getWorkManageModule().setFloat(value, 0x11000012);
}

void ftStatusUniqProcessGimmickTruck::execStatus(soModuleAccesser* moduleAccesser) {
    soGimmickTruckEventArgs_Ride args;
    args.m_stick.m_x = moduleAccesser->getControllerModule().getStickX();
    args.m_stick.m_y = moduleAccesser->getControllerModule().getStickY();
    presentEvent(&args, moduleAccesser);
}

void ftStatusUniqProcessGimmickTruck::exitStatus(soModuleAccesser* moduleAccesser, int next) {
    if (next == 11) {
        Vec2f speed(moduleAccesser->getWorkManageModule().getFloat(0x21000004), moduleAccesser->getWorkManageModule().getFloat(0x21000005));
        soKineticEnergyNormal& normal = dynamic_cast<soKineticEnergyNormal&>(*moduleAccesser->getKineticModule().getEnergy(3));
        normal.m_speed = speed;
        normal.enable();
        soGimmickTruckEventArgs_Exit args;
        presentEvent(&args, moduleAccesser);
    }
    moduleAccesser->getVisibilityModule().setWhole(true);
    ftStatusUniqProcessGimmick::exitStatus(moduleAccesser, next);
}

void ftStatusUniqProcessGimmickTruck::notifyEvent(soGimmickEventArgs* eventInfo, soModuleAccesser* moduleAccesser) {
    if (eventInfo->m_kind <= 0x1B || eventInfo->m_kind >= 0x22) {
        ftStatusUniqProcessGimmick::notifyEvent(eventInfo, moduleAccesser);
    } else {
        switch (eventInfo->m_kind) {
        case Gimmick::Truck_Event_Start_Run:
            moduleAccesser->getWorkManageModule().onFlag(0x22000010);
            break;
        case Gimmick::Truck_Event_Pos: {
            soGimmickTruckEventArgs* args = static_cast<soGimmickTruckEventArgs*>(eventInfo);
            Vec3f pos = moduleAccesser->getPostureModule().getPos();
            moduleAccesser->getWorkManageModule().setFloat(args->m_pos.m_x - pos.m_x, 0x21000004);
            moduleAccesser->getWorkManageModule().setFloat(args->m_pos.m_y - pos.m_y, 0x21000005);
            pos.m_x = args->m_pos.m_x;
            pos.m_y = args->m_pos.m_y;
            moduleAccesser->getPostureModule().setPos(&pos);
            break;
        }
        case Gimmick::Truck_Event_Crash:
            moduleAccesser->getWorkManageModule().offFlag(0x22000010);
            moduleAccesser->getStatusModule().changeStatusRequest(0x49, moduleAccesser);
            break;
        }
    }
}
