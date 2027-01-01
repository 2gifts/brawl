#pragma once

// The articles PokeLizardon owns and the mediator that hands them out. The pools are chained base first (see
// include/wn/wn_article_pool.h).
// HYPOTHESIS: all class names that are not in the module map.

#include <wn/wn_article_pool.h>
#include <wn/wn_article_build_info.h>
#include <wn/weapon.h>
#pragma dont_inline off // it/it_gen_archive.h (reached through weapon.h) leaves dont_inline on for everything parsed after it

#ifdef FT_POKELIZARDON_ARTICLE_POOLS // Lizardon's own unit keeps weak copies of its articles' destructors, so it needs the complete classes
// The articles' observer lists call their shared destructors (as in ft_fox_article_pools.h).
#define FT_POKELIZARDON_EVENT_UNIT(Observer, Count)                                                                              \
    template <> class soEventUnitWithWorkArea<Observer, Count> : public soEventUnitImpl<Observer> {                              \
        soInstanceManagerFullPropertyVector<Observer*, Count> m_observerList;                                                    \
    public:                                                                                                                      \
        soEventUnitWithWorkArea(s16 managerId, s16 eventId) : soEventUnitImpl<Observer>(managerId, eventId) { }                  \
        virtual ~soEventUnitWithWorkArea();                                                                                      \
        virtual u32 getObserverNum() const { return m_observerList.size(); }                                                     \
    }
FT_POKELIZARDON_EVENT_UNIT(soStatusEventObserver, 11);
FT_POKELIZARDON_EVENT_UNIT(soAnimCmdEventObserver, 17);
FT_POKELIZARDON_EVENT_UNIT(soAnimCmdEventObserver, 18);
FT_POKELIZARDON_EVENT_UNIT(soAnimCmdEventObserver, 20);
FT_POKELIZARDON_EVENT_UNIT(soLinkEventObserver, 1);
FT_POKELIZARDON_EVENT_UNIT(soLinkEventObserver, 2);
FT_POKELIZARDON_EVENT_UNIT(soCollisionHitEventObserver, 2);
FT_POKELIZARDON_EVENT_UNIT(soCollisionAttackEventObserver, 2);
FT_POKELIZARDON_EVENT_UNIT(soArticleEventObserver, 1);
FT_POKELIZARDON_EVENT_UNIT(soCollisionShieldEventObserver, 1);
FT_POKELIZARDON_EVENT_UNIT(soTurnEventObserver, 7);
FT_POKELIZARDON_EVENT_UNIT(soTurnEventObserver, 8);
#undef FT_POKELIZARDON_EVENT_UNIT

#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
#define WN_POKE_LIZARDON_FIGHTER_TU
#include <wn/wn_module_accesser_builder.h>
#include <wn/samus/wn_szerosuit_stack_vector.h>
FT_DOL_ARRAY_VECTOR(soModelNodeSetUp, 1);
#include <wn/poke/wn_poke_lizardon_breath.h>
// BYTES: the stones are defined ahead of the rock (the type information comes out in reverse definition order).
#include <wn/poke/wn_poke_lizardon_rock_stone.h>
#include <wn/poke/wn_poke_lizardon_rock.h>
#undef WN_ARTICLE_NATIVE_BUILDERS // the fighter's own builders keep their out-of-line teardown (ft/builder/ft_builder_noinline.h)
#else
#include <wn/poke/wn_poke_lizardon_breath.h>
#include <wn/poke/wn_poke_lizardon_rock_stone.h>
#endif

class Vec3f;
class wnPokeLizardonRockStone;
struct wnPokeLizardonRockData;
struct wnPokeLizardonRockStoneData;

#ifndef WN_POKE_LIZARDON_ROCK_DEFINED
// The rock of the down special (wn_poke_lizardon_rock). Opaque shell for the same reason.
class wnPokeLizardonRock : public Weapon {
    u8 m_unreconstructed[0x18EC - sizeof(Weapon)];
public:
    wnPokeLizardonRock(s32 articleId, const wnArticleBuildInfo& info, const wnPokeLizardonRockData* data);
    virtual ~wnPokeLizardonRock();
    void shoot(bool unk);
    void activate(u32 founderTaskId, u32 resourceId, int team, const Vec3f& pos, float lr, float unk);
    virtual void updateNodeSRT();
    virtual bool notifyEventAnimCmd(acAnimCmd* cmd, soModuleAccesser* acc, int index);
    virtual void notifyEventLink(soLinkEventArgs* event, soModuleAccesser* acc, StageObject* sender, int index);
    virtual void notifyEventCollisionHit(float power, soCollisionAttackData* data, u32 index, int kind,
                                         soModuleAccesser* acc, const soCollisionLog* log);
    static bool activeArticle(wnPokeLizardonRockStone* stone, soModuleAccesser* acc);
};
static_assert(sizeof(wnPokeLizardonRock) == 0x18EC, "wnPokeLizardonRock layout is wrong!");
#endif

// The stones the rock breaks into (wn_poke_lizardon_rock_stone). Opaque shell outside its own unit.
#ifndef WN_WEAPON_BUILDER
class wnPokeLizardonRockStone : public Weapon {
    u8 m_unreconstructed[0x16DC - sizeof(Weapon)];
public:
    wnPokeLizardonRockStone(s32 articleId, const wnArticleBuildInfo& info, const wnPokeLizardonRockStoneData* data);
    virtual ~wnPokeLizardonRockStone();
    virtual void updateNodeSRT();
    virtual bool notifyEventAnimCmd(acAnimCmd* cmd, soModuleAccesser* acc, int index);
    // HYPOTHESIS: parameter names and types, from the call in wnPokeLizardonRock::activeArticle.
    void activate(int founderTaskId, int resourceId, int team, const Vec3f* position, float lr, float angle, float speed, int life, int variant);
};
static_assert(sizeof(wnPokeLizardonRockStone) == 0x16DC, "wnPokeLizardonRockStone layout is wrong!");
#endif

