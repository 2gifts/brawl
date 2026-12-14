#pragma once

// Toon Link's hookshot (article kind 4, the Clawshot special). Only the members the fighter calls are declared so far; the
// article itself (src/mo_fighter/ft_toonlink/wn_toon_link_hook_shot.cpp) is not reconstructed yet.

#include <wn/weapon.h>

#ifndef WN_TOON_LINK_HOOK_SHOT_FULL
class wnToonLinkHookShot : public Weapon {
public:
    // HYPOTHESIS: parameter names beyond the founder, resource and team; the position is the node the hook starts at and the
    // flag is set while Toon Link is in one of the hookshot statuses.
    void activate(int founderTaskId, int resourceId, int team, float lr, const Vec3f& position, bool unk);
};
#endif

#ifdef WN_TOON_LINK_HOOK_SHOT_FULL
// The complete hookshot, only compiled where its builders are wanted (src/mo_fighter/ft_toonlink/wn_toon_link_hook_shot.cpp). The
// fighter unit keeps the incomplete class above.
#include <wn/wn_article_pool.h>
#include <wn/wn_extend_param_accesser.h>
#include <wn/wn_module_accesser_builder.h>
#include <wn/wn_simple.h>

// The parameter block (kind 148): three floats and two ints, ids 4000.. and 24000..
// HYPOTHESIS: meanings; the layout follows the pointer table the constructor builds.
struct wnToonLinkHookShotParam {
    float unk0;
    s32 unk4;
    s32 unk8;
    float unkC;
    float unk10;
};

struct wnToonLinkHookShotData {
    s32 m_resGroupNo; // The constructor reads the low byte of this first word.
    u8 unk4[0x30];
    const wnToonLinkHookShotParam* m_param; // +0x34
};

class wnToonLinkHookShotParamAccesser : public wnExtendParamAccesser<3999, 3, 23999, 2, 0, 0> {
public:
    explicit wnToonLinkHookShotParamAccesser(const wnToonLinkHookShotParam* param) :
        wnExtendParamAccesser<3999, 3, 23999, 2, 0, 0>(148) {
        m_floats[0] = &param->unk0;
        m_floats[1] = &param->unkC;
        m_floats[2] = &param->unk10;
        m_ints[0] = &param->unk4;
        m_ints[1] = &param->unk8;
    }
    virtual ~wnToonLinkHookShotParamAccesser() { }
};

// The hookshot owns one simple article (the claw tip), as Jigglypuff's costume accessory does.
// HYPOTHESIS: the original pool classes are soInstancePool / soLineHierarchy / soArticleMediatorImpl ... over a type list;
// these copies of the generic pool of wn/wn_article_pool.h carry a name that contains the original template name.
// WN_TOON_LINK_HOOK_SHOT_REAL_POOLS (opt-in, src/mo_fighter/ft_toonlink/wn_toon_link_hook_shot.cpp): the pools under the template names of
// the original, read from the RTTI name strings of the unit (ft_link .data 0x9518..0x9964):
//   soArticleMediatorImpl<soTypeList<soInstancePoolInfo<wnSimple, 1, wnInstanceHolder, soIntToType<0>>, soTypeListNullType>,
//     soTypeList<soArticleMediatorAssignmentInfo<wnToonLinkHookShot, soArticleMediatorAssignmentNull>, soTypeListNullType>,
//     soKindInfoGeneric<2, 148>, soTypeListNullType>
//   soLineHierarchy<..., soInstancePool, soInstancePoolRoot, soKindInfoGeneric<2, 148>, 0>
//   soInstancePool<soInstancePoolInfo<...>, soInstancePoolRoot, soKindInfoGeneric<2, 148>, 0>
//   soInstancePoolSub<soInstancePoolInfo<...>, soKindInfoGeneric<2, 148>>
//   wnInstanceHolder<wnSimple, soKindInfoGeneric<2, 148>, soIntToType<0>>
// The mediator's members are out-of-line members of a class template, so the compiler instantiates them after the vtable
// batch: their switch jump tables then land after the unit's RTTI records, as in the original (the invented
// non-template classes below compile the members in place and put the tables before the vtables).
#ifdef WN_TOON_LINK_HOOK_SHOT_REAL_POOLS
typedef soKindInfoGeneric<2, 148> wnToonLinkHookShotKindInfo;
typedef soInstancePoolInfo<wnSimple, 1, wnInstanceHolder, soIntToType<0> > wnToonLinkHookShotPoolInfo;
typedef soTypeList<wnToonLinkHookShotPoolInfo, soTypeListNullType> wnToonLinkHookShotPoolList;

