#define MT_VEC3F_ASSIGN_NOINLINE
#define WN_WEAPON_BUILDER
#define SO_TEAM_DTOR_WEAK // BYTES: the team implementation calls its base teardown, a weak copy of this unit
#define SO_SOUND_3D_GENERATOR_ACCESSER_DTOR_WEAK // BYTES: the sound builder teardown leaves a weak copy of the accesser destructor here
#define WN_ARTICLE_ANIMCMD_INT
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
#define FT_REL_LINK_EXTERN
#define IP_INPUT_BUTTON_RAW // BYTES: IpNull returns its one-word button mask directly.
#include <wn/wn_module_accesser_builder.h>
// These vectors are built by their sora_melee constructors.
WN_STATUS_PROC_VECTOR_ARG_CTOR(3);
FT_DOL_ARRAY_VECTOR(soInterpolation<Vec3f>, 2);
#include <wn/robot/wn_robot_gyro.h>
#include <ft/robot/ft_robot_link_event.h>
#include <wn/wn_activate_desc.h>
#include <so/so_value_accesser.h>
#include <so/so_module_accesser.h>

wnRobotGyro::wnRobotGyro(s32 articleId, const ftRobotArticleConstructionInfo& info, void* data)
    : wnWeaponBuilder<wnRobotGyroModuleAccesserBuildConfig>(
          "RobotGyro", articleId, info,
          wnModuleAccesserBuildData(0x2d, data,
              info.getHeapModule()->getInstanceHeap(),
              info.getHeapModule()->getNWModelInstanceHeap(),
              info.getHeapModule()->getNWMotionInstanceHeap(),
              static_cast<u8>(static_cast<wnRobotArticleData*>(data)->m_resGroupNo), 0, &g_soParamAccesserNull,
              0, 0, 0, 0, 0, 0, 0)) {
    m_param = static_cast<wnRobotArticleData*>(data)->m_param;
    // HYPOTHESIS: the original registers its three embedded processes through the first one's address.
    soStatusUniqProcess* procs[3];
    procs[0] = &m_hold;
    procs[1] = &m_hold;
    procs[2] = &m_hold;
    m_moduleAccesser->getStatusModule().addRangeUniqProc(procs, 3);
    Weapon::deactivate(false);
}

void wnRobotGyro::activate(s32 founderTaskId, u32 resourceId, s32 team,
                           const Vec3f& position, float lr, float power) {
    wnActivateDesc desc;
    desc.founderTaskId = founderTaskId;
    desc.resourceId = resourceId;
    desc.unk8 = resourceId;
    desc.unkC = resourceId;
    desc.unk10 = -1;
    desc.unk14 = -1;
    desc.unk18 = 0;
    desc.unk1C = 0;
    // MATCH-ONLY: activation copies position with integer moves.
    __memcpy(&desc.pos, &position, sizeof(Vec3f));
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
    // HYPOTHESIS: this work float carries the founder's Gyro charge/power.
    m_moduleAccesser->getWorkManageModule().setFloat(power, 0x11000001);
    m_moduleAccesser->getStatusModule().changeStatusForce(0, m_moduleAccesser);
}

void wnRobotGyro::onDeactivate() { }

// Keep the visual article's root synchronized with the weapon posture.
void wnRobotGyro::updateNodeSRT() {
    float size = m_moduleAccesser->getPostureModule().getScale();
    Vec3f scale;
    scale.m_z = size;
    scale.m_y = size;
    scale.m_x = size;
    Vec3f rotation;
    Vec3f position;
    position = m_moduleAccesser->getPostureModule().getPos();
    rotation = m_moduleAccesser->getPostureModule().getRot(0);
    m_moduleAccesser->getModelModule().setNodeSRT(0, &scale, &rotation, &position);
}

void wnRobotGyro::notifyEventLink(soLinkEventArgs* event, soModuleAccesser* acc,
                                 StageObject* parent, int index) {
    switch (event->m_eventKind) {
    case 0x839:
        if (acc->getStatusModule().getStatusKind() == 0) {
            m_moduleAccesser->getStatusModule().changeStatusRequest(1, m_moduleAccesser);
        }
        break;
    case 0x83a:
        m_moduleAccesser->getStatusModule().changeStatusRequest(2, m_moduleAccesser);
        break;
    }
    Weapon::notifyEventLink(event, acc, parent, index);
}

