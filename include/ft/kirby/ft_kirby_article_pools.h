#pragma once

// Kirby's owned articles and the mediator that hands them out. Innermost pool is a wnSimple (id 10); outermost is the
// hammer (id 0). The chain is a forward soLineHierarchy (Wario's pattern) because that is the instance-pool spelling
// in this REL. The article types themselves are the real builders: WN_WEAPON_BUILDER, WN_ARTICLE_NATIVE_BUILDERS and
// WN_SHARED_ARRAYS_1 are set first, as in ft_gamewatch.
// HYPOTHESIS: template parameter lists of the hierarchy specializations are not spelled by RTTI symbols. The pool
// element types and the indices 10..0 are the ones in the module map.

#include <wn/wn_article_pool.h>
#include <ft/builder/ft_builder_transition.h>

#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
// Hammer's two-entry status vector is the argument constructor, not the shared default one.
#define WN_STATUS_PROC_VECTOR2_DEFAULT_CTOR
#include <wn/wn_module_accesser_builder.h>
// The simple article uses five model observers; its teardown calls sora_melee's event unit teardown out of line (the same
// declaration as ft_donkey_article_pools.h and ft_ganon_article_pools.h).
template <> class soEventUnitWithWorkArea<soModelEventObserver, 5> : public soEventUnitImpl<soModelEventObserver> {
    soInstanceManagerFullPropertyVector<soModelEventObserver*, 5> m_observerList;
public:
    soEventUnitWithWorkArea(s16 managerId, s16 eventId) : soEventUnitImpl<soModelEventObserver>(managerId, eventId) { }
    virtual ~soEventUnitWithWorkArea();
    virtual u32 getObserverNum() const { return m_observerList.size(); }
};
#include <wn/kirby/wn_kirby_hammer.h>
#include <wn/kirby/wn_kirby_final_cutter.h>
#include <wn/kirby/wn_kirby_starmissile.h>
#include <wn/kirby/wn_kirby_stone.h>
#include <wn/kirby/wn_kirby_nabe.h>
#include <wn/kirby/wn_kirby_cook_hat.h>
#define WN_SIMPLE_AFTER_ARTICLE_BUILDERS
// The simple article's color blend and visibility builders are the same types as the Kirby articles.
#define WN_SIMPLE_COLOR_BLEND_BUILD_CONFIG soColorBlendModuleBuildConfig<-1, 0, soColorBlendModuleImpl>
#define WN_SIMPLE_VISIBILITY_BUILDER soVisibilityModuleBuilder<soVisibilityModuleBuildConfig<soVisibilityModuleSimple, 1> >
#include <wn/wn_simple.h>
#pragma dont_inline off // it/it_gen_archive.h (reached through weapon.h) leaves dont_inline on for everything parsed after it

// The fighter's own builders keep their out-of-line teardown (ft/builder/ft_builder_noinline.h).
#undef WN_ARTICLE_NATIVE_BUILDERS
#undef WN_WEAPON_BUILDER
#undef WN_SHARED_ARRAYS_1

class ftKirby;

typedef soKindInfoGeneric<0, 5> ftKirbyArticleKindInfo;
typedef soInstancePoolInfo<wnSimple, 1, wnInstanceHolder, soIntToType<10> > ftKirbySimple10Info;
typedef soInstancePoolInfo<wnSimple, 1, wnInstanceHolder, soIntToType<9> > ftKirbySimple9Info;
typedef soInstancePoolInfo<wnSimple, 1, wnInstanceHolder, soIntToType<8> > ftKirbySimple8Info;
typedef soInstancePoolInfo<wnSimple, 1, wnInstanceHolder, soIntToType<7> > ftKirbySimple7Info;
typedef soInstancePoolInfo<wnSimple, 1, wnInstanceHolder, soIntToType<6> > ftKirbySimple6Info;
typedef soInstancePoolInfo<wnKirbyCookHat, 1, wnInstanceHolder, soIntToType<5> > ftKirbyCookHatInfo;
typedef soInstancePoolInfo<wnKirbyNabe, 1, wnInstanceHolder, soIntToType<4> > ftKirbyNabeInfo;
typedef soInstancePoolInfo<wnKirbyStone, 1, wnInstanceHolder, soIntToType<3> > ftKirbyStoneInfo;
typedef soInstancePoolInfo<wnKirbyStarmissile, 1, wnInstanceHolder, soIntToType<2> > ftKirbyStarmissileInfo;
typedef soInstancePoolInfo<wnKirbyFinalCutter, 1, wnInstanceHolder, soIntToType<1> > ftKirbyFinalCutterInfo;
typedef soInstancePoolInfo<wnKirbyHammer, 1, wnInstanceHolder, soIntToType<0> > ftKirbyHammerInfo;

