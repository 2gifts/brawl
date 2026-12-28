#pragma once

// The articles Yoshi owns and the mediator that hands them out. The pools are the instance pools of the fighter
// (ft/builder/ft_builder_kinetic.h) with a wnInstanceHolder per article; the first entry of the type list is the innermost
// pool, so the fire cannon sits right after the root and the star is the outermost level.
// HYPOTHESIS: names that are not in the module map.

#include <wn/wn_article_pool.h>
#include <wn/wn_article_build_info.h>
#include <wn/weapon.h>
#ifdef FT_YOSHI_FULL_ARTICLES
// The wing's model observer list calls its shared sora_melee destructor (as in ft_falco_article_pools.h).
template <> class soEventUnitWithWorkArea<soModelEventObserver, 5> : public soEventUnitImpl<soModelEventObserver> {
    soInstanceManagerFullPropertyVector<soModelEventObserver*, 5> m_observerList;
public:
    soEventUnitWithWorkArea(s16 managerId, s16 eventId) : soEventUnitImpl<soModelEventObserver>(managerId, eventId) { }
    virtual ~soEventUnitWithWorkArea();
    virtual u32 getObserverNum() const { return m_observerList.size(); }
};

// Full article types let the fighter own their pools and teardown.
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
#include <wn/wn_module_accesser_builder.h>
// The fire breath's teardown calls these builder destructors out of line (the other articles inline theirs).
#pragma dont_inline on
template wnAnimCmdModuleSubBuilder<wnAnimCmdModuleSubBuildConfigDefault<1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0> >::~wnAnimCmdModuleSubBuilder();
template soMotionModuleBuilder<soMotionModuleBuildConfig<1, soMotionModuleImpl, 0, 0, soTransitionModuleBuildConfig<wnMotionTransitionTypeList>,
                                                         soMotionAnimObjCacheModuleBuildConfig<0, soMotionAnimObjCacheModuleNull> > >::~soMotionModuleBuilder();
#pragma dont_inline off
// BYTES, link order: the articles in the order of their ids (the type information comes out in the reverse order).
#include <wn/yoshi/wn_yoshi_star_build.h> // the star's teardown is a weak copy here too
#include <wn/yoshi/wn_yoshi_tamago.h>
#include <wn/yoshi/wn_yoshi_wing_build.h>
#include <wn/yoshi/wn_yoshi_fire_breath.h>
#include <wn/yoshi/wn_yoshi_fire_cannon.h>
#else
#include <wn/yoshi/wn_yoshi_star.h>
#include <wn/yoshi/wn_yoshi_tamago.h>
#include <wn/yoshi/wn_yoshi_wing.h>
#include <ft/yoshi/ft_yoshi_article_calls.h>
#endif
#pragma dont_inline off // it/it_gen_archive.h (reached through weapon.h) leaves dont_inline on for everything parsed after it

// The pools and the mediator under the original's names (RTTI): one soInstancePool level per article id over the kind info of the
// owner (category 0, the fighter kind). Article ids: 0 Star, 1 Egg, 2 Wing, 3 Fire breath, 4 Fire cannon.
typedef soKindInfoGeneric<0, Fighter_Yoshi> ftYoshiArticleKindInfo;
typedef soInstancePoolInfo<wnYoshiStar, 2, wnInstanceHolder, soIntToType<0> > ftYoshiStarInfo;
typedef soInstancePoolInfo<wnYoshiTamago, 4, wnInstanceHolder, soIntToType<1> > ftYoshiTamagoInfo;
typedef soInstancePoolInfo<wnYoshiWing, 1, wnInstanceHolder, soIntToType<2> > ftYoshiWingInfo;
typedef soInstancePoolInfo<wnYoshiFireBreath, 4, wnInstanceHolder, soIntToType<3> > ftYoshiFireBreathInfo;
typedef soInstancePoolInfo<wnYoshiFireCannon, 2, wnInstanceHolder, soIntToType<4> > ftYoshiFireCannonInfo;
typedef soTypeList<ftYoshiFireCannonInfo, soTypeListNullType> ftYoshiArticleList4;
typedef soTypeList<ftYoshiFireBreathInfo, ftYoshiArticleList4> ftYoshiArticleList3;
typedef soTypeList<ftYoshiWingInfo, ftYoshiArticleList3> ftYoshiArticleList2;
typedef soTypeList<ftYoshiTamagoInfo, ftYoshiArticleList2> ftYoshiArticleList1;
typedef soTypeList<ftYoshiStarInfo, ftYoshiArticleList1> ftYoshiArticleList;

