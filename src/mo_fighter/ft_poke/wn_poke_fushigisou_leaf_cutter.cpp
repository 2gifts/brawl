// BYTES: unit-wide vector policy (mt_vector.h): the original calls the Vec2f/Vec3f helpers out of line and copies vectors memberwise.
#define MT_VEC2F_CTOR_NOINLINE
#define MT_VEC2F_ASSIGN_NOINLINE
#define MT_VEC2F_SCALE_NOINLINE
#define MT_VEC2F_MUL_SCALE
#define MT_VEC2F_COPY_MEMBERWISE
#define MT_VEC3F_CTOR_NOINLINE
#define MT_VEC3F_ASSIGN_NOINLINE
#define WN_WEAPON_BUILDER
#define SO_GENERAL_WORK_SIMPLE_CTOR_INLINE
#define WN_STATUS_PROC_VECTOR2_DEFAULT_CTOR
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
#define WN_ARTICLE_ANIMCMD_INT
#define FT_REL_LINK_EXTERN
#include <wn/wn_module_accesser_builder.h>
#include <wn/poke/wn_poke_fushigisou_leaf_cutter.h>
#include <wn/wn_activate_desc.h>
#include <wn/wn_kinetic_energy_normal.h>
#include <so/so_module_accesser.h>
#include <so/so_value_accesser.h>
#include <ac/ac_anim_cmd_impl.h>
#include <mt/mt_prng.h>
#include <math.h>


extern soStatusUniqProcess g_wnPokeFushigisouLeafCutterStatusUniqProcessMove;

wnPokeFushigisouLeafCutter::wnPokeFushigisouLeafCutter(s32 articleId, const wnArticleBuildInfo& info,
                                                       const wnPokeFushigisouLeafCutterData* data) :
    wnWeaponBuilder<wnPokeFushigisouLeafCutterModuleAccesserBuildConfig>(
        "PokeFushigisouLeafCutter", articleId, info,
        wnModuleAccesserBuildData(73, data, info.getHeapModule()->getInstanceHeap(), info.getHeapModule()->getNWModelInstanceHeap(),
                                  info.getHeapModule()->getNWMotionInstanceHeap(), data->m_resGroupNo, -1, &m_paramAccesser,
                                  0, 0, 0, 0, 0, 0, 0)),
    m_param(data->m_param), m_paramAccesser(data->m_param) {
    soStatusUniqProcess* uniqProcs[2] = {0, 0};
    uniqProcs[0] = &g_wnPokeFushigisouLeafCutterStatusUniqProcessMove;
    m_moduleAccesser->getStatusModule().addRangeUniqProc(uniqProcs, 2);
    Weapon::deactivate(false);
}

// HYPOTHESIS: descriptive names, corroborated by the movement-status reader.
enum {
    Work_Float_SpinAngle = 0x11000001,
    Work_Float_SpinStep = 0x11000002,
    Work_Float_Heading = 0x11000003,
    Work_Float_TargetHeading = 0x11000004,
};

void wnPokeFushigisouLeafCutter::activate(int founderTaskId, int resourceId, int team,
                                        Vec3f* position, float lr, float speed, float angle) {
    const wnPokeFushigisouLeafCutterParam* param;
    int life = m_param->lifeFrames;
    wnActivateDesc desc(founderTaskId, resourceId, resourceId, resourceId, -1, -1, 0, 0, *position, lr, team, life, 5,
                        0x80, 0, 0x35F, 0);
    desc.flagsHigh = 1;
    desc.flagsMidHigh = 0;
    desc.flagsMidLow = 1;
    desc.flagsLow = 0;
    desc.unk4DHigh = 0;
    Weapon::activate(&desc);
    m_moduleAccesser->getStatusModule().changeStatusForce(0, m_moduleAccesser);

    float sine = (float)sin(0.017453292f * angle);
    float cosine = (float)cos(0.017453292f * angle);
    Vec2f velocity(lr * (speed * cosine), speed * sine);
    float brake = soValueAccesser::getConstantFloat(m_moduleAccesser, 0xFA0, 0);
    wnKineticEnergyNormal& normal =
        dynamic_cast<wnKineticEnergyNormal&>(*m_moduleAccesser->getKineticModule().getEnergy(0));
    normal.resetEnergy(1, velocity, Vec3f(0.0f, 0.0f, 0.0f), m_moduleAccesser);
    Vec2f braking;
    braking.m_x = brake;
    braking.m_y = 0.0f;
    normal.m_brake = braking;
    normal.enable();
    m_moduleAccesser->getCollisionAttackModule().setSpeed(&velocity);

    param = m_param;
    float spin = param->spinMin + (param->spinMax - param->spinMin) * randf();
    m_moduleAccesser->getWorkManageModule().setFloat(spin, Work_Float_SpinStep);
    m_moduleAccesser->getWorkManageModule().setFloat(angle, Work_Float_Heading);
    m_moduleAccesser->getWorkManageModule().setFloat(angle, Work_Float_TargetHeading);
    updateNodeSRT();
}

