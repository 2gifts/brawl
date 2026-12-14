#define WN_SIMPLE_AFTER_ARTICLE_BUILDERS
#define FT_POOL_ROOT_NONPOLYMORPHIC
#define WN_TOON_LINK_HOOK_SHOT_FULL
#define WN_TOON_LINK_HOOK_SHOT_REAL_POOLS
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
#define WN_ARTICLE_ANIMCMD_INT
#define FT_REL_LINK_EXTERN
#define MT_VEC3F_CTOR_NOINLINE
#define WN_KINETIC_GENERIC_BUILDER
// HYPOTHESIS: ft_builder_transition.h declares a 3-parameter soLineHierarchy (the transition term pools); the pool
// hierarchy of the mediator needs the 5-parameter one under the same name, so the builders see it renamed (as in
// src/mo_melee/sora_melee/wn/wn_peach_kinopio.cpp).
#define soLineHierarchy soLineHierarchyOfArrayPool
#include <wn/wn_module_accesser_builder.h>
#undef soLineHierarchy
WN_STATUS_PROC_VECTOR_ARG_CTOR(9);
#include <wn/toonlink/wn_toon_link_hook_shot.h>
#include <ft/toonlink/ft_toonlink_data.h>
#include <ft/purin/ft_purin_article.h>
#include <wn/wn_activate_desc.h>
#include <wn/wn_lasso_status_view.h>
#include <so/so_module_accesser.h>

// The status unique processes of the hookshot (named Lasso in the object).
extern soStatusUniqProcess g_wnLassoStatusUniqProcessShoot;
extern soStatusUniqProcess g_wnLassoStatusUniqProcessRewind;
extern soStatusUniqProcess g_wnLassoStatusUniqProcessPull;
extern soStatusUniqProcess g_wnLassoStatusUniqProcessHang;
extern soStatusUniqProcess g_wnLassoStatusUniqProcessHangRewind;
extern soStatusUniqProcess g_wnLassoStatusUniqProcessReach;

// The claw tip is built with the kind pair of the hookshot itself (the owner weapon's build kind).
static inline const wnSimpleKindInfo& ownerKindInfo(soModuleAccesser* acc) {
    return dynamic_cast<Weapon&>(*acc->m_stageObject).getKindInfo();
}
static inline ftKind ownerSubKind(soModuleAccesser* acc) {
    return static_cast<ftKind>(ownerKindInfo(acc).subKind);
}
// The heap the claw tip is built from (read through a getter: the native constructor keeps it in a later register
// than a direct member read gives).
static inline void* ownerHeapModule(soModuleAccesser* acc) {
    return acc->m_enumerationStart->m_heapModule;
}

// HYPOTHESIS: the "found" output of the simple-data lookup is a one-byte record built from the holder's index tag
// (the holder is wnInstanceHolder<wnSimple, soKindInfoGeneric<2, 148>, soIntToType<0> > in the map). The native frame has
// two separate zeroed bytes for it (tag, then flag), not the two-bool record the fighter units use.
struct wnSimpleDataFound {
    bool value;
    wnSimpleDataFound(const soIntToType<0>&) : value(false) { }
};

inline wnInstanceHolder<wnSimple, wnToonLinkHookShotKindInfo, soIntToType<0> >::wnInstanceHolder(soModuleAccesser* acc) :
    m_instance(0, wnSimpleConstructionInfo(ownerKindInfo(acc), ownerHeapModule(acc)),
               g_ftCommonDataAccesser.getSimpleData(ownerSubKind(acc), &wnSimpleDataFound(soIntToType<0>()).value), false) { }

// BYTES: a file-scope static: the word comes out ahead of the string pool of the constructor, as in the original .data.
static s32 negOne = -1;

