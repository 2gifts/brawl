#pragma once
#include <wn/weapon.h>
#include <ft/robot/ft_robot_article_info.h>
#include <wn/robot/wn_robot_gyro_status_uniq_process.h>

// The article's own unit builds the complete class (it defines WN_ROBOT_GYRO_BUILDER).
#ifdef WN_ROBOT_GYRO_BUILDER
#include <wn/wn_module_accesser_builder.h>
#include <wn/robot/wn_robot_article_data.h>

typedef soInsideEventManageModuleBuildConfig<16, 32, 4, 2, 4, 4, 4, 4, 2, 4, 4, 4, 4, 4, 1, 1, 0, 0, 0,
                                             wnInsideEventManageModuleTypes> wnRobotInsideEventConfig;

class wnRobotGyroModuleAccesserBuildConfig : public wnCommonBuildConfig {
public:
    typedef wnRobotInsideEventConfig InsideEventManageModuleBuildConfig;
    typedef soPostureModuleBuildConfig<2, soPostureModuleImpl> PostureModuleBuildConfig;
    typedef soModelModuleBuildConfig<5, 0, soModelModuleImpl> ModelModuleBuildConfig;
    typedef soMotionModuleBuildConfig<1, soMotionModuleImpl, 0, 0,
        soTransitionModuleBuildConfig<wnMotionTransitionTypeList>,
        soMotionAnimObjCacheModuleBuildConfig<0, soMotionAnimObjCacheModuleNull> > MotionModuleBuildConfig;
    typedef soCollisionAttackModuleBuildConfig<soCollision::Category_Fighter, 1, 0,
        soCollisionAttackModuleImpl, 1, false, true> CollisionAttackModuleBuildConfig;
    typedef soCollisionHitModuleBuildConfigNull CollisionHitModuleBuildConfig;
    typedef soDamageModuleBuildConfigNull DamageModuleBuildConfig;
    typedef soVisibilityModuleBuildConfig<soVisibilityModuleImpl, 1> VisibilityModuleBuildConfig;
    typedef soLinkModuleBuildConfigCap<5, soLinkModuleImpl> LinkModuleBuildConfig;
    typedef wnStatusModuleBuildConfig<3, soGeneralWorkBuildConfig<2, 8, 1>, 3,
        soTransitionModuleBuildConfig<wnStatusTransitionTypeList> > StatusModuleBuildConfig;
    typedef wnAnimCmdModuleSubBuildConfigDefault<1, 3, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0>
        AnimCmdModuleSubBuildConfig;
};

class wnRobotGyro : public wnWeaponBuilder<wnRobotGyroModuleAccesserBuildConfig> {
    wnRobotGyroStatusUniqProcessHold m_hold;
    wnRobotGyroStatusUniqProcessMove m_move;
    wnRobotGyroStatusUniqProcessStop m_stop;
    const void* m_param; // 0x202C
public:
    wnRobotGyro(s32 articleId, const ftRobotArticleConstructionInfo& info, void* data);
    virtual ~wnRobotGyro();
    virtual void onDeactivate();
    virtual void updateNodeSRT();
    virtual void notifyEventLink(soLinkEventArgs*, soModuleAccesser*, StageObject*, int);

    // HYPOTHESIS: source reference spelling; the callee reads all three position components.
    void activate(s32 founderTaskId, u32 resourceId, s32 team, const Vec3f& position, float lr, float power);
};
#else
// Other units see the article as opaque storage.
class wnRobotGyro : public Weapon {
    u8 m_unreconstructed[0x2030 - sizeof(Weapon)];
public:
    wnRobotGyro(s32 articleId, const ftRobotArticleConstructionInfo& info, void* data);
    virtual ~wnRobotGyro();
    virtual void onDeactivate();
    virtual void updateNodeSRT();
    virtual void notifyEventLink(soLinkEventArgs*, soModuleAccesser*, StageObject*, int);

    // HYPOTHESIS: source reference spelling; the callee reads all three position components.
    void activate(s32 founderTaskId, u32 resourceId, s32 team, const Vec3f& position, float lr, float power);
};
#endif
static_assert(sizeof(wnRobotGyro) == 0x2030, "wnRobotGyro layout is wrong!");
