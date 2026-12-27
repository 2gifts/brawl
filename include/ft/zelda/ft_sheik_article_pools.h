#pragma once

// The articles Sheik owns and the mediator that hands them out (see include/wn/wn_article_pool.h). The needles are
// sora_melee/blob shells; the chain, the vanish (Fusin) and the light bow of the Final Smash are built here.
// HYPOTHESIS: all class names that are not in the module map.

#include <wn/wn_article_pool.h>
#include <wn/wn_article_build_info.h>
#include <wn/weapon.h>
#define WN_STATUS_PROC_VECTOR2_DEFAULT_CTOR
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
#include <wn/wn_module_accesser_builder.h>
#ifdef FT_SHEIK_FULL_ARTICLES
FT_DOL_ARRAY_VECTOR(soCollisionAttackPart, 4);
FT_DOL_ARRAY_VECTOR(acCmdInterpreterStackData, 2);
SO_DECLARE_STATUS_PROC_VECTOR(4, (s32));
// The model observer list calls its shared sora_melee destructor (as in ft_pit_article_pools.h).
template <> class soEventUnitWithWorkArea<soModelEventObserver, 5> : public soEventUnitImpl<soModelEventObserver> {
    soInstanceManagerFullPropertyVector<soModelEventObserver*, 5> m_observerList;
public:
    soEventUnitWithWorkArea(s16 managerId, s16 eventId) : soEventUnitImpl<soModelEventObserver>(managerId, eventId) { }
    virtual ~soEventUnitWithWorkArea();
    virtual u32 getObserverNum() const { return m_observerList.size(); }
};
#ifdef FT_SHEIK_LINK_FORM
// The articles' status builder: the singleton null-array type in the process holder (map names), unlike the fighter's own
// builder in the same unit (ft/builder/ft_builder_status.h).
template <s32 StatusKinds, typename GeneralWorkConfig, s32 StatusDataCount, typename TransitionConfig>
class soStatusModuleBuilder<wnStatusModuleBuildConfig<StatusKinds, GeneralWorkConfig, StatusDataCount, TransitionConfig> > {
    typedef wnStatusModuleBuildConfig<StatusKinds, GeneralWorkConfig, StatusDataCount, TransitionConfig> BC;
    soArrayContractibleTable<const soStatusData> m_statusTable;
    soGeneralWorkBuilder<typename BC::GeneralWorkBuildConfig> m_generalWorkBuilder;
    soTransitionModuleBuilder<typename BC::TransitionBuildConfig> m_transitionBuilder;
    soArraySelectHolder<1, soArrayVector<soStatusUniqProcess*, BC::StatusKindCap>, soSingletonHolder<soArrayNull<soStatusUniqProcess*> > > m_uniqProcs;
    soArrayQueueImpl<soArrayVector<s32, 1> > m_changeRequests;
    soStatusModuleImpl m_module;
    u32 unkEB4; // as in the primary builder
public:
    soStatusModuleBuilder(soModuleAccesser* acc, const soStatusData* statusData, void* preCheckData) :
        m_statusTable(statusData, BC::DataCount),
        m_generalWorkBuilder(),
        m_transitionBuilder(),
        m_uniqProcs(),
        m_changeRequests(-1),
        m_module(acc, &m_statusTable, (soArray<soStatusUniqProcess*>*)m_uniqProcs.get(), m_generalWorkBuilder.getModule(),
                 m_transitionBuilder.getModule(), &m_changeRequests, preCheckData, BC::StatusKindCap, 1) { }
    ~soStatusModuleBuilder() { } // declared: the vanish instantiates it out of line below
    soStatusModule* getModule() { return &m_module; }
};
#endif
// Instantiate the event manage teardown shared by the needle and the vanish before their first use, so their destructors call it out of line.
#pragma push
#pragma dont_inline on
template soInsideEventManageModuleBuilder<soInsideEventManageModuleBuildConfig<16, 32, 4, 2, 4, 4, 4, 4, 2, 4, 4, 4, 4, 4, 1, 1, 0, 0, 0, wnInsideEventManageModuleTypes>, wnInsideEventManageModuleTypes>::~soInsideEventManageModuleBuilder();
// BYTES: the held needle and the vanish (one motion) call the teardown of their motion builder out of line.
template soMotionModuleBuilder<soMotionModuleBuildConfig<1, soMotionModuleImpl, 0, 0, soTransitionModuleBuildConfig<wnMotionTransitionTypeList>, soMotionAnimObjCacheModuleBuildConfig<0, soMotionAnimObjCacheModuleNull> > >::~soMotionModuleBuilder();
// BYTES: only the vanish calls the teardowns of its status and animation command builders out of line.
template soStatusModuleBuilder<wnStatusModuleBuildConfig<1, soGeneralWorkBuildConfig<2, 2, 1>, 1, soTransitionModuleBuildConfig<wnStatusTransitionTypeList> > >::~soStatusModuleBuilder();
template wnAnimCmdModuleSubBuilder<wnAnimCmdModuleSubBuildConfigDefault<1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0> >::~wnAnimCmdModuleSubBuilder();
#pragma pop
#endif
#include <wn/sheik/wn_sheik_needle.h>
#include <wn/sheik/wn_sheik_needle_have.h>
#include <wn/sheik/wn_sheik_iron_wire.h>
#include <wn/zelda/wn_sheik_fusin.h>
#pragma dont_inline off // it/it_gen_archive.h (reached through weapon.h) leaves dont_inline on for everything parsed after it

