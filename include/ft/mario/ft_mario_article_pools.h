#pragma once

// The articles Mario owns and the mediator that hands them out: the cape (one), the fireballs (five), the Pump (F.L.U.D.D., one)
// and the Final Smash flame (one). The pools are chained base first (see include/wn/wn_article_pool.h).
// HYPOTHESIS: the class names that are not in the type strings of the module.

#include <wn/wn_article_pool.h>
#include <ft/builder/ft_builder_transition.h>
#include <ft/builder/ft_builder_motion.h>

#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
#include <wn/wn_module_accesser_builder.h>
FT_DOL_ARRAY_VECTOR(soModelNodeSetUp, 1);
// BYTES, link order: the type information of the articles comes out last class first.
#define WN_MARIO_FIREBALL_CTOR_OUTLINE
#include <wn/mario/wn_mario_fireball.h>
#include <wn/mario/wn_mario_mantle.h>
#include <wn/mario/wn_mario_pump.h>
#include <wn/mario/wn_mario_huge_flame.h>
#pragma dont_inline off // it/it_gen_archive.h (reached through weapon.h) leaves dont_inline on for everything parsed after it

// The fighter's own builders keep their out-of-line teardown (ft/builder/ft_builder_noinline.h).
#undef WN_ARTICLE_NATIVE_BUILDERS
#undef WN_WEAPON_BUILDER
#undef WN_SHARED_ARRAYS_1

// The pools and the mediator under the original's names (RTTI): one soInstancePool level per article id over the kind info of the
// owner (category 0, the fighter kind).
typedef soKindInfoGeneric<0, Fighter_Mario> ftMarioArticleKindInfo;
typedef soInstancePoolInfo<wnMarioMantle, 1, wnInstanceHolder, soIntToType<0> > ftMarioMantleInfo;
typedef soInstancePoolInfo<wnMarioFireball, 5, wnInstanceHolder, soIntToType<1> > ftMarioFireballInfo;
typedef soInstancePoolInfo<wnMarioPump, 1, wnInstanceHolder, soIntToType<2> > ftMarioPumpInfo;
typedef soInstancePoolInfo<wnMarioHugeFlame, 1, wnInstanceHolder, soIntToType<3> > ftMarioHugeFlameInfo;
typedef soTypeList<ftMarioHugeFlameInfo, soTypeListNullType> ftMarioArticleList3;
typedef soTypeList<ftMarioPumpInfo, ftMarioArticleList3> ftMarioArticleList2;
typedef soTypeList<ftMarioFireballInfo, ftMarioArticleList2> ftMarioArticleList1;
typedef soTypeList<ftMarioMantleInfo, ftMarioArticleList1> ftMarioArticleList;

#include <ft/builder/ft_builder_article.h>
#include <ft/ft_common_data_accesser.h>

// The owner of the articles: category 0, the fighter kind.
struct ftMarioArticleKind : wnArticleKindInfo {
    ftKind getSubKind() const { return static_cast<ftKind>(subKind); }
    ftMarioArticleKind() {
        kind = 0;
        subKind = Fighter_Mario;
    }
};

// The holder of a fireball, the only one that is not expanded in the pool (there are five fireballs).
// BYTES, link order: a constructor in the class template comes out after the destructors of the sub pools.
template <class KindInfo, class Id>
class wnInstanceHolder<wnMarioFireball, KindInfo, Id> {
public:
    virtual ~wnInstanceHolder() { }
private:
    wnMarioFireball m_instance;
public:
    wnInstanceHolder(soModuleAccesser* acc) :
        m_instance(Id::value, ftArticleBuildInfo(ftMarioArticleKind(), &acc->getHeapModule()),
                   static_cast<const wnMarioFireballData*>(g_ftCommonDataAccesser.getWeaponData7(
                       ftMarioArticleKind().getSubKind(), &ftArticleDataFlags().get().resourceGroup))) { }
    wnMarioFireball* getEnergy() { return &m_instance; }
};

