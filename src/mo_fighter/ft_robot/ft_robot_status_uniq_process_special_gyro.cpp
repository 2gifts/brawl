#define SO_STATUS_UNIQ_PROCESS_OUT_OF_LINE
// BYTES: the launch speed is scaled in place through the shared paired-single Vec3fScale, in the register form that
// scales x/y in place.
#define MT_VEC3F_SCALE_XY_IN_PLACE
#include <ft/robot/ft_robot_status_uniq_process_special_gyro.h>
#include <ft/robot/ft_robot_link_event.h>
#include <ft/ft_common_data_accesser.h>
#include <it/it_gen_archive.h>
#include <it/it_manager.h>
#include <so/article/so_generate_article_manage_module.h>
#include <so/so_module_accesser.h>
#include <so/so_value_accesser.h>

// Work variables (HYPOTHESIS names, from how the statuses use them):
//   float 0x11000014  gyro charge; grows by 1 per frame while charging, the gyro is ready once it reaches const 0xfcf
//   float 0x21000004  set to const 0xfcf on entry
//   int   0x20000001 / 0x20000002  motion kinds of the two hands, chosen by how many gyros are already out
//   flag  0x22000011  the gyro item still has to be created   0x22000013  the stage already holds the maximum gyros

// HYPOTHESIS: the two item generation sheet records (level 0 and 1) the original constructs before the status process; nothing reads them.
static itGenSheetKind s_genSheetKind0(static_cast<Stages::srStageKind>(0xff), 0);
static itGenSheetKind s_genSheetKind1(static_cast<Stages::srStageKind>(0xff), 1);

static soGenerateArticleManageModule& getArticles(soModuleAccesser* acc) {
    return *static_cast<soGenerateArticleManageModule*>(acc->m_enumerationStart->m_generateArticleManageModule);
}

void ftRobotStatusUniqProcessSpecialGyro::initStatus(soModuleAccesser* moduleAccesser) {
    switch (moduleAccesser->getStatusModule().getStatusKind()) {
    case 0x115: {
        moduleAccesser->getWorkManageModule().setFloat(soValueAccesser::getConstantFloat(moduleAccesser, 0xfcf, 0), 0x21000004);
        s32 taskId = moduleAccesser->getStageObject().m_taskId;
        itManager* manager = itManager::getInstance();
        int gyros = manager->getItemNum(static_cast<itKind>(0x57), 0, taskId, -1);
        if (gyros < soValueAccesser::getConstantInt(moduleAccesser, 0x5dc7, 0)) {
            moduleAccesser->getWorkManageModule().setInt(0x1da, 0x20000001);
            moduleAccesser->getWorkManageModule().setInt(0x1e0, 0x20000002);
        } else {
            moduleAccesser->getWorkManageModule().setInt(0x1db, 0x20000001);
            moduleAccesser->getWorkManageModule().setInt(0x1e1, 0x20000002);
            moduleAccesser->getWorkManageModule().onFlag(0x22000013);
        }
        break;
    }
    case 0x11b: {
        ftRobotGyroLinkEvent event(0x839);
        moduleAccesser->getLinkModule().sendEventNodes(-1, event, 0);
        break;
    }
    case 0x11c: {
        ftRobotGyroLinkEvent event(0x83a);
        moduleAccesser->getLinkModule().sendEventNodes(-1, event, 0);
        break;
    }
    case 0x11d: {
        ftRobotGyroLinkEvent event(0x83b);
        moduleAccesser->getLinkModule().sendEventNodes(-1, event, 0);
        if (moduleAccesser->getWorkManageModule().isFlag(0x22000013)) {
            moduleAccesser->getWorkManageModule().setInt(0x1df, 0x20000001);
            moduleAccesser->getWorkManageModule().setInt(0x1e5, 0x20000002);
        } else {
            moduleAccesser->getWorkManageModule().setInt(0x1de, 0x20000001);
            moduleAccesser->getWorkManageModule().setInt(0x1e4, 0x20000002);
        }
        moduleAccesser->getEffectModule().removeCommon(0x1a);
        break;
    }
    }
}