#ifdef FT_POKELIZARDON_LINK_FORM
#undef WN_ARTICLE_NATIVE_BUILDERS // the fighter defines the shared kinetic destructor out of line (ft_builder_noinline.h)

// The pools and the mediator under the original's names (RTTI): one soInstancePool level per article id over the kind info of the
// owner (category 0, the fighter kind).
typedef soKindInfoGeneric<0, Fighter_PokeLizardon> ftPokeLizardonArticleKindInfo;
typedef soInstancePoolInfo<wnPokeLizardonBreath, 5, wnInstanceHolder, soIntToType<0> > ftPokeLizardonBreathInfo;
typedef soInstancePoolInfo<wnPokeLizardonRock, 2, wnInstanceHolder, soIntToType<1> > ftPokeLizardonRockInfo;
typedef soInstancePoolInfo<wnPokeLizardonRockStone, 4, wnInstanceHolder, soIntToType<2> > ftPokeLizardonRockStoneInfo;
typedef soTypeList<ftPokeLizardonRockStoneInfo, soTypeListNullType> ftPokeLizardonArticleList2;
typedef soTypeList<ftPokeLizardonRockInfo, ftPokeLizardonArticleList2> ftPokeLizardonArticleList1;
typedef soTypeList<ftPokeLizardonBreathInfo, ftPokeLizardonArticleList1> ftPokeLizardonArticleList;

// The hierarchy below each level and the level itself.
typedef soLineHierarchy<ftPokeLizardonArticleList2, soInstancePool, soInstancePoolRoot, ftPokeLizardonArticleKindInfo, 2> ftPokeLizardonRockStonePool;
typedef soLineHierarchy<ftPokeLizardonArticleList1, soInstancePool, soInstancePoolRoot, ftPokeLizardonArticleKindInfo, 1> ftPokeLizardonRockPool;
typedef soLineHierarchy<ftPokeLizardonArticleList, soInstancePool, soInstancePoolRoot, ftPokeLizardonArticleKindInfo, 0> ftPokeLizardonBreathPool;
typedef soInstancePool<ftPokeLizardonBreathInfo, ftPokeLizardonRockPool, ftPokeLizardonArticleKindInfo, 0> ftPokeLizardonBreathLevel;
typedef soInstancePool<ftPokeLizardonRockInfo, ftPokeLizardonRockStonePool, ftPokeLizardonArticleKindInfo, 1> ftPokeLizardonRockLevel;
typedef soInstancePool<ftPokeLizardonRockStoneInfo, soInstancePoolRoot, ftPokeLizardonArticleKindInfo, 2> ftPokeLizardonRockStoneLevel;

// The founders of the slots, from the RTTI string: the fighter starts the breath (through its transactor) and the rock, the rock
// its stones.
class ftPokeLizardon;
typedef soTypeList<soArticleMediatorAssignmentInfo<ftPokeLizardon, soArticleMediatorAssignmentNull>,
    soTypeList<soArticleMediatorAssignmentInfo<ftPokeLizardon, ftPokeLizardon>,
    soTypeList<soArticleMediatorAssignmentInfo<wnPokeLizardonRock, soArticleMediatorAssignmentNull>, soTypeListNullType> > >
    ftPokeLizardonArticleAssignmentList;

template <class PoolList, class AssignmentList, class KindInfo, class Extra>
class soArticleMediatorImpl;

// BYTES: the form for this article list stays a template, so that its members come out in the template sweep.
template <class AssignmentList, class KindInfo, class Extra>
class soArticleMediatorImpl<ftPokeLizardonArticleList, AssignmentList, KindInfo, Extra> : public soArticleMediator {
public:
    // Public: the slot functions (wnArticleSlot*, wn/wn_article_pool.h) read the pool chain, and MWCC does not take
    // WN_ARTICLE_SLOT_FRIENDS in a class template.
    ftPokeLizardonBreathPool m_pools;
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
typedef soArticleMediatorImpl<ftPokeLizardonArticleList, ftPokeLizardonArticleAssignmentList, ftPokeLizardonArticleKindInfo, soTypeListNullType>
    ftPokeLizardonArticleMediator;

#else
typedef wnArticleHierarchy<wnPokeLizardonRockStone, 4, soInstancePoolRoot> ftPokeLizardonRockStonePool;
typedef wnArticleHierarchy<wnPokeLizardonRock, 2, ftPokeLizardonRockStonePool> ftPokeLizardonRockPool;
typedef wnArticleHierarchy<wnPokeLizardonBreath, 5, ftPokeLizardonRockPool> ftPokeLizardonBreathPool;

class ftPokeLizardonArticleMediator : public soArticleMediator {
    ftPokeLizardonBreathPool m_pools;
    u8 m_autoRecycle;
    // The slot members (wnArticleSlot*, wn/wn_article_pool.h) read the pool chain.
    WN_ARTICLE_SLOT_FRIENDS
public:
    ftPokeLizardonArticleMediator(soModuleAccesser* acc) : soArticleMediator(acc), m_pools(acc), m_autoRecycle(false) { }
    virtual ~ftPokeLizardonArticleMediator();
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

typedef wnArticleManageModuleBuilder<ftPokeLizardonArticleMediator, 5> ftPokeLizardonArticleManageModuleBuilder;
#ifndef WN_WEAPON_BUILDER
static_assert(sizeof(ftPokeLizardonArticleManageModuleBuilder) == 0xFDF0, "PokeLizardon article manage builder layout is wrong!");
#endif
