#define MT_VEC3F_ASSIGN_NOINLINE
#define WN_WEAPON_BUILDER
#define WN_ROBOT_GYRO_BUILDER
#define SO_TEAM_DTOR_WEAK // BYTES: the team implementation calls its base teardown, a weak copy of this unit
#define SO_SOUND_3D_GENERATOR_ACCESSER_DTOR_WEAK // BYTES: the sound builder teardown leaves a weak copy of the accesser destructor here
#define WN_ARTICLE_ANIMCMD_INT
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
#define FT_REL_LINK_EXTERN
#define IP_INPUT_BUTTON_RAW // BYTES: IpNull returns its one-word button mask directly.
#define WN_TEAM_MODULE_BUILDER_PARTIAL // BYTES: link order, the team builder is instantiated on use (team teardown after the posture builder)
#define WN_PARAM_CUSTOMIZE_BUILDER_PARTIAL // BYTES: link order, the customize builder is instantiated on use
#define WN_KINETIC_MANAGER_INSTANTIATED_AFTER_MEDIATOR_DTOR_ORDER_POKE_TRAINER_ICE_DODGE_PAD_LENGTH_SCANNED_ON_WINDOWS_CI_AND_LINUX_SERVER_CI_WITH_WN_ICE_PAD_INCLUDE_2026_12_23_AFTER_PR_1258_M // BYTES: link order, the energy manager's weak destructor follows the mediator's
#define SO_KINETIC_MEDIATOR_NULL_UPDATE_REVERSED
#define WN_BUILD_DATA_INLINE_DTOR
#define SO_PARAM_CUSTOMIZE_IMPL_LATE
#define SO_ARTICLE_LOG_HELPER_LATE
#include <ip/ip_null.h>
#include <ft/builder/ft_dol_array_list.h>
#include <so/team/so_team.h>
#include <so/resource/so_resource_id_accesser.h>
#include <so/team/so_team_impl.h>
#include <so/kinetic/so_kinetic_mediator_null.h>
#include <so/article/so_article_mediator_null.h>
#include <so/param/so_param_customize_module_impl.h>
#include <wn/wn_module_accesser_builder.h>
// These vectors are built by their sora_melee constructors. The status process holder is the class template's
// (instantiated on use, which places its destructor after the transition builder's).
SO_DECLARE_STATUS_PROC_VECTOR(3, (s32));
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
    // The three statuses are registered through the first embedded process's address (the same pointer three times).
    soStatusUniqProcess* procs[3];
    procs[0] = &m_hold;
    procs[1] = &m_hold;
    procs[2] = &m_hold;
    m_moduleAccesser->getStatusModule().addRangeUniqProc(procs, 3);
    Weapon::deactivate(false);
}

wnRobotGyro::~wnRobotGyro() { }

void wnRobotGyro::activate(s32 founderTaskId, u32 resourceId, s32 team,
                           const Vec3f& position, float lr, float power) {
    // The descriptor is built member by member; the flag bytes are written field by field afterwards.
    wnActivateDesc desc(founderTaskId, resourceId, resourceId, resourceId, -1, -1, 0, 0, position, lr, team, 0, 2, 0x80, 0,
                        0x35f, 0);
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