// Innermost list entry is the highest id. The full list's first entry is the hammer.
typedef soTypeList<ftKirbySimple10Info, soTypeListNullType> ftKirbyArticleList10;
typedef soTypeList<ftKirbySimple9Info, ftKirbyArticleList10> ftKirbyArticleList9;
typedef soTypeList<ftKirbySimple8Info, ftKirbyArticleList9> ftKirbyArticleList8;
typedef soTypeList<ftKirbySimple7Info, ftKirbyArticleList8> ftKirbyArticleList7;
typedef soTypeList<ftKirbySimple6Info, ftKirbyArticleList7> ftKirbyArticleList6;
typedef soTypeList<ftKirbyCookHatInfo, ftKirbyArticleList6> ftKirbyArticleList5;
typedef soTypeList<ftKirbyNabeInfo, ftKirbyArticleList5> ftKirbyArticleList4;
typedef soTypeList<ftKirbyStoneInfo, ftKirbyArticleList4> ftKirbyArticleList3;
typedef soTypeList<ftKirbyStarmissileInfo, ftKirbyArticleList3> ftKirbyArticleList2;
typedef soTypeList<ftKirbyFinalCutterInfo, ftKirbyArticleList2> ftKirbyArticleList1;
typedef soTypeList<ftKirbyHammerInfo, ftKirbyArticleList1> ftKirbyArticleList;

#ifdef FT_KIRBY_LINK_FORM
// The pools under the original's names (RTTI): one soInstancePool level per article id over the kind info of Kirby
// (category 0, his fighter kind), chained by soLineHierarchy, the hammer outermost.
typedef soInstancePoolRoot ftKirbyArticlePool10Parent;
typedef soLineHierarchy<ftKirbyArticleList10, soInstancePool, soInstancePoolRoot, ftKirbyArticleKindInfo, 10> ftKirbyArticlePool9Parent;
typedef soLineHierarchy<ftKirbyArticleList9, soInstancePool, soInstancePoolRoot, ftKirbyArticleKindInfo, 9> ftKirbyArticlePool8Parent;
typedef soLineHierarchy<ftKirbyArticleList8, soInstancePool, soInstancePoolRoot, ftKirbyArticleKindInfo, 8> ftKirbyArticlePool7Parent;
typedef soLineHierarchy<ftKirbyArticleList7, soInstancePool, soInstancePoolRoot, ftKirbyArticleKindInfo, 7> ftKirbyArticlePool6Parent;
typedef soLineHierarchy<ftKirbyArticleList6, soInstancePool, soInstancePoolRoot, ftKirbyArticleKindInfo, 6> ftKirbyArticlePool5Parent;
typedef soLineHierarchy<ftKirbyArticleList5, soInstancePool, soInstancePoolRoot, ftKirbyArticleKindInfo, 5> ftKirbyArticlePool4Parent;
typedef soLineHierarchy<ftKirbyArticleList4, soInstancePool, soInstancePoolRoot, ftKirbyArticleKindInfo, 4> ftKirbyArticlePool3Parent;
typedef soLineHierarchy<ftKirbyArticleList3, soInstancePool, soInstancePoolRoot, ftKirbyArticleKindInfo, 3> ftKirbyArticlePool2Parent;
typedef soLineHierarchy<ftKirbyArticleList2, soInstancePool, soInstancePoolRoot, ftKirbyArticleKindInfo, 2> ftKirbyArticlePool1Parent;
typedef soLineHierarchy<ftKirbyArticleList1, soInstancePool, soInstancePoolRoot, ftKirbyArticleKindInfo, 1> ftKirbyArticlePool0Parent;
typedef soLineHierarchy<ftKirbyArticleList, soInstancePool, soInstancePoolRoot, ftKirbyArticleKindInfo, 0> ftKirbyArticlePools;

