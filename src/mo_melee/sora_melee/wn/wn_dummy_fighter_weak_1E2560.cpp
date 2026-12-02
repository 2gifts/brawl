#define FT_POKETRAINER_NULL_SHAKE // the shared null shake module (lbl_27_bss_434)
#define WN_PARAM_CUSTOMIZE_INLINE_DTOR // BYTES: the builder destructors expand the empty param customize module destructor
#define WN_PARAM_ACCESSER_INLINE_DTOR // BYTES: the empty soParamAccesser base destructor is inlined in sora_melee
#define FT_MODULE_BUILDER
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
#define WN_ATTACK_ABSOLUTE_DTOR_INLINE
#define WN_KINETIC_MEDIATOR_INLINE_DTOR
#define WN_TRANSITION_CTOR_INLINE
#define WN_TRANSITION_INFO_BARE
#define SO_GENERAL_WORK_SIMPLE_CTOR_INLINE
#define FT_GENERAL_WORK_ABSTRACT_DTOR_INLINE
#define WN_ARTICLE_ANIMCMD_INT
#define SO_NULLABLE_INLINE_CTOR
#define WN_DUMMY_FIGHTER_FULL_BUILDER
#include <wn/wn_module_accesser_builder.h>
#include <wn/dummy/wn_dummy_fighter.h>
#include <wn/wn_class_info_impl.h>
#include <so/so_module_accesser.h>
#include <so/kinetic/so_kinetic_module_impl.h>
#include <memory.h>

inline soTeam::~soTeam() { }
inline soSound3dGeneratorAccesserImpl::~soSound3dGeneratorAccesserImpl() { }
inline soResourceIdAccesser::~soResourceIdAccesser() { }
inline soTransitionInfo::~soTransitionInfo() { }
inline soKineticEnergy::~soKineticEnergy() { }


// The article constructor calls these builders out of line. Explicit instantiation keeps a copy for the linker.
typedef wnDummyFighterModuleAccesserBuildConfig wnDummyFighterBC;
#pragma dont_inline on
template soInsideEventManageModuleBuilder<wnDummyFighterBC::InsideEventManageModuleBuildConfig,
                                          wnDummyFighterBC::InsideEventManageModuleTypes>::soInsideEventManageModuleBuilder();
template soGroundModuleBuilder<wnDummyFighterBC::GroundModuleBuildConfig>::soGroundModuleBuilder(soModuleAccesser*, soGroundConditionChecker*);
template soKineticModuleBuilder<wnDummyFighterBC::KineticModuleBuildConfig>::soKineticModuleBuilder(soModuleAccesser*);
template soEffectModuleBuilder<wnDummyFighterBC::EffectModuleBuildConfig>::soEffectModuleBuilder(soModuleAccesser*, void*, void*, void*, void*, soEventObserverRegistrationDesc*);
template soPostureModuleBuilder<wnDummyFighterBC::PostureModuleBuildConfig>::soPostureModuleBuilder(soModuleAccesser*, soEventObserverRegistrationDesc*);
template soGeneralWorkBuilder<wnDummyFighterBC::GeneralWorkBuildConfig>::soGeneralWorkBuilder();
#pragma dont_inline off

wnDummyFighter::wnDummyFighter(s32 articleId, const wnArticleBuildInfo& info, const wnDummyFighterData* data)
    : wnWeaponBuilder<wnDummyFighterModuleAccesserBuildConfig>(
          "wnDummyFighter", articleId, info,
          wnModuleAccesserBuildData(152, data,
              info.getHeapModule()->getInstanceHeap(),
              info.getHeapModule()->getNWModelInstanceHeap(),
              info.getHeapModule()->getNWMotionInstanceHeap(),
              0, -1, &g_soParamAccesserNull,
              0, 0, 0, 0, 0, 0, 0)),
      soSituationEventObserver(ftGetManageId(m_moduleAccesser), -1) {
    m_unk9E8 = 0;
    Weapon::deactivate(false);
}

// HYPOTHESIS: m_unk9E8 is the handle of the effect the article keeps attached to itself.
void wnDummyFighter::deactivate(bool unk) {
    if (m_unk9E8 != 0) {
        m_moduleAccesser->getEffectModule().remove(m_unk9E8);
        m_unk9E8 = 0;
    }
    Weapon::deactivate(unk);
}

// HYPOTHESIS: the first block of settings is used on the ground, the second one in the air.
void wnDummyFighter::notifyEventChangeSituation(SituationKind kind, SituationKind prevKind, soModuleAccesser* moduleAccesser) {
    soKineticModule& kinetic = moduleAccesser->getKineticModule();
    wnKineticEnergyNormal& energy = dynamic_cast<wnKineticEnergyNormal&>(*kinetic.getEnergy(0));
    energy.m_speed = Vec2f(kinetic.getSumSpeed(soKineticEnergy::AttributeFlag(-1)));
    if (kind == 0) {
        moduleAccesser->getGroundModule().setCorrect(soGroundShapeImpl::Correct_Ground, 0);
        energy.m_accel.m_x = m_settingsGround[0][0];
        energy.m_accel.m_y = m_settingsGround[0][1];
        energy.m_brake.m_x = m_settingsGround[1][0];
        energy.m_brake.m_y = m_settingsGround[1][1];
        energy.m_speedTarget.m_x = m_settingsGround[2][0];
        energy.m_speedTarget.m_y = m_settingsGround[2][1];
        energy.m_speedLimit.m_x = m_settingsGround[3][0];
        energy.m_speedLimit.m_y = m_settingsGround[3][1];
    } else {
        moduleAccesser->getGroundModule().setCorrect(soGroundShapeImpl::Correct_Air, 0);
        energy.m_accel.m_x = m_settingsAir[0][0];
        energy.m_accel.m_y = m_settingsAir[0][1];
        energy.m_brake.m_x = m_settingsAir[1][0];
        energy.m_brake.m_y = m_settingsAir[1][1];
        energy.m_speedTarget.m_x = m_settingsAir[2][0];
        energy.m_speedTarget.m_y = m_settingsAir[2][1];
        energy.m_speedLimit.m_x = m_settingsAir[3][0];
        energy.m_speedLimit.m_y = m_settingsAir[3][1];
    }
}

void wnDummyFighter::processFixPosition() {
    Weapon::processFixPosition();
    m_moduleAccesser->getWorkManageModule().getInt(0x10000005);
    Vec3f pos = m_moduleAccesser->getPostureModule().getPos();
    float scale = m_moduleAccesser->getPostureModule().getScale();
    m_moduleAccesser->getEffectModule().setPos(m_unk9E8, &pos);
    Vec3f scaleVec(scale, scale, scale);
    m_moduleAccesser->getEffectModule().setScale(m_unk9E8, &scaleVec);
}
