#define MT_VEC3F_SUB_FRESH_REGS_RESULT_FIRST // BYTES: the node offset subtracts into fresh registers
#define SO_STATUS_UNIQ_PROCESS_OUT_OF_LINE
#define SO_CONTROLLER_CLATTER_S8 // the mash-out clatter takes -1 as its signed byte
#include <ft/fighter.h>
#include <ft/ft_kinetic_energy.h>
#include <math.h>
#include <so/ground/so_ground_module_impl.h>
#include <so/kinetic/so_kinetic_module_impl.h>
#include <so/so_kinetic_energy_normal.h>
#include <ft/ft_util.h>
#include <so/collision/so_collision_hit_module_impl.h>
#include <so/controller/so_controller_module_impl.h>
#include <so/damage/so_damage.h>
#include <so/effect/so_effect_module_impl.h>
#include <so/situation/so_situation_module_impl.h>
#include <so/so_module_accesser.h>
#include <so/so_value_accesser.h>
#include <so/sound/so_sound_module_impl.h>
#include <so/status/so_status_module_impl.h>
#include <so/work/so_work_manage_module_impl.h>
#include <so/model/so_model_module_impl.h>
#include <so/motion/so_motion_change_param.h>
#include <so/motion/so_motion_module_impl.h>
#include <so/damage/so_damage_module_impl.h>
#include <so/posture/so_posture_module_impl.h>
#include <so/so_kinetic_utility.h>
#include <mt/mt_prng.h>
#include <types.h>

// HYPOTHESIS: view of the damage record passed to checkDamage: the added damage at +0x4 and the attack attribute
// (soCollisionAttackData::Attribute) in the low five bits of the word at +0x6C.
struct ftIceDamageRecord {
    u8 unk00[0x4];
    float m_damageAdd;
    u8 unk08[0x6C - 0x8];
    u32 unk6C : 27;
    u32 m_attribute : 5;
};

class ftStatusUniqProcessIce : public soStatusUniqProcess {
public:
    virtual ~ftStatusUniqProcessIce() { }
    virtual void initStatus(soModuleAccesser* moduleAccesser);
    virtual void exitStatus(soModuleAccesser* moduleAccesser, int nextStatus);
    virtual void execStatus(soModuleAccesser* moduleAccesser);
    virtual void execStop(soModuleAccesser* moduleAccesser);
    virtual void execFixPos(soModuleAccesser* moduleAccesser);
    virtual bool checkDamage(soModuleAccesser* moduleAccesser, void* damage);
};

// BYTES: the original pool starts with an int that no function reads, before the float constants; kept as an object, as
// the unread pool words of ft_status_uniq_process_swallowed.
extern const int g_ftStatusUniqProcessIcePoolPad = 3;

ftStatusUniqProcessIce g_ftStatusUniqProcessIce;

// HYPOTHESIS: the original expands these three steps from inline helpers: MWCC places an inlined body's locals and
// temporaries after the caller's own, and only with these three bodies inlined do the motion request, the node position
// and the two zero rotations take the original's stack slots.
static inline void changeIceMotion(soModuleAccesser* moduleAccesser) {
    soMotionChangeParam param;
    param.m_kind = 0xa7;
    param.m_frame = 0.0f;
    param.m_rate = 0.0f;
    param._12 = 0;
    param._13 = 0;
    param._14 = 0;
    param._15 = 0;
    moduleAccesser->getMotionModule().changeMotionRequest(&param);
}

static inline void resetIceEnergy(soModuleAccesser* moduleAccesser, int mode, Vec2f* speed) {
    Vec3f rot(0.0f, 0.0f, 0.0f);
    soKineticUtility::resetEnableEnergy(4, moduleAccesser, mode, speed, &rot);
}

static inline Vec3f getIceNodeOffset(soModuleAccesser* moduleAccesser, u32 nodeId, const Vec3f& pos) {
    return moduleAccesser->getModelModule().getNodeGlobalPosition(nodeId, false) - pos;
}

