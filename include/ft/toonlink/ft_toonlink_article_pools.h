#pragma once

// Toon Link's articles (bow, arrows, boomerang, simple article, hookshot, simple article) and the mediator that hands them out. The
// pools are chained base first (see include/wn/wn_article_pool.h); slot 6 of the mediator is an item (the bomb), not a pool.
// HYPOTHESIS: the class names that are not in the type strings of the module.

#include <wn/wn_article_pool.h>
#include <ft/builder/ft_builder_transition.h>
#include <ft/builder/ft_builder_motion.h>

// The model observer list calls its shared sora_melee destructor (as in ft_pit_article_pools.h): the simple article's
// inside-event builder teardown calls it out of line.
template <> class soEventUnitWithWorkArea<soModelEventObserver, 5> : public soEventUnitImpl<soModelEventObserver> {
    soInstanceManagerFullPropertyVector<soModelEventObserver*, 5> m_observerList;
public:
    soEventUnitWithWorkArea(s16 managerId, s16 eventId) : soEventUnitImpl<soModelEventObserver>(managerId, eventId) { }
    virtual ~soEventUnitWithWorkArea();
    virtual u32 getObserverNum() const { return m_observerList.size(); }
};

#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
#include <wn/wn_module_accesser_builder.h>
#define WN_SIMPLE_AFTER_ARTICLE_BUILDERS
// The simple article shares the hookshot's color blend and visibility builders (both teardowns call the same
// out-of-line copies), as in ft_snake_article_pools.h.
#define WN_SIMPLE_COLOR_BLEND_BUILD_CONFIG soColorBlendModuleBuildConfig<-1, 0, soColorBlendModuleImpl>
#define WN_SIMPLE_VISIBILITY_BUILDER soVisibilityModuleBuilder<soVisibilityModuleBuildConfig<soVisibilityModuleSimple, 1> >
WN_STATUS_PROC_VECTOR_ARG_CTOR(9);
// BYTES, link order: the type information of the articles comes out last class first.
#define WN_TOON_LINK_BOW_FULL_BUILDER
#include <wn/toon_link/wn_toon_link_bow.h>
#define WN_TOON_LINK_BOW_ARROW_FULL_BUILDER
#define FT_TOONLINK_BOW_ARROW_DTOR_EXTERNAL
#include <wn/toon_link/wn_toon_link_bow_arrow.h>
#define FT_TOONLINK_BOOMERANG_DTOR_EXTERNAL
#include <wn/toonlink/wn_toon_link_boomerang.h>
#include <wn/wn_simple.h>
#define WN_TOON_LINK_HOOK_SHOT_FULL
#define FT_TOONLINK_HOOK_SHOT_DTOR_OUT_OF_LINE
#include <wn/toonlink/wn_toon_link_hook_shot.h>
#pragma dont_inline off // it/it_gen_archive.h (reached through weapon.h) leaves dont_inline on for everything parsed after it

// The fighter's own builders keep their out-of-line teardown (ft/builder/ft_builder_noinline.h).
#undef WN_ARTICLE_NATIVE_BUILDERS
#undef WN_WEAPON_BUILDER
#undef WN_SHARED_ARRAYS_1

// The pools and the mediator under the original's names (RTTI): one soInstancePool level per article id over the kind info of the
// owner (category 0, the fighter kind).
typedef soKindInfoGeneric<0, Fighter_ToonLink> ftToonLinkArticleKindInfo;
typedef soInstancePoolInfo<wnToonLinkBow, 1, wnInstanceHolder, soIntToType<0> > ftToonLinkBowInfo;
typedef soInstancePoolInfo<wnToonLinkBowArrow, 4, wnInstanceHolder, soIntToType<1> > ftToonLinkBowArrowInfo;
typedef soInstancePoolInfo<wnToonLinkBoomerang, 1, wnInstanceHolder, soIntToType<2> > ftToonLinkBoomerangInfo;
typedef soInstancePoolInfo<wnSimple, 1, wnInstanceHolder, soIntToType<3> > ftToonLinkSimple3Info;
typedef soInstancePoolInfo<wnToonLinkHookShot, 1, wnInstanceHolder, soIntToType<4> > ftToonLinkHookShotInfo;
typedef soInstancePoolInfo<wnSimple, 1, wnInstanceHolder, soIntToType<5> > ftToonLinkSimple5Info;
typedef soTypeList<ftToonLinkSimple5Info, soTypeListNullType> ftToonLinkArticleList5;
typedef soTypeList<ftToonLinkHookShotInfo, ftToonLinkArticleList5> ftToonLinkArticleList4;
typedef soTypeList<ftToonLinkSimple3Info, ftToonLinkArticleList4> ftToonLinkArticleList3;
typedef soTypeList<ftToonLinkBoomerangInfo, ftToonLinkArticleList3> ftToonLinkArticleList2;
typedef soTypeList<ftToonLinkBowArrowInfo, ftToonLinkArticleList2> ftToonLinkArticleList1;
typedef soTypeList<ftToonLinkBowInfo, ftToonLinkArticleList1> ftToonLinkArticleList;

