#define WN_ARTICLE_BUILDER_DTOR_OWNER // BYTES: this unit defines the builder destructors, in the original order
#define WN_ANIMCMD_SUB_BUILDER_LATE // BYTES: the anim cmd sub builder constructor is emitted after the module builders
#define WN_STATUS_MODULE_KIND_COUNT_ZERO // BYTES: the status module is built with a status kind count of 0 (ft_builder_status.h)
#define WN_ANIM_CMD_UNIQ_STACK_OF_UNIT0 // the uniq animation command thread has the stack capacity of thread 0 (wn_anim_cmd_full_property.h)
#define WN_ZELDA_BUILDER_CTOR_WEAK // the module accesser builder constructor is a weak symbol of this unit
#define WN_EVENT_UNIT_DTOR_INLINE // BYTES: the inside event builder destructor expands the event unit destructors
#define SO_EVENT_OBSERVER_MANAGE_S16 // the observer registration keeps the manage id as the s16 the article returns (so_event_presenter.h)
#define WN_KINETIC_MEDIATOR_INLINE_DTOR // the kinetic builder destructor this unit owns expands the empty mediator destructor
#define SO_OTHER_ANIM_CTOR // BYTES: the sora_melee motion builder constructs and destroys its other-animation slot
#define MT_VEC3F_IMPLICIT_ASSIGN // BYTES: activate copies the Vec3f position as an aggregate (word moves), see mt_vector.h
#define FT_MODULE_BUILDER
#define WN_POKE_FUSHIGISOU_SEED_UNIT // the article unit mode of this source (the real class and its builders)
#define WN_PARAM_CUSTOMIZE_INLINE_DTOR // BYTES: the builder destructors expand the empty param customize module destructor
#define WN_PARAM_ACCESSER_INLINE_DTOR // BYTES: the empty soParamAccesser base destructor is inlined in sora_melee
#define WN_MARIO_FIREBALL_UNIT // the sora_melee article unit mode shared with the Mario fireball (builders out of line)
#define WN_ZELDA_LIGHTING_BOW_UNIT // the member layout and constructor of the module builder of this unit mode
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define SO_INSTANCE_MANAGER_SIMPLE_NATIVE // BYTES: the simple manager base owns the fixed view; the derived vtable is stored last
#define WN_STATUS_NO_TAIL
#define WN_TRANSITION_CTOR_INLINE
#define FT_POOL_ROOT_NONPOLYMORPHIC // BYTES: without it the hierarchy destructor is never_inline
#define WN_ANIMCMD_RESET_MODE_BOX // BYTES: word-aligned reset-mode temporaries (frame size of the anim cmd sub builder)
#define WN_ANIMCMD_PRESENTER_LOCAL_STORE // the interpreters' presenters take the list from the lookup as a value
#define WN_ANIMCMD_STACK_PTR // BYTES: the interpreter stacks stay in a saved register across getManageId
#define WN_ARTICLE_ANIMCMD_INT // BYTES: the builder vtable takes Weapon's int-index notifyEventAnimCmd thunk
#define FT_REL_LINK_EXTERN
#define SO_NULLABLE_INLINE_CTOR
#include <wn/wn_module_accesser_builder.h>
#include <wn/poke/wn_poke_fushigisou_seed.h>
#include <wn/wn_class_info_impl.h>
#include <so/so_module_accesser.h>
#include <so/status/so_status_module_impl.h>
#include <so/so_value_accesser.h>
#include <mt/mt_prng.h>
#include <wn/wn_activate_desc.h>
#include <wn/wn_kinetic_energy_normal.h>
#include <so/work/so_work_manage_module_impl.h>

// BYTES: the empty base destructors that sora_melee always expands (they have no out-of-line copy there).
inline soTeam::~soTeam() { }
inline soSound3dGeneratorAccesserImpl::~soSound3dGeneratorAccesserImpl() { }
inline soResourceIdAccesser::~soResourceIdAccesser() { }

// Registers the Pokemon seed article class (kind 74) in the class info table during static initialization.
wnClassInfoImpl<74, wnPokeFushigisouSeed, wnPokeFushigisouSeedData> g_wnPokeFushigisouSeedClassInfo;

wnPokeFushigisouSeed::wnPokeFushigisouSeed(s32 articleId, const wnArticleBuildInfo& info, const wnPokeFushigisouSeedData* data) :
    wnWeaponBuilder<wnPokeFushigisouSeedModuleAccesserBuildConfig>(
        "PokeFushigisouSeed", articleId, info,
        wnModuleAccesserBuildData(0x4a, data, info.getHeapModule()->getInstanceHeap(),
            info.getHeapModule()->getNWModelInstanceHeap(), info.getHeapModule()->getNWMotionInstanceHeap(),
            static_cast<u8>(data->m_resGroupNo), -1, &m_paramAccesser, 0, 0, 0, 0, 0, 0, 0)),
    m_param(data->m_param), m_paramAccesser(data->m_param) {
    Weapon::deactivate(false);
}

