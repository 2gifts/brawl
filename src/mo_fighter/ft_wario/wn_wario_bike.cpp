#define WN_CONTROLLER_NULL_ARRAYS_FN // BYTES: .bss order, the clatter singleton precedes the controller one (as Super Sonic)
#define SO_CONTROLLER_LINK_REF_INLINE_DTOR // BYTES: the controller builder destructor leaves a weak copy of the module destructor here; its vtable stays with sora_melee
#define WN_WARIO_BIKE_GENERIC_BUILDER // this unit instantiates the generic weapon builder template (see the header)
#define WN_WEAPON_BUILDER
#define WN_WEAPON_NO_COMMON_ENERGIES // the bike builder holds no common energies (its mediator owns all three)
#define WN_WEAPON_BUILDER_CTOR_NO_FLAG
#define WN_DAMAGE_ACTOR_INTERFACE
#define WN_DAMAGE_EFFECTOR_NULL_EXTERN
#define SO_KINETIC_ENERGY_ABSTRACT // the base vtable (empty pure slots) and its friction switches are weak copies here
#define IP_INPUT_BUTTON_RAW // BYTES: IpNull::getButton returns the raw button mask (8 bytes, not a struct copy)
#define MT_VEC3F_IMPLICIT_ASSIGN // BYTES: this unit copies Vec3f as an aggregate (word moves), see mt_vector.h
#define MT_VEC2F_ASSIGN_NOINLINE // BYTES: the native code calls Vec2f's assignment out of line
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
#define WN_ARTICLE_ANIMCMD_INT
#define FT_REL_LINK_EXTERN
#define WN_KINETIC_GENERIC_BUILDER
#define WN_KINETIC_UPDATE_HELPER // BYTES: the mediator's updateEnergy passes soKineticUpdateEnergyHelper down the pools
#define WN_KINETIC_POOL_SUB_LOOPS // BYTES: link order, the per-energy update loop belongs to the sub-pool
#define SO_LINE_INVERT_HIERARCHY_CLEAR_SPEED // BYTES: link order, every pool level forwards clearSpeed itself
#define WN_KINETIC_MEDIATOR_LATE // BYTES: link order, the mediator template is declared after the accesser and builder templates
#define SO_LINE_INVERT_HIERARCHY_IMPLICIT_DTOR // BYTES: the upper pool levels have no destructor of their own
#define WN_KINETIC_MEDIATOR_OUT_OF_CLASS // BYTES: link order, the mediator and its pools are instantiated at the end of the unit
#define WN_BUILD_DATA_INLINE_DTOR // BYTES: the build data temporary's weak destructor comes right after getHeapModule
// BYTES: link order. MWCC emits the weak vtables (and with them their inline virtual functions) in reverse order of the
// class definitions; these headers come first, in the order the original defines the classes (as in the Ikarus).
#define SO_PARAM_CUSTOMIZE_IMPL_LATE
#define SO_ARTICLE_LOG_HELPER_LATE
#include <ip/ip_null.h>
#include <so/kinetic/so_kinetic_energy.h>
#include <ft/builder/ft_dol_array_list.h>
#include <so/team/so_team.h>
#include <so/resource/so_resource_id_accesser.h>
#include <so/team/so_team_impl.h>
#include <so/article/so_article_mediator_null.h>
#include <so/param/so_param_customize_module_impl.h>
// BYTES: link order, the weapon builder template is declared ahead of the parameter accesser template (the template
// members are emitted last declared first).
template <class BuildConfig> class wnWeaponBuilder;
#include <wn/wario/wn_wario_bike_param.h>
#include <wn/wn_module_accesser_builder.h>
// These vectors are built by their sora_melee constructors.
WN_STATUS_PROC_VECTOR_ARG_CTOR(19);
FT_DOL_ARRAY_VECTOR(soCollisionAttackPart, 4);
FT_DOL_ARRAY_VECTOR(soCollisionAttackAbsolute, 1);
FT_DOL_ARRAY_VECTOR(soCollisionHitPart, 4);
#include <wn/wario/wn_wario_bike_kinetic_transactor.h>
#include <wn/wario/wn_wario_bike.h>
#include <so/stop/so_stop_module_impl.h>
#include <ft/ft_entry.h>
#include <it/item.h>
#include <gf/gf_task_scheduler.h>
#include <so/damage/so_damage_util_actor.h>
#include <so/so_external_value_accesser.h>
#include <wn/wn_kinetic_transactor.h>
#include <wn/wn_activate_desc.h>
#include <wn/wario/wn_wario_bike_link_event.h>
#include <so/so_module_accesser.h>
#include <so/so_value_accesser.h>
#include <wn/wario/wn_wario_bike_status_uniq_process.h>
#include <it/it_manager.h>
#include <ft/wario/ft_wario_unk8.h>
#include <so/kinetic/so_kinetic_energy_null.h>

