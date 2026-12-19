#define MT_VEC3F_SUB_NOINLINE // BYTES: the original calls its weak out-of-line Vec3f::operator- (emitted after initStatus)
#define MT_VEC3F_SUB_NATIVE_ORDER // BYTES: register order of that weak copy
#define MT_VEC3F_MUL_INLINE // BYTES: the step along the direction is the paired-single scale, inline
#define MT_VEC3F_CTOR_NOINLINE // BYTES: the original calls the weak Vec3f constructor
#define MT_VEC3F_ADD_NATIVE_ORDER_Z_FIRST // BYTES: the step is added into the position with the right operand registers reused (mt_vector.h)
#include <ft/builder/ft_dol_array_list.h>
#include <ft/ike/ft_ike.h>
#include <ft/fighter.h>
#include <ft/ft_kinetic_energy.h>
#include <so/so_value_accesser.h>
#include <math.h>
#include <so/article/so_generate_article_manage_module.h>
#include <so/link/so_link_event_presenter.h>
#include <so/so_module_accesser.h>
#include <so/status/so_status_module_impl.h>
#include <types.h>

class ftIkeStatusUniqProcessFinal : public soStatusUniqProcess {
public:
    virtual ~ftIkeStatusUniqProcessFinal() { }
    virtual void initStatus(soModuleAccesser* moduleAccesser);
    virtual void execStatus(soModuleAccesser* moduleAccesser);
    virtual void execStop(soModuleAccesser* moduleAccesser);
    virtual void execFixPos(soModuleAccesser* moduleAccesser);
    virtual void exitStatus(soModuleAccesser* moduleAccesser, int nextStatus);
    // HYPOTHESIS: parameter types; the caller in ft_ike passes the addresses of two local positions.
    static float getTargetLr(Vec3f* targetPos, Vec3f* pos, soModuleAccesser* moduleAccesser);
};

// HYPOTHESIS: the link event Great Aether sends to its linked nodes when it ends early.
struct ftIkeFinalLinkEventArgs : public soLinkEventArgs {
    ftIkeFinalLinkEventArgs(int eventKind) : soLinkEventArgs(eventKind) { }
};

void ftKineticEnergyDisableAndClear(int index, soModuleAccesser* moduleAccesser);

