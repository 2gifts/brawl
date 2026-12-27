#pragma once

// The articles Ganon owns and the mediator that hands them out. The pools are chained base first (see
// include/wn/wn_article_pool.h): the beast (article 0) holds the pool of the simple article (article 1).
// HYPOTHESIS: all class names that are not in the module map.

#include <wn/wn_article_pool.h>
#include <wn/wn_article_build_info.h>
#include <wn/weapon.h>
#pragma dont_inline off // it/it_gen_archive.h (reached through weapon.h) leaves dont_inline on for everything parsed after it

// Full article types let the fighter own their pools and teardown.
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
#include <wn/wn_module_accesser_builder.h>
#include <wn/ganon/wn_ganon_beast.h>
#define WN_SIMPLE_AFTER_ARTICLE_BUILDERS
// Only the simple article uses five model observers; its teardown calls sora_melee's event unit teardown out of
// line (the same declaration as wn/wn_simple_builder.h and ft_snake_article_pools.h).
template <> class soEventUnitWithWorkArea<soModelEventObserver, 5> : public soEventUnitImpl<soModelEventObserver> {
    soInstanceManagerFullPropertyVector<soModelEventObserver*, 5> m_observerList;
public:
    soEventUnitWithWorkArea(s16 managerId, s16 eventId) : soEventUnitImpl<soModelEventObserver>(managerId, eventId) { }
    virtual ~soEventUnitWithWorkArea();
    virtual u32 getObserverNum() const { return m_observerList.size(); }
};
#include <wn/wn_simple.h>

// The pools and the mediator under the original's names (RTTI): one soInstancePool level per article id over the kind info of the
// owner (category 0, the fighter kind).
typedef soKindInfoGeneric<0, Fighter_Ganon> ftGanonArticleKindInfo;
typedef soInstancePoolInfo<wnGanonBeast, 1, wnInstanceHolder, soIntToType<0> > ftGanonBeastInfo;
typedef soInstancePoolInfo<wnSimple, 1, wnInstanceHolder, soIntToType<1> > ftGanonSimpleInfo;
typedef soTypeList<ftGanonSimpleInfo, soTypeListNullType> ftGanonArticleList1;
typedef soTypeList<ftGanonBeastInfo, ftGanonArticleList1> ftGanonArticleList;

// The hierarchy below each level and the level itself.
typedef soLineHierarchy<ftGanonArticleList1, soInstancePool, soInstancePoolRoot, ftGanonArticleKindInfo, 1> ftGanonSimplePool;
typedef soLineHierarchy<ftGanonArticleList, soInstancePool, soInstancePoolRoot, ftGanonArticleKindInfo, 0> ftGanonBeastPool;
typedef soInstancePool<ftGanonBeastInfo, ftGanonSimplePool, ftGanonArticleKindInfo, 0> ftGanonBeastLevel;
typedef soInstancePool<ftGanonSimpleInfo, soInstancePoolRoot, ftGanonArticleKindInfo, 1> ftGanonSimpleLevel;

// The founders of the slots, from the RTTI string.
class ftGanon;
typedef soArticleMediatorAssignmentInfo<ftGanon, soArticleMediatorAssignmentNull> ftGanonArticleAssignment;
typedef soTypeList<ftGanonArticleAssignment, soTypeList<ftGanonArticleAssignment, soTypeListNullType > > ftGanonArticleAssignmentList;

template <class PoolList, class AssignmentList, class KindInfo, class Extra>
class soArticleMediatorImpl;

// BYTES: the form for this article list stays a template, so that its members come out in the template sweep.
template <class AssignmentList, class KindInfo, class Extra>
class soArticleMediatorImpl<ftGanonArticleList, AssignmentList, KindInfo, Extra> : public soArticleMediator {
public:
    // Public: the slot functions (wnArticleSlot*, wn/wn_article_pool.h) read the pool chain, and MWCC does not take
    // WN_ARTICLE_SLOT_FRIENDS in a class template.
    ftGanonBeastPool m_pools;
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
typedef soArticleMediatorImpl<ftGanonArticleList, ftGanonArticleAssignmentList, ftGanonArticleKindInfo, soTypeListNullType>
    ftGanonArticleMediator;

// The lists of the module live in sora_melee (only declared here).
FT_DOL_ARRAY_VECTOR(soArticle*, 5);

typedef wnArticleManageModuleBuilder<ftGanonArticleMediator, 5> ftGanonArticleManageModuleBuilder;
static_assert(sizeof(ftGanonArticleManageModuleBuilder) == 0x4630, "Ganon article manage builder layout is wrong!");
