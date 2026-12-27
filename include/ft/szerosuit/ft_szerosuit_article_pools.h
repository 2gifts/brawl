#pragma once

// The articles Zero Suit Samus owns and the mediator that hands them out. The pools are chained base first (see
// include/wn/wn_article_pool.h).
// HYPOTHESIS: all class names that are not in the module map.

// Full article types let the fighter own their pools and teardown.
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
#include <wn/wn_article_pool.h>
#include <wn/wn_article_build_info.h>
#include <wn/weapon.h>
#pragma dont_inline off // it/it_gen_archive.h (reached through weapon.h) leaves dont_inline on for everything parsed after it
// These observer lists call their shared sora_melee destructors (as in ft_pit_article_pools.h).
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
template <> class soEventUnitWithWorkArea<soArticleEventObserver, 2> : public soEventUnitImpl<soArticleEventObserver> {
    soInstanceManagerFullPropertyVector<soArticleEventObserver*, 2> m_observerList;
public:
    soEventUnitWithWorkArea(s16 managerId, s16 eventId) : soEventUnitImpl<soArticleEventObserver>(managerId, eventId) { }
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
#include <ft/samus/ft_samus_event_units.h> // the paralyzer bullet has the grapple beam's observer lists
template <> class soEventUnitWithWorkArea<soTurnEventObserver, 4> : public soEventUnitImpl<soTurnEventObserver> {
    soInstanceManagerFullPropertyVector<soTurnEventObserver*, 4> m_observerList;
public:
    soEventUnitWithWorkArea(s16 managerId, s16 eventId) : soEventUnitImpl<soTurnEventObserver>(managerId, eventId) { }
    virtual ~soEventUnitWithWorkArea();
    virtual u32 getObserverNum() const { return m_observerList.size(); }
};
#include <wn/wn_module_accesser_builder.h>
// BYTES, link order: the type information of the articles comes out last declared first.
#include <wn/samus/wn_szerosuit_stack_vector.h> // before the first article builder
#include <wn/zelda/wn_szerosuit_paralyzer.h>
#include <wn/zelda/wn_szerosuit_paralyzer_bullet.h>
#include <wn/samus/wn_s_zerosuit_whip.h>
#include <wn/samus/wn_szerosuit_armor.h>

static_assert(sizeof(wnSZerosuitWhip) == 0x1D50, "wnSZerosuitWhip layout is wrong!");

// The pools and the mediator under the original's names (RTTI): one soInstancePool level per article id over the kind info of the
// owner (category 0, the fighter kind).
typedef soKindInfoGeneric<0, Fighter_SZeroSuit> ftSZerosuitArticleKindInfo;
typedef soInstancePoolInfo<wnSZerosuitParalyzer, 1, wnInstanceHolder, soIntToType<0> > ftSZerosuitParalyzerInfo;
typedef soInstancePoolInfo<wnSZerosuitParalyzerBullet, 2, wnInstanceHolder, soIntToType<1> > ftSZerosuitBulletInfo;
typedef soInstancePoolInfo<wnSZerosuitWhip, 1, wnInstanceHolder, soIntToType<2> > ftSZerosuitWhipInfo;
typedef soInstancePoolInfo<wnSZerosuitArmor, 8, wnInstanceHolder, soIntToType<3> > ftSZerosuitArmorInfo;
typedef soTypeList<ftSZerosuitArmorInfo, soTypeListNullType> ftSZerosuitArticleList3;
typedef soTypeList<ftSZerosuitWhipInfo, ftSZerosuitArticleList3> ftSZerosuitArticleList2;
typedef soTypeList<ftSZerosuitBulletInfo, ftSZerosuitArticleList2> ftSZerosuitArticleList1;
typedef soTypeList<ftSZerosuitParalyzerInfo, ftSZerosuitArticleList1> ftSZerosuitArticleList;

// The hierarchy below each level and the level itself.
typedef soLineHierarchy<ftSZerosuitArticleList3, soInstancePool, soInstancePoolRoot, ftSZerosuitArticleKindInfo, 3> ftSZerosuitArmorPool;
typedef soLineHierarchy<ftSZerosuitArticleList2, soInstancePool, soInstancePoolRoot, ftSZerosuitArticleKindInfo, 2> ftSZerosuitWhipPool;
typedef soLineHierarchy<ftSZerosuitArticleList1, soInstancePool, soInstancePoolRoot, ftSZerosuitArticleKindInfo, 1> ftSZerosuitBulletPool;
typedef soLineHierarchy<ftSZerosuitArticleList, soInstancePool, soInstancePoolRoot, ftSZerosuitArticleKindInfo, 0> ftSZerosuitParalyzerPool;
typedef soInstancePool<ftSZerosuitParalyzerInfo, ftSZerosuitBulletPool, ftSZerosuitArticleKindInfo, 0> ftSZerosuitParalyzerLevel;
typedef soInstancePool<ftSZerosuitBulletInfo, ftSZerosuitWhipPool, ftSZerosuitArticleKindInfo, 1> ftSZerosuitBulletLevel;
typedef soInstancePool<ftSZerosuitWhipInfo, ftSZerosuitArmorPool, ftSZerosuitArticleKindInfo, 2> ftSZerosuitWhipLevel;
typedef soInstancePool<ftSZerosuitArmorInfo, soInstancePoolRoot, ftSZerosuitArticleKindInfo, 3> ftSZerosuitArmorLevel;

// The founders of the slots, from the RTTI string.
class ftSZerosuit;
typedef soArticleMediatorAssignmentInfo<ftSZerosuit, soArticleMediatorAssignmentNull> ftSZerosuitArticleAssignment;
typedef soArticleMediatorAssignmentInfo<ftSZerosuit, ftSZerosuit> ftSZerosuitArticleAssignment1;
typedef soTypeList<ftSZerosuitArticleAssignment, soTypeList<ftSZerosuitArticleAssignment, soTypeList<ftSZerosuitArticleAssignment,
    soTypeList<ftSZerosuitArticleAssignment1, soTypeListNullType> > > > ftSZerosuitArticleAssignmentList;

template <class PoolList, class AssignmentList, class KindInfo, class Extra>
class soArticleMediatorImpl;

// BYTES: the form for this article list stays a template, so that its members come out in the template sweep.
template <class AssignmentList, class KindInfo, class Extra>
class soArticleMediatorImpl<ftSZerosuitArticleList, AssignmentList, KindInfo, Extra> : public soArticleMediator {
public:
    // Public: the slot functions (wnArticleSlot*, wn/wn_article_pool.h) read the pool chain, and MWCC does not take
    // WN_ARTICLE_SLOT_FRIENDS in a class template.
    ftSZerosuitParalyzerPool m_pools;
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
typedef soArticleMediatorImpl<ftSZerosuitArticleList, ftSZerosuitArticleAssignmentList, ftSZerosuitArticleKindInfo, soTypeListNullType>
    ftSZerosuitArticleMediator;

// The lists of the module live in sora_melee (only declared here).
FT_DOL_ARRAY_VECTOR(soArticle*, 10);

typedef wnArticleManageModuleBuilder<ftSZerosuitArticleMediator, 10> ftSZerosuitArticleManageModuleBuilder;
