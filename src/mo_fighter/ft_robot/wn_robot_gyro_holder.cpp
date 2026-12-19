#define SO_BUILD_DATA_SLOPE_LIMIT_EXTERNAL // BYTES: this unit emits no getSlopeAngleLimit copy (its 20.0f is absent from the unit's .rodata)
#define WN_STATUS_NO_TAIL // the null kinetic builder follows the status builder directly
#define WN_WEAPON_NO_COMMON_ENERGIES // the holder has no kinetic module of its own
#define WN_WEAPON_BUILDER_CTOR_NO_FLAG
#define MT_VEC3F_IMPLICIT_ASSIGN // BYTES: this unit copies Vec3f as an aggregate (word moves), see mt_vector.h
#define WN_WEAPON_BUILDER
#define WN_ROBOT_GYRO_HOLDER_BUILDER
#define WN_ARTICLE_ANIMCMD_INT
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
#define FT_REL_LINK_EXTERN
#define IP_INPUT_BUTTON_RAW // BYTES: IpNull returns its one-word button mask directly.
#include <wn/wn_module_accesser_builder.h>
WN_STATUS_PROC_VECTOR_ARG_CTOR(3);
#include <wn/robot/wn_robot_gyro_holder.h>
#include <ft/robot/ft_robot_link_event.h>
#include <wn/wn_activate_desc.h>
#include <so/so_value_accesser.h>
#include <so/so_module_accesser.h>

wnRobotGyroHolder::wnRobotGyroHolder(s32 articleId, const ftRobotArticleConstructionInfo& info, void* data)
    : wnWeaponBuilder<wnRobotGyroHolderModuleAccesserBuildConfig>(
          "RobotGyroHolder", articleId, info,
          wnModuleAccesserBuildData(0x2f, data,
              info.getHeapModule()->getInstanceHeap(),
              info.getHeapModule()->getNWModelInstanceHeap(),
              info.getHeapModule()->getNWMotionInstanceHeap(),
              static_cast<u8>(static_cast<wnRobotArticleData*>(data)->m_resGroupNo), -1, &g_soParamAccesserNull,
              0, 0, 0, 0, 0, 0, 0)) {
    // The holder's three statuses have no process of their own.
    soStatusUniqProcess* uniqProcs[3] = {};
    getModuleAccesser()->getStatusModule().addRangeUniqProc(uniqProcs, 3);
    Weapon::deactivate(false);
}

wnRobotGyroHolder::~wnRobotGyroHolder() { }

void wnRobotGyroHolder::activate(s32 founderTaskId, u32 resourceId, s32 team,
                                 float lr, const Vec3f& position, SituationKind situation) {
    wnActivateDesc desc;
    desc.founderTaskId = founderTaskId;
    desc.resourceId = resourceId;
    desc.unk8 = resourceId;
    desc.unkC = resourceId;
    desc.unk10 = -1;
    desc.unk14 = -1;
    desc.unk18 = 0;
    desc.unk1C = 0;
    desc.pos = position;
    desc.lr = lr;
    desc.team = team;
    desc.life = 0;
    desc.unk38 = 2;
    desc.unk3C = 0x80;
    desc.unk40 = 0;
    desc.unk44 = 0x35f;
    desc.unk48 = 0;
    desc.flagsHighPair = 3;
    desc.flagsMidPair = 0;
    desc.flagsBit3 = 1;
    desc.flagsLow = 0;
    desc.unk4DHigh = 0;
    Weapon::activate(&desc);
    if (situation == Situation_Air) {
        m_moduleAccesser->getWorkManageModule().onFlag(0x22000002);
    }
    m_moduleAccesser->getStatusModule().changeStatusForce(0, m_moduleAccesser);
    // HYPOTHESIS: flag 8 selects the holder's model constraint policy.
    m_moduleAccesser->getLinkModule().setModelConstraintFlag(8);
}

void wnRobotGyroHolder::onDeactivate() { }

void wnRobotGyroHolder::notifyEventLink(soLinkEventArgs* event, soModuleAccesser* acc,
                                       StageObject* parent, int index) {
    switch (event->m_eventKind) {
    case 0x839:
        if (acc->getStatusModule().getStatusKind() == 0) {
            m_moduleAccesser->getStatusModule().changeStatusRequest(1, m_moduleAccesser);
        }
        break;
    case 0x83b:
        m_moduleAccesser->getStatusModule().changeStatusRequest(2, m_moduleAccesser);
        break;
    case 0x83c:
        m_moduleAccesser->getWorkManageModule().offFlag(0x22000002);
        m_moduleAccesser->getWorkManageModule().onFlag(0x22000001);
        break;
    case 0x83d:
        m_moduleAccesser->getWorkManageModule().onFlag(0x22000002);
        m_moduleAccesser->getWorkManageModule().onFlag(0x22000001);
        break;
    }
    Weapon::notifyEventLink(event, acc, parent, index);
}