// BYTES: the destructors that the article destructors call, in the original order.
typedef wnPokeFushigisouSeedModuleAccesserBuildConfig SfBC;
template <>
soStatusModuleBuilder<SfBC::StatusModuleBuildConfig>::~soStatusModuleBuilder() { }
template <>
soInsideEventManageModuleBuilder<SfBC::InsideEventManageModuleBuildConfig, SfBC::InsideEventManageModuleTypes>::~soInsideEventManageModuleBuilder() { }

wnPokeFushigisouSeedParamAccesser::~wnPokeFushigisouSeedParamAccesser() { }

template class wnExtendParamAccesser<3999, 1, 23999, 1, 0, 0>;

#define WN_ZELDA_LIGHTING_BOW_BUILDER_CONFIG wnPokeFushigisouSeedModuleAccesserBuildConfig
#include <wn/zelda/wn_zelda_lighting_bow_builder_ctor.h>

template <>
wnAnimCmdModuleSubBuilder<SfBC::AnimCmdModuleSubBuildConfig>::wnAnimCmdModuleSubBuilder(
    soModuleAccesser* acc, const soModuleAccesserBuildData& bd) :
    m_unit0(acc, bd.getAnimCmdData(0, 0), bd.getAnimCmdData(0, 1), bd.getAnimCmdData(0, 2)),
    m_unit1(acc, bd.getAnimCmdData(1, 0), bd.getAnimCmdData(1, 1), bd.getAnimCmdData(1, 2)),
    m_unit2(acc, bd.getAnimCmdData(2, 0), bd.getAnimCmdData(2, 1), bd.getAnimCmdData(2, 2)),
    m_unit3(acc, bd.getAnimCmdData(3, 0), bd.getAnimCmdData(3, 1), bd.getAnimCmdData(3, 2)),
    m_unit4(acc),
    m_unit5(acc, bd.getAnimCmdData(5, 0), bd.getAnimCmdData(5, 1), bd.getAnimCmdData(5, 2)) { }

// BYTES: instantiate the status singleton after the motion singletons so their destructor records follow registration.
inline soArray<soStatusUniqProcess*>* soArraySelectHolder<
    1, soArrayVector<soStatusUniqProcess*, 3>, soSingletonHolder<soArrayNull<soStatusUniqProcess*> > >::get() {
    return soSingletonHolder<soArrayNull<soStatusUniqProcess*> >::getInstance();
}

// Launches the seed straight up at the given speed; the kind flag selects the Kirby variant of the effect.
void wnPokeFushigisouSeed::activate(int founderTaskId, int team, const Vec3f* position, int unk, bool kind, float lr, float speed) {
    wnActivateDesc desc(founderTaskId, 0xFFFF, 0xFFFF, 0xFFFF, -1, -1, 0, 0, *position, lr, team, 0, 5, 0x80, 0, 0x35F, 0);
    desc.flagsHigh = 1;
    desc.flagsMidHigh = 0;
    desc.flagsMidLow = 1;
    desc.flagsLow = 0;
    desc.unk4DHigh = 0;
    Weapon::activate(&desc);
    m_moduleAccesser->getWorkManageModule().setFlag(kind, 0x12000003);
    m_moduleAccesser->getStatusModule().changeStatusForce(0, m_moduleAccesser);
    wnKineticEnergyNormal& energy = dynamic_cast<wnKineticEnergyNormal&>(*m_moduleAccesser->getKineticModule().getEnergy(0));
    energy.m_speed = Vec2f(0.0f, speed);
    updateNodeSRT();
}

void wnPokeFushigisouSeed::onDeactivate() { }

// A hit on a target bursts the seed (status 2).
bool wnPokeFushigisouSeed::notifyEventCollisionAttackCheck(u32 flags) {
    if (flags & 6) {
        m_moduleAccesser->getStatusModule().changeStatusRequest(2, m_moduleAccesser);
        return false;
    }
    return Weapon::notifyEventCollisionAttackCheck(flags);
}

void wnPokeFushigisouSeed::notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser) {
    switch (statusKind) {
    case 2: {
        float threshold = soValueAccesser::getConstantFloat(moduleAccesser, 0xFA0, 0);
        if (randf() >= threshold) {
            Vec3f position = moduleAccesser->getPostureModule().getPos();
            if (!moduleAccesser->getWorkManageModule().isFlag(0x12000003)) {
                moduleAccesser->getEffectModule().req(ef_ptc_poke_fushigisou_tane_mghit, &position, &Vec3f(0.0f, 0.0f, 0.0f), 1.0f, 0, -1);
            } else {
                moduleAccesser->getEffectModule().req(ef_ptc_kb_poke_fushigisou_tane_mghit, &position, &Vec3f(0.0f, 0.0f, 0.0f), 1.0f, 0, -1);
            }
        }
        break;
    }
    case 1: {
        Vec3f position = moduleAccesser->getPostureModule().getPos();
        if (!moduleAccesser->getWorkManageModule().isFlag(0x12000003)) {
            moduleAccesser->getEffectModule().req(ef_ptc_poke_fushigisou_tane_mghit, &position, &Vec3f(0.0f, 0.0f, 0.0f), 1.0f, 0, -1);
        } else {
            moduleAccesser->getEffectModule().req(ef_ptc_kb_poke_fushigisou_tane_mghit, &position, &Vec3f(0.0f, 0.0f, 0.0f), 1.0f, 0, -1);
        }
        break;
    }
    }
}