// The root follows the article's posture. Node 1 spins in the flight plane;
// its 90-degree Z rotation places the leaf model flat in that plane.
void wnPokeFushigisouLeafCutter::updateNodeSRT() {
    Vec3f scale;
    Vec3f rotation;
    Vec3f leafRotation;
    Vec3f position;
    scale.m_x = scale.m_y = scale.m_z = m_moduleAccesser->getPostureModule().getScale();
    position = m_moduleAccesser->getPostureModule().getPos();
    rotation = m_moduleAccesser->getPostureModule().getRot(0);
    rotation.m_y += m_moduleAccesser->getPostureModule().getRotYLr();
    leafRotation.m_x = 0.0f;
    leafRotation.m_y = getModuleAccesser()->getWorkManageModule().getFloat(Work_Float_Heading) +
                       getModuleAccesser()->getWorkManageModule().getFloat(Work_Float_SpinAngle);
    leafRotation.m_z = 90.0f;
    m_moduleAccesser->getModelModule().setNodeRotate(1, &leafRotation);
    m_moduleAccesser->getModelModule().setNodeSRT(0, &scale, &rotation, &position);
}

bool wnPokeFushigisouLeafCutter::notifyEventAnimCmd(acAnimCmd* cmd,
                                                  soModuleAccesser* accesser, int index) {
    if (Weapon::notifyEventAnimCmd(cmd, accesser, index)) return true;
    s8 group = cmd->getGroup();
    if (!isObserv(group)) return false;
    if (cmd->getType() <= -1 || cmd->getType() >= 11) return false;
    switch (cmd->getType()) {
    case 6: {
        wnKineticEnergyNormal& normal =
            dynamic_cast<wnKineticEnergyNormal&>(*accesser->getKineticModule().getEnergy(0));
        Vec2f velocity = normal.getSpeed();
        Vec2f surface = accesser->getGroundModule().getTouchNormal(
            static_cast<grCollStatus::TouchMask>(0xFF), 0);
        float incidence = 57.29578f * surface.angle(&velocity);
        if (incidence - 90.0f < soValueAccesser::getConstantFloat(m_moduleAccesser, 0xFA4, 0)) {
            float retention = soValueAccesser::getConstantFloat(m_moduleAccesser, 0xFA5, 0);
            float lr = m_moduleAccesser->getPostureModule().getLr();
            Vec2f::copy(velocity, velocity - surface * 2.0f * (surface.m_x * velocity.m_x + surface.m_y * velocity.m_y));
            velocity.scale(retention, &velocity);
            normal.m_speed = velocity;
            float x = velocity.m_x * lr;
            float angle = 57.29578f * (float)atan2(velocity.m_y, x);
            m_moduleAccesser->getWorkManageModule().setFloat(angle, Work_Float_TargetHeading);
        } else {
            m_moduleAccesser->getStatusModule().changeStatusForce(1, m_moduleAccesser);
        }
        return true;
    }
    }
    return false;
}

bool wnPokeFushigisouLeafCutter::notifyEventCollisionAttackCheck(u32 flags) {
    if (flags & 6) return false;
    return Weapon::notifyEventCollisionAttackCheck(flags);
}