#include <ft/builder/ft_builder_article.h>
#include <ft/ft_common_data_accesser.h>

// The owner of the articles: category 0, the fighter kind.
struct ftToonLinkArticleKind : wnArticleKindInfo {
    ftKind getSubKind() const { return static_cast<ftKind>(subKind); }
    ftToonLinkArticleKind() {
        kind = 0;
        subKind = Fighter_ToonLink;
    }
};

// The holder of an arrow, the only one that is not expanded in the pool (there are four arrows).
// BYTES, link order: a constructor in the class template comes out after the destructors of the sub pools.
template <class KindInfo, class Id>
class wnInstanceHolder<wnToonLinkBowArrow, KindInfo, Id> {
public:
    virtual ~wnInstanceHolder() { }
private:
    wnToonLinkBowArrow m_instance;
public:
    wnInstanceHolder(soModuleAccesser* acc) :
        m_instance(Id::value, ftArticleBuildInfo(ftToonLinkArticleKind(), &acc->getHeapModule()),
                   static_cast<const wnToonLinkBowArrowData*>(g_ftCommonDataAccesser.getWeaponData<wnToonLinkBowArrowData>(
                       ftToonLinkArticleKind().getSubKind(), &ftArticleDataFlags().get().resourceGroup))) { }
    wnToonLinkBowArrow* getEnergy() { return &m_instance; }
};

// The hierarchy below each level and the level itself.
typedef soLineHierarchy<ftToonLinkArticleList5, soInstancePool, soInstancePoolRoot, ftToonLinkArticleKindInfo, 5> ftToonLinkSimple5Pool;
typedef soLineHierarchy<ftToonLinkArticleList4, soInstancePool, soInstancePoolRoot, ftToonLinkArticleKindInfo, 4> ftToonLinkHookShotPool;
typedef soLineHierarchy<ftToonLinkArticleList3, soInstancePool, soInstancePoolRoot, ftToonLinkArticleKindInfo, 3> ftToonLinkSimple3Pool;
typedef soLineHierarchy<ftToonLinkArticleList2, soInstancePool, soInstancePoolRoot, ftToonLinkArticleKindInfo, 2> ftToonLinkBoomerangPool;
typedef soLineHierarchy<ftToonLinkArticleList1, soInstancePool, soInstancePoolRoot, ftToonLinkArticleKindInfo, 1> ftToonLinkBowArrowPool;
typedef soLineHierarchy<ftToonLinkArticleList, soInstancePool, soInstancePoolRoot, ftToonLinkArticleKindInfo, 0> ftToonLinkBowPool;
typedef soInstancePool<ftToonLinkBowInfo, ftToonLinkBowArrowPool, ftToonLinkArticleKindInfo, 0> ftToonLinkBowLevel;
typedef soInstancePool<ftToonLinkBowArrowInfo, ftToonLinkBoomerangPool, ftToonLinkArticleKindInfo, 1> ftToonLinkBowArrowLevel;
typedef soInstancePool<ftToonLinkBoomerangInfo, ftToonLinkSimple3Pool, ftToonLinkArticleKindInfo, 2> ftToonLinkBoomerangLevel;
typedef soInstancePool<ftToonLinkSimple3Info, ftToonLinkHookShotPool, ftToonLinkArticleKindInfo, 3> ftToonLinkSimple3Level;
typedef soInstancePool<ftToonLinkHookShotInfo, ftToonLinkSimple5Pool, ftToonLinkArticleKindInfo, 4> ftToonLinkHookShotLevel;
typedef soInstancePool<ftToonLinkSimple5Info, soInstancePoolRoot, ftToonLinkArticleKindInfo, 5> ftToonLinkSimple5Level;

