#pragma once

// The Pokemon Trainer's articles (article 0 the Poke Ball, article 1 the Final Smash) and the mediator that hands them out. The pools are chained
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
#include <wn/zelda/wn_zelda_lighting_bow.h> // the builder members of the sora_melee article units
#include <wn/poke/wn_poke_trainer_m_ball.h>
#include <wn/poke/wn_poke_trainer_final.h>

// The pools and the mediator under the original's names (RTTI): one soInstancePool level per article id over the kind info of the
// owner (category 0, the fighter kind).
typedef soKindInfoGeneric<0, Fighter_PokeTrainer> ftPokeTrainerArticleKindInfo;
typedef soInstancePoolInfo<wnPokeTrainerMBall, 1, wnInstanceHolder, soIntToType<0> > ftPokeTrainerMBallInfo;
typedef soInstancePoolInfo<wnPokeTrainerFinal, 1, wnInstanceHolder, soIntToType<1> > ftPokeTrainerFinalInfo;
typedef soTypeList<ftPokeTrainerFinalInfo, soTypeListNullType> ftPokeTrainerArticleList1;
typedef soTypeList<ftPokeTrainerMBallInfo, ftPokeTrainerArticleList1> ftPokeTrainerArticleList;

// The hierarchy below each level and the level itself.
typedef soLineHierarchy<ftPokeTrainerArticleList1, soInstancePool, soInstancePoolRoot, ftPokeTrainerArticleKindInfo, 1> ftPokeTrainerFinalPool;
typedef soLineHierarchy<ftPokeTrainerArticleList, soInstancePool, soInstancePoolRoot, ftPokeTrainerArticleKindInfo, 0> ftPokeTrainerMBallPool;
typedef soInstancePool<ftPokeTrainerMBallInfo, ftPokeTrainerFinalPool, ftPokeTrainerArticleKindInfo, 0> ftPokeTrainerMBallLevel;
typedef soInstancePool<ftPokeTrainerFinalInfo, soInstancePoolRoot, ftPokeTrainerArticleKindInfo, 1> ftPokeTrainerFinalLevel;

// The founders of the slots, from the RTTI string.
class ftPokeTrainer;
typedef soArticleMediatorAssignmentInfo<ftPokeTrainer, ftPokeTrainer> ftPokeTrainerMBallAssignment;
typedef soArticleMediatorAssignmentInfo<ftPokeTrainer, soArticleMediatorAssignmentNull> ftPokeTrainerFinalAssignment;
typedef soTypeList<ftPokeTrainerMBallAssignment, soTypeList<ftPokeTrainerFinalAssignment, soTypeListNullType> > ftPokeTrainerArticleAssignmentList;

template <class PoolList, class AssignmentList, class KindInfo, class Extra>
class soArticleMediatorImpl;

// BYTES: the form for this article list stays a template, so that its members come out in the template sweep.
template <class AssignmentList, class KindInfo, class Extra>
class soArticleMediatorImpl<ftPokeTrainerArticleList, AssignmentList, KindInfo, Extra> : public soArticleMediator {
public:
    // Public: the slot functions (wnArticleSlot*, wn/wn_article_pool.h) read the pool chain, and MWCC does not take
    // WN_ARTICLE_SLOT_FRIENDS in a class template.
    ftPokeTrainerMBallPool m_pools;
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
typedef soArticleMediatorImpl<ftPokeTrainerArticleList, ftPokeTrainerArticleAssignmentList, ftPokeTrainerArticleKindInfo, soTypeListNullType>
    ftPokeTrainerArticleMediator;


typedef wnArticleManageModuleBuilder<ftPokeTrainerArticleMediator, 2> ftPokeTrainerArticleManageModuleBuilder;
static_assert(sizeof(ftPokeTrainerArticleManageModuleBuilder) == 0x3A68, "PokeTrainer article manage builder layout is wrong!");
