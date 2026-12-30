#define MT_VEC3F_SUB_FRESH_REGS
#define MT_VEC3F_ADD_FRESH_REGS
#define FT_FIGHTER_FIELDS
#define SO_STATUS_UNIQ_PROCESS_OUT_OF_LINE
#define MT_VEC3F_MUL_INLINE
#include <ft/fighter.h>
#include <ft/ft_manager.h>
#include <ft/ft_owner.h>
#include <ft/ft_status_uniq_process_rebirth.h>
#include <so/so_module_accesser.h>
#include <so/so_value_accesser.h>
#include <so/effect/so_effect_module_impl.h>
#include <mt/mt_prng.h>
#include <mt/mt_spline.h>
#include <so/collision/so_collision_hit_module_impl.h>
#include <so/ground/so_ground_module_impl.h>
#include <so/posture/so_posture_module_simple.h>
#include <so/work/so_work_manage_module_impl.h>
#include <types.h>

ftStatusUniqProcessRebirth g_ftStatusUniqProcessRebirth;

void ftStatusUniqProcessRebirth::initStatus(soModuleAccesser* acc) {
    // MATCH-ONLY: the inlined Final Smash check contributes the first two pool entries.
    (void)(100.0f, 4503601774854144.0);
    Vec3f pos = acc->getPostureModule().getPos();
    Vec3f end = pos;
    int entryId = acc->getWorkManageModule().getInt(0x10000000);
    ftOwner* owner = g_ftManager->getOwner(entryId);
    if (acc->getWorkManageModule().isFlag(0x12000023) == 1) {
        int length = soValueAccesser::getConstantInt(acc, 0x5a3f, 0);
        attachEffect(acc, pos);
        acc->getWorkManageModule().setInt(0, 0x20000000);
        acc->getWorkManageModule().setInt(length, 0x20000001);
        acc->getWorkManageModule().onFlag(0x12000001);
        acc->getWorkManageModule().onFlag(0x22000013);
        Vec3f offset;
        Vec3f rot;
        Vec3f posRange;
        Vec3f rotRange;
        rotRange.m_x = 0.0f;
        rotRange.m_y = 0.0f;
        rotRange.m_z = 0.0f;
        posRange.m_x = 0.0f;
        posRange.m_y = 0.0f;
        posRange.m_z = 0.0f;
        rot.m_x = 0.0f;
        rot.m_y = 0.0f;
        rot.m_z = 0.0f;
        offset.m_x = 0.0f;
        offset.m_y = 0.0f;
        offset.m_z = 0.0f;
        acc->getEffectModule().req(static_cast<EfID>(0x104004e), 0x12e, &offset, &rot, 1.0f, &posRange, &rotRange, false, 0);
    } else if (acc->getWorkManageModule().isFlag(0x1200001d) == 1) {
        dynamic_cast<Fighter&>(acc->getStageObject()).dropDragoonAll();
        acc->getWorkManageModule().onFlag(0x22000012);
        acc->getWorkManageModule().onFlag(0x22000010);
        acc->getWorkManageModule().offFlag(0x12000001);
        acc->getGroundModule().setCorrect(soGroundShapeImpl::Correct_Air, 0);
        acc->getCameraModule().setWhole(true);
        if (g_ftManager->isEnableDiscretionFinal() == 1 && g_ftManager->isAvailableFinal(true) == 1 &&
            !g_ftManager->isProcessTechnique() && owner->getLog().m_logDataAccesser.getInt(9, 0) != 0x3d &&
            !owner->isLastDeadSuicide()) {
            int difference = g_ftManager->getBeatPointDiffFromTop(entryId);
            int threshold = soValueAccesser::getConstantInt(acc, 0x5a1b, 0);
            if (difference >= threshold) {
                float bonus = (difference - threshold) * soValueAccesser::getConstantFloat(acc, 0xc92, 0);
                float base = soValueAccesser::getConstantFloat(acc, 0xc91, 0);
                float chance = base + bonus;
                float maxChance = soValueAccesser::getConstantFloat(acc, 0xc93, 0);
                if (chance > maxChance) {
                    chance = maxChance;
                }
                if (randf() < chance / 100.0f) {
                    g_ftManager->setFinal(entryId, true);
                }
            }
        }
        acc->getGroundModule().setTestDynamicCollisionStatus(false, 0);
    } else {
        int length = soValueAccesser::getConstantInt(acc, 0x5a3c, 0);
        acc->getCameraModule().setWhole(false);
        pos.set(pos.m_x, 100.0f + pos.m_y, 0.0f);
        acc->getPostureModule().setPos(&pos);
        acc->getStageObject().updateNodeSRT();
        acc->getWorkManageModule().setInt(0, 0x20000000);
        acc->getWorkManageModule().setInt(length, 0x20000001);
        acc->getWorkManageModule().setFloat(pos.m_x, 0x21000004);
        acc->getWorkManageModule().setFloat(pos.m_y, 0x21000005);
        acc->getWorkManageModule().setFloat(end.m_x, 0x21000006);
        acc->getWorkManageModule().setFloat(end.m_y, 0x21000007);
        acc->getWorkManageModule().onFlag(0x12000001);
        if (!acc->getWorkManageModule().isFlag(0x1200002e)) {
            soPostureModule& posture = acc->getPostureModule();
            float z = end.m_z;
            float y = end.m_y + acc->getCameraModule().getSubjectOffsetY(0);
            Vec3f camera;
            camera.m_x = end.m_x;
            camera.m_y = y;
            camera.m_z = z;
            ftManager* manager = g_ftManager;
            // MATCH-ONLY: the map's Fiffii signature passes the position address in the first trailing int.
            manager->setInterporateTemporaryCamera(entryId, posture.getLr(), 0.094f, (int)&camera, length);
            attachEffect(acc, pos);
        }
        if (g_ftManager->isEnableDiscretionFinal() == 1 && g_ftManager->isAvailableFinal(true) == 1 &&
            !g_ftManager->isProcessTechnique() && owner->getLog().m_logDataAccesser.getInt(9, 0) != 0x3d &&
            !owner->isLastDeadSuicide()) {
            int difference = g_ftManager->getBeatPointDiffFromTop(entryId);
            int threshold = soValueAccesser::getConstantInt(acc, 0x5a1b, 0);
            if (difference >= threshold) {
                float bonus = (difference - threshold) * soValueAccesser::getConstantFloat(acc, 0xc92, 0);
                float base = soValueAccesser::getConstantFloat(acc, 0xc91, 0);
                float chance = base + bonus;
                float maxChance = soValueAccesser::getConstantFloat(acc, 0xc93, 0);
                if (chance > maxChance) {
                    chance = maxChance;
                }
                if (randf() < chance / 100.0f) {
                    g_ftManager->setFinal(entryId, true);
                }
            }
        }
        acc->getGroundModule().setTestDynamicCollisionStatus(false, 0);
    }
    if (owner->getRebirthXlu() == 1) {
        acc->getCollisionHitModule().setWhole(3, 0);
        acc->getEffectModule().reqCommon(0x21, 0.0f);
    }
    owner->setLogInt(0, 9, 0);
}