#else
// Adapter unit tag so the 3-parameter soLineHierarchy specializes Kirby's forward article pool chain while keeping
// soInstancePool<Info, Parent, KindInfo, Index> as the base type.
template <class Info, class Parent>
struct ftKirbyArticlePoolUnit;

#define FT_KIRBY_POOL_LEVEL(LIST, INFO, PARENT, INDEX)                                                         \
    template <>                                                                                                \
    class soLineHierarchy<LIST, ftKirbyArticlePoolUnit, soInstancePoolRoot>                                   \
        : public soInstancePool<INFO, PARENT, ftKirbyArticleKindInfo, INDEX> {                                \
        typedef soInstancePool<INFO, PARENT, ftKirbyArticleKindInfo, INDEX> Base;                             \
    public:                                                                                                    \
        soLineHierarchy(soModuleAccesser* acc) : Base(acc) { }                                                 \
        ~soLineHierarchy() { }                                                                                 \
    };

typedef soInstancePoolRoot ftKirbyArticlePool10Parent;
FT_KIRBY_POOL_LEVEL(ftKirbyArticleList10, ftKirbySimple10Info, ftKirbyArticlePool10Parent, 10)
typedef soLineHierarchy<ftKirbyArticleList10, ftKirbyArticlePoolUnit, soInstancePoolRoot> ftKirbyArticlePool9Parent;
FT_KIRBY_POOL_LEVEL(ftKirbyArticleList9, ftKirbySimple9Info, ftKirbyArticlePool9Parent, 9)
typedef soLineHierarchy<ftKirbyArticleList9, ftKirbyArticlePoolUnit, soInstancePoolRoot> ftKirbyArticlePool8Parent;
FT_KIRBY_POOL_LEVEL(ftKirbyArticleList8, ftKirbySimple8Info, ftKirbyArticlePool8Parent, 8)
typedef soLineHierarchy<ftKirbyArticleList8, ftKirbyArticlePoolUnit, soInstancePoolRoot> ftKirbyArticlePool7Parent;
FT_KIRBY_POOL_LEVEL(ftKirbyArticleList7, ftKirbySimple7Info, ftKirbyArticlePool7Parent, 7)
typedef soLineHierarchy<ftKirbyArticleList7, ftKirbyArticlePoolUnit, soInstancePoolRoot> ftKirbyArticlePool6Parent;
FT_KIRBY_POOL_LEVEL(ftKirbyArticleList6, ftKirbySimple6Info, ftKirbyArticlePool6Parent, 6)
typedef soLineHierarchy<ftKirbyArticleList6, ftKirbyArticlePoolUnit, soInstancePoolRoot> ftKirbyArticlePool5Parent;
FT_KIRBY_POOL_LEVEL(ftKirbyArticleList5, ftKirbyCookHatInfo, ftKirbyArticlePool5Parent, 5)
typedef soLineHierarchy<ftKirbyArticleList5, ftKirbyArticlePoolUnit, soInstancePoolRoot> ftKirbyArticlePool4Parent;
FT_KIRBY_POOL_LEVEL(ftKirbyArticleList4, ftKirbyNabeInfo, ftKirbyArticlePool4Parent, 4)
typedef soLineHierarchy<ftKirbyArticleList4, ftKirbyArticlePoolUnit, soInstancePoolRoot> ftKirbyArticlePool3Parent;
FT_KIRBY_POOL_LEVEL(ftKirbyArticleList3, ftKirbyStoneInfo, ftKirbyArticlePool3Parent, 3)
typedef soLineHierarchy<ftKirbyArticleList3, ftKirbyArticlePoolUnit, soInstancePoolRoot> ftKirbyArticlePool2Parent;
FT_KIRBY_POOL_LEVEL(ftKirbyArticleList2, ftKirbyStarmissileInfo, ftKirbyArticlePool2Parent, 2)
typedef soLineHierarchy<ftKirbyArticleList2, ftKirbyArticlePoolUnit, soInstancePoolRoot> ftKirbyArticlePool1Parent;
FT_KIRBY_POOL_LEVEL(ftKirbyArticleList1, ftKirbyFinalCutterInfo, ftKirbyArticlePool1Parent, 1)
typedef soLineHierarchy<ftKirbyArticleList1, ftKirbyArticlePoolUnit, soInstancePoolRoot> ftKirbyArticlePool0Parent;
FT_KIRBY_POOL_LEVEL(ftKirbyArticleList, ftKirbyHammerInfo, ftKirbyArticlePool0Parent, 0)

