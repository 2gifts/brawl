#pragma once

// The article PokeZenigame owns (the Water Gun shot) and the mediator that hands it out. The pools are chained base first
// (see include/wn/wn_article_pool.h).
// HYPOTHESIS: all class names that are not in the module map.

#include <wn/wn_article_pool.h>
#include <wn/wn_article_build_info.h>
#include <wn/weapon.h>
#pragma dont_inline off // it/it_gen_archive.h (reached through weapon.h) leaves dont_inline on for everything parsed after it

#ifdef FT_POKEZENIGAME_LINK_FORM // Zenigame's own unit keeps a weak copy of the water's destructor, so it needs the complete class
// The article's observer lists call their shared destructors (as in ft_poke_lizardon_article_pools.h).
#define FT_POKEZENIGAME_EVENT_UNIT(Observer, Count)                                                                              \
    template <> class soEventUnitWithWorkArea<Observer, Count> : public soEventUnitImpl<Observer> {                              \
        soInstanceManagerFullPropertyVector<Observer*, Count> m_observerList;                                                    \
    public:                                                                                                                      \
        soEventUnitWithWorkArea(s16 managerId, s16 eventId) : soEventUnitImpl<Observer>(managerId, eventId) { }                  \
        virtual ~soEventUnitWithWorkArea();                                                                                      \
        virtual u32 getObserverNum() const { return m_observerList.size(); }                                                     \
    }
FT_POKEZENIGAME_EVENT_UNIT(soStatusEventObserver, 10);
FT_POKEZENIGAME_EVENT_UNIT(soAnimCmdEventObserver, 18);
FT_POKEZENIGAME_EVENT_UNIT(soLinkEventObserver, 1);
FT_POKEZENIGAME_EVENT_UNIT(soCollisionAttackEventObserver, 4);
FT_POKEZENIGAME_EVENT_UNIT(soModelEventObserver, 4);
FT_POKEZENIGAME_EVENT_UNIT(soCollisionShieldEventObserver, 1);
FT_POKEZENIGAME_EVENT_UNIT(soTurnEventObserver, 6);
#undef FT_POKEZENIGAME_EVENT_UNIT

#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
#define WN_POKE_ZENIGAME_FIGHTER_TU
#include <wn/wn_module_accesser_builder.h>
#include <wn/samus/wn_szerosuit_stack_vector.h>
FT_DOL_ARRAY_VECTOR(soModelNodeSetUp, 1);
#include <wn/poke/wn_poke_zenigame_water.h>
#else
#include <wn/poke/wn_poke_zenigame_water.h>
#endif

#ifdef FT_POKEZENIGAME_LINK_FORM
#undef WN_ARTICLE_NATIVE_BUILDERS // the fighter defines the shared kinetic destructor out of line (ft_builder_noinline.h)

// The pools and the mediator under the original's names (RTTI): one soInstancePool level per article id over the kind info of the
// owner (category 0, the fighter kind).
typedef soKindInfoGeneric<0, Fighter_PokeZenigame> ftPokeZenigameArticleKindInfo;
typedef soInstancePoolInfo<wnPokeZenigameWater, 10, wnInstanceHolder, soIntToType<0> > ftPokeZenigameWaterInfo;
typedef soTypeList<ftPokeZenigameWaterInfo, soTypeListNullType> ftPokeZenigameArticleList;

// The hierarchy below each level and the level itself.
typedef soLineHierarchy<ftPokeZenigameArticleList, soInstancePool, soInstancePoolRoot, ftPokeZenigameArticleKindInfo, 0> ftPokeZenigameWaterPool;
typedef soInstancePool<ftPokeZenigameWaterInfo, soInstancePoolRoot, ftPokeZenigameArticleKindInfo, 0> ftPokeZenigameWaterLevel;

// The founder of the slot, from the RTTI string. HYPOTHESIS: the fighter starts the water (through its transactor).
class ftPokeZenigame;
typedef soTypeList<soArticleMediatorAssignmentInfo<ftPokeZenigame, soArticleMediatorAssignmentNull>, soTypeListNullType>
    ftPokeZenigameArticleAssignmentList;

template <class PoolList, class AssignmentList, class KindInfo, class Extra>
class soArticleMediatorImpl;

// BYTES: the form for this article list stays a template, so that its members come out in the template sweep.
template <class AssignmentList, class KindInfo, class Extra>
class soArticleMediatorImpl<ftPokeZenigameArticleList, AssignmentList, KindInfo, Extra> : public soArticleMediator {
public:
    // Public: the slot functions (wnArticleSlot*, wn/wn_article_pool.h) read the pool chain, and MWCC does not take
    // WN_ARTICLE_SLOT_FRIENDS in a class template.
    ftPokeZenigameWaterPool m_pools;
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
typedef soArticleMediatorImpl<ftPokeZenigameArticleList, ftPokeZenigameArticleAssignmentList, ftPokeZenigameArticleKindInfo, soTypeListNullType>
    ftPokeZenigameArticleMediator;

#else
typedef wnArticleHierarchy<wnPokeZenigameWater, 10, soInstancePoolRoot> ftPokeZenigameWaterPool;

class ftPokeZenigameArticleMediator : public soArticleMediator {
    ftPokeZenigameWaterPool m_pools;
    u8 m_autoRecycle;
    // The slot members (wnArticleSlot*, wn/wn_article_pool.h) read the pool chain.
    WN_ARTICLE_SLOT_FRIENDS
public:
    ftPokeZenigameArticleMediator(soModuleAccesser* acc) : soArticleMediator(acc), m_pools(acc), m_autoRecycle(false) { }
    virtual ~ftPokeZenigameArticleMediator();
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

typedef wnArticleManageModuleBuilder<ftPokeZenigameArticleMediator, 5> ftPokeZenigameArticleManageModuleBuilder;
static_assert(sizeof(ftPokeZenigameArticleManageModuleBuilder) == 0xE2BC, "PokeZenigame article manage builder layout is wrong!");
