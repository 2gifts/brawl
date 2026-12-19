#define WN_DIDDY_BARREL_GENERIC_BUILDER // this unit instantiates the generic weapon builder template (see the header)
#define WN_WEAPON_BUILDER
#define WN_WEAPON_NO_COMMON_ENERGIES // the barrel builder holds no common energies (its mediator owns all five)
#define WN_WEAPON_BUILDER_CTOR_NO_FLAG
#define WN_DAMAGE_ACTOR_INTERFACE
#define WN_DAMAGE_EFFECTOR_NULL_EXTERN
#define SO_SOUND_3D_GENERATOR_ACCESSER_DTOR_WEAK // this article owns the weak copy of the sound accesser destructor
#define WN_PARAM_ACCESSER_INLINE_DTOR
#define SO_PARAM_ACCESSER_DTOR_NEVER_INLINE // this article owns the weak copy of the empty accesser base destructor
#define SO_KINETIC_ENERGY_ABSTRACT // the base vtable (empty pure slots) and its friction switches are weak copies here
#define IP_INPUT_BUTTON_RAW // BYTES: IpNull::getButton returns the raw button mask (8 bytes, not a struct copy)
#define MT_VEC2F_ASSIGN_NOINLINE // BYTES: the native code calls Vec2f's assignment out of line
#define MT_VEC3F_CTOR_NOINLINE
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
#define WN_PARAM_CUSTOMIZE_BUILDER_PARTIAL // BYTES: link order, the two module builders below are instantiated on use
#define WN_TEAM_MODULE_BUILDER_PARTIAL
// BYTES: link order. A parsed inline destructor of a class derived from soKineticEnergyNormal claims the base destructor's
// place among the weak functions; the fighter energies are declared without destructor bodies here.
#define FT_KINETIC_NORMAL_FAMILY_DTORS_EXTERN
#define WN_BUILD_DATA_INLINE_DTOR // BYTES: the build data temporary's weak destructor comes right after getHeapModule
// BYTES: link order. MWCC emits the weak vtables (and with them their inline virtual functions) in reverse order of the
// class definitions; these headers come first, in the order the original defines the classes (as in the Wario bike).
#define SO_PARAM_CUSTOMIZE_IMPL_LATE
#define SO_ARTICLE_LOG_HELPER_LATE
#include <ip/ip_null.h>
#include <so/kinetic/so_kinetic_energy.h>
#include <ft/builder/ft_dol_array_list.h>
#include <so/team/so_team.h>
#include <so/resource/so_resource_id_accesser.h>
#include <so/team/so_team_impl.h>
#include <so/kinetic/so_kinetic_energy_null.h>
#include <so/article/so_article_mediator_null.h>
#include <so/param/so_param_customize_module_impl.h>
// BYTES: link order, the weapon builder template is declared ahead of the parameter accesser template (the template
// members are emitted last declared first).
template <class BuildConfig> class wnWeaponBuilder;
#include <wn/diddy/wn_diddy_barrel_param.h>
#include <wn/wn_module_accesser_builder.h>
// These vectors are built by their sora_melee constructors.
FT_DOL_ARRAY_VECTOR(soCollisionHitPart, 1);
#include <wn/diddy/wn_diddy_barrel.h>
#include <wn/wn_activate_desc.h>
#include <so/so_module_accesser.h>
#include <so/status/so_status_module_impl.h>

// The gravity energy's weak teardown is emitted in this unit (its pool lives in the barrel builder).
inline wnKineticEnergyGravity::~wnKineticEnergyGravity() { }

// BYTES: the constructor calls the build data, the accessors and the module getters out of line.
#pragma dont_inline on
wnDiddyBarrel::wnDiddyBarrel(s32 articleId, const wnArticleBuildInfo& info, const wnDiddyBarrelData* data) :
    wnWeaponBuilder<wnDiddyBarrelModuleAccesserBuildConfig>(
        "DiddyBarrel", articleId, info,
        wnModuleAccesserBuildData(0x37, data, info.getHeapModule()->getInstanceHeap(),
                                  info.getHeapModule()->getNWModelInstanceHeap(), info.getHeapModule()->getNWMotionInstanceHeap(),
                                  data->m_resGroupNo, -1, &m_paramAccesser, 0, 0, 0, 0, 0, 0, 0)),
    m_data(data), m_param(data->m_param), m_paramAccesser(data->m_param) {
    soStatusUniqProcess* uniqProcs[3];
    uniqProcs[0] = wnDiddyBarrelStatusUniqProcess::getInstance();
    uniqProcs[1] = wnDiddyBarrelStatusUniqProcess::getInstance();
    uniqProcs[2] = wnDiddyBarrelStatusUniqProcess::getInstance();
    getModuleAccesser()->getStatusModule().addRangeUniqProc(uniqProcs, 3);
    getModuleAccesser()->getCollisionHitModule().add((soSet<soCollisionHitData>*)&m_data->m_hitDataStorage, 0);
    Weapon::deactivate(false);
}
#pragma dont_inline reset