// The hierarchy below each level and the level itself.
typedef soLineHierarchy<ftMarioArticleList3, soInstancePool, soInstancePoolRoot, ftMarioArticleKindInfo, 3> ftMarioHugeFlamePool;
typedef soLineHierarchy<ftMarioArticleList2, soInstancePool, soInstancePoolRoot, ftMarioArticleKindInfo, 2> ftMarioPumpPool;
typedef soLineHierarchy<ftMarioArticleList1, soInstancePool, soInstancePoolRoot, ftMarioArticleKindInfo, 1> ftMarioFireballPool;
typedef soLineHierarchy<ftMarioArticleList, soInstancePool, soInstancePoolRoot, ftMarioArticleKindInfo, 0> ftMarioMantlePool;
typedef soInstancePool<ftMarioMantleInfo, ftMarioFireballPool, ftMarioArticleKindInfo, 0> ftMarioMantleLevel;
typedef soInstancePool<ftMarioFireballInfo, ftMarioPumpPool, ftMarioArticleKindInfo, 1> ftMarioFireballLevel;
typedef soInstancePool<ftMarioPumpInfo, ftMarioHugeFlamePool, ftMarioArticleKindInfo, 2> ftMarioPumpLevel;
typedef soInstancePool<ftMarioHugeFlameInfo, soInstancePoolRoot, ftMarioArticleKindInfo, 3> ftMarioHugeFlameLevel;

// The founders of the slots, from the RTTI string.
class ftMario;
typedef soArticleMediatorAssignmentInfo<ftMario, soArticleMediatorAssignmentNull> ftMarioArticleAssignment;
typedef soArticleMediatorAssignmentInfo<ftMario, ftMario> ftMarioArticleAssignment1;
typedef soTypeList<ftMarioArticleAssignment, soTypeList<ftMarioArticleAssignment, soTypeList<ftMarioArticleAssignment,
    soTypeList<ftMarioArticleAssignment1, soTypeListNullType> > > > ftMarioArticleAssignmentList;

// Counts the active articles of a slot with the counter functor (map: soEachCounter<...>::operator()(wnSimple&)).
template <class Fn>
struct ftMarioEachCounter {
    Fn* m_fn;
    s32 m_trueNum;
    s32 m_falseNum;
    ftMarioEachCounter(Fn* fn) : m_fn(fn), m_trueNum(0), m_falseNum(0) { }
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
inline s32 ftMarioSlotActiveNum(Mediator* mediator, const soIntToType<S>&, const soIntToType<L>&) {
    ftMarioEachCounter<bool(soArticle*)> counter(wnArticleIsActive);
    for (s32 i = 0; i < N; ++i) {
        ftMarioEachCounter<bool(soArticle*)>* c = &counter;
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
class soArticleMediatorImpl<ftMarioArticleList, AssignmentList, KindInfo, Extra> : public soArticleMediator {
public:
    // Public: the slot functions (wnArticleSlot*, wn/wn_article_pool.h) read the pool chain, and MWCC does not take
    // WN_ARTICLE_SLOT_FRIENDS in a class template.
    ftMarioMantlePool m_pools;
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
        return ftMarioSlotActiveNum<Pool::Num, Pool>(this, slot, level);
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
typedef soArticleMediatorImpl<ftMarioArticleList, ftMarioArticleAssignmentList, ftMarioArticleKindInfo, soTypeListNullType>
    ftMarioArticleMediator;

// The lists of the module live in sora_melee (only declared here).
FT_DOL_ARRAY_VECTOR(soArticle*, 5);

typedef wnArticleManageModuleBuilder<ftMarioArticleMediator, 5> ftMarioArticleManageModuleBuilder;
static_assert(sizeof(ftMarioArticleManageModuleBuilder) == 0x25AA8, "Mario article manage builder layout is wrong");