template <>
class wnInstanceHolder<wnSimple, wnToonLinkHookShotKindInfo, soIntToType<0> > {
public:
    virtual ~wnInstanceHolder() { }
private:
    wnSimple m_instance;
public:
    wnInstanceHolder(soModuleAccesser* acc);
    wnSimple* getInstance() { return &m_instance; }
    wnSimple* getEnergy() { return &m_instance; }
};

// The single-instance sub pool: the vtable, the empty tail (one word) and the holder.
// Written as a partial specialization over the pool entry so that its members are instantiated lazily, like the original's.
template <class E, template <class, class, class> class H, class Init>
class soInstancePoolSub<soInstancePoolInfo<E, 1, H, Init>, wnToonLinkHookShotKindInfo> {
public:
    virtual ~soInstancePoolSub() { }
private:
    u32 m_terminal;
    H<E, wnToonLinkHookShotKindInfo, Init> m_holder;
public:
    soInstancePoolSub(soModuleAccesser* acc) : m_holder(acc) { }
    E* getInstanceAt(s32 index) {
        if (index == 0) {
            return m_holder.getInstance();
        }
        return NULL;
    }
    template <class Predicate>
    E* find(Predicate& predicate) {
        if (predicate(&static_cast<soArticle&>(*m_holder.getInstance())) == true) {
            return m_holder.getInstance();
        }
        return NULL;
    }
    template <class Predicate, int L>
    E* find(Predicate& predicate, const soIntToType<L>&) { return find(predicate); }
};

template <>
class soInstancePool<wnToonLinkHookShotPoolInfo, soInstancePoolRoot, wnToonLinkHookShotKindInfo, 0> : public soInstancePoolRoot {
public:
    typedef soInstancePoolSub<wnToonLinkHookShotPoolInfo, wnToonLinkHookShotKindInfo> SubType;
    virtual ~soInstancePool() { }
private:
    SubType m_sub;
public:
    soInstancePool(soModuleAccesser* acc) : soInstancePoolRoot(acc), m_sub(acc) { }
    SubType& getSub() { return m_sub; }
    template <class Predicate, int L>
    wnSimple* find(Predicate& predicate, const soIntToType<L>& tag) { return m_sub.find(predicate, tag); }
};

// HYPOTHESIS: ft_builder_transition.h gives the name soLineHierarchy to a 3-parameter template (the transition term
// pools); both cannot be declared in one unit, so the unit renames that one while it includes the builders.
template <class TL, template <class, class, class, int> class Unit, class Root, class KindInfo, int Depth>
class soLineHierarchy;
template <class H, template <class, class, class, int> class Unit, class Root, class KindInfo, int Depth>
class soLineHierarchy<soTypeList<H, soTypeListNullType>, Unit, Root, KindInfo, Depth> : public Unit<H, Root, KindInfo, Depth> {
public:
    soLineHierarchy(soModuleAccesser* acc) : Unit<H, Root, KindInfo, Depth>(acc) { }
    ~soLineHierarchy() { }
};

