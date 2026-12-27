#pragma once

// The article Meta Knight owns and the mediator that hands it out: the Mantle (one, the cape of the Final Smash). The pool is
// chained base first (see include/wn/wn_article_pool.h).
// HYPOTHESIS: all class names that are not in the module map.

#include <wn/wn_article_pool.h>
#include <wn/wn_article_build_info.h>
#include <wn/weapon.h>
#pragma dont_inline off // it/it_gen_archive.h (reached through weapon.h) leaves dont_inline on for everything parsed after it

struct wnMetaknightMantleData;

// The fighter owns Mantle teardown and needs its complete type.
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
#include <wn/metaknight/wn_metaknight_mantle.h>
static_assert(sizeof(wnMetaknightMantle) == 0x20A4, "Meta Knight Mantle extent");

#ifdef FT_METAKNIGHT_LINK_FORM
#undef WN_ARTICLE_NATIVE_BUILDERS // the fighter defines the shared kinetic destructor out of line (ft_builder_noinline.h)

// The pools and the mediator under the original's names (RTTI): one soInstancePool level per article id over the kind info of the
// owner (category 0, the fighter kind).
typedef soKindInfoGeneric<0, Fighter_MetaKnight> ftMetaknightArticleKindInfo;
typedef soInstancePoolInfo<wnMetaknightMantle, 1, wnInstanceHolder, soIntToType<0> > ftMetaknightMantleInfo;
typedef soTypeList<ftMetaknightMantleInfo, soTypeListNullType> ftMetaknightArticleList;

// The hierarchy below the level and the level itself.
typedef soLineHierarchy<ftMetaknightArticleList, soInstancePool, soInstancePoolRoot, ftMetaknightArticleKindInfo, 0> ftMetaknightMantlePool;
typedef soInstancePool<ftMetaknightMantleInfo, soInstancePoolRoot, ftMetaknightArticleKindInfo, 0> ftMetaknightMantleLevel;

// The founder of the slot, from the RTTI string: the fighter starts it.
class ftMetaknight;
typedef soArticleMediatorAssignmentInfo<ftMetaknight, soArticleMediatorAssignmentNull> ftMetaknightArticleAssignment;
typedef soTypeList<ftMetaknightArticleAssignment, soTypeListNullType> ftMetaknightArticleAssignmentList;

template <class PoolList, class AssignmentList, class KindInfo, class Extra>
class soArticleMediatorImpl;

// BYTES: the form for this article list stays a template, so that its members come out in the template sweep.
template <class AssignmentList, class KindInfo, class Extra>
class soArticleMediatorImpl<ftMetaknightArticleList, AssignmentList, KindInfo, Extra> : public soArticleMediator {
public:
    // Public: the slot functions (wnArticleSlot*, wn/wn_article_pool.h) read the pool chain, and MWCC does not take
    // WN_ARTICLE_SLOT_FRIENDS in a class template.
    ftMetaknightMantlePool m_pools;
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
typedef soArticleMediatorImpl<ftMetaknightArticleList, ftMetaknightArticleAssignmentList, ftMetaknightArticleKindInfo, soTypeListNullType>
    ftMetaknightArticleMediator;

#else
typedef wnArticleHierarchy<wnMetaknightMantle, 1, soInstancePoolRoot> ftMetaknightMantlePool;

class ftMetaknightArticleMediator : public soArticleMediator {
    ftMetaknightMantlePool m_pools;
    u8 m_autoRecycle;
    // The slot members (wnArticleSlot*, wn/wn_article_pool.h) read the pool chain.
    WN_ARTICLE_SLOT_FRIENDS
public:
    ftMetaknightArticleMediator(soModuleAccesser* acc) : soArticleMediator(acc), m_pools(acc), m_autoRecycle(false) { }
    virtual ~ftMetaknightArticleMediator();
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

typedef wnArticleManageModuleBuilder<ftMetaknightArticleMediator, 5> ftMetaknightArticleManageModuleBuilder;
static_assert(sizeof(ftMetaknightArticleManageModuleBuilder) == 0x2178, "Metaknight article manage builder layout is wrong!");
