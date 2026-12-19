#pragma once
#include <wn/weapon.h>
#include <ft/robot/ft_robot_article_info.h>

// The article's own unit builds the complete class (it defines WN_ROBOT_FINAL_BEAM_BUILDER).
#ifdef WN_ROBOT_FINAL_BEAM_BUILDER
#include <wn/wn_module_accesser_builder.h>
#include <wn/robot/wn_robot_article_data.h>

typedef soInsideEventManageModuleBuildConfig<16, 32, 4, 2, 4, 4, 4, 4, 2, 4, 4, 4, 4, 4, 1, 1, 0, 0, 0,
                                             wnInsideEventManageModuleTypes> wnRobotInsideEventConfig;

class wnRobotFinalBeamModuleAccesserBuildConfig : public wnCommonBuildConfig {
public:
    typedef wnRobotInsideEventConfig InsideEventManageModuleBuildConfig;
    typedef soResourceModuleBuildConfigNull ResourceModuleBuildConfig;
    typedef soGroundModuleBuildConfigNull GroundModuleBuildConfig;
    typedef soGlowModuleBuildConfigNull GlowModuleBuildConfig;
    typedef soModelModuleBuildConfig<5, 0, soModelModuleImpl> ModelModuleBuildConfig;
    typedef soMotionModuleBuildConfig<4, soMotionModuleImpl, 0, 0,
        soTransitionModuleBuildConfig<wnMotionTransitionTypeList>,
        soMotionAnimObjCacheModuleBuildConfig<0, soMotionAnimObjCacheModuleNull> > MotionModuleBuildConfig;
    typedef soCollisionAttackModuleBuildConfig<soCollision::Category_Fighter, 5, 0,
        soCollisionAttackModuleImpl, 3, false, true> CollisionAttackModuleBuildConfig;
    typedef soCollisionHitModuleBuildConfigNull CollisionHitModuleBuildConfig;
    typedef soDamageModuleBuildConfigNull DamageModuleBuildConfig;
    typedef soLinkModuleBuildConfigCap<5, soLinkModuleImpl> LinkModuleBuildConfig;
    typedef wnStatusModuleBuildConfig<4, soGeneralWorkBuildConfig<2, 2, 1>, 4,
        soTransitionModuleBuildConfig<wnStatusTransitionTypeList> > StatusModuleBuildConfig;
    typedef wnAnimCmdModuleSubBuildConfigDefault<1, 4, 0, 0, 1, 4, 0, 0, 1, 4, 0, 0, 1, 4, 0, 0>
        AnimCmdModuleSubBuildConfig;
};

class wnRobotFinalBeam : public wnWeaponBuilder<wnRobotFinalBeamModuleAccesserBuildConfig> {
    const void* m_param; // 0x2208
public:
    virtual bool notifyEventCollisionAttackCheck(u32) { return false; }
    wnRobotFinalBeam(s32 articleId, const ftRobotArticleConstructionInfo& info, void* data);
    virtual ~wnRobotFinalBeam();
    virtual void processUpdate();
    virtual void processFixPosition();
    virtual void notifyEventLink(soLinkEventArgs*, soModuleAccesser*, StageObject*, int);

    void activate(s32 founderTaskId, u32 resourceId, s32 team, const Vec3f* position, float lr,
                  s32 count, s32 selection);
};
#else
// Other units see the article as opaque storage.
class wnRobotFinalBeam : public Weapon {
    u8 m_unreconstructed[0x220c - sizeof(Weapon)];
public:
    virtual bool notifyEventCollisionAttackCheck(u32) { return false; }
    wnRobotFinalBeam(s32 articleId, const ftRobotArticleConstructionInfo& info, void* data);
    virtual ~wnRobotFinalBeam();
    virtual void processUpdate();
    virtual void processFixPosition();
    virtual void notifyEventLink(soLinkEventArgs*, soModuleAccesser*, StageObject*, int);

    void activate(s32 founderTaskId, u32 resourceId, s32 team, const Vec3f* position, float lr,
                  s32 count, s32 selection);
};
#endif
static_assert(sizeof(wnRobotFinalBeam) == 0x220c, "wnRobotFinalBeam layout is wrong!");