// HYPOTHESIS: shared-header records; see ft_wario_unk8.h. Keep native initialization order.
static ftWarioUnk8 s_unkTag0(0xff, 0);
static ftWarioUnk8 s_unkTag1(0xff, 1);

#pragma dont_inline on // BYTES: the native constructor calls its helpers out of line
wnWarioBike::wnWarioBike(s32 articleId, const wnArticleBuildInfo& info, const wnWarioBikeData* data) :
    wnWeaponBuilder<wnWarioBikeModuleAccesserBuildConfig>(
        "WarioBike", articleId, info,
        wnModuleAccesserBuildData(0x60, data, info.getHeapModule()->getInstanceHeap(),
                                  info.getHeapModule()->getNWModelInstanceHeap(), info.getHeapModule()->getNWMotionInstanceHeap(),
                                  data->m_resGroupNo, -1, &m_paramAccesser, 0, 0, 0, 0, 0, 0, 0)),
    m_param(const_cast<wnWarioBikeParam*>(data->m_param)), m_paramAccesser(data->m_param) {
    soStatusUniqProcess* uniqProcs[19] = {};
    uniqProcs[0] = wnWarioBikeStatusUniqProcessStart::getInstance();
    uniqProcs[1] = wnWarioBikeStatusUniqProcessStart::getInstance();
    uniqProcs[2] = wnWarioBikeStatusUniqProcessDrive::getInstance();
    uniqProcs[3] = wnWarioBikeStatusUniqProcessWheelie::getInstance();
    uniqProcs[4] = wnWarioBikeStatusUniqProcessBump::getInstance();
    uniqProcs[5] = wnWarioBikeStatusUniqProcessTurnStart::getInstance();
    uniqProcs[6] = wnWarioBikeStatusUniqProcessTurnLoop::getInstance();
    uniqProcs[7] = wnWarioBikeStatusUniqProcessTurnEnd::getInstance();
    uniqProcs[8] = wnWarioBikeStatusUniqProcessTurnDown::getInstance();
    uniqProcs[9] = wnWarioBikeStatusUniqProcessUtility::getInstance();
    uniqProcs[10] = wnWarioBikeStatusUniqProcessEscape::getInstance();
    uniqProcs[11] = wnWarioBikeStatusUniqProcessDown::getInstance();
    uniqProcs[13] = wnWarioBikeStatusUniqProcessItem::getInstance();
    uniqProcs[14] = wnWarioBikeStatusUniqProcessAppeal::getInstance();
    getModuleAccesser()->getStatusModule().addRangeUniqProc(uniqProcs, 19);
    getModuleAccesser()->getCollisionHitModule().add((soSet<soCollisionHitData::Simple>*)data->m_hitData, 0);
    if (!itManager::getInstance()->isCompItemKindArchive(static_cast<itKind>(0x5C), 0, true))
        itManager::getInstance()->preloadItemKindArchive(static_cast<itKind>(0x5C), 0, static_cast<itArchive::Type>(0), true);
    Weapon::deactivate(false);
}
#pragma dont_inline off

