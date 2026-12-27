#pragma once

#include <wn/wn_weapon_builder.h>
#include <wn/wn_extend_param_accesser.h>
#include <wn/diddy/wn_diddy_barrel_param.h>
#ifdef FT_LINK_ORDER
// The fighter unit only stores the barrel and calls it: the builder is a block of the original's size there, so the unit
// does not read the article's kinetic mediator and damage transactor (their policies are those of article units).
struct wnDiddyBarrelModuleAccesserBuildConfig;
template <>
class wnWeaponBuilder<wnDiddyBarrelModuleAccesserBuildConfig> : public Weapon {
    u8 m_modules[0x2584 - sizeof(Weapon)];
public:
    wnWeaponBuilder(const char* name, s32 articleId, const wnArticleBuildInfo& info, const wnModuleAccesserBuildData& bd);
    virtual ~wnWeaponBuilder();
    virtual void deactivateDescendantForce();
};
#else
#include <wn/wn_kinetic_mediator_impl.h>
#include <wn/wn_kinetic_mediator.h>
#include <wn/wn_damage_transactor_actor.h>

// BYTES: the status module's uniq-process vector is the sora_melee instance (called, not expanded here).
FT_DOL_ARRAY_VECTOR(soStatusUniqProcess*, 3);

#include <wn/diddy/wn_diddy_barrel_kinetic_transactor.h>
#include <wn/diddy/wn_diddy_barrel_damage_transactor.h>

typedef soTypeList<soInstancePoolInfo<soKineticEnergyNormal, 1, soKineticEnergyHolder, soKineticEnergyInitInfo<0, 1> >,
        soTypeList<soInstancePoolInfo<wnKineticEnergyGravity, 1, soKineticEnergyHolder, soKineticEnergyInitInfo<1, 1> >,
        soTypeList<soInstancePoolInfo<soKineticEnergyNormal, 1, soKineticEnergyHolder, soKineticEnergyInitInfo<2, 2> >,
        soTypeList<soInstancePoolInfo<soKineticEnergyGroundMovement, 1, soKineticEnergyHolder, soKineticEnergyInitInfo<3, 8> >,
        soTypeList<soInstancePoolInfo<soKineticEnergyWindNormal, 1, soKineticEnergyHolder, soKineticEnergyInitInfo<4, 4> >,
        soTypeListNullType> > > > > wnDiddyBarrelKineticEnergyTypeList;
typedef soKineticTransactorInfo<wnDiddyBarrelKineticTransactor, wnKineticTransactor,
                                wnDiddyBarrelKineticTransactor, soKineticTransactHelper>
    wnDiddyBarrelKineticTransactorInfo;
struct wnDiddyBarrelModuleAccesserBuildConfig : wnCommonBuildConfig {
    typedef soKineticModuleBuildConfig<soKineticModuleGenericImpl,
                                       soKineticMediatorImpl<wnDiddyBarrelKineticEnergyTypeList,
                                                             wnDiddyBarrelKineticTransactorInfo> >
        KineticModuleBuildConfig;
    typedef soInsideEventManageModuleBuildConfig<16, 32, 4, 2, 4, 4, 4, 5, 2, 4, 4, 4, 4, 4, 1, 1, 0, 0, 0,
                                                 wnInsideEventManageModuleTypes>
        InsideEventManageModuleBuildConfig;
    typedef soModelModuleBuildConfig<5, 0, soModelModuleImpl> ModelModuleBuildConfig;
    typedef soMotionModuleBuildConfig<3, soMotionModuleImpl, 0, 0, soTransitionModuleBuildConfig<soTypeList<soIntToType<4>,
                                                 soTypeListNullType> >,
                                      soMotionAnimObjCacheModuleBuildConfig<0, soMotionAnimObjCacheModuleNull> >
        MotionModuleBuildConfig;
    typedef soCollisionAttackModuleBuildConfig<soCollision::Category_Fighter, 1, 0, soCollisionAttackModuleImpl, 1, false,
                                               true>
        CollisionAttackModuleBuildConfig;
    typedef soCollisionHitModuleBuildConfig<soCollision::Category_Fighter, 1, 1, soCollisionHitModuleImpl, 0x3ff, true>
        CollisionHitModuleBuildConfig;
    typedef wnDamageModuleBuildConfig<soDamageModuleActor, 1,
                                     soSingletonHolder<wnDiddyBarrelDamageTransactorImpl>,
                                     soSingletonHolder<soDamageEffectorNull> >
        DamageModuleBuildConfig;
    typedef soLinkModuleBuildConfigCap<5, soLinkModuleImpl> LinkModuleBuildConfig;
    typedef soVisibilityModuleBuildConfig<soVisibilityModuleImpl, 1> VisibilityModuleBuildConfig;
    typedef wnStatusModuleBuildConfig<3, soGeneralWorkBuildConfig<3, 6, 1>, 3,
                                      soTransitionModuleBuildConfig<wnStatusTransitionTypeList> >
        StatusModuleBuildConfig;
    typedef wnAnimCmdModuleSubBuildConfigDefault<1, 3, 0, 0, 1, 3, 0, 0, 1, 3, 0, 0, 1, 3, 0, 0>
        AnimCmdModuleSubBuildConfig;
    typedef soColorBlendModuleBuildConfig<-1, 0, soColorBlendModuleImpl> ColorBlendModuleBuildConfig;
};