// Great Aether: 0x116 is the start, 0x122 the flight to the launch point above the target, 0x123 the approach,
// 0x124 the fall and 0x125 the landing.
// Work variables (HYPOTHESIS names, from how the statuses use them):
//   float 0x21000004/0x21000005  position the flight goes to
//   float 0x21000008  frames of the flight still to wait
//   float 0x21000009  facing for the fall (the reverse of the flight's)
//   float 0x2100000A  angle (degrees) of the flight path
//   float 0x2100000B  horizontal offset of the launch point
//   float 0x2100000F  flight speed per frame
//   float 0x21000011  launch point offset set by the fighter
//   flag  0x22000012  the flight wait counts down; 0x22000013 the flight arrived; 0x22000016 start falling
void ftIkeStatusUniqProcessFinal::initStatus(soModuleAccesser* moduleAccesser) {
    switch (moduleAccesser->getStatusModule().getStatusKind()) {
    case 0x116:
        ftKineticEnergyDisableAndClear(3, moduleAccesser);
        ftKineticEnergyDisableAndClear(1, moduleAccesser);
        ftKineticEnergyDisableAndClear(2, moduleAccesser);
        ftKineticEnergyDisableAndClear(4, moduleAccesser);
        ftKineticEnergyDisableAndClear(0, moduleAccesser);
        break;
    case 0x122: {
        Vec3f targetPos = ftIke::getFinalTargetPosBaseWork(moduleAccesser);
        Vec3f pos = moduleAccesser->getPostureModule().getPos();
        float offsetX = -moduleAccesser->getWorkManageModule().getFloat(0x21000011);
        Vec3f launchPos = targetPos;
        float scale = moduleAccesser->getPostureModule().getScale();
        launchPos.m_x = targetPos.m_x + offsetX * (scale * soValueAccesser::getConstantFloat(moduleAccesser, 4039, 0));
        launchPos.m_y = targetPos.m_y + scale * soValueAccesser::getConstantFloat(moduleAccesser, 4040, 0);
        moduleAccesser->getWorkManageModule().setFloat(launchPos.m_x, 0x21000004);
        moduleAccesser->getWorkManageModule().setFloat(launchPos.m_y, 0x21000005);
        moduleAccesser->getWorkManageModule().setFloat(offsetX, 0x2100000B);
        float lr = launchPos.m_x - targetPos.m_x < 0.0f ? -1 : 1;
        moduleAccesser->getWorkManageModule().setFloat(-lr, 0x21000009);
        launchPos.m_z = pos.m_z;
        Vec3f diff = launchPos - pos;
        float distance = diff.length();
        float speed = soValueAccesser::getConstantFloat(moduleAccesser, 4041, 0);
        float frames;
        float maxFrames = soValueAccesser::getConstantInt(moduleAccesser, 24009, 0);
        frames = distance / speed;
        if (frames < 1.0f) {
            speed = distance;
            frames = 1.0f;
        } else if (frames > maxFrames) {
            speed = distance / maxFrames;
            frames = maxFrames;
        }
        moduleAccesser->getWorkManageModule().setFloat(speed, 0x2100000F);
        moduleAccesser->getWorkManageModule().setFloat(maxFrames - frames, 0x21000008);
        break;
    }
    case 0x123: {
        Vec3f pos = moduleAccesser->getPostureModule().getPos();
        float dx = moduleAccesser->getWorkManageModule().getFloat(0x21000004) - pos.m_x;
        float dy = moduleAccesser->getWorkManageModule().getFloat(0x21000005) - pos.m_y;
        float angle = 57.29578f * (float)atan2(dx, dy);
        moduleAccesser->getWorkManageModule().setFloat(angle, 0x2100000A);
        Vec3f targetPos = ftIke::getFinalTargetPosBaseWork(moduleAccesser);
        float lr = targetPos.m_x - moduleAccesser->getWorkManageModule().getFloat(0x21000004) < 0.0f ? -1 : 1;
        moduleAccesser->getPostureModule().setLr(lr);
        moduleAccesser->getPostureModule().updateRotYLr();
        moduleAccesser->getStageObject().updateNodeSRT();
        break;
    }
    case 0x124: {
        soPostureModule& posture = moduleAccesser->getPostureModule();
        posture.setLr(moduleAccesser->getWorkManageModule().getFloat(0x21000009));
        moduleAccesser->getPostureModule().updateRotYLr();
        moduleAccesser->getStageObject().updateNodeSRT();
        ftKineticEnergyGravity& gravity = dynamic_cast<ftKineticEnergyGravity&>(*moduleAccesser->getKineticModule().getEnergy(1));
        float speed = soValueAccesser::getConstantFloat(moduleAccesser, 4037, 0);
        gravity.resetEnergy(0, Vec2f(0.0f, speed), Vec3f(0.0f, 0.0f, 0.0f), moduleAccesser);
        gravity.m_gravity = 0.0f;
        gravity.m_fallSpeedMax = speed;
        gravity.unk1C = -1.0f;
        gravity.unk18 = 0.0f;
        gravity.enable();
        break;
    }
    case 0x125: {
        ftKineticEnergyGravity& gravity = dynamic_cast<ftKineticEnergyGravity&>(*moduleAccesser->getKineticModule().getEnergy(1));
        float speed = soValueAccesser::getConstantFloat(moduleAccesser, 4038, 0);
        gravity.resetEnergy(0, Vec2f(0.0f, -speed), Vec3f(0.0f, 0.0f, 0.0f), moduleAccesser);
        gravity.m_gravity = 0.0f;
        gravity.m_fallSpeedMax = speed;
        gravity.unk1C = -1.0f;
        gravity.unk18 = 0.0f;
        gravity.enable();
        break;
    }
    }
}

// The unit's weak copy of Vec3f::length (ft_ike.cpp's copy is the one linked); only its FLT_MIN literal survives.
inline float Vec3f::length() {
    float lengthSquared = m_z * m_z + (m_x * m_x + m_y * m_y);
    if (static_cast<float>(__fabs(lengthSquared)) <= 1.17549435e-38f) {
        return 0.0f;
    }
    return lengthSquared * rsqrtf(lengthSquared);
}

