#pragma once

// The article Jigglypuff owns, the simple article of a costume accessory (one), and the mediator that hands it out (see
// include/wn/wn_article_pool.h).
// HYPOTHESIS: the class names that are not in the type strings of the module.

#include <wn/wn_article_pool.h>
#include <wn/wn_article_build_info.h>
#include <wn/wn_simple_builder.h>
#include <wn/wn_simple.h>
#pragma dont_inline off // it/it_gen_archive.h (reached through weapon.h) leaves dont_inline on for everything parsed after it

// The pools and the mediator under the original's names (RTTI): one soInstancePool level per article id over the kind info of the
// owner (category 0, the fighter kind).
typedef soKindInfoGeneric<0, Fighter_Jigglypuff> ftPurinArticleKindInfo;
typedef soInstancePoolInfo<wnSimple, 1, wnInstanceHolder, soIntToType<0> > ftPurinSimpleInfo;
typedef soTypeList<ftPurinSimpleInfo, soTypeListNullType> ftPurinArticleList;

// The hierarchy and its only level.
typedef soLineHierarchy<ftPurinArticleList, soInstancePool, soInstancePoolRoot, ftPurinArticleKindInfo, 0> ftPurinSimplePool;
typedef soInstancePool<ftPurinSimpleInfo, soInstancePoolRoot, ftPurinArticleKindInfo, 0> ftPurinSimpleLevel;

// The founder of the slot, from the RTTI string.
class ftPurin;
typedef soArticleMediatorAssignmentInfo<ftPurin, soArticleMediatorAssignmentNull> ftPurinArticleAssignment;
typedef soTypeList<ftPurinArticleAssignment, soTypeListNullType> ftPurinArticleAssignmentList;

template <class PoolList, class AssignmentList, class KindInfo, class Extra>
class soArticleMediatorImpl;

// BYTES: the form for this article list stays a template, so that its members come out in the template sweep.
template <class AssignmentList, class KindInfo, class Extra>
class soArticleMediatorImpl<ftPurinArticleList, AssignmentList, KindInfo, Extra> : public soArticleMediator {
public:
    // Public: the slot functions (wnArticleSlot*, wn/wn_article_pool.h) read the pool chain, and MWCC does not take
    // WN_ARTICLE_SLOT_FRIENDS in a class template.
    ftPurinSimplePool m_pools;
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
typedef soArticleMediatorImpl<ftPurinArticleList, ftPurinArticleAssignmentList, ftPurinArticleKindInfo, soTypeListNullType>
    ftPurinArticleMediator;

// The lists of the module live in sora_melee (only declared here).
FT_DOL_ARRAY_VECTOR(soArticle*, 2);

typedef wnArticleManageModuleBuilder<ftPurinArticleMediator, 2> ftPurinArticleManageModuleBuilder;
static_assert(sizeof(ftPurinArticleManageModuleBuilder) == 0x1760, "Puff article builder");
