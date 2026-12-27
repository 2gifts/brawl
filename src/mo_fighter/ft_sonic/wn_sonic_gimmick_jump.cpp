// MATCH-ONLY: Spring's native getter relocations target sora_melee's existing
// specialization; this TU must not inline or emit a replacement getter body.
#define SO_EVENT_OBSERVER_ID_OUT_OF_LINE
// MATCH-ONLY: the spring offset uses its original module-local Vec2 constructor.
#define MT_VEC2F_CTOR_NOINLINE
// MATCH-ONLY: status resets call the original scalar Vec2 assignment.
#define MT_VEC2F_ASSIGN_NOINLINE
// MATCH-ONLY: the spring emits its native XY-plus-Z constructor.
#define MT_VEC3F_FROM_VEC2_CTOR_NOINLINE
// MATCH-ONLY: the spring calls the module's scalar Vec3 assignment.
#define MT_VEC3F_ASSIGN_NOINLINE
// MATCH-ONLY: the presenter's constructor starts its list lookup from the cached list member.
#define SO_EVENT_PRESENTER_LOOKUP_FROM_MEMBER
// The shoot event is default constructed and then filled in.
#define SO_GIMMICK_SPRING_SHOOT_DEFAULT_CTOR
// MATCH-ONLY: retain the native one-word null-input result (as in the Snake C4 unit).
#define IP_INPUT_BUTTON_RAW
// MATCH-ONLY: the null input answers its sticks with inline stores although Vec2f's constructor is out of line here.
#define IP_NULL_STICK_ZERO_FIELDS
#define SO_GIMMICK_EVENT_PRESENTER_IMPLICIT_DTOR // BYTES: its weak copy follows Weapon::onDeactivate
#define WN_WEAPON_BUILDER
#define WN_SHARED_ARRAYS_1
#define SO_EVENT_OBSERVER_CTOR_EXTERN
#define SO_GIMMICK_EVENT_OBSERVER_INLINE
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_ARTICLE_ANIMCMD_INT
#define SO_KINETIC_ENERGY_ABSTRACT // the base vtable (empty pure slots) and its friction switches are weak copies here
#define WN_BUILD_DATA_INLINE_DTOR // BYTES: the build data temporary's weak destructor comes right after the constructor
#define FT_REL_LINK_EXTERN
#define SO_ARTICLE_LOG_HELPER_LATE // BYTES: the Weapon thunk of updateLogAttackInfo follows getActiveGlobalFrame's
#define SO_PARAM_CUSTOMIZE_IMPL_LATE
#define SO_KINETIC_MEDIATOR_NULL_UPDATE_REVERSED
// The class headers in the order the original parses them (sets the .data order of the null-class vtables).
#include <ip/input.h>
#include <ip/ip_null.h>
#include <so/kinetic/so_kinetic_energy.h>
#include <so/so_kinetic_energy_rot_normal.h>
#include <so/team/so_team.h>
#include <so/resource/so_resource_id_accesser.h>
#include <so/team/so_team_impl.h>
#include <so/kinetic/so_kinetic_energy_null.h>
#include <so/kinetic/so_kinetic_mediator_null.h>
#include <so/article/so_article_mediator_null.h>
#include <so/param/so_param_customize_module_impl.h>
// BYTES: link order, the weapon builder template is declared ahead of the parameter accesser template (the template
// members are emitted last declared first), and the presenter is defined after the spring.
template <class BuildConfig> class wnWeaponBuilder;
#include <wn/sonic/wn_sonic_gimmick_jump_param.h>
#include <wn/wn_module_accesser_builder.h>
// The sora_melee array instances the spring's builders call.
WN_STATUS_PROC_VECTOR_ARG_CTOR(4);
FT_DOL_ARRAY_VECTOR(soAreaContactLog, 4);
#include <wn/sonic/wn_sonic_gimmick_jump.h>
#include <so/so_gimmick_event_presenter.h>
#include <wn/wn_activate_desc.h>
#include <so/so_module_accesser.h>
#include <wn/wn_kinetic_module_impl.h>
#include <so/so_value_accesser.h>
#include <so/so_kinetic_energy_normal.h>
#include <so/so_kinetic_energy_rot_normal.h>
#include <mt/mt_prng.h>

// The presenter's members are weak copies of the unit.
inline soGimmickEventPresenter::soGimmickEventPresenter(int manageID, int sendID)
    : soEventPresenter<soGimmickEventObserver>(manageID, static_cast<short>(3)), m_sendID(sendID) { }