#undef FT_KIRBY_POOL_LEVEL

typedef soLineHierarchy<ftKirbyArticleList, ftKirbyArticlePoolUnit, soInstancePoolRoot> ftKirbyArticlePools;

#endif

// One wnSimple level is the root vptr, the sub-pool vptr, the empty tail and the holder vptr, then the article.
typedef soInstancePool<ftKirbySimple10Info, soInstancePoolRoot, ftKirbyArticleKindInfo, 10> ftKirbySimple10Pool;
static_assert(sizeof(ftKirbySimple10Pool) == 0x16D8, "Kirby wnSimple pool level is the wrong size");
static_assert(sizeof(wnKirbyCookHat) == 0x1BE0, "Kirby cook hat article is the wrong size");
static_assert(sizeof(wnKirbyNabe) == 0x2078, "Kirby nabe article is the wrong size");
static_assert(sizeof(wnKirbyStone) == 0x20FC, "Kirby stone article is the wrong size");
static_assert(sizeof(wnKirbyStarmissile) == 0x1FD8, "Kirby starmissile article is the wrong size");
static_assert(sizeof(wnKirbyFinalCutter) == 0x1FDC, "Kirby final cutter article is the wrong size");
static_assert(sizeof(wnKirbyHammer) == 0x18A8, "Kirby hammer article is the wrong size");

#ifdef FT_KIRBY_LINK_FORM
// Every pooled article is founded by Kirby. The twelfth slot is an item (kind 0x59, the copy ability's article), which
// Kirby shoots.
typedef soArticleMediatorAssignmentInfo<ftKirby, soArticleMediatorAssignmentNull> ftKirbyArticleAssignment;
typedef soArticleMediatorAssignmentInfo<soArticleMediatorAssignmentNull, ftKirby> ftKirbyItemAssignment;
typedef soTypeList<ftKirbyArticleAssignment, soTypeList<ftKirbyArticleAssignment, soTypeList<ftKirbyArticleAssignment, soTypeList<ftKirbyArticleAssignment, soTypeList<ftKirbyArticleAssignment, soTypeList<ftKirbyArticleAssignment, soTypeList<ftKirbyArticleAssignment, soTypeList<ftKirbyArticleAssignment, soTypeList<ftKirbyArticleAssignment, soTypeList<ftKirbyArticleAssignment, soTypeList<ftKirbyArticleAssignment, soTypeList<ftKirbyItemAssignment, soTypeListNullType> > > > > > > > > > > >
    ftKirbyArticleAssignmentList;
template <int ItemKind, int Variation> struct soArticleMediatorItemInfo { };
typedef soTypeList<soArticleMediatorItemInfo<0x59, 2>, soTypeListNullType> ftKirbyArticleItemList;

// HYPOTHESIS: the simple articles' pools count their active instances with a functor over the predicate type; its call
// operator stays out of line (defined in ft_kirby.cpp). Name as in include/em/em_article_mediator.h (not includable here).
// BYTES: the counter and the two slot functions below are defined here, in this order and ahead of the mediator, and are
// called through the mediator's member templates: that is what puts checkActivate, the counter's operator and the
// getInstanceAt copies (slot 10 down to 0) after isEmpty in the order of the original.
template <class Fn>
struct soEachCounter {
    Fn* m_fn;
    s32 m_trueNum;
    s32 m_falseNum;
    soEachCounter(Fn* fn) : m_fn(fn), m_trueNum(0), m_falseNum(0) { }
    template <class T>
    bool operator()(T* instance);
};