// Freezes the fighter in the ice block: the damage motion, a clatter (mash-out) time from the added damage, the ice effect
// and sound, a hurtbox over the block, and the block's ground diamond around the model node; the launch speed of the hit
// carries over into the stopped energy; in the air it is raised and the block gets a random spin speed.
// HYPOTHESIS: the meaning of the common constants (0xC26 the ice block size, 0xD0F/0xD10 the spin range).
void ftStatusUniqProcessIce::initStatus(soModuleAccesser* moduleAccesser) {
    soDamageLog* log = moduleAccesser->getDamageModule().getDamageLog();
    float size = soValueAccesser::getConstantFloat(moduleAccesser, 0xc26, 0);
    moduleAccesser->getStatusModule().getStatusKind();
    if (moduleAccesser->getStatusModule().getPrevStatusKind(0) != 0xca) {
        changeIceMotion(moduleAccesser);
        float clatterTime = log->m_damageAdd * soValueAccesser::getConstantFloat(moduleAccesser, 0xd11, 0);
        moduleAccesser->getControllerModule().startClatter(clatterTime, soValueAccesser::getConstantFloat(moduleAccesser, 0xd12, 0),
                                                           soValueAccesser::getConstantFloat(moduleAccesser, 0xd13, 0), 0, -1, 0,
                                                           false);
        ftUtil::setIceEffect(moduleAccesser, 0x20000001);
        moduleAccesser->getSoundModule().playSE(static_cast<SndID>(0xc3), false, 0, 0);
        moduleAccesser->getWorkManageModule().setInt(0, 0x20000000);
        moduleAccesser->getWorkManageModule().setFloat(0.0f, 0x21000004);
        moduleAccesser->getControllerModule().setRumble(2, 0, true, -1);
        soCollisionHitData hitData;
        hitData.m_startOffsetPos.m_x = hitData.m_startOffsetPos.m_y = hitData.m_startOffsetPos.m_z =
            hitData.m_endOffsetPos.m_x = hitData.m_endOffsetPos.m_y = hitData.m_endOffsetPos.m_z = 0.0f;
        hitData.m_size = soValueAccesser::getConstantFloat(moduleAccesser, 0xc26, 0);
        hitData.m_nodeIndex = moduleAccesser->getModelModule().getCorrectNodeId(0x12e);
        hitData.m_part = 0;
        hitData.m_height = soCollisionHitData::Height_Low;
        hitData.m_0x1c_3 = 0;
        hitData.m_shapeType = 1;
        moduleAccesser->getCollisionHitModule().set(0, &hitData, 0);
        moduleAccesser->getCollisionHitModule().setStatusAll(3, 0);
        moduleAccesser->getCollisionHitModule().setStatus(0, 0, 0);
    }
    moduleAccesser->getWorkManageModule().setInt(3, 0x20000002);
    moduleAccesser->getGroundModule().setShapeKind(static_cast<soGroundShapeImpl::ShapeKind>(1), 0);
    u32 nodeId = moduleAccesser->getModelModule().getCorrectNodeId(0x12e);
    Vec3f pos = moduleAccesser->getPostureModule().getPos();
    float scale = moduleAccesser->getPostureModule().getScale();
    Vec3f offset = getIceNodeOffset(moduleAccesser, nodeId, pos);
    if (scale != 0.0f) {
        offset.m_y /= scale;
    }
    moduleAccesser->getGroundModule().modifyRhombus(offset.m_y + size, offset.m_y - size, size, 0);
    if (log->m_isDamageAir) {
        moduleAccesser->getSituationModule().setKind(Situation_Air, false);
    } else {
        moduleAccesser->getSituationModule().setKind(Situation_Ground, false);
    }
    if (moduleAccesser->getSituationModule().getKind() == Situation_Ground) {
        Vec2f speed(log->m_speed.m_x, log->m_speed.m_y);
        resetIceEnergy(moduleAccesser, 1, &speed);
    } else {
        Vec2f speed(log->m_speed.m_x, log->m_speed.m_y);
        speed.m_y += soValueAccesser::getConstantFloat(moduleAccesser, 0xcd9, 0) *
                     (soValueAccesser::getConstantFloat(moduleAccesser, 0xbcf, 0) - soValueAccesser::getConstantFloat(moduleAccesser, 0xcd8, 0));
        resetIceEnergy(moduleAccesser, 3, &speed);
        float minSpin = soValueAccesser::getConstantFloat(moduleAccesser, 0xd0f, 0);
        float maxSpin = soValueAccesser::getConstantFloat(moduleAccesser, 0xd10, 0);
        float spin = minSpin + (maxSpin - minSpin) * randf();
        moduleAccesser->getWorkManageModule().setFloat(spin, 0x21000005);
    }
    float damageMul = soValueAccesser::getConstantFloat(moduleAccesser, 0xd0c, 0);
    moduleAccesser->getDamageModule().setDamageMul(damageMul);
    float reactionMul = soValueAccesser::getConstantFloat(moduleAccesser, 0xd0d, 0);
    moduleAccesser->getDamageModule().setReactionMul2nd(reactionMul);
    moduleAccesser->getWorkManageModule().onFlag(0x22000011);
}