#ifdef FT_SHEIK_LINK_FORM
#include <wn/zelda/wn_zelda_lighting_bow.h>
#undef WN_ARTICLE_NATIVE_BUILDERS // the fighter defines the shared kinetic destructor out of line (ft_builder_noinline.h)

// The pools and the mediator under the original's names (RTTI): one soInstancePool level per article id over the kind info of the
// owner (category 0, the fighter kind).
typedef soKindInfoGeneric<0, Fighter_Sheik> ftSheikArticleKindInfo;
typedef soInstancePoolInfo<wnSheikNeedle, 8, wnInstanceHolder, soIntToType<0> > ftSheikNeedleInfo;
typedef soInstancePoolInfo<wnSheikNeedleHave, 1, wnInstanceHolder, soIntToType<1> > ftSheikNeedleHaveInfo;
typedef soInstancePoolInfo<wnSheikIronWire, 1, wnInstanceHolder, soIntToType<2> > ftSheikIronWireInfo;
typedef soInstancePoolInfo<wnSheikFusin, 1, wnInstanceHolder, soIntToType<3> > ftSheikFusinInfo;
typedef soInstancePoolInfo<wnZeldaLightingBow, 1, wnInstanceHolder, soIntToType<4> > ftSheikLightingBowInfo;
typedef soInstancePoolInfo<wnZeldaLightingBowArrow, 1, wnInstanceHolder, soIntToType<5> > ftSheikLightingBowArrowInfo;
typedef soTypeList<ftSheikLightingBowArrowInfo, soTypeListNullType> ftSheikArticleList5;
typedef soTypeList<ftSheikLightingBowInfo, ftSheikArticleList5> ftSheikArticleList4;
typedef soTypeList<ftSheikFusinInfo, ftSheikArticleList4> ftSheikArticleList3;
typedef soTypeList<ftSheikIronWireInfo, ftSheikArticleList3> ftSheikArticleList2;
typedef soTypeList<ftSheikNeedleHaveInfo, ftSheikArticleList2> ftSheikArticleList1;
typedef soTypeList<ftSheikNeedleInfo, ftSheikArticleList1> ftSheikArticleList;

