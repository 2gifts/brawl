#pragma once

// The articles of Snake that share the ladder module configuration, up to the grenade launcher sight. Split from
// ft/snake/ft_snake_article_pools.h so the sora_melee unit of the sight (which has a different unit mode than the fighter) can
// include them alone.

#include <wn/snake/wn_snake_ladder_build_config.h>

// The grenade launcher sight (parameter accesser kind 0x88). It is steered with the controller of its owner.
// HYPOTHESIS: meaning of the parameters.
struct wnSnakeRgb6SightParam {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
    float unk10;
    float unk14;
};
struct wnSnakeRgb6SightData {
    s32 m_resGroupNo;
    u8 unk4[0x30];
    const wnSnakeRgb6SightParam* m_param; // +0x34
};

class wnSnakeRgb6SightParamAccesser : public wnExtendParamAccesser<3999, 6, 23999, 0, 0, 0> {
public:
    wnSnakeRgb6SightParamAccesser(const wnSnakeRgb6SightParam* param) : wnExtendParamAccesser<3999, 6, 23999, 0, 0, 0>(0x88) {
        m_floats[0] = &param->unk0;
        m_floats[1] = &param->unk4;
        m_floats[2] = &param->unk8;
        m_floats[3] = &param->unkC;
        m_floats[4] = &param->unk10;
        m_floats[5] = &param->unk14;
    }
#ifdef WN_SNAKE_RGB6SIGHT_UNIT
    // The sight unit defines it (a strong copy in the original).
    virtual ~wnSnakeRgb6SightParamAccesser();
#else
    virtual ~wnSnakeRgb6SightParamAccesser() { }
#endif
};

class wnSnakeRgb6SightModuleAccesserBuildConfig : public wnSnakeLadderModuleAccesserBuildConfig {
public:
    // HYPOTHESIS: two motions (the other-animation slots and the command tables are two).
    typedef soMotionModuleBuildConfig<2, soMotionModuleImpl, 0, 2, soTransitionModuleBuildConfig<wnMotionTransitionTypeList>,
                                      soMotionAnimObjCacheModuleBuildConfig<0, soMotionAnimObjCacheModuleNull> > MotionModuleBuildConfig;
    typedef wnControllerModuleBuildConfig<soControllerModuleLinkRef, 0, 0> ControllerModuleBuildConfig;
#ifdef WN_SNAKE_RGB6SIGHT_UNIT
    // BYTES: in its own unit the sight's status builder ends without the tail word (0x1BC bytes), as the C4 switch's one.
    typedef wnSnakeOneStatusBuildConfig StatusModuleBuildConfig;
    typedef soGenerateArticleManageModuleBuilder<soGenerateArticleManageModuleBuildConfigNull> GenerateArticleManageModuleBuilder;
#endif
    typedef wnAnimCmdModuleSubBuildConfigDefault<1, 1, 0, 0, 1, 2, 0, 0, 1, 2, 0, 0, 1, 2, 0, 0> AnimCmdModuleSubBuildConfig;
};

#ifdef WN_SNAKE_RGB6SIGHT_UNIT // the sora_melee unit mode of the module accesser builder (as for the Samus bomb)
template <>
class soModuleAccesserBuilder<wnSnakeRgb6SightModuleAccesserBuildConfig> : public utUnCopyable {
public:
    typedef wnSnakeRgb6SightModuleAccesserBuildConfig BC;
    WN_ZELDA_LIGHTING_BOW_BUILDER_MEMBERS

    soModuleAccesserBuilder(StageObject* owner, const wnModuleAccesserBuildData& bd);
    ~soModuleAccesserBuilder();
    soModuleAccesser* getModuleAccesser();
};
#endif

class wnSnakeRgb6Sight : public wnWeaponBuilder<wnSnakeRgb6SightModuleAccesserBuildConfig> {
public:
    const wnSnakeRgb6SightParam* m_param;         // +0x1F80
    wnSnakeRgb6SightParamAccesser m_paramAccesser; // +0x1F84

    wnSnakeRgb6Sight(s32 articleId, const wnArticleBuildInfo& info, const wnSnakeRgb6SightData* data);
    virtual ~wnSnakeRgb6Sight() { }
    void activate(int founderTaskId, int finalResourceId, int team);
#ifdef WN_SNAKE_RGB6SIGHT_UNIT
    void enableOperate();
    void unableOperate();
    virtual void renderDebug();
    virtual void processUpdate();
    virtual void processFixPosition();
#endif
};
static_assert(sizeof(wnSnakeRgb6Sight) == 0x1FC4, "wnSnakeRgb6Sight layout is wrong!");