void ftStatusUniqProcessIce::execStatus(soModuleAccesser* moduleAccesser) {
    float angle = moduleAccesser->getWorkManageModule().getFloat(0x21000004);
    if (moduleAccesser->getSituationModule().getKind() == Situation_Air) {
        angle += moduleAccesser->getWorkManageModule().getFloat(0x21000005);
        moduleAccesser->getWorkManageModule().setFloat(angle, 0x21000004);
    }
    ftUtil::setXAngle(moduleAccesser, angle);
}

void ftStatusUniqProcessIce::execStop(soModuleAccesser* moduleAccesser) {
    ftUtil::setXAngle(moduleAccesser, moduleAccesser->getWorkManageModule().getFloat(0x21000004));
}

static inline void reflectVec(Vec2f& out, const Vec2f& v, const Vec2f& n) {
    float dot = n.m_x * v.m_x + n.m_y * v.m_y;
    out = v - n * 2.0f * dot;
}

static inline void reflectSpeed(Vec2f& speed, const Vec2f& n) {
    reflectVec(speed, speed, n);
}

void ftStatusUniqProcessIce::execFixPos(soModuleAccesser* moduleAccesser) {
    u32 touch = moduleAccesser->getGroundModule().getTouchFlag(0);
    if ((u8)touch) {
        if (!moduleAccesser->getWorkManageModule().isFlag(0x22000011)) {
            moduleAccesser->getSoundModule().playSE(static_cast<SndID>(0x9b), false, 0, 0);
        }
        moduleAccesser->getWorkManageModule().onFlag(0x22000011);
    } else {
        moduleAccesser->getWorkManageModule().offFlag(0x22000011);
    }
    if (moduleAccesser->getSituationModule().getKind() == Situation_Air && (touch & 7)) {
        ftKineticEnergyStop& stop = dynamic_cast<ftKineticEnergyStop&>(*moduleAccesser->getKineticModule().getEnergy(4));
        Vec2f speed = stop.getSpeed();
        Vec2f pos;
        Vec2f normal;
        ftUtil::getAirGroundTouchInfo(moduleAccesser, &pos, &normal);
        float angle = atan2(-normal.m_x, normal.m_y);
        moduleAccesser->getEffectModule().req(static_cast<EfID>(9), &Vec3f(pos.m_x, pos.m_y, 0.0f), &Vec3f(0.0f, 0.0f, angle), 1.0f, 0, -1);
        moduleAccesser->getControllerModule().setRumble(8, 0, true, -1);
        reflectSpeed(speed, normal);
        speed = speed * soValueAccesser::getConstantFloat(moduleAccesser, 0xd0b, 0);
        stop.m_speed = Vec2f(speed.m_x, speed.m_y);
        if (speed.length() > soValueAccesser::getConstantFloat(moduleAccesser, 0xd0a, 0)) {
            moduleAccesser->getStatusModule().changeStatusRequest(0x49, moduleAccesser);
        }
    }
}

void ftStatusUniqProcessIce::exitStatus(soModuleAccesser* moduleAccesser, int nextStatus) {
    if (nextStatus == 0xca) {
        return;
    }
    int handle = moduleAccesser->getWorkManageModule().getInt(0x20000001);
    moduleAccesser->getEffectModule().remove(handle);
    ftUtil::setXAngle(moduleAccesser, 0.0f);
    ftUtil::setIceExitEffect(moduleAccesser);
    moduleAccesser->getSoundModule().playSE(static_cast<SndID>(0x1f88), false, 0, 0);
    soCollisionHitModule& hit = moduleAccesser->getCollisionHitModule();
    hit.set(static_cast<soSet<soCollisionHitData>*>(soValueAccesser::getConstantIndefinite(moduleAccesser, 0xa803, 0)), 0);
}

// BYTES: __restrict, the original reads the damage record above the prologue saves (as gr_madein and gr_earth_oniyon; the
// virtual's signature fixes the parameter type, and a const local record pointer gives 85%).
bool ftStatusUniqProcessIce::checkDamage(soModuleAccesser* moduleAccesser, void* __restrict damage) {
    if (static_cast<ftIceDamageRecord*>(damage)->m_attribute == soCollisionAttackData::Attribute_Fire) {
        moduleAccesser->getControllerModule().endClatter(0);
    } else {
        float rate = soValueAccesser::getConstantFloat(moduleAccesser, 0xd13, 0);
        moduleAccesser->getControllerModule().addClatterTime(-static_cast<ftIceDamageRecord*>(damage)->m_damageAdd * rate, 0);
    }
    return false;
}