template <class Pool, class Mediator>
inline s32 ftKirbySlotActiveNumEachM(Mediator* mediator, const soIntToType<0>&, const soIntToType<0>&) {
    soEachCounter<bool(soArticle&)> counter(soArticle::checkActivate);
    for (s32 i = 0; i < Pool::Num; ++i) {
        soEachCounter<bool(soArticle&)>* c = &counter;
        if (!(*c)(static_cast<Pool&>(mediator->m_pools).getSub().getInstanceAt(i))) {
            break;
        }
    }
    return counter.m_trueNum;
}

template <class Pool, class Mediator>
inline s32 ftKirbySlotActiveNumM(Mediator* mediator, const soIntToType<0>&, const soIntToType<0>&) {
    wnArticleSlotCounter counter;
    counter.m_isActive = wnArticleIsActive;
    counter.m_activeNum = 0;
    counter.m_inactiveNum = 0;
    for (s32 i = 0; i < Pool::Num; ++i) {
        wnArticleSlotCounter* c = &counter;
        if (c->m_isActive(static_cast<soArticle&>(*static_cast<Pool&>(mediator->m_pools).getSub().getInstanceAt(i))) == true) {
            ++c->m_activeNum;
        } else {
            ++c->m_inactiveNum;
        }
    }
    return counter.m_activeNum;
}

template <class PoolList, class AssignmentList, class KindInfo, class Extra>
class soArticleMediatorImpl;

// BYTES: the form for Kirby's article list stays a template, so that its members come out in the template sweep.
template <class AssignmentList, class KindInfo, class Extra>
class soArticleMediatorImpl<ftKirbyArticleList, AssignmentList, KindInfo, Extra> : public soArticleMediator {
public:
    ftKirbyArticlePools m_pools;
private:
    u8 m_autoRecycle;
public:
    soArticleMediatorImpl(soModuleAccesser* acc) : soArticleMediator(acc), m_pools(acc), m_autoRecycle(false) { }
    virtual ~soArticleMediatorImpl() { }
    // The slot lookups go through member templates (as in ft_snake_article_pools.h).
    template <class Pool>
    bool isGeneratableSlot(const soIntToType<0>& slot, const soIntToType<0>& level) {
        return wnArticleSlotIsGeneratable<Pool>(this, slot, level);
    }
    template <class Pool>
    s32 getActiveNumSlot(const soIntToType<0>& slot, const soIntToType<0>& level) {
        return ftKirbySlotActiveNumM<Pool>(this, slot, level);
    }
    template <class Pool>
    s32 getActiveNumEachSlot(const soIntToType<0>& slot, const soIntToType<0>& level) {
        return ftKirbySlotActiveNumEachM<Pool>(this, slot, level);
    }
    // Declared in the order of their code (the vtable order comes from the bases).
    virtual soArticle* generate(s32 articleId, soModuleAccesser* acc);
    virtual bool isGeneratable(soModuleAccesser* acc, s32 articleId);
    virtual s32 getActiveNum(soModuleAccesser* acc, s32 articleId);
    virtual s32 getGenerateMaxNum(s32 articleId);
    virtual bool shoot(soModuleAccesser* acc, soArticle* article);
    virtual void deactivate();
    virtual s32 getMediateNum();
    virtual void setAutoRecycle(bool enabled);
};
typedef soArticleMediatorImpl<ftKirbyArticleList, ftKirbyArticleAssignmentList, ftKirbyArticleKindInfo, ftKirbyArticleItemList>
    ftKirbyArticleMediator;

// The lists of the module live in sora_melee (only declared here).
FT_DOL_ARRAY_VECTOR(soArticle*, 12);

