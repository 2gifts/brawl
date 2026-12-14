#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
#define WN_ARTICLE_ANIMCMD_INT
#define FT_REL_LINK_EXTERN
#define MT_VEC3F_CTOR_NOINLINE
#define MT_VEC2F_ASSIGN_NOINLINE
#include <wn/wn_module_accesser_builder.h>
#include <wn/sheik/wn_sheik_iron_wire.h>
#include <wn/wn_activate_desc.h>
#include <so/so_module_accesser.h>
#include <so/status/so_status_module_impl.h>
#include <mt/mt_vector.h>
#include <so/link/so_link_module_impl.h>
#include <so/posture/so_posture_module_simple.h>
#include <so/resource/so_resource_module_impl.h>
#include <so/work/so_work_manage_module_impl.h>
#include <wn/wn_lasso_status_view.h>
extern soStatusUniqProcess g_wnSheikIronWireStatusUniqProcessHad;
extern soStatusUniqProcess g_wnSheikIronWireStatusUniqProcessShot;
extern soStatusUniqProcess g_wnSheikIronWireStatusUniqProcessShotFall;
extern soStatusUniqProcess g_wnSheikIronWireStatusUniqProcessFall;
extern soStatusUniqProcess g_wnSheikIronWireStatusUniqProcessTakeup;
extern soStatusUniqProcess g_wnLassoStatusUniqProcessHang;
extern soStatusUniqProcess g_wnLassoStatusUniqProcessHangRewind;
extern soStatusUniqProcess g_wnLassoStatusUniqProcessReach;
extern soStatusUniqProcess g_wnLassoStatusUniqProcessFailure;

// HYPOTHESIS: the model node the wire attaches to; -1 means none. A writable file static: the original keeps it in this
// unit's .data (CB60) ahead of the "SheikIronWire" string, and activate() reads it.
static u32 s_attachNodeId = 0xFFFFFFFF;

wnSheikIronWire::wnSheikIronWire(s32 articleId, const wnArticleBuildInfo& info, const wnSheikIronWireData* data) :
    wnWeaponBuilder<wnSheikIronWireModuleAccesserBuildConfig>(
        "SheikIronWire", articleId, info,
        wnModuleAccesserBuildData(0x46, data, info.getHeapModule()->getInstanceHeap(), info.getHeapModule()->getNWModelInstanceHeap(),
                                  info.getHeapModule()->getNWMotionInstanceHeap(), data->m_resGroupNo, -1, &m_paramAccesser,
                                  0, 0, 0, 0, 0, 0, 0)),
    m_param(data->m_param), m_paramAccesser(data->m_param) {
    soStatusUniqProcess* uniqProcs[9];
    uniqProcs[0] = &g_wnSheikIronWireStatusUniqProcessHad;
    uniqProcs[1] = &g_wnSheikIronWireStatusUniqProcessShot;
    uniqProcs[2] = &g_wnSheikIronWireStatusUniqProcessShotFall;
    uniqProcs[3] = &g_wnSheikIronWireStatusUniqProcessFall;
    uniqProcs[4] = &g_wnSheikIronWireStatusUniqProcessTakeup;
    uniqProcs[5] = &g_wnLassoStatusUniqProcessHang;
    uniqProcs[6] = &g_wnLassoStatusUniqProcessHangRewind;
    uniqProcs[7] = &g_wnLassoStatusUniqProcessReach;
    uniqProcs[8] = &g_wnLassoStatusUniqProcessFailure;
    m_moduleAccesser->getStatusModule().addRangeUniqProc(uniqProcs, 9);
    Weapon::deactivate(false);
}

// On the ground the wire is attached to its founder's model node before it is shot; in the air it flies free.
void wnSheikIronWire::activate(int founderTaskId, int archiveId, int team, float lr, bool fromAir) {
    Vec3f zero(0.0f, 0.0f, 0.0f);
    wnActivateDesc desc(founderTaskId, archiveId, archiveId, archiveId, -1, -1, 0, 0, zero, lr, team, 0, 2, 0x80, 0, 0x35f, 0);
    desc.flagsHigh = 1;
    desc.flagsMidHigh = 0;
    desc.flagsMidLow = 1;
    desc.flagsLow = 0;
    desc.unk4DHigh = 0;
    Weapon::activate(&desc);
    if (!fromAir) {
        constraint(-1, -1, -1);
        soResourceModule& resource = m_moduleAccesser->getResourceModule();
        wnLassoAltStatusView* alt = wnLassoGetAltStatus(m_moduleAccesser);
        u32 nodeId = s_attachNodeId;
        int noValue = 0;
        alt->unk18Attach(resource.getResourceIdAccesser()->getBinResId(), noValue, nodeId, nodeId, 1, 0, noValue, -1);
        soPostureModule& posture = m_moduleAccesser->getPostureModule();
        alt = wnLassoGetAltStatus(m_moduleAccesser);
        alt->unkDCFloat(posture.getScale());
        wnLassoGetAltStatus(m_moduleAccesser)->unkA4Int(6);
        m_moduleAccesser->getWorkManageModule().setInt(10, 0x10000005);
        m_moduleAccesser->getPostureModule().setOwnerScale(1.0f);
        updateNodeSRT();
    }
    m_moduleAccesser->getWorkManageModule().setFlag(fromAir, 0x12000003);
}

// The wire never asks to be checked against attack collisions.
bool wnSheikIronWire::notifyEventCollisionAttackCheck(u32 flags) {
    return false;
}

// While the wire hangs from the fighter (link 3) and is flagged as attached, its root node follows the parent's model
// node instead of the posture; otherwise the default posture-driven placement applies.
void wnSheikIronWire::updateNodeSRT() {
    soModuleAccesser* accesser = m_moduleAccesser;
    if (accesser->getLinkModule().isLink(3) &&
        accesser->getWorkManageModule().isFlag(0x12000003)) {
        float scale = accesser->getPostureModule().getScale();
        Vec3f nodeScale;
        nodeScale.m_x = nodeScale.m_y = nodeScale.m_z = scale;
        Vec3f rotation;
        Vec3f position;
        u32 zero = 0;
        Vec3f rawPosition = accesser->getLinkModule().getParentModelNodeGlobalPosition(3, zero, false);
        position = rawPosition;
        Vec3f rawRotation = accesser->getLinkModule().getParentRot(3);
        rotation = rawRotation;
        rotation.m_y += accesser->getPostureModule().getRotYLr();
        accesser->getModelModule().setNodeSRT(0, &nodeScale, &rotation, &position);
    } else {
        StageObject::updateNodeSRT();
    }
}

