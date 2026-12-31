#pragma once

// The articles Popo owns and the mediator that hands them out. The pools are chained base first (see
// include/wn/wn_article_pool.h).
// HYPOTHESIS: all class names that are not in the module map.

#include <wn/wn_article_pool.h>
#include <wn/wn_article_build_info.h>
#include <wn/weapon.h>
#pragma dont_inline off // it/it_gen_archive.h (reached through weapon.h) leaves dont_inline on for everything parsed after it

// Full article types let the fighter own their pools and teardown.
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
#include <wn/wn_module_accesser_builder.h>
#include <wn/popo/wn_popo_blizzard.h>
#include <wn/popo/wn_popo_ice_shot.h>
#include <wn/popo/wn_popo_ice_berg.h>
#include <wn/popo/wn_popo_rubber.h>
#include <wn/popo/wn_popo_ice_berg_wind.h>

typedef wnArticleHierarchy<wnPopoIceBergWind, 1, soInstancePoolRoot> ftPopoIceBergWindPool;
typedef wnArticleHierarchy<wnPopoRubber, 1, ftPopoIceBergWindPool> ftPopoRubberPool;
typedef wnArticleHierarchy<wnPopoIceBerg, 1, ftPopoRubberPool> ftPopoIceBergPool;
typedef wnArticleHierarchy<wnPopoIceShot, 5, ftPopoIceBergPool> ftPopoIceShotPool;
typedef wnArticleHierarchy<wnPopoBlizzard, 3, ftPopoIceShotPool> ftPopoBlizzardPool;

#ifdef FT_POPO_MEDIATOR_IN_CLASS
// ---- the article mediator -------------------------------------------------------------------------------------------
// Slots: 0 Blizzard, 1 IceShot, 2 IceBerg, 3 Rubber, 4 IceBergWind (the rest are unused).

#define FT_POPO_POOL_BLIZZARD_BASE static_cast<wnArticlePool<wnPopoBlizzard, 3, ftPopoIceShotPool>&>(m_pools)
#define FT_POPO_POOL_BLIZZARD FT_POPO_POOL_BLIZZARD_BASE.getSub()
#define FT_POPO_POOL_ICESHOT_BASE static_cast<wnArticlePool<wnPopoIceShot, 5, ftPopoIceBergPool>&>(m_pools)
#define FT_POPO_POOL_ICESHOT FT_POPO_POOL_ICESHOT_BASE.getSub()
#define FT_POPO_POOL_ICEBERG_BASE static_cast<wnArticlePool<wnPopoIceBerg, 1, ftPopoRubberPool>&>(m_pools)
#define FT_POPO_POOL_ICEBERG FT_POPO_POOL_ICEBERG_BASE.getSub()
#define FT_POPO_POOL_RUBBER_BASE static_cast<wnArticlePool<wnPopoRubber, 1, ftPopoIceBergWindPool>&>(m_pools)
#define FT_POPO_POOL_RUBBER FT_POPO_POOL_RUBBER_BASE.getSub()
#define FT_POPO_POOL_ICEBERGWIND_BASE static_cast<wnArticlePool<wnPopoIceBergWind, 1, soInstancePoolRoot>&>(m_pools)
#define FT_POPO_POOL_ICEBERGWIND FT_POPO_POOL_ICEBERGWIND_BASE.getSub()

#define FT_POPO_UNUSED_SLOTS(value) \
    WN_ARTICLE_UNUSED_SLOT(5, value) WN_ARTICLE_UNUSED_SLOT(6, value) WN_ARTICLE_UNUSED_SLOT(7, value) \
    WN_ARTICLE_UNUSED_SLOT(8, value) WN_ARTICLE_UNUSED_SLOT(9, value) WN_ARTICLE_UNUSED_SLOT(10, value) \
    WN_ARTICLE_UNUSED_SLOT(11, value) WN_ARTICLE_UNUSED_SLOT(12, value) WN_ARTICLE_UNUSED_SLOT(13, value) \
    WN_ARTICLE_UNUSED_SLOT(14, value) WN_ARTICLE_UNUSED_SLOT(15, value) WN_ARTICLE_UNUSED_SLOT(16, value)

// The counter is a plain aggregate here; the original counts with a functor whose methods MWCC inlines.
struct ftPopoActiveCounter {
    bool (*m_isActive)(soArticle*);
    s32 m_activeNum;
    s32 m_inactiveNum;
};