// The hierarchy below each level and the level itself.
typedef soLineHierarchy<ftYoshiArticleList4, soInstancePool, soInstancePoolRoot, ftYoshiArticleKindInfo, 4> ftYoshiFireCannonPool;
typedef soLineHierarchy<ftYoshiArticleList3, soInstancePool, soInstancePoolRoot, ftYoshiArticleKindInfo, 3> ftYoshiFireBreathPool;
typedef soLineHierarchy<ftYoshiArticleList2, soInstancePool, soInstancePoolRoot, ftYoshiArticleKindInfo, 2> ftYoshiWingPool;
typedef soLineHierarchy<ftYoshiArticleList1, soInstancePool, soInstancePoolRoot, ftYoshiArticleKindInfo, 1> ftYoshiTamagoPool;
typedef soLineHierarchy<ftYoshiArticleList, soInstancePool, soInstancePoolRoot, ftYoshiArticleKindInfo, 0> ftYoshiStarPool;
typedef soInstancePool<ftYoshiStarInfo, ftYoshiTamagoPool, ftYoshiArticleKindInfo, 0> ftYoshiStarLevel;
typedef soInstancePool<ftYoshiTamagoInfo, ftYoshiWingPool, ftYoshiArticleKindInfo, 1> ftYoshiTamagoLevel;
typedef soInstancePool<ftYoshiWingInfo, ftYoshiFireBreathPool, ftYoshiArticleKindInfo, 2> ftYoshiWingLevel;
typedef soInstancePool<ftYoshiFireBreathInfo, ftYoshiFireCannonPool, ftYoshiArticleKindInfo, 3> ftYoshiFireBreathLevel;
typedef soInstancePool<ftYoshiFireCannonInfo, soInstancePoolRoot, ftYoshiArticleKindInfo, 4> ftYoshiFireCannonLevel;

// The founders of the slots, from the RTTI string: the egg is also shot by the fighter.
class ftYoshi;
typedef soArticleMediatorAssignmentInfo<ftYoshi, soArticleMediatorAssignmentNull> ftYoshiArticleAssignment;
typedef soArticleMediatorAssignmentInfo<ftYoshi, ftYoshi> ftYoshiArticleAssignmentShoot;
typedef soTypeList<ftYoshiArticleAssignment, soTypeList<ftYoshiArticleAssignmentShoot, soTypeList<ftYoshiArticleAssignment,
    soTypeList<ftYoshiArticleAssignment, soTypeList<ftYoshiArticleAssignment,
    soTypeListNullType> > > > > ftYoshiArticleAssignmentList;

template <class PoolList, class AssignmentList, class KindInfo, class Extra>
class soArticleMediatorImpl;

// BYTES: the form for this article list stays a template, so that its members come out in the template sweep.
template <class AssignmentList, class KindInfo, class Extra>
class soArticleMediatorImpl<ftYoshiArticleList, AssignmentList, KindInfo, Extra> : public soArticleMediator {
public:
    // Public: the slot functions (wnArticleSlot*, wn/wn_article_pool.h) read the pool chain, and MWCC does not take
    // WN_ARTICLE_SLOT_FRIENDS in a class template.
    ftYoshiStarPool m_pools;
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
typedef soArticleMediatorImpl<ftYoshiArticleList, ftYoshiArticleAssignmentList, ftYoshiArticleKindInfo, soTypeListNullType>
    ftYoshiArticleMediator;

// The list of the articles of the module lives in sora_melee (only declared here).
FT_DOL_ARRAY_VECTOR(soArticle*, 5);

typedef wnArticleManageModuleBuilder<ftYoshiArticleMediator, 5> ftYoshiArticleManageModuleBuilder;
static_assert(sizeof(ftYoshiArticleManageModuleBuilder) == 0x19E5C, "Yoshi article manage builder layout is wrong!");