wnDiddyBarrel::~wnDiddyBarrel() { }

void wnDiddyBarrel::activate(int founderTaskId, int resourceId, int team, float lr, Vec3f* pos, Vec2f* speed, float rot,
                             bool unk5) {
    wnActivateDesc desc(founderTaskId, resourceId, resourceId, resourceId, -1, -1, 0, 0, *pos, lr, team, 0, 2, 0x80, 0, 0x35F, 0);
    desc.flagsHigh = 1;
    desc.flagsMidHigh = 0;
    desc.flagsMidLow = 1;
    desc.flagsLow = 0;
    desc.unk4DHigh = 0;
    Weapon::activate(&desc);

    m_moduleAccesser->getWorkManageModule().setFloat(rot, 0x21000000);
    m_moduleAccesser->getWorkManageModule().setFloat((float)m_param->unk0, 0x21000003);
    if (unk5) {
        m_moduleAccesser->getStatusModule().changeStatusForce(2, m_moduleAccesser);
    } else {
        float base = m_param->unk4;
        float launchSpeed = base + rot * m_param->unk8;
        m_moduleAccesser->getWorkManageModule().setFloat(launchSpeed, 0x21000002);
        m_moduleAccesser->getWorkManageModule().setFloat(speed->m_x, 0x21000004);
        m_moduleAccesser->getWorkManageModule().setFloat(speed->m_y, 0x21000005);
        m_moduleAccesser->getStatusModule().changeStatusForce(1, m_moduleAccesser);
    }
}

void wnDiddyBarrel::onDeactivate() { }

void wnDiddyBarrel::processUpdate() {
    m_moduleAccesser->getWorkManageModule().setFloat(0.0f, 0x11000001);
    Weapon::processUpdate();
}

void wnDiddyBarrel::shoot(Vec3f* pos, Vec2f* speed, float lr, float value, float, bool unk0) {
    m_moduleAccesser->getPostureModule().init(pos, lr);
    m_moduleAccesser->getLinkModule().removeModelConstraint(true);
    m_moduleAccesser->getWorkManageModule().setFloat(value, 0x21000000);
    if (unk0) {
        m_moduleAccesser->getStatusModule().changeStatusForce(2, m_moduleAccesser);
    } else {
        m_moduleAccesser->getWorkManageModule().setFloat(speed->m_x, 0x21000004);
        m_moduleAccesser->getWorkManageModule().setFloat(speed->m_y, 0x21000005);
        m_moduleAccesser->getStatusModule().changeStatusForce(1, m_moduleAccesser);
    }
}

bool wnDiddyBarrel::notifyEventAnimCmd(acAnimCmd* cmd, soModuleAccesser* acc, int index) {
    return Weapon::notifyEventAnimCmd(cmd, acc, index);
}

void wnDiddyBarrel::notifyEventCollisionAttack(float power, const soCollisionLog* collisionLog,
                                                soModuleAccesser* moduleAccesser) {
    float minPower = m_moduleAccesser->getWorkManageModule().getFloat(0x11000001);
    if (minPower < power) {
        m_moduleAccesser->getWorkManageModule().setFloat(power, 0x11000001);
    }
    Weapon::notifyEventCollisionAttack(power, collisionLog, moduleAccesser);
}

bool wnDiddyBarrel::notifyEventCollisionAttackCheck(u32 flags) {
    bool result = false;
    if (m_moduleAccesser->getStatusModule().getStatusKind() == 1) {
        if ((flags & 3) == 0 && (flags & 0x10) == 0) {
            if (flags & 4) {
                if (unkA4Bit7 == 1) return hop();
            } else if (flags & 8) {
                if (m_moduleAccesser->getReflectModule().isReflect() == true) {
                    m_moduleAccesser->getPostureModule().reverseLr();
                    m_moduleAccesser->getPostureModule().updateRotYLr();
                    int team = m_moduleAccesser->getReflectModule().getTeam();
                    m_moduleAccesser->getTeamModule().setTeam(team, true);
                    m_moduleAccesser->getTeamModule().setHitTeam(team);
                    m_moduleAccesser->getTeamModule().setTeamOwnerId(m_moduleAccesser->getReflectModule().getTaskId());
                    return reflect();
                }
            }
        }
    } else {
        result = false;
    }

    if (m_moduleAccesser->getWorkManageModule().getFloat(0x11000001) > 0.0f) {
        float hitStop = m_moduleAccesser->getWorkManageModule().getFloat(0x11000001);
        setHitStop(hitStop, 0, 1.0f);
    }
    return result;
}

bool wnDiddyBarrel::isCanEat() {
    return m_moduleAccesser->getStatusModule().getStatusKind() != 2;
}