// WN_DIDDY_BARREL_GENERIC_BUILDER (opt-in, the article unit): the unit instantiates the generic weapon builder template
// (with WN_WEAPON_NO_COMMON_ENERGIES: the five-energy kinetic mediator belongs to the kinetic module). The explicit
// specialization below is what ft_diddy.cpp and the status units still read.
#ifndef WN_DIDDY_BARREL_GENERIC_BUILDER
template <>
class wnWeaponBuilder<wnDiddyBarrelModuleAccesserBuildConfig> : public Weapon {
    wnModuleAccesserBuilder<wnDiddyBarrelModuleAccesserBuildConfig> m_modules;
public:
    wnWeaponBuilder(const char* name, s32 articleId, const wnArticleBuildInfo& info,
                    const wnModuleAccesserBuildData& bd) __attribute__((never_inline));
    virtual ~wnWeaponBuilder();
    virtual void deactivateDescendantForce();
};
static_assert(sizeof(wnWeaponBuilder<wnDiddyBarrelModuleAccesserBuildConfig>) == 0x2580,
              "Diddy Barrel module builder extent");
#endif

#include <wn/diddy/wn_diddy_barrel_status_uniq_process.h>
#endif // FT_LINK_ORDER

class wnDiddyBarrel : public wnWeaponBuilder<wnDiddyBarrelModuleAccesserBuildConfig> {
#ifndef WN_DIDDY_BARREL_GENERIC_BUILDER
    u32 unk2580; // the generic builder's own last word (m_modulesPad)
#endif
    const wnDiddyBarrelData* m_data;            // +0x2584
    const wnDiddyBarrelParam* m_param;          // +0x2588
    wnDiddyBarrelParamAccesser m_paramAccesser; // +0x258C
public:
    wnDiddyBarrel(s32 articleId, const wnArticleBuildInfo& info, const wnDiddyBarrelData* data);
#ifdef WN_DIDDY_BARREL_GENERIC_BUILDER
    virtual ~wnDiddyBarrel(); // defined by the article unit, after its constructor
#else
    virtual ~wnDiddyBarrel() { }
#endif
    // Parameter order from the entry copies here and the argument moves of ftDiddy::activeArticle1 (the link map name is unsigned).
    void activate(int founderTaskId, int resourceId, int team, float lr, Vec3f* pos, Vec2f* speed, float rot, bool unk5);
    virtual void onDeactivate();
    virtual void processUpdate();
    void shoot(Vec3f* pos, Vec2f* speed, float lr, float value, float unk2, bool unk0);
    virtual bool notifyEventAnimCmd(acAnimCmd*, soModuleAccesser*, int);
    virtual void notifyEventCollisionAttack(float power, const soCollisionLog*, soModuleAccesser*);
    virtual bool notifyEventCollisionAttackCheck(u32 flags);
    virtual bool isCanEat();
};
static_assert(sizeof(wnDiddyBarrel) == 0x25F0, "Diddy Barrel object extent");