wnToonLinkHookShot::wnToonLinkHookShot(s32 articleId, const wnArticleBuildInfo& info, const wnToonLinkHookShotData* data) :
    wnWeaponBuilder<wnToonLinkHookShotModuleAccesserBuildConfig>(
        "ToonLinkHookShot", articleId, info,
        wnModuleAccesserBuildData(148, data, info.getHeapModule()->getInstanceHeap(), info.getHeapModule()->getNWModelInstanceHeap(),
                                  info.getHeapModule()->getNWMotionInstanceHeap(), static_cast<u8>(data->m_resGroupNo), -1,
                                  &m_paramAccesser, 0, 0, 0, 0, 0, 0, 0)),
    m_param(data->m_param), m_paramAccesser(data->m_param) {
    soStatusUniqProcess* uniqProcs[9] = {0, 0, 0, 0, 0, 0, 0, 0, 0};
    uniqProcs[1] = &g_wnLassoStatusUniqProcessShoot;
    uniqProcs[3] = &g_wnLassoStatusUniqProcessRewind;
    uniqProcs[4] = &g_wnLassoStatusUniqProcessPull;
    uniqProcs[5] = &g_wnLassoStatusUniqProcessHang;
    uniqProcs[6] = &g_wnLassoStatusUniqProcessHangRewind;
    uniqProcs[7] = &g_wnLassoStatusUniqProcessReach;
    m_moduleAccesser->getStatusModule().addRangeUniqProc(uniqProcs, 9);
    Weapon::deactivate(false);
}

void wnToonLinkHookShot::activate(int founderTaskId, int resourceId, int team, float lr, const Vec3f& position, bool unk) {
    wnActivateDesc desc(founderTaskId, resourceId, resourceId, resourceId, -1, -1, 0, 0, position, lr, team, 0, 2, 0x80, 0, 0x35F, 0);
    // The two top bits of each flag byte are separate one-bit flags: the original writes them one at a time.
    desc.flagBit7 = 1;
    desc.flagBit6 = 1;
    desc.flagsMidPair = 0;
    desc.flagsBit3 = 1;
    desc.flagsLow = 0;
    desc.flag4DBit7 = 0;
    desc.flag4DBit6 = 0;
    Weapon::activate(&desc);
    soResourceModule& resource = m_moduleAccesser->getResourceModule();
    wnLassoAltStatusView* alt = wnLassoGetAltStatus(m_moduleAccesser);
    u32 nodeId = negOne;
    alt->unk18Attach(resource.getResourceIdAccesser()->getBinResId(), 0, nodeId, nodeId, true, 0, 0, -1);
    m_moduleAccesser->getWorkManageModule().setFlag(unk, 0x22000000);
    m_moduleAccesser->getWorkManageModule().setInt(0x17, 0x10000005);
    soArticle* tip = static_cast<soGenerateArticleManageModule*>(m_moduleAccesser->m_enumerationStart->m_generateArticleManageModule)->generate(0, 0, false);
    if (!reinterpret_cast<soNullable*>(tip)->isNull()) {
        static_cast<soGenerateArticleManageModule*>(m_moduleAccesser->m_enumerationStart->m_generateArticleManageModule)->entry(tip);
    }
    m_moduleAccesser->getStatusModule().changeStatusForce(0, m_moduleAccesser);
    wnLassoGetAltStatus(m_moduleAccesser)->unkDCFloat(m_moduleAccesser->getPostureModule().getScale());
    wnLassoGetAltStatus(m_moduleAccesser)->unkA4Int(6);
}

struct wnToonLinkHookShotActivator {
    static bool activate(wnSimple* weapon, soModuleAccesser* acc) { return wnToonLinkHookShot::activeArticle(weapon, acc); }
};

bool wnToonLinkHookShot::activeArticle(wnSimple* article, soModuleAccesser* acc) {
    soResourceModule& resources = acc->getResourceModule();
    s32 founderTaskId = acc->getStageObject().m_taskId;
    article->activate(founderTaskId, resources.getResourceIdAccesser()->getBinResId(),
                      static_cast<ftToonLinkData*>(g_ftCommonDataAccesser.getData(Fighter_ToonLink))->m_hookshotTipData,
                      true, false, Vec3f(0.0f, 0.0f, 0.0f), 0xFFFF, 0xFFFF, 0, true, false, -1, 0, false, 2, 0, false);
    return true;
}

template <class PoolTL, class AssignTL, class KindInfo, class Extra>
template <int S, int L>
inline soArticle* soArticleMediatorImpl<PoolTL, AssignTL, KindInfo, Extra>::generateSlot(soModuleAccesser* acc, const soIntToType<S>&, const soIntToType<L>&) {
    soArticleDeactivateChecker checker;
    wnSimple* weapon = m_pools.find(checker, soIntToType<0>());
    if (weapon == NULL) {
        weapon = static_cast<wnSimple*>(checker.getCandidate());
        if (weapon == NULL) {
            return wnGetNullArticle();
        }
        weapon->deactivateArticle();
    }
    if (wnToonLinkHookShotActivator::activate(weapon, acc) == true) {
        return &static_cast<soArticle&>(*weapon);
    }
    return wnGetNullArticle();
}