// Link 5 identifies the rider selected by side-special entry. When a bike item
// is reclaimed, this can be its previous rider rather than its new founder.
void wnWarioBike::activate(int founderTaskId, int riderTaskId, int resourceId,
                           int team, Vec3f* position, float lr) {
    wnActivateDesc desc;
    desc.founderTaskId = founderTaskId;
    desc.resourceId = resourceId;
    desc.unk8 = resourceId;
    desc.unkC = resourceId;
    desc.unk10 = -1;
    desc.unk14 = -1;
    desc.unk18 = 0;
    desc.unk1C = 0;
    desc.pos = *position;
    desc.lr = lr;
    desc.team = team;
    desc.life = 0;
    desc.unk38 = 2;
    desc.unk3C = 0x80;
    desc.unk40 = 0;
    desc.unk48 = 0;
    desc.flagsHighPair = 3;
    desc.flagsMidPair = 0;
    desc.flagsBit3 = 1;
    desc.flagsLow = 0;
    desc.unk4DHigh = 0;
    desc.flag4DBit7 = true;
    desc.unk44 = 0x50;
    Weapon::activate(&desc);

    soLinkModule& link = m_moduleAccesser->getLinkModule();
    link.setAttribute(3, static_cast<soLinkConnection::Attribute>(3), false);
    link.setAttribute(3, soLinkConnection::Attribute_Reference_Parent_Unknown_4, true);
    link.setAttribute(3, soLinkConnection::Attribute_Reference_Parent_Stop, true);
    link.setAttribute(3, soLinkConnection::Attribute_Reference_Parent_Shake, true);
    link.setAttribute(3, static_cast<soLinkConnection::Attribute>(15), true);
    m_moduleAccesser->getWorkManageModule().onFlag(0x12000000);
    m_moduleAccesser->getWorkManageModule().setInt(resourceId, 0x10000006);
    m_moduleAccesser->getWorkManageModule().setInt(*static_cast<const int*>(m_data) + 1, 0x10000005);
    m_moduleAccesser->getKineticModule().unableEnergyAll();

    int taskId = m_taskId;
    ftWarioBikeTaskEvent event(0x45C, taskId);
    link.link(5, riderTaskId);
    link.sendEventParents(5, event);
    m_moduleAccesser->getDamageModule().setNoReactionModePerfect(true);
    m_moduleAccesser->getGroundModule().setEventToGround(true, 0);
}

void wnWarioBike::processUpdate() {
    if (m_moduleAccesser->getWorkManageModule().isFlag(0x2200000B)) {
        m_moduleAccesser->getWorkManageModule().offFlag(0x2200000B);
        deactivate(false);
        return;
    }

    Weapon::processUpdate();
    m_moduleAccesser->getWorkManageModule().setFloat(
        m_moduleAccesser->getPostureModule().getLr(), 0x21000008);
}

void wnWarioBike::notifyEventLink(soLinkEventArgs* eventInfo,
                                  soModuleAccesser* accesser,
                                  StageObject* other, int unk4) {
    soWorkManageModule& work = accesser->getWorkManageModule();
    soKineticModule& kinetic = accesser->getKineticModule();
    soPostureModule& posture = accesser->getPostureModule();
    soStatusModule& status = accesser->getStatusModule();
    soLinkModule& link = accesser->getLinkModule();
    if (other->m_taskCategory == gfTask::Category_Fighter &&
        (other->soGetSubKind() == Fighter_Wario || other->soGetSubKind() == Fighter_WarioMan) &&
        link.isLink(3)) {
        u32 parentTaskId;
        u32 taskId = other->m_taskId;
        parentTaskId = link.getParentTaskId(3);
        if (parentTaskId == taskId) {
            switch (eventInfo->m_eventKind) {
            case 1109: {
                soKineticEnergyNormal& normal = dynamic_cast<soKineticEnergyNormal&>(*kinetic.getEnergy(0));
                wnKineticEnergyGravity& gravity = dynamic_cast<wnKineticEnergyGravity&>(*kinetic.getEnergy(1));
                const Vec2f& speed = static_cast<ftWarioBikeSpeedEvent*>(eventInfo)->speed;
                normal.m_speed = Vec2f(speed.m_x, 0.0f);
                gravity.m_speedY = speed.m_y;
                Vec3f parentPosition = link.getParentModelNodeGlobalPosition(3, static_cast<u32>(0), false);
                posture.setPos(&parentPosition);
                posture.setLr(link.getParentLr(3));
                posture.updateRotYLr();
                link.removeModelConstraint(true);
                link.setModelConstraintAttribute(3, true);
                link.setAttribute(3, static_cast<soLinkConnection::Attribute>(3), false);
                gfTaskScheduler::getInstance()->changeTaskPriorityRequest(m_taskId, 5);
                accesser->getWorkManageModule().onFlag(0x12000002);
                work.onFlag(0x22000000);
                status.changeStatusRequest(2, accesser);
                return;
            }
            case 1110:
                status.changeStatusRequest(9, accesser);
                return;
            case 1111:
                static_cast<ftWarioBikeSpeedEvent*>(eventInfo)->speed =
                    kinetic.getSumSpeed(soKineticEnergy::AttributeFlag(1));
                if (accesser->getSituationModule().getKind() == Situation_Ground)
                    status.changeStatusRequest(10, accesser);
                else
                    status.changeStatusRequest(13, accesser);
                return;
            case 1112:
                static_cast<ftWarioBikeSpeedEvent*>(eventInfo)->speed =
                    kinetic.getSumSpeed(soKineticEnergy::AttributeFlag(1));
                return;
            case 1114: {
                if (link.isModelConstraint()) link.removeModelConstraint(true);
                soKineticModule& releaseKinetic = accesser->getKineticModule();
                soKineticEnergyNormal& normal = dynamic_cast<soKineticEnergyNormal&>(*releaseKinetic.getEnergy(0));
                // HYPOTHESIS: this parameter is the multiplier for the release velocity.
                Vec2f speed = static_cast<ftWarioBikeSpeedEvent*>(eventInfo)->speed * m_param->unk90;
                normal.m_speed = speed;
                normal.enable();
                accesser->getKineticModule().unableEnergy(1);
                status.changeStatusRequest(13, accesser);
                return;
            }
            case 1113:
                status.changeStatusRequest(11, accesser);
                return;
            case 1115:
                status.changeStatusRequest(14, accesser);
                return;
            case 60:
                link.setModelConstraintAttribute(3, false);
                if (link.isModelConstraint()) {
                    link.removeModelConstraint(true);
                    status.changeStatusRequest(13, accesser);
                }
                break;
            case 0:
                work.onFlag(0x2200000B);
                break;
            }
            goto baseEvent;
        }
    }
    if (link.isLink(5)) {
        u32 parentTaskId;
        u32 taskId = other->m_taskId;
        parentTaskId = link.getParentTaskId(5);
        if (parentTaskId == taskId) {
            switch (eventInfo->m_eventKind) {
            case 0:
                work.onFlag(0x2200000B);
                break;
            }
            goto baseEvent;
        }
    }
    switch (eventInfo->m_eventKind) {
    case StageObject::Link::Event_Touch_Item:
        if (link.isLinked(6)) {
            StageObject* item = static_cast<soLinkTouchItemEventArgs*>(eventInfo)->m_item;
            switch (item->soGetSubKind()) {
            case 5:
            case 15:
                accesser->getLinkModule().sendEventParents(3, *eventInfo);
                break;
            }
        }
        break;
    }
baseEvent:
    Weapon::notifyEventLink(eventInfo, accesser, other, unk4);
}

