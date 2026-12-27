#pragma once

// The articles Diddy owns and the mediator that hands them out. The pools are chained base first (see
// include/wn/wn_article_pool.h).
// HYPOTHESIS: all class names that are not in the module map.

// Full article types let the fighter own their pools and teardown.
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
#define WN_WEAPON_NO_COMMON_ENERGIES // the popgun has no kinetic module and the barrel's mediator owns all its energies
#define WN_DIDDY_GUN_FIGHTER_TU
#define WN_DIDDY_BARREL_GENERIC_BUILDER
#include <wn/wn_article_pool.h>
#include <wn/wn_article_build_info.h>
#include <wn/weapon.h>
#pragma dont_inline off // it/it_gen_archive.h (reached through weapon.h) leaves dont_inline on for everything parsed after it
// The popgun's observer lists call their shared sora_melee destructors (as in ft_snake_article_pools.h).
template <> class soEventUnitWithWorkArea<soStatusEventObserver, 16> : public soEventUnitImpl<soStatusEventObserver> {
    soInstanceManagerFullPropertyVector<soStatusEventObserver*, 16> m_observerList;
public:
    soEventUnitWithWorkArea(s16 managerId, s16 eventId) : soEventUnitImpl<soStatusEventObserver>(managerId, eventId) { }
    virtual ~soEventUnitWithWorkArea();
    virtual u32 getObserverNum() const { return m_observerList.size(); }
};
template <> class soEventUnitWithWorkArea<soAnimCmdEventObserver, 32> : public soEventUnitImpl<soAnimCmdEventObserver> {
    soInstanceManagerFullPropertyVector<soAnimCmdEventObserver*, 32> m_observerList;
public:
    soEventUnitWithWorkArea(s16 managerId, s16 eventId) : soEventUnitImpl<soAnimCmdEventObserver>(managerId, eventId) { }
    virtual ~soEventUnitWithWorkArea();
    virtual u32 getObserverNum() const { return m_observerList.size(); }
};
template <> class soEventUnitWithWorkArea<soLinkEventObserver, 2> : public soEventUnitImpl<soLinkEventObserver> {
    soInstanceManagerFullPropertyVector<soLinkEventObserver*, 2> m_observerList;
public:
    soEventUnitWithWorkArea(s16 managerId, s16 eventId) : soEventUnitImpl<soLinkEventObserver>(managerId, eventId) { }
    virtual ~soEventUnitWithWorkArea();
    virtual u32 getObserverNum() const { return m_observerList.size(); }
};
template <> class soEventUnitWithWorkArea<soModelEventObserver, 5> : public soEventUnitImpl<soModelEventObserver> {
    soInstanceManagerFullPropertyVector<soModelEventObserver*, 5> m_observerList;
public:
    soEventUnitWithWorkArea(s16 managerId, s16 eventId) : soEventUnitImpl<soModelEventObserver>(managerId, eventId) { }
    virtual ~soEventUnitWithWorkArea();
    virtual u32 getObserverNum() const { return m_observerList.size(); }
};
template <> class soEventUnitWithWorkArea<soArticleEventObserver, 2> : public soEventUnitImpl<soArticleEventObserver> {
    soInstanceManagerFullPropertyVector<soArticleEventObserver*, 2> m_observerList;
public:
    soEventUnitWithWorkArea(s16 managerId, s16 eventId) : soEventUnitImpl<soArticleEventObserver>(managerId, eventId) { }
    virtual ~soEventUnitWithWorkArea();
    virtual u32 getObserverNum() const { return m_observerList.size(); }
};

#include <wn/wn_module_accesser_builder.h>
// The sora_melee vectors the articles share, before their first use.
FT_DOL_ARRAY_VECTOR(soModelNodeSetUp, 1);
FT_DOL_ARRAY_VECTOR(acCmdInterpreterStackData, 1);
FT_DOL_ARRAY_VECTOR(soStatusUniqProcess*, 3);
// Link order: the type information comes out in the reverse order of the includes.
#include <wn/diddy/wn_diddy_gun.h>
#include <wn/diddy/wn_diddy_barrel.h>
#include <wn/diddy/wn_diddy_peanuts.h>
#include <wn/diddy/wn_diddy_explosion.h>

