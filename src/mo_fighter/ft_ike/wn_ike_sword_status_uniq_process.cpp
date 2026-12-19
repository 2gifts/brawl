#define MT_VEC3F_CTOR_NOINLINE
#include <wn/ike/wn_ike_sword_status_uniq_process.h>
#include <so/so_module_accesser.h>
#include <so/so_value_accesser.h>
#include <types.h>

void wnIkeSwordStatusUniqProcess::initStatus(soModuleAccesser* moduleAccesser) {
    switch (moduleAccesser->getStatusModule().getStatusKind()) {
    case 3: {
        Vec3f rot = moduleAccesser->getModelModule().getNodeRotate(3);
        rot.m_x = moduleAccesser->getWorkManageModule().getFloat(0x21000007);
        moduleAccesser->getModelModule().setNodeRotate(3, &rot);
        break;
    }
    }
}

void wnIkeSwordStatusUniqProcess::execStatus(soModuleAccesser* moduleAccesser) {
    soParamAccesser* params = static_cast<soParamAccesser*>(moduleAccesser->getWorkManageModule().getParamAccesser());
    switch (moduleAccesser->getStatusModule().getStatusKind()) {
    case 3: {
        Vec3f position = moduleAccesser->getPostureModule().getPos();
        float quadratic = moduleAccesser->getWorkManageModule().getFloat(0x21000002);
        float linear = moduleAccesser->getWorkManageModule().getFloat(0x21000003);
        float constant = moduleAccesser->getWorkManageModule().getFloat(0x21000004);
        float progress;
        if (moduleAccesser->getWorkManageModule().isFlag(0x22000000)) {
            progress = moduleAccesser->getWorkManageModule().getFloat(0x21000006);
            progress += moduleAccesser->getWorkManageModule().getFloat(0x21000005);
            moduleAccesser->getWorkManageModule().setFloat(progress, 0x21000006);
        } else {
            position.m_x += moduleAccesser->getWorkManageModule().getFloat(0x21000005);
            progress = position.m_x;
        }
        position.m_y = constant + (progress * (quadratic * progress) + linear * progress);
        moduleAccesser->getPostureModule().setPos(&position);
        Vec3f rotation = moduleAccesser->getModelModule().getNodeRotate(3);
        float angle = moduleAccesser->getWorkManageModule().getFloat(0x21000007);
        angle += params->getParamFloat(moduleAccesser, 4000, 0);
        if (angle > 360.0f) {
            angle -= 360.0f;
        } else if (angle < 0.0f) {
            angle += 360.0f;
        }
        rotation.m_x = angle;
        moduleAccesser->getModelModule().setNodeRotate(3, &rotation);
        moduleAccesser->getWorkManageModule().setFloat(angle, 0x21000007);
        break;
    }
    }
}

void wnIkeSwordStatusUniqProcess::execFixPos(soModuleAccesser*) { }

void wnIkeSwordStatusUniqProcess::execStop(soModuleAccesser* moduleAccesser) {
    Vec3f rot = moduleAccesser->getModelModule().getNodeRotate(3);
    rot.m_x = moduleAccesser->getWorkManageModule().getFloat(0x21000007);
    moduleAccesser->getModelModule().setNodeRotate(3, &rot);
}

wnIkeSwordStatusUniqProcess::~wnIkeSwordStatusUniqProcess() { }

// The status unique process of the sword (slot 3). HYPOTHESIS: unknown status.
wnIkeSwordStatusUniqProcess g_wnIkeSwordStatusUniqProcessUnk3;
