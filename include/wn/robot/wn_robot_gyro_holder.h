#pragma once
#include <wn/weapon.h>
#include <ft/robot/ft_robot_article_info.h>

// The article's own unit builds the complete class (it defines WN_ROBOT_GYRO_HOLDER_BUILDER).
#ifdef WN_ROBOT_GYRO_HOLDER_BUILDER
#include <wn/wn_module_accesser_builder.h>
#include <wn/robot/wn_robot_article_data.h>

class wnRobotGyroHolderModuleAccesserBuildConfig : public wnCommonBuildConfig {
public:
    typedef soInsideEventManageModuleBuildConfig<16, 32, 4, 2, 4, 4, 4, 5, 2, 4, 4, 4, 4, 4, 1, 1, 0, 0, 0,
                                                 wnInsideEventManageModuleTypes> InsideEventManageModuleBuildConfig;
    typedef soSituationModuleBuildConfigNull SituationModuleBuildConfig;
    typedef soPostureModuleBuildConfigNull PostureModuleBuildConfig;
    typedef soGroundModuleBuildConfigNull GroundModuleBuildConfig;
    typedef soStopModuleBuildConfigNull StopModuleBuildConfig;
    typedef soVisibilityModuleBuildConfigNull VisibilityModuleBuildConfig;
    typedef soSoundModuleBuildConfigNull SoundModuleBuildConfig;
    typedef soKineticModuleBuildConfigNull KineticModuleBuildConfig;
    typedef soCollisionAttackModuleBuildConfigNull CollisionAttackModuleBuildConfig;
    typedef soCollisionHitModuleBuildConfigNull CollisionHitModuleBuildConfig;
    typedef soDamageModuleBuildConfigNull DamageModuleBuildConfig;
    typedef soColorBlendModuleBuildConfig<-1, 0, soColorBlendModuleImpl> ColorBlendModuleBuildConfig;
    typedef soModelModuleBuildConfig<5, 0, soModelModuleImpl> ModelModuleBuildConfig;
    typedef soMotionModuleBuildConfig<6, soMotionModuleImpl, 0, 0,
        soTransitionModuleBuildConfig<wnMotionTransitionTypeList>,
        soMotionAnimObjCacheModuleBuildConfig<0, soMotionAnimObjCacheModuleNull> > MotionModuleBuildConfig;
    typedef soLinkModuleBuildConfigCap<5, soLinkModuleImpl> LinkModuleBuildConfig;
    typedef wnStatusModuleBuildConfig<3, soGeneralWorkBuildConfig<2, 1, 3>, 3,
        soTransitionModuleBuildConfig<wnStatusTransitionTypeList> > StatusModuleBuildConfig;
    typedef wnAnimCmdModuleSubBuildConfigDefault<1, 3, 0, 0, 1, 6, 0, 0, 1, 6, 0, 0, 1, 6, 0, 0>
        AnimCmdModuleSubBuildConfig;
};

class wnRobotGyroHolder : public wnWeaponBuilder<wnRobotGyroHolderModuleAccesserBuildConfig> {
public:
    wnRobotGyroHolder(s32 articleId, const ftRobotArticleConstructionInfo& info, void* data);
    virtual ~wnRobotGyroHolder();
    virtual void onDeactivate();
    virtual void notifyEventLink(soLinkEventArgs*, soModuleAccesser*, StageObject*, int);

    // HYPOTHESIS: source reference spelling, as for the Gyro activation above.
    void activate(s32 founderTaskId, u32 resourceId, s32 team, float lr, const Vec3f& position,
                  SituationKind situation);
};
#else
// Other units see the article as opaque storage.
class wnRobotGyroHolder : public Weapon {
    u8 m_unreconstructed[0x1bfc - sizeof(Weapon)];
public:
    wnRobotGyroHolder(s32 articleId, const ftRobotArticleConstructionInfo& info, void* data);
    virtual ~wnRobotGyroHolder();
    virtual void onDeactivate();
    virtual void notifyEventLink(soLinkEventArgs*, soModuleAccesser*, StageObject*, int);

    // HYPOTHESIS: source reference spelling, as for the Gyro activation above.
    void activate(s32 founderTaskId, u32 resourceId, s32 team, float lr, const Vec3f& position,
                  SituationKind situation);
};
#endif
static_assert(sizeof(wnRobotGyroHolder) == 0x1bfc, "wnRobotGyroHolder layout is wrong!");