template <class PoolTL, class AssignTL, class KindInfo, class Extra>
class soArticleMediatorImpl : public soArticleMediator {
public:
    typedef soLineHierarchy<PoolTL, soInstancePool, soInstancePoolRoot, KindInfo, 0> PoolHierarchy;
    soArticleMediatorImpl(soModuleAccesser* acc) : soArticleMediator(acc), m_pools(acc), m_autoRecycle(false) { }
    virtual ~soArticleMediatorImpl() { }
    virtual soArticle* generate(s32 articleId, soModuleAccesser* acc);
    virtual bool isGeneratable(soModuleAccesser* acc, s32 articleId);
    virtual s32 getActiveNum(soModuleAccesser* acc, s32 articleId);
    virtual s32 getGenerateMaxNum(s32 articleId);
    virtual bool shoot(soModuleAccesser* acc, soArticle* article);
    virtual void deactivate();
    virtual s32 getMediateNum();
    virtual void setAutoRecycle(bool enabled);
private:
    // HYPOTHESIS: the switch of each virtual hands slot 0 to a member overloaded on two empty soIntToType tags.
    template <int S, int L>
    inline soArticle* generateSlot(soModuleAccesser* acc, const soIntToType<S>&, const soIntToType<L>&);
    template <int S, int L>
    inline bool isGeneratableSlot(const soIntToType<S>&, const soIntToType<L>&);
    template <int S, int L>
    inline s32 getActiveNumSlot(const soIntToType<S>&, const soIntToType<L>&);
    PoolHierarchy m_pools;
    bool m_autoRecycle;
};

struct soArticleMediatorAssignmentNull { };
template <class Founder, class ShootAssignment>
struct soArticleMediatorAssignmentInfo {
    typedef Founder FounderType;
};
class wnToonLinkHookShot;
typedef soArticleMediatorImpl<wnToonLinkHookShotPoolList,
                              soTypeList<soArticleMediatorAssignmentInfo<wnToonLinkHookShot, soArticleMediatorAssignmentNull>, soTypeListNullType>,
                              wnToonLinkHookShotKindInfo, soTypeListNullType>
    wnToonLinkHookShotArticleMediator;