template <class PoolTL, class AssignTL, class KindInfo, class Extra>
template <int S, int L>
inline bool soArticleMediatorImpl<PoolTL, AssignTL, KindInfo, Extra>::isGeneratableSlot(const soIntToType<S>&, const soIntToType<L>&) {
    bool allActive;
    s32 i;
    for (i = 0; i < 1; ++i) {
        if (static_cast<soArticle&>(*m_pools.getSub().getInstanceAt(i)).isActiveArticle() == false) {
            allActive = false;
            goto done;
        }
    }
    allActive = true;
done:
    return allActive == false;
}

template <class PoolTL, class AssignTL, class KindInfo, class Extra>
template <int S, int L>
inline s32 soArticleMediatorImpl<PoolTL, AssignTL, KindInfo, Extra>::getActiveNumSlot(const soIntToType<S>&, const soIntToType<L>&) {
    wnArticleSlotCounter counter;
    counter.m_isActive = wnArticleIsActive;
    counter.m_activeNum = 0;
    counter.m_inactiveNum = 0;
    for (s32 i = 0; i < 1; ++i) {
        wnArticleSlotCounter* c = &counter;
        if (c->m_isActive(&static_cast<soArticle&>(*m_pools.getSub().getInstanceAt(i))) == true) {
            ++c->m_activeNum;
        } else {
            ++c->m_inactiveNum;
        }
    }
    return counter.m_activeNum;
}

template <class PoolTL, class AssignTL, class KindInfo, class Extra>
soArticle* soArticleMediatorImpl<PoolTL, AssignTL, KindInfo, Extra>::generate(s32 articleId, soModuleAccesser* acc) {
    switch (articleId) {
    case 0: return generateSlot(acc, WN_ARTICLE_SLOT_TAGS);
    WN_ARTICLE_UNUSED_SLOTS_FROM_1(wnGetNullArticle())
    default: return wnGetNullArticle();
    }
}
template <class PoolTL, class AssignTL, class KindInfo, class Extra>
bool soArticleMediatorImpl<PoolTL, AssignTL, KindInfo, Extra>::isGeneratable(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return isGeneratableSlot(WN_ARTICLE_SLOT_TAGS);
    WN_ARTICLE_UNUSED_SLOTS_FROM_1(false)
    default: return false;
    }
}
template <class PoolTL, class AssignTL, class KindInfo, class Extra>
s32 soArticleMediatorImpl<PoolTL, AssignTL, KindInfo, Extra>::getActiveNum(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return getActiveNumSlot(WN_ARTICLE_SLOT_TAGS);
    WN_ARTICLE_UNUSED_SLOTS_FROM_1(0)
    default: return 0;
    }
}
template <class PoolTL, class AssignTL, class KindInfo, class Extra>
s32 soArticleMediatorImpl<PoolTL, AssignTL, KindInfo, Extra>::getGenerateMaxNum(s32 articleId) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    WN_ARTICLE_UNUSED_SLOTS_FROM_1(0)
    default: return 0;
    }
}
template <class PoolTL, class AssignTL, class KindInfo, class Extra>
bool soArticleMediatorImpl<PoolTL, AssignTL, KindInfo, Extra>::shoot(soModuleAccesser*, soArticle* article) {
    switch (article->getArticleId()) {
    case 0: return wnArticleSlotShoot<wnSimple>(article, WN_ARTICLE_SLOT_TAGS);
    WN_ARTICLE_UNUSED_SLOTS_FROM_1(true)
    default: return false;
    }
}
template <class PoolTL, class AssignTL, class KindInfo, class Extra>
void soArticleMediatorImpl<PoolTL, AssignTL, KindInfo, Extra>::deactivate() {
    for (s32 i = 0; i < 1; ++i) {
        if (!static_cast<soArticle&>(*m_pools.getSub().getInstanceAt(i)).setDeactivateDescendant()) return;
    }
}
template <class PoolTL, class AssignTL, class KindInfo, class Extra>
s32 soArticleMediatorImpl<PoolTL, AssignTL, KindInfo, Extra>::getMediateNum() { return 1; }
template <class PoolTL, class AssignTL, class KindInfo, class Extra>
void soArticleMediatorImpl<PoolTL, AssignTL, KindInfo, Extra>::setAutoRecycle(bool enabled) { m_autoRecycle = enabled; }