// The hierarchy below each level and the level itself.
typedef soLineHierarchy<ftSheikArticleList5, soInstancePool, soInstancePoolRoot, ftSheikArticleKindInfo, 5> ftSheikLightingBowArrowPool;
typedef soLineHierarchy<ftSheikArticleList4, soInstancePool, soInstancePoolRoot, ftSheikArticleKindInfo, 4> ftSheikLightingBowPool;
typedef soLineHierarchy<ftSheikArticleList3, soInstancePool, soInstancePoolRoot, ftSheikArticleKindInfo, 3> ftSheikFusinPool;
typedef soLineHierarchy<ftSheikArticleList2, soInstancePool, soInstancePoolRoot, ftSheikArticleKindInfo, 2> ftSheikIronWirePool;
typedef soLineHierarchy<ftSheikArticleList1, soInstancePool, soInstancePoolRoot, ftSheikArticleKindInfo, 1> ftSheikNeedleHavePool;
typedef soLineHierarchy<ftSheikArticleList, soInstancePool, soInstancePoolRoot, ftSheikArticleKindInfo, 0> ftSheikNeedlePool;
typedef soInstancePool<ftSheikNeedleInfo, ftSheikNeedleHavePool, ftSheikArticleKindInfo, 0> ftSheikNeedleLevel;
typedef soInstancePool<ftSheikNeedleHaveInfo, ftSheikIronWirePool, ftSheikArticleKindInfo, 1> ftSheikNeedleHaveLevel;
typedef soInstancePool<ftSheikIronWireInfo, ftSheikFusinPool, ftSheikArticleKindInfo, 2> ftSheikIronWireLevel;
typedef soInstancePool<ftSheikFusinInfo, ftSheikLightingBowPool, ftSheikArticleKindInfo, 3> ftSheikFusinLevel;
typedef soInstancePool<ftSheikLightingBowInfo, ftSheikLightingBowArrowPool, ftSheikArticleKindInfo, 4> ftSheikLightingBowLevel;
typedef soInstancePool<ftSheikLightingBowArrowInfo, soInstancePoolRoot, ftSheikArticleKindInfo, 5> ftSheikLightingBowArrowLevel;

// The founders of the slots, from the RTTI string: the fighter starts all of them.
class ftSheik;
typedef soArticleMediatorAssignmentInfo<ftSheik, soArticleMediatorAssignmentNull> ftSheikArticleAssignment;
typedef soTypeList<ftSheikArticleAssignment, soTypeList<ftSheikArticleAssignment, soTypeList<ftSheikArticleAssignment,
    soTypeList<ftSheikArticleAssignment, soTypeList<ftSheikArticleAssignment, soTypeList<ftSheikArticleAssignment,
    soTypeListNullType> > > > > > ftSheikArticleAssignmentList;

template <class PoolList, class AssignmentList, class KindInfo, class Extra>
class soArticleMediatorImpl;

// BYTES: the form for this article list stays a template, so that its members come out in the template sweep.
template <class AssignmentList, class KindInfo, class Extra>
class soArticleMediatorImpl<ftSheikArticleList, AssignmentList, KindInfo, Extra> : public soArticleMediator {
public:
    // Public: the slot functions (wnArticleSlot*, wn/wn_article_pool.h) read the pool chain, and MWCC does not take
    // WN_ARTICLE_SLOT_FRIENDS in a class template.
    ftSheikNeedlePool m_pools;
private:
    u8 m_autoRecycle;
public:
    soArticleMediatorImpl(soModuleAccesser* acc) : soArticleMediator(acc), m_pools(acc), m_autoRecycle(false) { }
    virtual ~soArticleMediatorImpl() { }
    // Declared in the order of their code (the vtable order comes from the bases).
    // BYTES, link order: member templates; MWCC emits the pools' weak lookups innermost level first through them.
    template <class Pool>
    bool isGeneratableSlot(const soIntToType<0>& slot, const soIntToType<0>& level) {
        return wnArticleSlotIsGeneratable<Pool>(this, slot, level);
    }
    template <class Pool>
    s32 getActiveNumSlot(const soIntToType<0>& slot, const soIntToType<0>& level) {
        return wnArticleSlotActiveNum<Pool, wnArticleSlotCounter>(this, slot, level);
    }
    template <class W>
    bool shootSlot(soArticle* article, const soIntToType<0>& slot, const soIntToType<0>& level) {
        return wnArticleSlotShoot<W>(article, slot, level);
    }
    virtual soArticle* generate(s32 articleId, soModuleAccesser* acc);
    virtual bool isGeneratable(soModuleAccesser* acc, s32 articleId);
    virtual s32 getActiveNum(soModuleAccesser* acc, s32 articleId);
    virtual s32 getGenerateMaxNum(s32 articleId);
    virtual bool shoot(soModuleAccesser* acc, soArticle* article);
    virtual void deactivate();
    virtual s32 getMediateNum();
    virtual void setAutoRecycle(bool enabled);
};
typedef soArticleMediatorImpl<ftSheikArticleList, ftSheikArticleAssignmentList, ftSheikArticleKindInfo, soTypeListNullType>
    ftSheikArticleMediator;

