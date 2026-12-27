#define WN_PIKACHU_THUNDER_ARRAY_CTOR // MATCH-ONLY: the array element constructor lives in sora_melee; this unit only calls it
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
#define WN_ARTICLE_ANIMCMD_INT
#define FT_REL_LINK_EXTERN
#define MT_VEC3F_CTOR_NOINLINE
#define MT_VEC3F_ASSIGN_NOINLINE
#define MT_VEC2F_ASSIGN_NOINLINE
#define IP_INPUT_BUTTON_RAW
#define SO_PARAM_CUSTOMIZE_IMPL_LATE
#define SO_KINETIC_MEDIATOR_NULL_UPDATE_REVERSED
#define SO_ARTICLE_LOG_HELPER_LATE
#include <wn/wn_module_accesser_builder.h>

// MATCH-ONLY: this teardown lives in sora_melee.
template <>
soArrayVector<soCollisionAttackPart, 3>::~soArrayVector();

#include <wn/popo/wn_popo_ice_berg_wind.h>
#include <wn/wn_activate_desc.h>
#include <so/so_module_accesser.h>
#include <wn/wn_kinetic_energy_normal.h>
#include <gf/gf_task_scheduler.h>
#include <so/so_external_value_accesser.h>
#include <so/so_value_accesser.h>

// MATCH-ONLY: the constructor is inlined here; its out-of-line copy lives in another module.
inline soMotionChangeParam::soMotionChangeParam(int kind, float frame, float rate, bool a, bool b, bool c, bool d) :
    m_kind(kind), m_frame(frame), m_rate(rate), _12(a), _13(b), _14(c), _15(d) {}

wnPopoIceBergWind::wnPopoIceBergWind(s32 articleId, const wnArticleBuildInfo& info, const wnPopoIceBergWindData* data) :
    wnWeaponBuilder<wnPopoIceBergWindModuleAccesserBuildConfig>(
        "PopoIceBergWind", articleId, info,
        wnModuleAccesserBuildData(0x99, data, info.getHeapModule()->getInstanceHeap(), info.getHeapModule()->getNWModelInstanceHeap(),
                                  info.getHeapModule()->getNWMotionInstanceHeap(), data->m_resGroupNo, -1, &m_paramAccesser,
                                  0, 0, 0, 0, 0, 0, 0)),
    m_param(data->m_param), m_paramAccesser(data->m_param) {
    Weapon::deactivate(false);
}

// Starts the wind at the berg's scale. The attack offsets and the capsule offset are relative to the top of the berg; the
// attack offsets are divided by the horizontal scale (when it is positive and not 1).
void wnPopoIceBergWind::activate(int founderTaskId, int team, float lr, const Vec3f* capsuleOffset, const Vec3f* attackOffset2,
                                 const Vec3f* attackOffset1, float scaleX, float scaleY) {
    wnActivateDesc desc(founderTaskId, 0xFFFF, 0xFFFF, 0xFFFF, -1, -1, 0, 0, Vec3f(0.0f, 0.0f, 0.0f), lr, team, 0, 2, 0x80, 0,
                        0x35F, 0);
    desc.flagsHigh = 1;
    desc.flagsMidHigh = 0;
    desc.flagsMidLow = 1;
    desc.flagsLow = 0;
    desc.unk4DHigh = 0;
    Weapon::activate(&desc);
    m_moduleAccesser->getWorkManageModule().setFloat(scaleX, 0x11000001);
    m_moduleAccesser->getWorkManageModule().setFloat(scaleY, 0x11000002);
    static_cast<StageObject*>(this)->updateNodeSRT();
    m_moduleAccesser->getMotionModule().changeMotion(&soMotionChangeParam(0, 0.0f, 1.0f, 0, 0, 0, 0));
    Vec3f offset2 = *attackOffset2;
    Vec3f offset1 = *attackOffset1;
    if (scaleX > 0.0f && scaleX != 1.0f) {
        offset2.m_x /= scaleX;
        offset2.m_y /= scaleX;
        offset1.m_x /= scaleX;
        offset1.m_y /= scaleX;
    }
    m_moduleAccesser->getCollisionAttackModule().setOffset(2, &offset2);
    m_moduleAccesser->getCollisionAttackModule().setOffset(1, &offset1);
    Vec3f capsule = *capsuleOffset;
    syncCapsuleSRT(0, &capsule);
}

// The wind is scaled by the two work floats set on activation (x and z from the first one) and is placed on node 9 of
// the ice berg weapon that owns it, raised by the constant 4000 times the vertical scale.
// MATCH-ONLY: the three scale reads spell the same accesser three ways (member, local, StageObject member) to reproduce
// the original's reloads of the accesser between the calls.
void wnPopoIceBergWind::updateNodeSRT() {
    soModuleAccesser* acc = m_moduleAccesser;
    Vec3f scale(m_moduleAccesser->getWorkManageModule().getFloat(0x11000001), acc->getWorkManageModule().getFloat(0x11000002),
                static_cast<StageObject*>(this)->m_moduleAccesser->getWorkManageModule().getFloat(0x11000001));
    Vec3f rot = acc->getPostureModule().getRot(0);
    StageObject* owner = dynamic_cast<StageObject*>(
        gfTaskScheduler::getInstance()->getTaskById(gfTask::Category_Weapon, acc->getWorkManageModule().getInt(0x10000000)));
    Vec3f pos(0.0f, 0.0f, 0.0f);
    if (owner != NULL) {
        Vec3f nodePos = soExternalValueAccesser::getModelModule(owner)->getNodeGlobalPosition(9, false);
        pos.m_x = nodePos.m_x;
        pos.m_y = nodePos.m_y;
        pos.m_z = nodePos.m_z;
        float height = soValueAccesser::getConstantFloat(acc, 0xfa0, 0);
        pos.m_y += height * scale.m_y;
    }
    acc->getModelModule().setNodeSRT(0, &scale, &rot, &pos);
}

bool wnPopoIceBergWind::notifyEventCollisionAttackCheck(u32 flags) {
    if (flags & 6) {
        return false;
    }
    return Weapon::notifyEventCollisionAttackCheck(flags);
}

// The capsule offset of the attack is the attack data's offset plus the given one, which is divided by the horizontal
// scale of the wind (when it is positive and not 1).
void wnPopoIceBergWind::syncCapsuleSRT(int index, const Vec3f* offset) {
    if (m_moduleAccesser->getCollisionAttackModule().isAttack(index, false)) {
        soCollisionAttackData* data = m_moduleAccesser->getCollisionAttackModule().getData(index, false);
        if (data != NULL) {
            float scale = m_moduleAccesser->getWorkManageModule().getFloat(0x11000001);
            m_moduleAccesser->getWorkManageModule().getFloat(0x11000002);
            Vec3f pos = data->m_offsetPos;
            Vec3f add = *offset;
            if (scale > 0.0f && scale != 1.0f) {
                add.m_y /= scale;
                add.m_x /= scale;
            }
            Vec3fAdd(&pos, &pos, &add);
            m_moduleAccesser->getCollisionAttackModule().setOffset(index, &pos);
        }
    }
}
