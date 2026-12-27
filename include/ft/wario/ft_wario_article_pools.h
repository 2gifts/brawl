#pragma once

// Wario's owned articles (article 0 the bike, article 1 the garlic) and the mediator that hands them out. The pools are chained
// base first (see include/wn/wn_article_pool.h).

#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
#include <wn/wn_article_pool.h>
#include <wn/wn_article_build_info.h>
#include <wn/weapon.h>
#pragma dont_inline off // it/it_gen_archive.h (reached through weapon.h) leaves dont_inline on for everything parsed after it
#include <wn/wn_module_accesser_builder.h>
// Link order: the type information comes out in the reverse order of the includes.
#include <wn/wario/wn_wario_bike.h>
#include <wn/wario/wn_wario_garlic.h>

// The pools and the mediator under the original's names (RTTI): one soInstancePool level per article id over the kind info of the
// owner (category 0, the fighter kind).
typedef soKindInfoGeneric<0, 21> ftWarioArticleKindInfo;
typedef soInstancePoolInfo<wnWarioBike, 1, wnInstanceHolder, soIntToType<0> > ftWarioBikeInfo;
typedef soInstancePoolInfo<wnWarioGarlic, 1, wnInstanceHolder, soIntToType<1> > ftWarioGarlicInfo;
typedef soTypeList<ftWarioGarlicInfo, soTypeListNullType> ftWarioArticleList1;
typedef soTypeList<ftWarioBikeInfo, ftWarioArticleList1> ftWarioArticleList;

// The hierarchy below each level and the level itself.
typedef soLineHierarchy<ftWarioArticleList1, soInstancePool, soInstancePoolRoot, ftWarioArticleKindInfo, 1> ftWarioGarlicPool;
typedef soLineHierarchy<ftWarioArticleList, soInstancePool, soInstancePoolRoot, ftWarioArticleKindInfo, 0> ftWarioBikePool;
typedef soInstancePool<ftWarioBikeInfo, ftWarioGarlicPool, ftWarioArticleKindInfo, 0> ftWarioBikeLevel;
typedef soInstancePool<ftWarioGarlicInfo, soInstancePoolRoot, ftWarioArticleKindInfo, 1> ftWarioGarlicLevel;

// The founders of the slots, from the RTTI string.
class ftWario;
typedef soArticleMediatorAssignmentInfo<ftWario, soArticleMediatorAssignmentNull> ftWarioArticleAssignment;
typedef soTypeList<ftWarioArticleAssignment, soTypeList<ftWarioArticleAssignment, soTypeListNullType> > ftWarioArticleAssignmentList;

template <class PoolList, class AssignmentList, class KindInfo, class Extra>
class soArticleMediatorImpl;

// BYTES: the form for this article list stays a template, so that its members come out in the template sweep.
template <class AssignmentList, class KindInfo, class Extra>
class soArticleMediatorImpl<ftWarioArticleList, AssignmentList, KindInfo, Extra> : public soArticleMediator {
public:
    // Public: the slot functions (wnArticleSlot*, wn/wn_article_pool.h) read the pool chain, and MWCC does not take
    // WN_ARTICLE_SLOT_FRIENDS in a class template.
    ftWarioBikePool m_pools;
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
typedef soArticleMediatorImpl<ftWarioArticleList, ftWarioArticleAssignmentList, ftWarioArticleKindInfo, soTypeListNullType>
    ftWarioArticleMediator;

// The lists of the module live in sora_melee (only declared here).
FT_DOL_ARRAY_VECTOR(soArticle*, 5);

typedef wnArticleManageModuleBuilder<ftWarioArticleMediator, 5> ftWarioArticleManageModuleBuilder;
static_assert(sizeof(ftWarioArticleManageModuleBuilder) == 0x4BC8, "Wario article manage builder layout is wrong!");