// The pools and the mediator under the original's names (RTTI): one soInstancePool level per article id over the kind info of the
// owner (category 0, the fighter kind).
typedef soKindInfoGeneric<0, Fighter_Diddy> ftDiddyArticleKindInfo;
typedef soInstancePoolInfo<wnDiddyGun, 2, wnInstanceHolder, soIntToType<0> > ftDiddyGunInfo;
typedef soInstancePoolInfo<wnDiddyBarrel, 2, wnInstanceHolder, soIntToType<1> > ftDiddyBarrelInfo;
typedef soInstancePoolInfo<wnDiddyPeanuts, 10, wnInstanceHolder, soIntToType<2> > ftDiddyPeanutsInfo;
typedef soInstancePoolInfo<wnDiddyExplosion, 1, wnInstanceHolder, soIntToType<3> > ftDiddyExplosionInfo;
typedef soTypeList<ftDiddyExplosionInfo, soTypeListNullType> ftDiddyArticleList3;
typedef soTypeList<ftDiddyPeanutsInfo, ftDiddyArticleList3> ftDiddyArticleList2;
typedef soTypeList<ftDiddyBarrelInfo, ftDiddyArticleList2> ftDiddyArticleList1;
typedef soTypeList<ftDiddyGunInfo, ftDiddyArticleList1> ftDiddyArticleList;

// The hierarchy below each level and the level itself.
typedef soLineHierarchy<ftDiddyArticleList3, soInstancePool, soInstancePoolRoot, ftDiddyArticleKindInfo, 3> ftDiddyExplosionPool;
typedef soLineHierarchy<ftDiddyArticleList2, soInstancePool, soInstancePoolRoot, ftDiddyArticleKindInfo, 2> ftDiddyPeanutsPool;
typedef soLineHierarchy<ftDiddyArticleList1, soInstancePool, soInstancePoolRoot, ftDiddyArticleKindInfo, 1> ftDiddyBarrelPool;
typedef soLineHierarchy<ftDiddyArticleList, soInstancePool, soInstancePoolRoot, ftDiddyArticleKindInfo, 0> ftDiddyGunPool;
typedef soInstancePool<ftDiddyGunInfo, ftDiddyBarrelPool, ftDiddyArticleKindInfo, 0> ftDiddyGunLevel;
typedef soInstancePool<ftDiddyBarrelInfo, ftDiddyPeanutsPool, ftDiddyArticleKindInfo, 1> ftDiddyBarrelLevel;
typedef soInstancePool<ftDiddyPeanutsInfo, ftDiddyExplosionPool, ftDiddyArticleKindInfo, 2> ftDiddyPeanutsLevel;
typedef soInstancePool<ftDiddyExplosionInfo, soInstancePoolRoot, ftDiddyArticleKindInfo, 3> ftDiddyExplosionLevel;

// The founders of the slots, from the RTTI string.
class ftDiddy;
typedef soArticleMediatorAssignmentInfo<ftDiddy, soArticleMediatorAssignmentNull> ftDiddyArticleAssignment;
typedef soArticleMediatorAssignmentInfo<ftDiddy, ftDiddy> ftDiddyArticleAssignmentShoot;
typedef soTypeList<ftDiddyArticleAssignment, soTypeList<ftDiddyArticleAssignmentShoot, soTypeList<ftDiddyArticleAssignment,
    soTypeList<ftDiddyArticleAssignment, soTypeListNullType> > > > ftDiddyArticleAssignmentList;

template <class PoolList, class AssignmentList, class KindInfo, class Extra>
class soArticleMediatorImpl;

// BYTES: the form for this article list stays a template, so that its members come out in the template sweep.
template <class AssignmentList, class KindInfo, class Extra>
class soArticleMediatorImpl<ftDiddyArticleList, AssignmentList, KindInfo, Extra> : public soArticleMediator {
public:
    // Public: the slot functions (wnArticleSlot*, wn/wn_article_pool.h) read the pool chain, and MWCC does not take
    // WN_ARTICLE_SLOT_FRIENDS in a class template.
    ftDiddyGunPool m_pools;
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
typedef soArticleMediatorImpl<ftDiddyArticleList, ftDiddyArticleAssignmentList, ftDiddyArticleKindInfo, soTypeListNullType>
    ftDiddyArticleMediator;

// The lists of the module live in sora_melee (only declared here).
FT_DOL_ARRAY_VECTOR(soArticle*, 15);

typedef wnArticleManageModuleBuilder<ftDiddyArticleMediator, 15> ftDiddyArticleManageModuleBuilder;
static_assert(sizeof(ftDiddyArticleManageModuleBuilder) == 0x1E400, "Article builder layout is wrong!");
