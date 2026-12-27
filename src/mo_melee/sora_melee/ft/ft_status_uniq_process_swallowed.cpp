#define MT_VEC3F_SUB_FRESH_REGS
#define SO_STATUS_UNIQ_PROCESS_OUT_OF_LINE
#include <ft/fighter.h>
#include <ft/ft_manager.h>
#include <so/so_kinetic_utility.h>
#include <so/so_value_accesser.h>
#include <so/ground/so_ground_module_impl.h>
#include <so/posture/so_posture_module_simple.h>
#include <math.h>
#include <ft/ft_status_uniq_process_views.h>
#include <so/controller/so_controller_module_impl.h>
#include <so/damage/so_damage_module_impl.h>
#include <so/link/so_link_event_presenter.h>
#include <so/link/so_link_module_impl.h>
#include <so/so_module_accesser.h>
#include <so/status/so_status_module_impl.h>
#include <so/work/so_work_manage_module_impl.h>
#include <types.h>

// Defined in ft_external_value_accesser.cpp.
extern "C" bool fn_27_14D610(StageObject*);

// MATCH-ONLY: the original pool starts with a second copy of the two vertical offsets.
extern const float lbl_27_rodata_2470[] = { 3.4f, 8.4f };

class ftSwallowedLinkEvent : public soLinkEventArgs {
public:
    ftSwallowedLinkEvent(int eventKind) : soLinkEventArgs(eventKind) {}
};

class ftStatusUniqProcessSwallowed : public soStatusUniqProcess {
public:
    virtual ~ftStatusUniqProcessSwallowed() { }
    virtual void initStatus(soModuleAccesser* moduleAccesser);
    virtual void exitStatus(soModuleAccesser* moduleAccesser, int);
    virtual void execStatus(soModuleAccesser* moduleAccesser);
    virtual void execFixPos(soModuleAccesser* moduleAccesser);
    virtual bool checkDamage(soModuleAccesser* moduleAccesser, void*);
};

ftStatusUniqProcessSwallowed g_ftStatusUniqProcessSwallowed;

void ftStatusUniqProcessSwallowed::initStatus(soModuleAccesser* acc) {
    ftKineticEnergyDisableAndClear(3, acc);
    ftKineticEnergyDisableAndClear(1, acc);
    ftKineticEnergyDisableAndClear(2, acc);
    ftKineticEnergyDisableAndClear(4, acc);
    acc->getPostureModule().setLr(-acc->getLinkModule().getParentLr(0));
    acc->getPostureModule().updateRotYLr();
    acc->getStageObject().updateNodeSRT();

    int task = acc->getLinkModule().getParentTaskId(0);
    acc->getWorkManageModule().setInt(task, 0x20000000);
    ftManager* manager = g_ftManager;
    Fighter* parent = manager->getFighter(manager->getEntryIdFromTaskId(task, NULL), -1);
    acc->getWorkManageModule().setInt(parent->getFtKind(), 0x20000001);
    if (fn_27_14D610(parent)) {
        acc->getWorkManageModule().onFlag(0x22000013);
    } else {
        acc->getWorkManageModule().offFlag(0x22000013);
    }
    // MATCH-ONLY: retain both copies of the parent offset from the inlined calculation.
    Vec2f delta;
    Vec2f local;
    Vec2f offset;
    if (acc->getWorkManageModule().getInt(0x20000001) == 5) {
        offset.m_x = soValueAccesser::getConstantFloat(acc, 0xd35);
        offset.m_y = soValueAccesser::getConstantFloat(acc, 0xd36);
    } else if (acc->getWorkManageModule().getInt(0x20000001) == 0x20) {
        offset.m_x = soValueAccesser::getConstantFloat(acc, 0xd4c);
        offset.m_y = soValueAccesser::getConstantFloat(acc, 0xd4d);
    }
    Vec2f::copy(local, offset);
    Vec2f::copy(delta, local);
    Vec3f target = acc->getLinkModule().getParentModelNodeGlobalPosition(0, 0UL, false);
    Vec3f pos = acc->getPostureModule().getPos();
    float parentScale = acc->getLinkModule().getParentScale(0);
    float lr = acc->getLinkModule().getParentLr(0);
    float x = delta.m_x * parentScale;
    target.m_x += x * lr;
    target.m_y += delta.m_y * parentScale;
    float scale = acc->getPostureModule().getScale();
    pos.m_y += scale * (acc->getWorkManageModule().getInt(0x20000001) == 5 ? 3.4f : 8.4f);
    target.m_z = acc->getGroundModule().getZ();
    pos.m_z = acc->getGroundModule().getZ();
    Vec3f distance = pos - target;
    acc->getWorkManageModule().setFloat(distance.m_x, 0x21000007);
    acc->getWorkManageModule().setFloat(distance.m_y, 0x21000008);
    acc->getControllerModule().setRumble(2, 0, false, 4);
    acc->getWorkManageModule().onFlag(0x12000001);
    acc->getWorkManageModule().onFlag(0x12000029);
    if (scale < parentScale) {
        acc->getWorkManageModule().setInt(0x29, 0x20000003);
    } else {
        acc->getWorkManageModule().setInt(0xcc, 0x20000003);
    }
}