// HYPOTHESIS: article kind 0x70 and the observer arguments.
wnSonicGimmickJump::wnSonicGimmickJump(s32 articleId, const wnArticleBuildInfo& info, const wnSonicGimmickJumpData* data) :
    wnWeaponBuilder<wnSonicGimmickJumpModuleAccesserBuildConfig>(
        "SonicGimmickJump", articleId, info,
        wnModuleAccesserBuildData(0x70, data, info.getHeapModule()->getInstanceHeap(), info.getHeapModule()->getNWModelInstanceHeap(),
                                  info.getHeapModule()->getNWMotionInstanceHeap(), data->m_resGroupNo, -1, &m_paramAccesser,
                                  0, 0, 0, 0, 0, 0, 0)),
    soGimmickEventObserver(-1, -1), m_param(data->m_param), m_paramAccesser(data->m_param), m_groundMovement() {
    soEventManageModule& events = m_moduleAccesser->getEventManageModule();
    soGimmickEventObserver::addObserver(static_cast<soEventManager&>(events).getManageId(), -1);
    m_moduleAccesser->getKineticModule().addEnergy(&m_groundMovement, 2, soKineticEnergy::AttributeFlag(8), -1);
    wnKineticModuleImpl::setOutsideMovementGroundEnergyId(&m_moduleAccesser->getKineticModule(), 2);
    Weapon::deactivate(false);
}

void wnSonicGimmickJump::activate(int founderTaskId, int resourceId, int team,
                                 Vec2f* pos, float lr, bool unk) {
    Vec3f position(pos->m_x, pos->m_y, 0.0f);
    wnActivateDesc desc(founderTaskId, resourceId, resourceId, resourceId, -1, -1, 0, 0, position, lr, team, 0, 2, 0x80,
                        0, 0x35F, 0);
    // HYPOTHESIS: original bitfield names. All bits of flags are defined by
    // native stores; only the cleared top two bits of unk4D are consumed.
    desc.flagsHigh = 1;
    desc.flagsMidHigh = 0;
    desc.flagsMidLow = 1;
    desc.flagsLow = 0;
    desc.unk4DHigh = 0;
    Weapon::activate(&desc);
    if (unk == true) m_moduleAccesser->getWorkManageModule().onFlag(0x12000003);
    m_moduleAccesser->getStatusModule().changeStatusForce(0, m_moduleAccesser);
    m_moduleAccesser->getKineticModule().unableEnergy(0);
    m_moduleAccesser->getKineticModule().unableEnergy(1);
    m_moduleAccesser->getKineticModule().enableEnergy(2);
    m_moduleAccesser->getGroundModule().setCalcLineMove(false, 0);
}

void wnSonicGimmickJump::onDeactivate() {
    soEventManageModule& events = m_moduleAccesser->getEventManageModule();
    const int& sender = static_cast<s16>(soGimmickEventObserver::getObserverId());
    s16 manageId = static_cast<soEventManager&>(events).getManageId();
    soGimmickEventPresenter presenter(manageId, sender);
    soModuleAccesser* acc = m_moduleAccesser;
    soGimmickEventArgs_Disable args;
    presenter.presentEventGimmick(&args, acc, -1);
    Weapon::onDeactivate();
}

void wnSonicGimmickJump::shoot() {
    if (!m_moduleAccesser->getWorkManageModule().isFlag(0x12000003) &&
        m_moduleAccesser->getGroundModule().attachGround(0) == true) {
        m_moduleAccesser->getSituationModule().setKind(Situation_Ground, false);
        m_moduleAccesser->getWorkManageModule().onFlag(0x22000000);
        m_moduleAccesser->getAreaModule().enableArea(0, true, -1);
    } else {
        m_moduleAccesser->getStatusModule().changeStatusRequest(1, m_moduleAccesser);
    }
}