void ftIkeStatusUniqProcessFinal::execStatus(soModuleAccesser* moduleAccesser) {
    switch (moduleAccesser->getStatusModule().getStatusKind()) {
    case 0x122:
        if (moduleAccesser->getWorkManageModule().isFlag(0x22000012)) {
            moduleAccesser->getWorkManageModule().subFloat(1.0f, 0x21000008);
        }
        break;
    case 0x123: {
        Vec3f pos = moduleAccesser->getPostureModule().getPos();
        Vec3f launchPos;
        launchPos.m_x = moduleAccesser->getWorkManageModule().getFloat(0x21000004);
        launchPos.m_y = moduleAccesser->getWorkManageModule().getFloat(0x21000005);
        launchPos.m_z = pos.m_z;
        Vec3f dir = launchPos - pos;
        float distance = dir.length();
        float speed = moduleAccesser->getWorkManageModule().getFloat(0x2100000F);
        if (distance <= speed) {
            pos.m_x = launchPos.m_x;
            pos.m_y = launchPos.m_y;
            pos.m_z = launchPos.m_z;
            moduleAccesser->getWorkManageModule().onFlag(0x22000013);
        } else {
            dir.normalize();
            Vec3fAdd(&pos, &pos, &(dir * speed));
            Vec3f rot = moduleAccesser->getModelModule().getNodeRotate(11);
            soPostureModule& posture = moduleAccesser->getPostureModule();
            soWorkManageModule& work = moduleAccesser->getWorkManageModule();
            float lr = posture.getLr();
            float angle = work.getFloat(0x2100000A);
            rot.m_x = 45.0f + (angle * lr - 90.0f);
            if (rot.m_x < 0.0f) {
                rot.m_x += 360.0f;
            } else if (rot.m_x > 360.0f) {
                rot.m_x -= 360.0f;
            }
            moduleAccesser->getModelModule().setNodeRotate(11, &rot);
        }
        moduleAccesser->getPostureModule().setPos(&pos);
    }
    // fall through: the approach and the fall both wait for the start-falling flag
    case 0x124: {
        if (!moduleAccesser->getWorkManageModule().isFlag(0x22000016)) {
            break;
        }
        ftKineticEnergyGravity& gravity = dynamic_cast<ftKineticEnergyGravity&>(*moduleAccesser->getKineticModule().getEnergy(1));
        float speed = soValueAccesser::getConstantFloat(moduleAccesser, 4038, 0);
        gravity.resetEnergy(0, Vec2f(0.0f, -speed), Vec3f(0.0f, 0.0f, 0.0f), moduleAccesser);
        gravity.m_gravity = 0.0f;
        gravity.m_fallSpeedMax = speed;
        gravity.unk1C = -1.0f;
        gravity.unk18 = 0.0f;
        gravity.enable();
        break;
    }
    }
}

void ftIkeStatusUniqProcessFinal::execStop(soModuleAccesser* moduleAccesser) {
}

void ftIkeStatusUniqProcessFinal::execFixPos(soModuleAccesser* moduleAccesser) {
    switch (moduleAccesser->getStatusModule().getStatusKind()) {
    case 0x122:
        if (moduleAccesser->getWorkManageModule().isFlag(0x22000012) &&
            moduleAccesser->getWorkManageModule().getFloat(0x21000008) <= 1.0f) {
            moduleAccesser->getStatusModule().changeStatusRequest(0x123, moduleAccesser);
        }
        break;
    case 0x123:
        if (moduleAccesser->getWorkManageModule().isFlag(0x22000013)) {
            moduleAccesser->getStatusModule().changeStatusRequest(0x124, moduleAccesser);
        }
        break;
    }
}

void ftIkeStatusUniqProcessFinal::exitStatus(soModuleAccesser* moduleAccesser, int nextStatus) {
    switch (nextStatus) {
    case 0x124:
        moduleAccesser->getGenerateArticleManageModule().removeExist(0, 0);
        break;
    case 0x122:
    case 0x123:
    case 0x125:
    case 0x126:
        break;
    default:
        moduleAccesser->getGenerateArticleManageModule().removeExist(0, 0);
        if (moduleAccesser->getLinkModule().isLinked(4)) {
            ftIkeFinalLinkEventArgs args(0x2b);
            moduleAccesser->getLinkModule().sendEventNodes(4, args, 0);
        }
        break;
    }
}

float ftIkeStatusUniqProcessFinal::getTargetLr(Vec3f* targetPos, Vec3f* pos, soModuleAccesser* moduleAccesser) {
    float diff = targetPos->m_x - pos->m_x;
    if (0.0f == diff) {
        return moduleAccesser->getPostureModule().getLr();
    }
    return diff < 0.0f ? -1 : 1;
}

ftIkeStatusUniqProcessFinal g_ftIkeStatusUniqProcessFinal;