// The gyro charge grows while the move is charged.
void ftRobotStatusUniqProcessSpecialGyro::execStatus(soModuleAccesser* moduleAccesser) {
    switch (moduleAccesser->getStatusModule().getStatusKind()) {
    case 0x11b:
        if (moduleAccesser->getWorkManageModule().getFloat(0x11000014) < soValueAccesser::getConstantFloat(moduleAccesser, 0xfcf, 0)) {
            moduleAccesser->getWorkManageModule().addFloat(1.0f, 0x11000014);
            moduleAccesser->getWorkManageModule().getFloat(0x11000014);
        }
        break;
    }
}

// Throwing the gyro: creates the gyro item at the hand node, scaled with the fighter, and launches it with a speed
// that grows with the charge.
void ftRobotStatusUniqProcessSpecialGyro::execFixPos(soModuleAccesser* moduleAccesser) {
    switch (moduleAccesser->getStatusModule().getStatusKind()) {
    case 0x11d:
        if (moduleAccesser->getWorkManageModule().isFlag(0x22000011)) {
            float lr = moduleAccesser->getPostureModule().getLr();
            Vec3f offset(lr * soValueAccesser::getConstantFloat(moduleAccesser, 0xfd2, 0), soValueAccesser::getConstantFloat(moduleAccesser, 0xfd3, 0), 0.0f);
            Vec3f handPos = moduleAccesser->getModelModule().getNodeGlobalPosition(0xa2, &offset, false, false);
            Vec3f safePos(moduleAccesser->getGroundModule().getCenterPos(0).m_x, moduleAccesser->getGroundModule().getCenterPos(0).m_y, moduleAccesser->getGroundModule().getZ());
            BaseItem* gyro = itManager::getInstance()->createBaseItem(&safePos, &handPos, lr, static_cast<itKind>(0x57), 0,
                                                                        moduleAccesser->getStageObject().getTaskId(), moduleAccesser->getStageObject().getTaskId(),
                                                                        &moduleAccesser->getResourceModule(), 1,
                                                                        moduleAccesser->getResourceModule().getResourceIdAccesser()->getMdlResId(), 0, 0xffff, 0x14);
            if (gyro != NULL) {
                Vec3f speed(0.0f, 0.0f, 0.0f);
                float charge = moduleAccesser->getWorkManageModule().getFloat(0x11000014);
                speed.m_x = soValueAccesser::getConstantFloat(moduleAccesser, 0xfd0, 0) + charge * soValueAccesser::getConstantFloat(moduleAccesser, 0xfd1, 0);
                Vec3fScale(&speed, &speed, lr);
                gyro->setOwnerScale(moduleAccesser->getPostureModule().getScale());
                gyro->updateNodeSRT();
                gyro->action(0, charge);
                gyro->throwAttack(lr, &speed, 1.0f);
            }
            moduleAccesser->getWorkManageModule().setFloat(0.0f, 0x11000014);
            moduleAccesser->getWorkManageModule().offFlag(0x22000011);
        }
        break;
    }
}

void ftRobotStatusUniqProcessSpecialGyro::exitStatus(soModuleAccesser* moduleAccesser, int nextStatus) {
    switch (nextStatus) {
    case 0x0:
    case 0xe:
    case 0x1f:
    case 0x20:
        // Leaving for a plain ground/air status keeps the ready glow while the gyro is fully charged.
        if (moduleAccesser->getWorkManageModule().getFloat(0x11000014) >= soValueAccesser::getConstantFloat(moduleAccesser, 0xfcf, 0)) {
            moduleAccesser->getEffectModule().reqCommon(0x1a, 0.0f);
        }
        break;
    case 0x11b:
    case 0x11c:
    case 0x11d:
        // Moving on to another gyro status keeps the articles (the original jumps past the cleanup).
        goto done;
    default:
        moduleAccesser->getEffectModule().removeCommon(0x1a);
        moduleAccesser->getWorkManageModule().setFloat(0.0f, 0x11000014);
        break;
    }
    // The articles tied to the gyro move are removed from the data record's article ids.
    u8* data = reinterpret_cast<u8*>(g_ftCommonDataAccesser.getData(Fighter_Robot));
    getArticles(moduleAccesser).removeExist(*reinterpret_cast<int*>(data + 0x90), 0);
    data = reinterpret_cast<u8*>(g_ftCommonDataAccesser.getData(Fighter_Robot));
    getArticles(moduleAccesser).removeExist(*reinterpret_cast<int*>(data + 0xa0), 0);
done:;
}

ftRobotStatusUniqProcessSpecialGyro g_ftRobotStatusUniqProcessSpecialGyro;