void ftStatusUniqProcessRebirth::attachEffect(soModuleAccesser* moduleAccesser, const Vec3f& pos) {
    float scale = soValueAccesser::getConstantFloat(moduleAccesser, 0xbea, 0);
    Vec3f rot(0.0f, 0.0f, 0.0f);
    u32 handle = moduleAccesser->getEffectModule().req(static_cast<EfID>(0x62), const_cast<Vec3f*>(&pos), &rot, scale, 0, -1);
    moduleAccesser->getWorkManageModule().setInt(handle, 0x20000003);
}

void ftStatusUniqProcessRebirth::updateEffect(soModuleAccesser* moduleAccesser, const Vec3f& pos) {
    int handle = moduleAccesser->getWorkManageModule().getInt(0x20000003);
    if (handle != 0) {
        moduleAccesser->getEffectModule().setPos(handle, const_cast<Vec3f*>(&pos));
    }
}

void ftStatusUniqProcessRebirth::execStatus(soModuleAccesser* moduleAccesser) {
    if (moduleAccesser->getWorkManageModule().isFlag(0x22000010)) {
        return;
    }
    int frame = moduleAccesser->getWorkManageModule().getInt(0x20000000);
    int length = moduleAccesser->getWorkManageModule().getInt(0x20000001);
    moduleAccesser->getWorkManageModule().setInt(frame + 1, 0x20000000);
    if (frame + 1 > length) {
        moduleAccesser->getWorkManageModule().onFlag(0x22000010);
        moduleAccesser->getWorkManageModule().offFlag(0x12000001);
        moduleAccesser->getGroundModule().setCorrect(soGroundShapeImpl::Correct_Air, 0);
        moduleAccesser->getCameraModule().setWhole(true);
        return;
    }
    if (moduleAccesser->getWorkManageModule().isFlag(0x22000013)) {
        return;
    }
    Vec3f start(moduleAccesser->getWorkManageModule().getFloat(0x21000004), moduleAccesser->getWorkManageModule().getFloat(0x21000005), 0.0f);
    Vec3f end(moduleAccesser->getWorkManageModule().getFloat(0x21000006), moduleAccesser->getWorkManageModule().getFloat(0x21000007), 0.0f);
    Vec3f points[4] = { start, start + (end - start) * 0.68f, start + (end - start) * 0.95f, end };
    Vec3f pos;
    mtBezierCurve((float)(frame + 1) / (float)length, points, &pos);
    moduleAccesser->getPostureModule().setPos(&pos);
}

