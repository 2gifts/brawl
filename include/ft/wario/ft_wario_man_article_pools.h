#pragma once

// Wario-Man's owned article (article 0, the Wario Bike) and its mediator: the same shape as Wario's pools
// (ft_wario_article_pools.h) with the garlic left out, a one-entry type list and soKindInfoGeneric<0, 49>.

#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
#include <wn/wn_module_accesser_builder.h>
#include <wn/wn_article_pool.h>
#include <wn/wario/wn_wario_bike.h>
#pragma dont_inline off // it/it_gen_archive.h (reached through weapon.h) leaves dont_inline on for everything parsed after it

class ftWarioMan;

typedef soKindInfoGeneric<0, 49> ftWarioManArticleKindInfo;
typedef soInstancePoolInfo<wnWarioBike, 1, wnInstanceHolder, soIntToType<0> > ftWarioManBikeInfo;
typedef soTypeList<ftWarioManBikeInfo, soTypeListNullType> ftWarioManArticleList;

typedef soInstancePool<ftWarioManBikeInfo, soInstancePoolRoot, ftWarioManArticleKindInfo, 0> ftWarioManBikePool;

// The original's names (RTTI strings): soLineHierarchy<type list, soInstancePool, soInstancePoolRoot, kind info, 0>
// (the unit defines SO_ARRAY_LINE_HIERARCHY_RENAMED, the array chains take another name) and
// soArticleMediatorImpl<pools, assignments, kind info, soTypeListNullType>.
#ifndef WN_ARTICLE_POOL_INSTANCE_NAMES
template <class TL, template <class, class, class, int> class Unit, class Root, class KindInfo, int Index>
class soLineHierarchy;
struct soArticleMediatorAssignmentNull { };
template <class Founder, class ShootAssignment>
struct soArticleMediatorAssignmentInfo {
    typedef Founder FounderType;
};
#endif

template <>
class soLineHierarchy<ftWarioManArticleList, soInstancePool, soInstancePoolRoot, ftWarioManArticleKindInfo, 0>
    : public ftWarioManBikePool {
public:
    soLineHierarchy(soModuleAccesser* acc) : ftWarioManBikePool(acc) { }
    ~soLineHierarchy() { }
};

typedef soLineHierarchy<ftWarioManArticleList, soInstancePool, soInstancePoolRoot, ftWarioManArticleKindInfo, 0>
    ftWarioManArticlePools;
typedef soTypeList<soArticleMediatorAssignmentInfo<ftWarioMan, soArticleMediatorAssignmentNull>, soTypeListNullType>
    ftWarioManArticleAssignmentList;

template <class PoolList, class AssignmentList, class KindInfo, class Extra>
class soArticleMediatorImpl : public soArticleMediator {
    ftWarioManArticlePools m_pools;
    u8 m_autoRecycle;
public:
    soArticleMediatorImpl(soModuleAccesser* acc) : soArticleMediator(acc), m_pools(acc), m_autoRecycle(false) { }
    virtual ~soArticleMediatorImpl() { }
    // Declared in the order of their code (the vtable order comes from the bases).
    virtual soArticle* generate(s32 articleId, soModuleAccesser* acc);
    virtual bool isGeneratable(soModuleAccesser* acc, s32 articleId);
    virtual s32 getActiveNum(soModuleAccesser* acc, s32 articleId);
    virtual s32 getGenerateMaxNum(s32 articleId);
    virtual bool shoot(soModuleAccesser* acc, soArticle* article);
    virtual void deactivate();
    virtual s32 getMediateNum();
    virtual void setAutoRecycle(bool enabled);
    ftWarioManArticlePools& getPools() { return m_pools; }
};
typedef soArticleMediatorImpl<ftWarioManArticleList, ftWarioManArticleAssignmentList, ftWarioManArticleKindInfo,
                              soTypeListNullType> ftWarioManArticleMediator;

// HYPOTHESIS: selected mediator wrapper, destroyed through soSelectInstanceHolder's destructor.
template <class Mediator>
class soSelectInstanceHolder<Mediator, soArticleMediatorNull> {
    Mediator m_mediator;
public:
    soSelectInstanceHolder(soModuleAccesser* acc) : m_mediator(acc) { }
    soArticleMediator* getMediator() { return &m_mediator; }
};

// HYPOTHESIS: soGenerateArticleManageModuleBuilder<Config>
template <class Mediator, int N>
class soGenerateArticleManageModuleBuilder {
    soArrayVector<soArticle*, N> m_articles;
    soArrayVector<soArticleEventObserver, N> m_observers;
    soSelectInstanceHolder<Mediator, soArticleMediatorNull> m_mediator;
    soGenerateArticleManageModuleImpl m_module;
public:
    soGenerateArticleManageModuleBuilder(soModuleAccesser* acc) :
        m_articles(0), m_observers(N, 0), m_mediator(acc), m_module(acc, &m_articles, m_mediator.getMediator(), &m_observers) { }
    void* getModule() { return &m_module; }
    soArticleMediator* getMediator() { return m_mediator.getMediator(); }
};

FT_DOL_ARRAY_VECTOR(soArticle*, 5);

typedef soGenerateArticleManageModuleBuilder<ftWarioManArticleMediator, 5> ftWarioManArticleManageModuleBuilder;
static_assert(sizeof(ftWarioManArticleManageModuleBuilder) == 0x2B1C, "Wario-Man article manage builder layout is wrong!");