void ftStatusUniqProcessSwallowed::execStatus(soModuleAccesser* acc) {
    Vec2f limit;
    float threshold;
    if (acc->getWorkManageModule().getInt(0x20000001) == 0x20 || acc->getWorkManageModule().isFlag(0x22000013)) {
        limit.m_x = soValueAccesser::getConstantFloat(acc, 0xd4e);
        limit.m_y = soValueAccesser::getConstantFloat(acc, 0xd4f);
        threshold = soValueAccesser::getConstantFloat(acc, 0xd50);
    } else if (acc->getWorkManageModule().getInt(0x20000001) == 5) {
        limit.m_x = soValueAccesser::getConstantFloat(acc, 0xd37);
        limit.m_y = soValueAccesser::getConstantFloat(acc, 0xd38);
        threshold = soValueAccesser::getConstantFloat(acc, 0xd39);
    }

    Vec2f distance;
    distance.m_x = acc->getWorkManageModule().getFloat(0x21000007);
    distance.m_y = acc->getWorkManageModule().getFloat(0x21000008);
    float length = distance.length();
    bool done = false;
    if (length <= threshold) {
        done = true;
    } else {
        Vec2f step = distance;
        bool doneX = true;
        bool doneY = true;
        if (fabs(step.m_x) > limit.m_x) {
            step.m_x = limit.m_x * (distance.m_x < 0.0f ? -1 : 1);
            doneX = false;
        }
        if (fabs(step.m_y) > limit.m_y) {
            step.m_y = limit.m_y * (distance.m_y < 0.0f ? -1 : 1);
            doneY = false;
        }
        distance.m_x -= step.m_x;
        distance.m_y -= step.m_y;
        acc->getWorkManageModule().setFloat(distance.m_x, 0x21000007);
        acc->getWorkManageModule().setFloat(distance.m_y, 0x21000008);

        Vec3f target = acc->getLinkModule().getParentModelNodeGlobalPosition(0, 0UL, true);
        // MATCH-ONLY: same pair of copies as in initStatus.
        Vec2f delta;
        Vec2f local;
        Vec2f offset;
        if (acc->getWorkManageModule().getInt(0x20000001) == 5) {
            offset.m_x = soValueAccesser::getConstantFloat(acc, 0xd35);
            offset.m_y = soValueAccesser::getConstantFloat(acc, 0xd36);
        } else if (acc->getWorkManageModule().getInt(0x20000001) == 0x20) {
            offset.m_x = soValueAccesser::getConstantFloat(acc, 0xd4c);
            offset.m_y = soValueAccesser::getConstantFloat(acc, 0xd4d);
        }
        Vec2f::copy(local, offset);
        Vec2f::copy(delta, local);
        float parentScale = acc->getLinkModule().getParentScale(0);
        float lr = acc->getLinkModule().getParentLr(0);
        float x = delta.m_x * parentScale;
        target.m_x += x * lr;
        target.m_y += delta.m_y * parentScale;
        float scale = acc->getPostureModule().getScale();
        Vec3f pos;
        pos.m_x = target.m_x + distance.m_x;
        pos.m_y = target.m_y + distance.m_y - scale * (acc->getWorkManageModule().getInt(0x20000001) == 5 ? 3.4f : 8.4f);
        pos.m_z = acc->getGroundModule().getZ();
        acc->getPostureModule().setPos(&pos);
        if (doneX && doneY) {
            done = true;
        }
    }
    if (done) {
        acc->getWorkManageModule().onFlag(0x22000012);
    }
}

void ftStatusUniqProcessSwallowed::execFixPos(soModuleAccesser* moduleAccesser) {
    if (moduleAccesser->getWorkManageModule().isFlag(0x22000012)) {
        ftSwallowedLinkEvent event(0x14);
        moduleAccesser->getLinkModule().sendEventParents(0, event);
        moduleAccesser->getStatusModule().changeStatusRequest(0xd1, moduleAccesser);
    }
}

void ftStatusUniqProcessSwallowed::exitStatus(soModuleAccesser* moduleAccesser, int nextStatus) {
    moduleAccesser->getControllerModule().stopRumbleKind(2, 4);
    switch (nextStatus) {
    case 0xd1:
        return;
    default:
        reinterpret_cast<ftCaptureModuleSlotView*>(moduleAccesser->m_enumerationStart->m_captureModule)->slot30(0, 0);
        break;
    }
}

bool ftStatusUniqProcessSwallowed::checkDamage(soModuleAccesser* moduleAccesser, void*) {
    if (moduleAccesser->m_enumerationStart->m_damageModule->isCaptureCut() == true) {
        return false;
    }
    if (reinterpret_cast<ftLinkModuleSlotView*>(moduleAccesser->m_enumerationStart->m_linkModule)->slotC8(0) == 1) {
        return false;
    }
    return !moduleAccesser->getWorkManageModule().isFlag(0x22000014);
}