template <class Mediator>
class soGenerateArticleManageModuleBuildConfig {
public:
    typedef Mediator MediatorType;
    enum { ArticleCount = 1 };
};
template <>
class soSelectInstanceHolder<wnToonLinkHookShotArticleMediator, soArticleMediatorNull> {
    wnToonLinkHookShotArticleMediator m_mediator;
public:
    soSelectInstanceHolder(soModuleAccesser* acc) : m_mediator(acc) { }
    ~soSelectInstanceHolder() { }
    soArticleMediator* getMediator() { return &m_mediator; }
};
FT_DOL_ARRAY_VECTOR(soArticle*, 1);
template <class BC>
class soGenerateArticleManageModuleBuilder;
template <class Mediator>
class soGenerateArticleManageModuleBuilder<soGenerateArticleManageModuleBuildConfig<Mediator> > {
    typedef soGenerateArticleManageModuleBuildConfig<Mediator> BC;
    soArrayVector<soArticle*, BC::ArticleCount> m_articles;
    soArrayVector<soArticleEventObserver, BC::ArticleCount> m_observers;
    soSelectInstanceHolder<Mediator, soArticleMediatorNull> m_mediator;
    soGenerateArticleManageModuleImpl m_module;
public:
    soGenerateArticleManageModuleBuilder(soModuleAccesser* acc) :
        m_articles(0), m_observers(BC::ArticleCount, 0), m_mediator(acc),
        m_module(acc, &m_articles, m_mediator.getMediator(), &m_observers) { }
    ~soGenerateArticleManageModuleBuilder() { }
    void* getModule() { return &m_module; }
    soArticleMediator* getMediator() { return m_mediator.getMediator(); }
};
typedef soGenerateArticleManageModuleBuildConfig<wnToonLinkHookShotArticleMediator> wnToonLinkHookShotArticleBuildConfig;
typedef soGenerateArticleManageModuleBuilder<wnToonLinkHookShotArticleBuildConfig> wnToonLinkHookShotArticleManageModuleBuilder;
#else
class wnInstanceHolderHookShot : public soInstancePoolRoot {
public:
#ifdef FT_TOONLINK_HOOK_SHOT_DTOR_OUT_OF_LINE
    virtual ~wnInstanceHolderHookShot() { }
#else
    virtual ~wnInstanceHolderHookShot();
#endif
private:
    wnSimple m_instance;
public:
    wnInstanceHolderHookShot(soModuleAccesser* acc);
    wnSimple* getInstance() { return &m_instance; }
};
class soInstancePoolSubHookShot : public soInstancePoolRoot {
public:
#ifdef FT_TOONLINK_HOOK_SHOT_DTOR_OUT_OF_LINE
    virtual ~soInstancePoolSubHookShot() { }
#else
    virtual ~soInstancePoolSubHookShot();
#endif
private:
    u32 m_terminal;
    wnInstanceHolderHookShot m_holder;
public:
    soInstancePoolSubHookShot(soModuleAccesser* acc) : soInstancePoolRoot(acc), m_holder(acc) { }
    wnSimple* getInstanceAt(s32 index);
    wnSimple* getInstance() { return m_holder.getInstance(); }
};
class soInstancePoolHookShot : public soInstancePoolRoot {
public:
    virtual ~soInstancePoolHookShot() { }
private:
    soInstancePoolSubHookShot m_sub;
public:
    typedef wnSimple Article;
    enum { Num = 1 };
    soInstancePoolHookShot(soModuleAccesser* acc) : soInstancePoolRoot(acc), m_sub(acc) { }
    soInstancePoolSubHookShot& getSub() { return m_sub; }
    template <class Predicate, int N>
    wnSimple* find(Predicate& predicate, const soIntToType<N>&) {
        if (predicate(&static_cast<soArticle&>(*m_sub.getInstance())) == true) {
            return m_sub.getInstance();
        }
        return NULL;
    }
};
class soLineHierarchyHookShot : public soInstancePoolHookShot {
public:
    soLineHierarchyHookShot(soModuleAccesser* acc) : soInstancePoolHookShot(acc) { }
    virtual ~soLineHierarchyHookShot() { }
};
class soArticleMediatorImplHookShot : public soArticleMediator {
    soLineHierarchyHookShot m_pools;
    u8 m_autoRecycle;
    WN_ARTICLE_SLOT_FRIENDS
public:
    soArticleMediatorImplHookShot(soModuleAccesser* acc) : soArticleMediator(acc), m_pools(acc), m_autoRecycle(false) { }
    virtual ~soArticleMediatorImplHookShot() { }
    virtual soArticle* generate(s32 articleId, soModuleAccesser* acc);
    virtual bool shoot(soModuleAccesser* acc, soArticle* article);
    virtual s32 getMediateNum();
    virtual void setAutoRecycle(bool enabled);
    virtual void deactivate();
    virtual s32 getGenerateMaxNum(s32 articleId);
    virtual s32 getActiveNum(soModuleAccesser*, s32 articleId);
    virtual bool isGeneratable(soModuleAccesser*, s32 articleId);
};
class soSelectInstanceHolderHookShot {
    soArticleMediatorImplHookShot m_mediator;
public:
    soSelectInstanceHolderHookShot(soModuleAccesser* acc) : m_mediator(acc) { }
#ifdef FT_TOONLINK_HOOK_SHOT_DTOR_OUT_OF_LINE
    ~soSelectInstanceHolderHookShot() { } // ft_toonlink.o expands it inside the hookshot's teardown
#else
    ~soSelectInstanceHolderHookShot();
#endif
    soArticleMediator* getMediator() { return &m_mediator; }
};
FT_DOL_ARRAY_VECTOR(soArticle*, 1);
class soGenerateArticleManageModuleBuilderHookShot {
    soArrayVector<soArticle*, 1> m_articles;
    soArrayVector<soArticleEventObserver, 1> m_observers;
    soSelectInstanceHolderHookShot m_mediator;
    soGenerateArticleManageModuleImpl m_module;
public:
    soGenerateArticleManageModuleBuilderHookShot(soModuleAccesser* acc) :
        m_articles(0), m_observers(1, 0), m_mediator(acc), m_module(acc, &m_articles, m_mediator.getMediator(), &m_observers) { }
#ifdef FT_TOONLINK_HOOK_SHOT_DTOR_OUT_OF_LINE
    ~soGenerateArticleManageModuleBuilderHookShot() { } // ft_toonlink.o expands it inside the hookshot's teardown
#else
    ~soGenerateArticleManageModuleBuilderHookShot();
#endif
    void* getModule() { return &m_module; }
    soArticleMediator* getMediator() { return m_mediator.getMediator(); }
};
typedef soGenerateArticleManageModuleBuilderHookShot wnToonLinkHookShotArticleManageModuleBuilder;
#endif

