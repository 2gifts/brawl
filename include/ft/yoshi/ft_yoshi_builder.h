#pragma once
#include <so/anim/so_anim_obj.h>

// Builder view of ftYoshi for ft_yoshi.cpp only. The status units include ft_yoshi.h, whose Fighter-based
// declaration keeps the same layout; their status-process headers cannot coexist with the builder headers.
#include <ft/ft_fighter_builder.h>
#include <ft/yoshi/ft_yoshi_kinetic_transactor.h>
#include <sr/sr_common.h>

////////////////////////////////////////
// Yoshi Build Configuration
////////////////////////////////////////

// Template arguments follow the module map's builder instance names.
typedef soInsideEventManageModuleBuildConfig<
    32, 40, 4, 4, 4, 4, 4, 4, 5, 4, 4, 4, 4, 4, 1, 1, 0, 2, 1, ftInsideEventManageModuleTypes
> ftYoshiInsideEventManageModuleBuildConfig;
typedef soHeapModuleBuildConfig<soHeapModuleImpl> ftYoshiHeapModuleBuildConfig;
typedef soParamCustomizeModuleBuildConfig<ftParamCustomizeModuleImpl> ftYoshiParamCustomizeModuleBuildConfig;
typedef soResourceModuleBuildConfigDynamic<0, ftResourceIdAccesserImpl, soResourceModuleImpl> ftYoshiResourceModuleBuildConfig;
typedef soModelModuleBuildConfig<8, 3, soModelModuleImpl> ftYoshiModelModuleBuildConfig;

typedef ftAnimCmdModuleSubBuildConfig<293, 488> ftYoshiAnimCmdModuleSubBuildConfig;
typedef soMotionModuleBuildConfig<488, soMotionModuleImpl, 4, 1, soTransitionModuleBuildConfig<ftMotionTransitionTypeList>, soMotionAnimObjCacheModuleBuildConfig<5, soMotionAnimObjCacheModuleImpl> > ftYoshiMotionModuleBuildConfig;
typedef soCollisionShieldModuleBuildConfigGroups<2, 1, 1, soCollisionShieldEventPresenterShield, soCollisionShieldModuleImpl> ftYoshiCollisionShieldModuleBuildConfig;
typedef soCollisionReflectorModuleBuildConfigGroups<3, 20, 2, soCollisionShieldEventPresenterReflector, soCollisionShieldModuleImpl> ftYoshiCollisionReflectorModuleBuildConfig;
typedef soLinkModuleBuildConfigCap<6, soLinkModuleImpl> ftYoshiLinkModuleBuildConfig;
typedef soStatusModuleBuildConfig<293, soGeneralWorkBuildConfig<18, 14, 2>, 274, 71, soTransitionModuleBuildConfig<ftStatusTransitionTypeList> > ftYoshiStatusModuleBuildConfig;

// Yoshi dispatches his own kinetic modes but updates energies through the shared fighter transactor.
typedef soKineticModuleBuildConfigMediator<soKineticModuleGenericImpl, FT_KINETIC_MEDIATOR_SPEED_T(ftYoshiKineticTransactor, ftKineticTransactor, ftKineticTransactor, soKineticTransactHelper) > ftYoshiKineticModuleBuildConfig;

// HYPOTHESIS: soGenerateArticleManageModuleBuilder: the article pools of Yoshi and their mediator.
#include <ft/yoshi/ft_yoshi_article_pools.h>
typedef ftYoshiArticleManageModuleBuilder ftYoshiGenerateArticleManageModuleBuilder;

class ftYoshiBuildConfig : public ftCommonBuildConfig {
public:
    typedef ftYoshiInsideEventManageModuleBuildConfig InsideEventManageModuleBuildConfig;
    typedef ftYoshiHeapModuleBuildConfig HeapModuleBuildConfig;
    typedef ftYoshiParamCustomizeModuleBuildConfig ParamCustomizeModuleBuildConfig;
    typedef ftYoshiResourceModuleBuildConfig ResourceModuleBuildConfig;
    typedef ftYoshiAnimCmdModuleSubBuildConfig AnimCmdModuleSubBuildConfig;
    typedef ftYoshiModelModuleBuildConfig ModelModuleBuildConfig;
    typedef ftYoshiMotionModuleBuildConfig MotionModuleBuildConfig;
    typedef ftYoshiCollisionShieldModuleBuildConfig CollisionShieldModuleBuildConfig;
    typedef ftYoshiCollisionReflectorModuleBuildConfig CollisionReflectorModuleBuildConfig;
    typedef ftYoshiLinkModuleBuildConfig LinkModuleBuildConfig;
    typedef ftYoshiStatusModuleBuildConfig StatusModuleBuildConfig;
    typedef ftYoshiKineticModuleBuildConfig KineticModuleBuildConfig;
    typedef ftYoshiGenerateArticleManageModuleBuilder GenerateArticleManageModuleBuilder;
};
// The native constructor owns a status-data table, common fighter data, and
// the egg-shield animation after the shared fighter builder.
struct ftData;
class wnYoshiStar;
class wnYoshiTamago;
class wnYoshiWing;
class wnYoshiFireBreath;
class wnYoshiFireCannon;
class soModuleAccesser;

class ftYoshi : public ftFighterBuilder<ftYoshiBuildConfig> {
    soArrayContractibleTable<const soStatusData> m_statusDataTable; // +0x22274
    ftData* m_data; // Instance parameter data, proved by getExtendParam.
    soAnimObj m_guardColorAnim; // +0x22288: egg-shield material animation.
public:
    void** getExtendParam();
    virtual ~ftYoshi() { }
    virtual void onDeactivate();
    virtual void onStart(int kind);
    virtual void processUpdate();
    virtual void notifyEventLink(soLinkEventArgs*, soModuleAccesser*, StageObject*, int);
    virtual void notifyEventCollisionAttackFighter(soCollisionLog*, soModuleAccesser*);
    virtual void notifyEventChangeSituation(SituationKind, SituationKind, soModuleAccesser*);
    ftYoshi(s32 entryId,
            Heaps::HeapType instHeap,
            Heaps::HeapType nwModelInstHeap,
            Heaps::HeapType nwMotionInstHeap);
    static bool activeArticle1(wnYoshiTamago* article, soModuleAccesser* acc);
    static bool activeArticle(wnYoshiStar* article, soModuleAccesser* acc);
    static bool activeArticle(wnYoshiTamago* article, soModuleAccesser* acc);
    static bool activeArticle(wnYoshiWing* article, soModuleAccesser* acc);
    static bool activeArticle(wnYoshiFireBreath* article, soModuleAccesser* acc);
    static bool activeArticle(wnYoshiFireCannon* article, soModuleAccesser* acc);
    void createGuardColorAnim();
    void deleteGuardColorAnim();
    void updateGuardColorAnim();
};
static_assert(sizeof(ftYoshi) == 0x222b0, "Yoshi allocation size is wrong!");