void wnSonicGimmickJump::notifyEventChangeStatus(int kind, int prevKind, const soStatusData* data, soModuleAccesser* acc) {
    Weapon::notifyEventChangeStatus(kind, prevKind, data, acc);
    if (false) { Vec2f unused(0.0f, 0.0f); } // MATCH-ONLY: places the weak Vec2f constructor after this function.
    // HYPOTHESIS: names of the spring's article statuses remain unresolved.
    if (kind == 1) {
        soKineticEnergyNormal& normal = dynamic_cast<soKineticEnergyNormal&>(
            *m_moduleAccesser->getKineticModule().getEnergy(0));
        soModuleAccesser* const& ownAcc = static_cast<soModuleAccesser*>(m_moduleAccesser);
        float speedY = soValueAccesser::getConstantFloat(acc, 0xFA4, 0);
        Vec2f speed;
        speed.m_x = 0.0f;
        speed.m_y = speedY;
        normal.resetEnergy(0, speed, Vec3f(0.0f, 0.0f, 0.0f), ownAcc);
        float accelerationY = soValueAccesser::getConstantFloat(acc, 0xFA5, 0);
        Vec2f acceleration;
        acceleration.m_x = 0.0f;
        acceleration.m_y = accelerationY;
        normal.m_accel = acceleration;
        float targetY = soValueAccesser::getConstantFloat(acc, 0xFA6, 0);
        Vec2f target;
        target.m_x = 0.0f;
        target.m_y = targetY;
        normal.m_speedTarget = target;
        m_moduleAccesser->getKineticModule().enableEnergy(0);
        soKineticEnergyRotNormal& angular = dynamic_cast<soKineticEnergyRotNormal&>(
            *m_moduleAccesser->getKineticModule().getEnergy(1));
        float rate = soValueAccesser::getConstantFloat(acc, 0xFA7, 0) +
                     randf() * (soValueAccesser::getConstantFloat(acc, 0xFA8, 0) - soValueAccesser::getConstantFloat(acc, 0xFA7, 0));
        // Native bge takes the positive direction when LR is unordered as well.
        int sign = m_moduleAccesser->getPostureModule().getLr() < 0.0f ? -1 : 1;
        float signedRate = rate * sign;
        angular.m_rotSpeed = Vec3f(0.0f, 0.0f, signedRate);
        m_moduleAccesser->getKineticModule().enableEnergy(1);
    }
    if (kind == 3) {
        soKineticEnergyNormal& normal = dynamic_cast<soKineticEnergyNormal&>(
            *m_moduleAccesser->getKineticModule().getEnergy(0));
        soModuleAccesser* const& ownAcc = static_cast<soModuleAccesser*>(m_moduleAccesser);
        float speedY = soValueAccesser::getConstantFloat(acc, 0xFA9, 0);
        Vec2f speed;
        speed.m_x = 0.0f;
        speed.m_y = speedY;
        normal.resetEnergy(0, speed, Vec3f(0.0f, 0.0f, 0.0f), ownAcc);
        float accelerationY = soValueAccesser::getConstantFloat(acc, 0xFA5, 0);
        Vec2f acceleration;
        acceleration.m_x = 0.0f;
        acceleration.m_y = accelerationY;
        normal.m_accel = acceleration;
        float targetY = soValueAccesser::getConstantFloat(acc, 0xFA6, 0);
        Vec2f target;
        target.m_x = 0.0f;
        target.m_y = targetY;
        normal.m_speedTarget = target;
        m_moduleAccesser->getKineticModule().enableEnergy(0);
        soKineticEnergyRotNormal& angular = dynamic_cast<soKineticEnergyRotNormal&>(
            *m_moduleAccesser->getKineticModule().getEnergy(1));
        int sign = m_moduleAccesser->getPostureModule().getLr() < 0.0f ? -1 : 1;
        float direction = sign;
        float rate = soValueAccesser::getConstantFloat(acc, 0xFAA, 0);
        float signedRate = rate * direction;
        angular.m_rotSpeed = Vec3f(0.0f, 0.0f, signedRate);
        m_moduleAccesser->getKineticModule().enableEnergy(1);
    }
}

void wnSonicGimmickJump::updateNodeSRT() {
    float scale = m_moduleAccesser->getPostureModule().getScale();
    Vec3f scaling;
    scaling.m_x = scale;
    scaling.m_y = scale;
    scaling.m_z = scale;
    Vec3f position = m_moduleAccesser->getPostureModule().getPos();
    Vec3f rotation = m_moduleAccesser->getPostureModule().getRot(0);
    m_moduleAccesser->getModelModule().setNodeRotate(4, &rotation);
    m_moduleAccesser->getModelModule().setNodeScale(0, &scaling);
    m_moduleAccesser->getModelModule().setNodeTranslate(0, &position);
}

void wnSonicGimmickJump::notifyEventGimmick(soGimmickEventArgs* args, int*) {
    if (args->m_kind == Gimmick::Event_Exit) return;
    // MATCH-ONLY: preserve the original exclusive range comparisons.
    if (args->m_kind <= Gimmick::Spring_Event_On - 1 || args->m_kind >= Gimmick::Spring_Event_Pos + 1) return;
    switch (args->m_kind) {
    case Gimmick::Spring_Event_On: {
        soModuleAccesser* acc = m_moduleAccesser;
        Vec2f top2 = Vec2f(m_moduleAccesser->getPostureModule().getPos()) +
                     Vec2f(soValueAccesser::getConstantFloat(acc, 0xFA1, 0), soValueAccesser::getConstantFloat(acc, 0xFA2, 0));
        static_cast<soGimmickSpringEventArgs*>(args)->m_topPos = Vec3f(top2, 0.0f);
        soGimmickSpringEventArgs_Shoot event;
        event.m_topPos = Vec3f(top2, 0.0f);
        event.m_bounce = soValueAccesser::getConstantFloat(m_moduleAccesser, 0xFA0, 0);
        event.m_rot = 0.0f;
        soEventManageModule& events = m_moduleAccesser->getEventManageModule();
        const int& sender = static_cast<s16>(soGimmickEventObserver::getObserverId());
        s16 manageId = static_cast<soEventManager&>(events).getManageId();
        soGimmickEventPresenter presenter(manageId, sender);
        presenter.presentEventGimmick(&event, m_moduleAccesser, -1);
        m_moduleAccesser->getSoundModule().playSE(static_cast<SndID>(0x1989), false, 1, 0);
        break;
    }
    default: break;
    }
}