void ftStatusUniqProcessRebirth::execFixPos(soModuleAccesser* moduleAccesser) {
    if (!moduleAccesser->getWorkManageModule().isFlag(0x22000010)) {
        if (!moduleAccesser->getWorkManageModule().isFlag(0x22000012)) {
            int frame = moduleAccesser->getWorkManageModule().getInt(0x20000000);
            int length = moduleAccesser->getWorkManageModule().getInt(0x20000001);
            if (frame > length / 2) {
                dynamic_cast<Fighter&>(moduleAccesser->getStageObject()).dropDragoonAll();
                moduleAccesser->getWorkManageModule().onFlag(0x22000012);
            }
        }
    }
    if (!moduleAccesser->getWorkManageModule().isFlag(0x1200002e)) {
        Vec3f pos = moduleAccesser->getPostureModule().getPos();
        updateEffect(moduleAccesser, pos);
    }
}

void ftStatusUniqProcessRebirth::exitStatus(soModuleAccesser* moduleAccesser, int nextStatus) {
    ftOwner* owner = g_ftManager->getOwner(moduleAccesser->getWorkManageModule().getInt(0x10000000));
    int handle = moduleAccesser->getWorkManageModule().getInt(0x20000003);
    if (handle != 0) {
        moduleAccesser->getEffectModule().remove(handle);
        moduleAccesser->getWorkManageModule().setInt(0, 0x20000003);
    }
    moduleAccesser->getWorkManageModule().offFlag(0x12000001);
    if (!moduleAccesser->getWorkManageModule().isFlag(0x12000023) && owner->getRebirthXlu() == 1) {
        int frame = soValueAccesser::getConstantInt(moduleAccesser, 0x5a3e, 0);
        moduleAccesser->getCollisionHitModule().setInvincibleFrameGlobal(frame, false, 0);
    }
    moduleAccesser->getCameraModule().setWhole(true);
    owner->setOnRebirth(false);
}