// The founders of the slots, from the RTTI string.
class ftToonLink;
typedef soArticleMediatorAssignmentInfo<ftToonLink, soArticleMediatorAssignmentNull> ftToonLinkArticleAssignment;
typedef soArticleMediatorAssignmentInfo<ftToonLink, ftToonLink> ftToonLinkArticleAssignment1;
typedef soTypeList<ftToonLinkArticleAssignment, soTypeList<ftToonLinkArticleAssignment1, soTypeList<ftToonLinkArticleAssignment1,
    soTypeList<ftToonLinkArticleAssignment, soTypeList<ftToonLinkArticleAssignment, soTypeList<ftToonLinkArticleAssignment,
    soTypeList<ftToonLinkArticleAssignment1, soTypeListNullType > > > > > > > ftToonLinkArticleAssignmentList;

// The item of slot 6 (the bomb): its item kind and how many may exist.
template <int ItemKind, int Num>
struct soArticleMediatorItemInfo { };
typedef soTypeList<soArticleMediatorItemInfo<91, 2>, soTypeListNullType> ftToonLinkArticleItemList;

// HYPOTHESIS: the helper of the generic article mediator that creates an item as an article of a slot (as in ft_snake).
class BaseItem;
class soArticleMediatorHelper {
public:
    static BaseItem* createItem(int itemKind, int articleId, int ownerTaskId);
    static soArticle* castArticle(BaseItem* item);
};

// Counts the active articles of a slot with the counter functor (map: soEachCounter<...>::operator()(wnSimple&)).
template <class Fn>
struct ftToonLinkEachCounter {
    Fn* m_fn;
    s32 m_trueNum;
    s32 m_falseNum;
    ftToonLinkEachCounter(Fn* fn) : m_fn(fn), m_trueNum(0), m_falseNum(0) { }
    template <class T>
    bool operator()(T& instance) {
        if (m_fn(&static_cast<soArticle&>(instance)) == true) {
            ++m_trueNum;
        } else {
            ++m_falseNum;
        }
        return true;
    }
};

template <int N, class Pool, class Mediator, int S, int L>
inline s32 ftToonLinkSlotActiveNum(Mediator* mediator, const soIntToType<S>&, const soIntToType<L>&) {
    ftToonLinkEachCounter<bool(soArticle*)> counter(wnArticleIsActive);
    for (s32 i = 0; i < N; ++i) {
        ftToonLinkEachCounter<bool(soArticle*)>* c = &counter;
        if (!(*c)(*static_cast<Pool&>(mediator->m_pools).getSub().getInstanceAt(i))) {
            break;
        }
    }
    return counter.m_trueNum;
}

template <class PoolList, class AssignmentList, class KindInfo, class Extra>
class soArticleMediatorImpl;

// BYTES: the form for this article list stays a template, so that its members come out in the template sweep.
template <class AssignmentList, class KindInfo, class Extra>
class soArticleMediatorImpl<ftToonLinkArticleList, AssignmentList, KindInfo, Extra> : public soArticleMediator {
public:
    // Public: the slot functions (wnArticleSlot*, wn/wn_article_pool.h) read the pool chain, and MWCC does not take
    // WN_ARTICLE_SLOT_FRIENDS in a class template.
    ftToonLinkBowPool m_pools;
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
        return ftToonLinkSlotActiveNum<Pool::Num, Pool>(this, slot, level);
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
typedef soArticleMediatorImpl<ftToonLinkArticleList, ftToonLinkArticleAssignmentList, ftToonLinkArticleKindInfo, ftToonLinkArticleItemList>
    ftToonLinkArticleMediator;

// The lists of the module live in sora_melee (only declared here).
FT_DOL_ARRAY_VECTOR(soArticle*, 8);

typedef wnArticleManageModuleBuilder<ftToonLinkArticleMediator, 8> ftToonLinkArticleManageModuleBuilder;
static_assert(sizeof(ftToonLinkArticleManageModuleBuilder) == 0x11CE4, "Toon Link article manage builder layout is wrong");