class wnToonLinkHookShotModuleAccesserBuildConfig : public wnCommonBuildConfig {
public:
    typedef soInsideEventManageModuleBuildConfig<16, 32, 4, 2, 4, 4, 4, 4, 2, 4, 4, 4, 4, 4, 1, 1, 0, 0, 0, wnInsideEventManageModuleTypes>
        InsideEventManageModuleBuildConfig;
    typedef soModelModuleBuildConfig<5, 0, soModelModuleImpl> ModelModuleBuildConfig;
    typedef soMotionModuleBuildConfig<1, soMotionModuleImpl, 0, 0, soTransitionModuleBuildConfig<wnMotionTransitionTypeList>,
                                      soMotionAnimObjCacheModuleBuildConfig<0, soMotionAnimObjCacheModuleNull> >
        MotionModuleBuildConfig;
    typedef soGroundModuleBuildConfigNull GroundModuleBuildConfig;
    typedef soCollisionAttackModuleBuildConfig<soCollision::Category_Fighter, 1, 0, soCollisionAttackModuleImpl, 1, false, true>
        CollisionAttackModuleBuildConfig;
    typedef soCollisionHitModuleBuildConfigNull CollisionHitModuleBuildConfig;
    typedef soDamageModuleBuildConfigNull DamageModuleBuildConfig;
    typedef soLinkModuleBuildConfigCap<5, soLinkModuleImpl> LinkModuleBuildConfig;
    typedef soColorBlendModuleBuildConfig<-1, 0, soColorBlendModuleImpl> ColorBlendModuleBuildConfig;
    typedef soPhysicsModuleBuildConfigCap<0, soPhysicsModuleImpl> PhysicsModuleBuildConfig;
    typedef soGeneralWorkBuildConfig<7, 6, 1> GeneralWorkBuildConfig;
    typedef wnStatusModuleBuildConfig<9, soGeneralWorkBuildConfig<3, 3, 1>, 9, soTransitionModuleBuildConfig<wnStatusTransitionTypeList> >
        StatusModuleBuildConfig;
    typedef wnToonLinkHookShotArticleManageModuleBuilder GenerateArticleManageModuleBuilder;
    typedef wnAnimCmdModuleSubBuildConfigDefault<1, 9, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0> AnimCmdModuleSubBuildConfig;
    typedef soGlowModuleBuildConfigNull GlowModuleBuildConfig;
};

class wnToonLinkHookShot : public wnWeaponBuilder<wnToonLinkHookShotModuleAccesserBuildConfig> {
    const wnToonLinkHookShotParam* m_param;
    wnToonLinkHookShotParamAccesser m_paramAccesser;
public:
    wnToonLinkHookShot(s32 articleId, const wnArticleBuildInfo& info, const wnToonLinkHookShotData* data);
#ifdef FT_TOONLINK_HOOK_SHOT_DTOR_OUT_OF_LINE
    // ft_toonlink.o owns the plain destructor; the hookshot unit keeps the inline one.
    virtual ~wnToonLinkHookShot();
#else
    virtual ~wnToonLinkHookShot() { }
#endif
    void activate(int founderTaskId, int resourceId, int team, float lr, const Vec3f& position, bool unk);
    static bool activeArticle(wnSimple* weapon, soModuleAccesser* acc);
};
#endif