void wnWarioBike::notifyEventCollisionAttack(float power, const soCollisionLog* log,
                                             soModuleAccesser* accesser) {
    gfTask* task = gfTaskScheduler::getInstance()->getTaskById(
        static_cast<gfTask::Category>(log->m_taskCategory), log->m_taskId);
    soCollisionAttackData* attackData = accesser->getCollisionAttackModule().getData(
        log->m_damageIndex, log->m_isAbsolute);
    int frames = soDamageUtilActor::calcHitStopFrame(
        accesser, power, 1.0f, 1.0f, attackData, 0);

    // Native only substitutes the target reaction frame for the log's
    // reaction-frame case; the task is looked up from the collision log.
    if (log->m_kind == 1 && task != nullptr) {
        StageObject& target = dynamic_cast<StageObject&>(*task);
        soCollisionHitModule* hit =
            soExternalValueAccesser::getCollisionHitModule(&target);
        if (hit->isReactionFrame()) frames = hit->getReactionFrame();
    }

    soWorkManageModule& work = m_moduleAccesser->getWorkManageModule();
    int pending = work.getInt(0x10000007);
    if (pending < frames) pending = frames;
    work.setInt(pending, 0x10000007);
}

bool wnWarioBike::notifyEventCollisionAttackCheck(u32 flags) {
    (void)flags;
    int count = m_moduleAccesser->getWorkManageModule().getInt(0x10000007);
    if (count > 0) {
        struct CollisionAttackEvent : soLinkEventArgs {
            int m_count;
            u8 m_unk0C;

            explicit CollisionAttackEvent(int value)
                : soLinkEventArgs(2115), m_count(value), m_unk0C(0) {}
        } event(count);

        m_moduleAccesser->getLinkModule().sendEventParents(3, event);
        m_moduleAccesser->getStopModule().setHitStopFrame(count, false);
        m_moduleAccesser->getWorkManageModule().setInt(0, 0x10000007);
    }
    return false;
}

// Rider events govern release, throws, and the transfer of the bike's speed.

// The gravity energy's weak teardown is emitted here too (its pool lives in the bike builder). BYTES: link order, the
// class's weak vtable is created where this body is parsed, last in the unit, and so leads the weak virtual functions
// (it claims the kinetic energy base's friction switches).
inline wnKineticEnergyGravity::~wnKineticEnergyGravity() { }