#else
struct wnZeldaLightingBowData;
struct wnZeldaLightingBowArrowData;

// The light bow of the Final Smash (the class is in sora_melee).
class wnZeldaLightingBow : public Weapon {
    u8 m_unreconstructed[0x1F28 - sizeof(Weapon)];
public:
    wnZeldaLightingBow(s32 articleId, const wnArticleBuildInfo& info, const wnZeldaLightingBowData* data);
    virtual ~wnZeldaLightingBow();
    void activate(int founderTaskId, int resourceId, int team, int kind);
};
static_assert(sizeof(wnZeldaLightingBow) == 0x1F28, "wnZeldaLightingBow layout is wrong!");

// The light arrow of the Final Smash (the class is in sora_melee).
class wnZeldaLightingBowArrow : public Weapon {
    u8 m_unreconstructed[0x1F30 - sizeof(Weapon)];
public:
    wnZeldaLightingBowArrow(s32 articleId, const wnArticleBuildInfo& info, const wnZeldaLightingBowArrowData* data);
    virtual ~wnZeldaLightingBowArrow();
    void activate(int founderTaskId, int resourceId, int team, int kind);
};
static_assert(sizeof(wnZeldaLightingBowArrow) == 0x1F30, "wnZeldaLightingBowArrow layout is wrong!");

typedef wnArticleHierarchy<wnZeldaLightingBowArrow, 1, soInstancePoolRoot> ftSheikLightingBowArrowPool;
typedef wnArticleHierarchy<wnZeldaLightingBow, 1, ftSheikLightingBowArrowPool> ftSheikLightingBowPool;
typedef wnArticleHierarchy<wnSheikFusin, 1, ftSheikLightingBowPool> ftSheikFusinPool;
typedef wnArticleHierarchy<wnSheikIronWire, 1, ftSheikFusinPool> ftSheikIronWirePool;
typedef wnArticleHierarchy<wnSheikNeedleHave, 1, ftSheikIronWirePool> ftSheikNeedleHavePool;
typedef wnArticleHierarchy<wnSheikNeedle, 8, ftSheikNeedleHavePool> ftSheikNeedlePool;

class ftSheikArticleMediator : public soArticleMediator {
    ftSheikNeedlePool m_pools;
    u8 m_autoRecycle;
    // The slot members (wnArticleSlot*, wn/wn_article_pool.h) read the pool chain.
    WN_ARTICLE_SLOT_FRIENDS
public:
    ftSheikArticleMediator(soModuleAccesser* acc) : soArticleMediator(acc), m_pools(acc), m_autoRecycle(false) { }
    virtual ~ftSheikArticleMediator();
    virtual soArticle* generate(s32 articleId, soModuleAccesser* acc);
    virtual bool shoot(soModuleAccesser* acc, soArticle* article);
    virtual s32 getMediateNum();
    virtual void setAutoRecycle(bool enabled);
    virtual void deactivate();
    virtual s32 getGenerateMaxNum(s32 articleId);
    virtual s32 getActiveNum(soModuleAccesser* acc, s32 articleId);
    virtual bool isGeneratable(soModuleAccesser* acc, s32 articleId);
};

#endif

// The lists of the module live in sora_melee (only declared here).
FT_DOL_ARRAY_VECTOR(soArticle*, 5);

typedef wnArticleManageModuleBuilder<ftSheikArticleMediator, 5> ftSheikArticleManageModuleBuilder;