template <class W> struct ftPopoArticleActivator;
template <> struct ftPopoArticleActivator<wnPopoBlizzard> {
    static bool activate(wnPopoBlizzard* weapon, soModuleAccesser* acc);
};
template <> struct ftPopoArticleActivator<wnPopoIceShot> {
    static bool activate(wnPopoIceShot* weapon, soModuleAccesser* acc);
};
template <> struct ftPopoArticleActivator<wnPopoIceBerg> {
    static bool activate(wnPopoIceBerg* weapon, soModuleAccesser* acc);
};
template <> struct ftPopoArticleActivator<wnPopoRubber> {
    static bool activate(wnPopoRubber* weapon, soModuleAccesser* acc);
};
template <> struct ftPopoArticleActivator<wnPopoIceBergWind> {
    static bool activate(wnPopoIceBergWind* weapon, soModuleAccesser* acc);
};

template <int S, int L>
inline bool ftPopoShootSlot1(soArticle* article, const soIntToType<S>&, const soIntToType<L>&) {
    dynamic_cast<wnPopoIceShot&>(*article).shoot();
    return false;
}
#endif

class ftPopoArticleMediator : public soArticleMediator {
    ftPopoBlizzardPool m_pools;
    u8 m_autoRecycle;
    // The slot members (wnArticleSlot*, wn/wn_article_pool.h) read the pool chain.
    WN_ARTICLE_SLOT_FRIENDS
public:
    ftPopoArticleMediator(soModuleAccesser* acc) : soArticleMediator(acc), m_pools(acc), m_autoRecycle(false) { }
    virtual ~ftPopoArticleMediator() { }
#ifdef FT_POPO_MEDIATOR_IN_CLASS
    virtual bool shoot(soModuleAccesser* acc, soArticle* article) {
        switch (article->getArticleId()) {
        case 0: return wnArticleSlotShoot<wnPopoBlizzard>(article, WN_ARTICLE_SLOT_TAGS);
        case 1: return ftPopoShootSlot1(article, WN_ARTICLE_SLOT_TAGS);
        case 2: return wnArticleSlotShoot<wnPopoIceBerg>(article, WN_ARTICLE_SLOT_TAGS);
        case 3: return wnArticleSlotShoot<wnPopoRubber>(article, WN_ARTICLE_SLOT_TAGS);
        case 4: return wnArticleSlotShoot<wnPopoIceBergWind>(article, WN_ARTICLE_SLOT_TAGS);
        FT_POPO_UNUSED_SLOTS(true)
        default: return false;
        }
    }
    virtual void setAutoRecycle(bool enabled) { m_autoRecycle = enabled; }
    virtual s32 getMediateNum() { return 5; }
    virtual void deactivate() {
        for (s32 i = 0; i < 3; ++i) {
            wnPopoBlizzard* weapon = FT_POPO_POOL_BLIZZARD.getInstanceAt(i);
            if (!static_cast<soArticle&>(*weapon).setDeactivateDescendant()) {
                return;
            }
        }
        for (s32 i = 0; i < 5; ++i) {
            wnPopoIceShot* weapon = FT_POPO_POOL_ICESHOT.getInstanceAt(i);
            if (!static_cast<soArticle&>(*weapon).setDeactivateDescendant()) {
                return;
            }
        }
        for (s32 i = 0; i < 1; ++i) {
            wnPopoIceBerg* weapon = FT_POPO_POOL_ICEBERG.getInstanceAt(i);
            if (!static_cast<soArticle&>(*weapon).setDeactivateDescendant()) {
                return;
            }
        }
        for (s32 i = 0; i < 1; ++i) {
            wnPopoRubber* weapon = FT_POPO_POOL_RUBBER.getInstanceAt(i);
            if (!static_cast<soArticle&>(*weapon).setDeactivateDescendant()) {
                return;
            }
        }
        for (s32 i = 0; i < 1; ++i) {
            wnPopoIceBergWind* weapon = FT_POPO_POOL_ICEBERGWIND.getInstanceAt(i);
            if (!static_cast<soArticle&>(*weapon).setDeactivateDescendant()) {
                return;
            }
        }
    }
    virtual s32 getGenerateMaxNum(s32 articleId) {
        switch (articleId) {
        case 0: return wnArticleSlotGenerateMaxNum(3, WN_ARTICLE_SLOT_TAGS);
        case 1: return wnArticleSlotGenerateMaxNum(5, WN_ARTICLE_SLOT_TAGS);
        case 2: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
        case 3: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
        case 4: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
        FT_POPO_UNUSED_SLOTS(0)
        default: return 0;
        }
    }
    virtual s32 getActiveNum(soModuleAccesser*, s32 articleId) {
        switch (articleId) {
        case 0: return wnArticleSlotActiveNum<wnArticlePool<wnPopoBlizzard, 3, ftPopoIceShotPool>, ftPopoActiveCounter>(this, WN_ARTICLE_SLOT_TAGS);
        case 1: return wnArticleSlotActiveNum<wnArticlePool<wnPopoIceShot, 5, ftPopoIceBergPool>, ftPopoActiveCounter>(this, WN_ARTICLE_SLOT_TAGS);
        case 2: return wnArticleSlotActiveNum<wnArticlePool<wnPopoIceBerg, 1, ftPopoRubberPool>, ftPopoActiveCounter>(this, WN_ARTICLE_SLOT_TAGS);
        case 3: return wnArticleSlotActiveNum<wnArticlePool<wnPopoRubber, 1, ftPopoIceBergWindPool>, ftPopoActiveCounter>(this, WN_ARTICLE_SLOT_TAGS);
        case 4: return wnArticleSlotActiveNum<wnArticlePool<wnPopoIceBergWind, 1, soInstancePoolRoot>, ftPopoActiveCounter>(this, WN_ARTICLE_SLOT_TAGS);
        FT_POPO_UNUSED_SLOTS(0)
        default: return 0;
        }
    }
    virtual bool isGeneratable(soModuleAccesser*, s32 articleId) {
        switch (articleId) {
        case 0: return wnArticleSlotIsGeneratable<wnArticlePool<wnPopoBlizzard, 3, ftPopoIceShotPool> >(this, WN_ARTICLE_SLOT_TAGS);
        case 1: return wnArticleSlotIsGeneratable<wnArticlePool<wnPopoIceShot, 5, ftPopoIceBergPool> >(this, WN_ARTICLE_SLOT_TAGS);
        case 2: return wnArticleSlotIsGeneratable<wnArticlePool<wnPopoIceBerg, 1, ftPopoRubberPool> >(this, WN_ARTICLE_SLOT_TAGS);
        case 3: return wnArticleSlotIsGeneratable<wnArticlePool<wnPopoRubber, 1, ftPopoIceBergWindPool> >(this, WN_ARTICLE_SLOT_TAGS);
        case 4: return wnArticleSlotIsGeneratable<wnArticlePool<wnPopoIceBergWind, 1, soInstancePoolRoot> >(this, WN_ARTICLE_SLOT_TAGS);
        FT_POPO_UNUSED_SLOTS(false)
        default: return false;
        }
    }
    virtual soArticle* generate(s32 articleId, soModuleAccesser* acc) {
        switch (articleId) {
        case 0: return wnArticleSlotGenerate<ftPopoArticleActivator<wnPopoBlizzard> >(static_cast<wnArticlePool<wnPopoBlizzard, 3, ftPopoIceShotPool>&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
        case 1: return wnArticleSlotGenerate<ftPopoArticleActivator<wnPopoIceShot> >(static_cast<wnArticlePool<wnPopoIceShot, 5, ftPopoIceBergPool>&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
        case 2: return wnArticleSlotGenerate<ftPopoArticleActivator<wnPopoIceBerg> >(static_cast<wnArticlePool<wnPopoIceBerg, 1, ftPopoRubberPool>&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
        case 3: return wnArticleSlotGenerate<ftPopoArticleActivator<wnPopoRubber> >(static_cast<wnArticlePool<wnPopoRubber, 1, ftPopoIceBergWindPool>&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
        case 4: return wnArticleSlotGenerate<ftPopoArticleActivator<wnPopoIceBergWind> >(static_cast<wnArticlePool<wnPopoIceBergWind, 1, soInstancePoolRoot>&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
        FT_POPO_UNUSED_SLOTS(wnGetNullArticle())
        default: return wnGetNullArticle();
        }
    }
#else
    virtual soArticle* generate(s32 articleId, soModuleAccesser* acc);
    virtual bool shoot(soModuleAccesser* acc, soArticle* article);
    virtual s32 getMediateNum();
    virtual void setAutoRecycle(bool enabled);
    virtual void deactivate();
    virtual s32 getGenerateMaxNum(s32 articleId);
    virtual s32 getActiveNum(soModuleAccesser* acc, s32 articleId);
    virtual bool isGeneratable(soModuleAccesser* acc, s32 articleId);
#endif
};

// The lists of the module live in sora_melee (only declared here).
FT_DOL_ARRAY_VECTOR(soArticle*, 5);

typedef wnArticleManageModuleBuilder<ftPopoArticleMediator, 5> ftPopoArticleManageModuleBuilder;
static_assert(sizeof(ftPopoArticleManageModuleBuilder) == 0x17ACC, "Popo article manage builder layout is wrong!");
