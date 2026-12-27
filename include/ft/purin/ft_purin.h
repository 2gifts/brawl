#pragma once

#include <ft/ft_common_data_accesser.h>
#include <ft/ft_fighter_builder.h>
#include <ft/purin/ft_purin_article_pools.h>
#include <sr/sr_common.h>
#include <types.h>

////////////////////////////////////////
// Jigglypuff Build Configuration
////////////////////////////////////////

typedef soInsideEventManageModuleBuildConfig<
    32, 40, 4, 4, 4, 4, 4, 4, 5, 4, 4, 4, 4, 4, 1, 1, 0, 2, 1, ftInsideEventManageModuleTypes
> ftPurinInsideEventManageModuleBuildConfig;
typedef soHeapModuleBuildConfig<soHeapModuleImpl> ftPurinHeapModuleBuildConfig;
typedef soParamCustomizeModuleBuildConfig<ftParamCustomizeModuleImpl> ftPurinParamCustomizeModuleBuildConfig;
typedef soResourceModuleBuildConfigDynamic<0, ftResourceIdAccesserImpl, soResourceModuleImpl> ftPurinResourceModuleBuildConfig;
typedef soModelModuleBuildConfig<8, 3, soModelModuleImpl> ftPurinModelModuleBuildConfig;

typedef ftAnimCmdModuleSubBuildConfig<288, 501> ftPurinAnimCmdModuleSubBuildConfig;
typedef soStatusModuleBuildConfig<288, soGeneralWorkBuildConfig<18, 18, 3>, 274, 71, soTransitionModuleBuildConfig<ftStatusTransitionTypeList> > ftPurinStatusModuleBuildConfig;

typedef soCollisionShieldModuleBuildConfigGroups<2, 1, 1, soCollisionShieldEventPresenterShield, soCollisionShieldModuleImpl> ftPurinCollisionShieldModuleBuildConfig;
typedef soLinkModuleBuildConfigCap<6, soLinkModuleImpl> ftPurinLinkModuleBuildConfig;
typedef soPhysicsModuleBuildConfigCap<0, soPhysicsModuleImpl> ftPurinPhysicsModuleBuildConfig;
typedef ftPurinArticleManageModuleBuilder ftPurinGenerateArticleManageModuleBuilder;

class ftPurinBuildConfig : public ftCommonBuildConfig {
public:
    typedef ftPurinGenerateArticleManageModuleBuilder GenerateArticleManageModuleBuilder;
    typedef ftPurinCollisionShieldModuleBuildConfig CollisionShieldModuleBuildConfig;
    typedef ftPurinLinkModuleBuildConfig LinkModuleBuildConfig;
    typedef ftPurinPhysicsModuleBuildConfig PhysicsModuleBuildConfig;
    typedef ftPurinInsideEventManageModuleBuildConfig InsideEventManageModuleBuildConfig;
    typedef ftPurinHeapModuleBuildConfig HeapModuleBuildConfig;
    typedef ftPurinParamCustomizeModuleBuildConfig ParamCustomizeModuleBuildConfig;
    typedef ftPurinResourceModuleBuildConfig ResourceModuleBuildConfig;
    typedef ftPurinAnimCmdModuleSubBuildConfig AnimCmdModuleSubBuildConfig;
    typedef ftPurinModelModuleBuildConfig ModelModuleBuildConfig;
    typedef ftPurinStatusModuleBuildConfig StatusModuleBuildConfig;
};

class ftPurin : public ftFighterBuilder<ftPurinBuildConfig> {

    // begin ftPurin fields
    soArrayContractibleTable<const soStatusData> m_statusDataTable;
    ftData* m_data;
public:
    ftPurin(s32 entryId,
            Heaps::HeapType instHeap,
            Heaps::HeapType nwModelInstHeap,
            Heaps::HeapType nwMotionInstHeap);
    virtual ~ftPurin() { }
    virtual void onStart(int);
    static bool activeArticle(wnSimple* article, soModuleAccesser* acc);
    virtual void notifyEventChangeSituation(SituationKind, SituationKind, soModuleAccesser*);
    virtual void notifyEventCollisionAttackFighter(soCollisionLog*, soModuleAccesser*);
    virtual bool notifyEventCollisionAttackCheck(u32 flags);
    virtual void notifyEventOnDamage(soDamage*, bool, soModuleAccesser*);
};
static_assert(sizeof(ftPurin) == 0x9A5C, "Class is the wrong size!");