typedef wnArticleManageModuleBuilder<ftKirbyArticleMediator, 12> ftKirbyArticleManageModuleBuilder;
static_assert(sizeof(ftKirbyArticleManageModuleBuilder) == 0x12970, "Kirby article manage builder layout is wrong");
#else
// HYPOTHESIS: soArticleMediatorImpl<PoolList, Founder>
template <class PoolList, class Founder>
class soArticleMediatorImpl : public soArticleMediator {
    ftKirbyArticlePools m_pools;
    u8 m_autoRecycle;
public:
    soArticleMediatorImpl(soModuleAccesser* acc) : soArticleMediator(acc), m_pools(acc), m_autoRecycle(false) { }
    virtual ~soArticleMediatorImpl();
    virtual soArticle* generate(s32 articleId, soModuleAccesser* acc);
    virtual bool shoot(soModuleAccesser* acc, soArticle* article);
    virtual s32 getMediateNum();
    virtual void setAutoRecycle(bool enabled);
    virtual void deactivate();
    virtual s32 getGenerateMaxNum(s32 articleId);
    virtual s32 getActiveNum(soModuleAccesser* acc, s32 articleId);
    virtual bool isGeneratable(soModuleAccesser* acc, s32 articleId);
    ftKirbyArticlePools& getPools() { return m_pools; }
};
typedef soArticleMediatorImpl<ftKirbyArticleList, ftKirby> ftKirbyArticleMediator;

// HYPOTHESIS: selected mediator wrapper. No vptr of its own: the mediator's two bases start at the front of it.
template <class Mediator>
class soSelectInstanceHolder<Mediator, soArticleMediatorNull> {
    Mediator m_mediator;
public:
    soSelectInstanceHolder(soModuleAccesser* acc) : m_mediator(acc) { }
    ~soSelectInstanceHolder();
    soArticleMediator* getMediator() { return &m_mediator; }
};

// The article pointer array's constructor and destructor live in sora_melee (the builder calls them).
FT_DOL_ARRAY_VECTOR(soArticle*, 12);

// The fighter REL names this builder ftOpaqueGenerateArticleManageModuleBuilder<0x12970, Fighter_Kirby>.
// Other units see the byte-array primary; this unit's specialization has the real members.
template <>
class ftOpaqueGenerateArticleManageModuleBuilder<0x12970, Fighter_Kirby> {
    soArrayVector<soArticle*, 12> m_articles;
    soArrayVector<soArticleEventObserver, 12> m_observers;
    soSelectInstanceHolder<ftKirbyArticleMediator, soArticleMediatorNull> m_mediator;
    soGenerateArticleManageModuleImpl m_module;
public:
    // never_inline keeps this out of the fighter constructor without turning inlining off inside it.
    ftOpaqueGenerateArticleManageModuleBuilder(soModuleAccesser* acc) __attribute__((never_inline));
    ~ftOpaqueGenerateArticleManageModuleBuilder();
    void* getModule() { return &m_module; }
    soArticleMediator* getMediator() { return m_mediator.getMediator(); }
};

// HYPOTHESIS: soGenerateArticleManageModuleBuilder<Mediator, N>. The article list has room for 12.
template <class Mediator, int N>
class soGenerateArticleManageModuleBuilder {
    soArrayVector<soArticle*, N> m_articles;
    soArrayVector<soArticleEventObserver, N> m_observers;
    soSelectInstanceHolder<Mediator, soArticleMediatorNull> m_mediator;
    soGenerateArticleManageModuleImpl m_module;
public:
    soGenerateArticleManageModuleBuilder(soModuleAccesser* acc);
    ~soGenerateArticleManageModuleBuilder();
    void* getModule() { return &m_module; }
    soArticleMediator* getMediator() { return m_mediator.getMediator(); }
};

typedef soGenerateArticleManageModuleBuilder<ftKirbyArticleMediator, 12> ftKirbyArticleManageModuleBuilder;
static_assert(sizeof(soArrayVector<soArticle*, 12>) == 0x3C, "Kirby article pointer array is the wrong size");
static_assert(sizeof(soArrayVector<soArticleEventObserver, 12>) == 0xCC, "Kirby article observer array is the wrong size");
static_assert(sizeof(ftKirbyArticleManageModuleBuilder) == 0x12970, "Kirby article manage builder layout is wrong");

#endif

#ifdef FT_KIRBY_ARTICLE_POOLS
class BaseItem;
class soArticleMediatorHelper {
public:
    static BaseItem* createItem(int itemKind, int articleId, int ownerTaskId);
    static soArticle* castArticle(BaseItem* item);
};
#endif
