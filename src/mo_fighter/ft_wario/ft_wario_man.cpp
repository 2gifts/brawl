#define FT_POOL_ROOT_NONPOLYMORPHIC
#define SO_GENERAL_WORK_BOUNDED_CLEAR
#define SO_INSTANCE_MANAGER_FULL_PROPERTY_DTOR_OUT_OF_LINE
#define FT_FIGHTER_ANIMCMD_LONG
#define WN_WEAPON_ANIMCMD_LONG
#define MT_VEC3F_CTOR_NOINLINE
#define FT_NOINLINE_SKIP_SHARED_DEFS
#define SO_ARRAY_SPLIT_VECTOR_CTOR
#define FT_NOINLINE_SEARCH_BUILDER
#define FT_REL_LINK_EXTERN
#define FT_WARIO_ARTICLE_POOLS
#define WN_WEAPON_BUILDER
#define WN_KINETIC_MEDIATOR_INLINE_DTOR
#define WN_KINETIC_GRAVITY_INLINE_DTOR
#define WN_KINETIC_GENERIC_IN_FIGHTER_TU
#define WN_KINETIC_GENERIC_BUILDER
#define WN_DAMAGE_ACTOR_INTERFACE
#include <ft/builder/ft_dol_array_list.h>
#undef WN_WEAPON_BUILDER
#define SO_INPUT_NULL_CTOR
#include <so/stageobject.h>
#include <ip/ip_null.h>
#define WN_WEAPON_BUILDER
#include <ft/ft_manager.h>
#include <ft/ft_class_info_impl.h>
#include <ft/wario/ft_wario_man_builder.h>
#include <so/so_kinetic_utility.h>
#include <ft/wario/ft_wario_common.h>
#include <ft/wario/ft_wario_man_extend_param_accesser.h>
#include <ft/wario/ft_wario_transactor.h>
#include <ft/wario/ft_wario_unk8.h>
#include <ft/ft_common_data_accesser.h>
#include <so/damage/so_damage.h>
#include <so/so_module_accesser.h>
#include <so/so_slow.h>
#include <so/so_value_accesser.h>
#include <ac/ac_anim_cmd_impl.h>
#include <types.h>


#define FT_BC ftWarioManBuildConfig
#include <ft/builder/ft_builder_noinline.h>

ftWarioManExtendParamAccesser g_ftWarioManExtendParamAccesser;
static ftWarioUnk8 s_unkTag0(0xff, 0);
static ftWarioUnk8 s_unkTag1(0xff, 1);
ftClassInfoImpl<Fighter_WarioMan, ftWarioMan> g_ftClassInfoWarioMan;

// Wario-Man's data extends the common fighter data with an area set and the model node conversion data.
struct ftWarioManData : ftData {
    soSet<soAreaData> additionalAreas; // +0x94
    u32** costumeNodeConvertData; // +0x9C
};

extern soStatusUniqProcess g_ftWarioStatusUniqProcessSpecialNOpen;
extern soStatusUniqProcess g_ftWarioStatusUniqProcessSpecialS;
extern soStatusUniqProcess g_ftWarioStatusUniqProcessSpecialHiStart;
extern soStatusUniqProcess g_ftWarioStatusUniqProcessSpecialLw;
extern soStatusUniqProcess g_ftWarioStatusUniqProcessSpecialNBite;
extern soStatusUniqProcess g_ftWarioStatusUniqProcessSpecialNBiteEnd;
extern soStatusUniqProcess g_ftWarioStatusUniqProcessSpecialNEatStart;
extern soStatusUniqProcess g_ftWarioStatusUniqProcessSpecialNEat;
extern soStatusUniqProcess g_ftWarioStatusUniqProcessSpecialSStart;
extern soStatusUniqProcess g_ftWarioStatusUniqProcessSpecialSDrive;
extern soStatusUniqProcess g_ftWarioStatusUniqProcessSpecialSWheelie;
extern soStatusUniqProcess g_ftWarioStatusUniqProcessSpecialSCommon;
extern soStatusUniqProcess g_ftWarioStatusUniqProcessSpecialSEscape;
extern soStatusUniqProcess g_ftWarioStatusUniqProcessSpecialSDown;
extern soStatusUniqProcess g_ftWarioStatusUniqProcessSpecialHiJump;

ftWarioMan::ftWarioMan(s32 entryId,
                       Heaps::HeapType instHeap,
                       Heaps::HeapType nwModelInstHeap,
                       Heaps::HeapType nwMotionInstHeap) :
    ftFighterBuilder<ftWarioManBuildConfig>(entryId, Fighter_WarioMan, instHeap, instHeap, nwMotionInstHeap),
    m_extendParam(reinterpret_cast<ftWarioManDataView*>(g_ftCommonDataAccesser.getData(Fighter_WarioMan))) {
    // Wario-Man keeps Wario's special move processes (the form shares the Waft and bike states).
    soStatusUniqProcess* processes[30] = {0};
    processes[0] = &g_ftWarioStatusUniqProcessSpecialNOpen;
    processes[1] = &g_ftWarioStatusUniqProcessSpecialS;
    processes[2] = &g_ftWarioStatusUniqProcessSpecialHiStart;
    processes[3] = &g_ftWarioStatusUniqProcessSpecialLw;
    processes[5] = &g_ftWarioStatusUniqProcessSpecialNOpen;
    processes[7] = &g_ftWarioStatusUniqProcessSpecialNBite;
    processes[8] = &g_ftWarioStatusUniqProcessSpecialNBite;
    processes[9] = &g_ftWarioStatusUniqProcessSpecialNBiteEnd;
    processes[10] = &g_ftWarioStatusUniqProcessSpecialNEatStart;
    processes[11] = &g_ftWarioStatusUniqProcessSpecialNEat;
    processes[12] = &g_ftWarioStatusUniqProcessSpecialNEat;
    processes[13] = &g_ftWarioStatusUniqProcessSpecialNEat;
    processes[14] = &g_ftWarioStatusUniqProcessSpecialNEat;
    processes[15] = &g_ftWarioStatusUniqProcessSpecialSStart;
    processes[17] = &g_ftWarioStatusUniqProcessSpecialSStart;
    processes[18] = &g_ftWarioStatusUniqProcessSpecialSDrive;
    processes[19] = &g_ftWarioStatusUniqProcessSpecialSWheelie;
    processes[20] = &g_ftWarioStatusUniqProcessSpecialSCommon;
    processes[21] = &g_ftWarioStatusUniqProcessSpecialSCommon;
    processes[22] = &g_ftWarioStatusUniqProcessSpecialSCommon;
    processes[23] = &g_ftWarioStatusUniqProcessSpecialSCommon;
    processes[24] = &g_ftWarioStatusUniqProcessSpecialSCommon;
    processes[25] = &g_ftWarioStatusUniqProcessSpecialSEscape;
    processes[26] = &g_ftWarioStatusUniqProcessSpecialSDown;
    processes[27] = &g_ftWarioStatusUniqProcessSpecialSCommon;
    processes[28] = &g_ftWarioStatusUniqProcessSpecialHiJump;
    m_moduleAccesser->getStatusModule().addRangeUniqProc(processes, 30);

    m_moduleAccesser->getAreaModule().addArea(&reinterpret_cast<ftWarioManData*>(m_extendParam)->additionalAreas);
    m_moduleAccesser->getModelModule().setNodeConvertData(reinterpret_cast<ftWarioManData*>(m_extendParam)->costumeNodeConvertData);
}



// Wario-Man (the Final Smash form of Wario). The fighter overrides forward to the
// Waft gauge / bike code that Wario shares with it (ftWarioCommon, in the melee module).

// LA-Float 0x13 is the time left of the transformation, LA-Flag 0x3d tells that the form is active.
enum {
    Work_Float_FormTime = 0x11000013,
    Work_Flag_FormActive = 0x1200003D,
    Work_Flag_FormEnding = 0x1200003E,
};

// BYTES: as in ftWario, ftWarioManKineticTransactor::changeKineticSub calls this getter out of line (`bl`) in the
// original; without the pragma MWCC expands it there (98.11%).
#pragma dont_inline on
ftWarioExtendParam* ftWarioMan::getExtendParam() {
    return &m_extendParam->m_param;
}
#pragma dont_inline reset

void ftWarioMan::onActivate() {
    g_ftWarioCommon.onActivate(m_moduleAccesser, &m_animObj, m_extendParam->m_param.bikeRider->remountCooldownFrames);
}

void ftWarioMan::onDeactivate() {
    g_ftWarioCommon.onDeactivate(m_moduleAccesser, &m_animObj);
}

void ftWarioMan::onStart(int startKind) {
    Fighter::onStart(startKind);
    soWorkManageModule& work = m_moduleAccesser->getWorkManageModule();
    work.setFloat(0.0f, Work_Float_FormTime);
    work.offFlag(Work_Flag_FormActive);
    m_moduleAccesser->getCollisionHitModule().setInvincibleGlobal(0);
    g_ftWarioCommon.onStart(m_moduleAccesser, startKind);
}

void ftWarioMan::toDead(Dead::Reason deadReason) {
    g_ftWarioCommon.toDead(m_moduleAccesser, deadReason);
    Fighter::toDead(deadReason);
}

void ftWarioMan::onDeadEnd() {
    g_ftWarioCommon.toChange(m_moduleAccesser, m_entryId, 0, 0);
    int entryId = m_entryId;
    ftManager* manager = g_ftManager;
    manager->setControllerRumble(entryId, 6, soValueAccesser::getConstantInt(m_moduleAccesser, 0x5A38, 0), 0, m_taskId);
    Fighter::onDeadEnd();
}

void ftWarioMan::notifyEventLink(soLinkEventArgs* args, soModuleAccesser* moduleAccesser, StageObject* sender, int unk4) {
    // The bike and the rider events are handled by the common code, except while Wario is on the Waft (0x116).
    if (moduleAccesser->getStatusModule().getStatusKind() == 0x116) {
        Fighter::notifyEventLink(args, moduleAccesser, sender, unk4);
    } else if (!g_ftWarioCommon.notifyEventLink(static_cast<ftWarioLinkEventArgs*>(args), moduleAccesser, sender, unk4)) {
        Fighter::notifyEventLink(args, moduleAccesser, sender, unk4);
    }
}

void ftWarioMan::notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser) {
    Fighter::notifyEventChangeStatus(statusKind, prevStatusKind, statusData, moduleAccesser);
    g_ftWarioCommon.notifyEventChangeStatus(statusKind, prevStatusKind, statusData, moduleAccesser);
}

void ftWarioMan::notifyEventOnDamage(soDamage* damage, bool unk1, soModuleAccesser* moduleAccesser) {
    soWorkManageModule& work = moduleAccesser->getWorkManageModule();
    if (work.isFlag(Work_Flag_FormActive)) {
        // A hit takes time off the transformation.
        float amount = damage->m_damageAdd * m_extendParam->m_manParam->damageToGauge;
        work.subFloat(amount, Work_Float_FormTime);
    }
    Fighter::notifyEventOnDamage(damage, unk1, moduleAccesser);
}

bool ftWarioMan::notifyEventAnimCmd(acAnimCmd* acmd, soModuleAccesser* moduleAccesser, s32 unk3) {
    s8 group = acmd->getGroup();
    if (!isObserv(group)) {
        return false;
    }
    // Animation command type 5 changes Wario-Man back into Wario (or the next fighter of the team).
    switch (acmd->getType()) {
    case 5:
        g_ftWarioCommon.toChange(moduleAccesser, m_entryId, 1, 0);
        return true;
    }
    return Fighter::notifyEventAnimCmd(acmd, moduleAccesser, unk3);
}

void ftWarioMan::setupChangeSucceedWork(void* changeSucceedWork) {
    Fighter::setupChangeSucceedWork(changeSucceedWork);
    g_ftWarioCommon.setupChangeSucceedWork(m_moduleAccesser, changeSucceedWork);
}

void ftWarioMan::changeSucceedCore(void* changeSucceedWork, int unk2) {
    Fighter::changeSucceedCore(changeSucceedWork, unk2);
    g_ftWarioCommon.changeSucceedCore(m_moduleAccesser, changeSucceedWork, unk2);
}

void ftWarioMan::change(void* unk1, int startKind) {
    onStart(startKind);
    ftWarioManParam* param = m_extendParam->m_manParam;
    // How long the transformation lasts in frames: HYPOTHESIS: the second term shortens it with a fighter constant.
    float time = 60.0f * param->durationSeconds;
    float constant = soValueAccesser::getConstantFloat(m_moduleAccesser, 0xDB2, 0);
    time -= constant * param->unk4;
    m_moduleAccesser->getWorkManageModule().setFloat(time, Work_Float_FormTime);
    m_moduleAccesser->getWorkManageModule().onFlag(Work_Flag_FormActive);
    changeSucceedCore(unk1, 0x130);
}

void ftWarioMan::processUpdate() {
    Fighter::processUpdate();
    g_ftWarioCommon.processUpdate(m_extendParam->m_param.specialLw, m_moduleAccesser, &m_animObj);
    soWorkManageModule& work = m_moduleAccesser->getWorkManageModule();
    if (work.isFlag(Work_Flag_FormActive)) {
        // The form runs out one frame at a time; the end warning starts at a gauge level.
        work.subFloat(1.0f, Work_Float_FormTime);
        if (!work.isFlag(Work_Flag_FormEnding)) {
            ftWarioManParam* const& manParam = m_extendParam->m_manParam;
            float time = work.getFloat(Work_Float_FormTime);
            if (time < manParam->unkC) {
                work.onFlag(Work_Flag_FormEnding);
                m_moduleAccesser->getEffectModule().reqCommon(0x25, 0.0f);
            }
        }
    }
    if (m_moduleAccesser->getEffectModule().isExistCommon(1)) {
        m_moduleAccesser->getEffectModule().removeCommon(1);
    }
}

void ftWarioMan::processFixPosition() {
    Fighter::processFixPosition();
    soWorkManageModule& work = m_moduleAccesser->getWorkManageModule();
    soStatusModule& status = m_moduleAccesser->getStatusModule();
    // The form is over: leave it with status 0x116.
    if (soSlow::getInstance()->isAdjust() && work.isFlag(Work_Flag_FormActive) &&
        work.getFloat(Work_Float_FormTime) < 0.0f && status.getStatusKind() != 0x116) {
        status.changeStatusRequest(0x116, m_moduleAccesser);
    }
}


// BYTES: as in ftWario, the local static is addressed separately from the pooled BSS base.
#pragma pool_data off
void ftWarioMan::notifyEventCollisionSearch(soCollisionLog* log, soModuleAccesser* acc) {
    static ftWarioTransactor transactor;
    static_cast<ftKirbyCopyAbilityProcess&>(transactor).notifyEventCollisionSearch(log, acc);
    Fighter::notifyEventCollisionSearch(log, acc);
}
#pragma pool_data reset

// ---- Wario-Man's article holder, builder, and mediator (the bike only; Wario's in ft_wario.cpp) --------------------

#include <ft/builder/ft_builder_article.h>

struct ftWarioManArticleKind : wnArticleKindInfo {
    ftKind getSubKind() const { return static_cast<ftKind>(subKind); }
    ftWarioManArticleKind() {
        kind = 0;
        subKind = Fighter_WarioMan;
    }
};

extern "C" void* fn_27_14948C(const ftCommonDataAccesser* accesser, s32 subKind, bool* resourceGroup);

template <>
inline wnInstanceHolder<wnWarioBike, ftWarioManArticleKindInfo, soIntToType<0> >::wnInstanceHolder(soModuleAccesser* acc) :
    m_instance(0, ftArticleBuildInfo(ftWarioManArticleKind(), &acc->getHeapModule()),
               static_cast<const wnWarioBikeData*>(fn_27_14948C(&g_ftCommonDataAccesser,
                                                               ftWarioManArticleKind().getSubKind(),
                                                               &ftArticleDataFlags().get().resourceGroup))) { }

#pragma dont_inline on
template <class Mediator, int N>
soGenerateArticleManageModuleBuilder<Mediator, N>::~soGenerateArticleManageModuleBuilder() { }
template <class Mediator, int N>
soGenerateArticleManageModuleBuilder<Mediator, N>::soGenerateArticleManageModuleBuilder(soModuleAccesser* acc) :
    m_articles(0), m_observers(N, 0), m_mediator(acc), m_module(acc, &m_articles, m_mediator.getMediator(), &m_observers) { }
template soGenerateArticleManageModuleBuilder<ftWarioManArticleMediator, 5>::~soGenerateArticleManageModuleBuilder();
template soGenerateArticleManageModuleBuilder<ftWarioManArticleMediator, 5>::soGenerateArticleManageModuleBuilder(soModuleAccesser*);
template <class Mediator>
soSelectInstanceHolder<Mediator, soArticleMediatorNull>::~soSelectInstanceHolder() { }
template soSelectInstanceHolder<ftWarioManArticleMediator, soArticleMediatorNull>::~soSelectInstanceHolder();
template <class PoolList, class Founder>
soArticleMediatorImpl<PoolList, Founder>::~soArticleMediatorImpl() { }
#pragma dont_inline off

template <class PoolList, class Founder>
s32 soArticleMediatorImpl<PoolList, Founder>::getMediateNum() { return 1; }

template <class PoolList, class Founder>
void soArticleMediatorImpl<PoolList, Founder>::setAutoRecycle(bool enabled) { m_autoRecycle = enabled; }

template <class Level, class W, int N, class Mediator, int S, int L>
inline s32 ftWarioManSlotActiveNum(Mediator* mediator, const soIntToType<S>&, const soIntToType<L>&) {
    wnArticleSlotCounter counter;
    counter.m_isActive = wnArticleIsActive;
    counter.m_activeNum = 0;
    counter.m_inactiveNum = 0;
    for (s32 i = 0; i < N; ++i) {
        wnArticleSlotCounter* c = &counter;
        if (c->m_isActive(&static_cast<soArticle&>(*static_cast<Level&>(mediator->getPools()).getSub().getInstanceAt(i))) == true) {
            ++c->m_activeNum;
        } else {
            ++c->m_inactiveNum;
        }
    }
    return counter.m_activeNum;
}

template <class Level, int N, class Mediator, int S, int L>
inline bool ftWarioManSlotIsGeneratable(Mediator* mediator, const soIntToType<S>&, const soIntToType<L>&) {
    bool allActive;
    s32 i;
    for (i = 0; i < N; ++i) {
        if (static_cast<soArticle&>(*static_cast<Level&>(mediator->getPools()).getSub().getInstanceAt(i)).isActiveArticle() == false) {
            allActive = false;
            goto done;
        }
    }
    allActive = true;
done:
    return allActive == false;
}

// HYPOTHESIS: pool-level tag parameter matches the one-byte zero temporary in native generate().
template <class W, class Level, class Predicate, int Tag>
inline W* ftWarioManFindInPool(Level& pool, Predicate& checker, const soIntToType<Tag>&) {
    return pool.getSub().find(checker);
}

template <class Activator, class W, class Level, int S, int L>
inline soArticle* ftWarioManSlotGenerate(Level& pool, soModuleAccesser* acc, const soIntToType<S>&, const soIntToType<L>&) {
    soArticleDeactivateChecker checker;
    W* weapon = ftWarioManFindInPool<W>(pool, checker, soIntToType<0>());
    if (weapon == NULL) {
        weapon = static_cast<W*>(checker.getCandidate());
        if (weapon == NULL) {
            return wnGetNullArticle();
        }
        weapon->deactivateArticle();
    }
    if (Activator::activeArticle(weapon, acc) == true) {
        return &static_cast<soArticle&>(*weapon);
    }
    return wnGetNullArticle();
}

struct ftWarioManBikeActivator {
    static bool activeArticle(wnWarioBike* weapon, soModuleAccesser* acc) {
        return g_ftWarioCommon.activeArticle(weapon, acc);
    }
};

#define FT_WARIO_MAN_POOL_BIKE static_cast<ftWarioManBikePool&>(m_pools).getSub()

#define FT_WARIO_MAN_UNUSED_SLOTS(value) \
    WN_ARTICLE_UNUSED_SLOT(1, value) WN_ARTICLE_UNUSED_SLOT(2, value) WN_ARTICLE_UNUSED_SLOT(3, value) \
    WN_ARTICLE_UNUSED_SLOT(4, value) WN_ARTICLE_UNUSED_SLOT(5, value) WN_ARTICLE_UNUSED_SLOT(6, value) \
    WN_ARTICLE_UNUSED_SLOT(7, value) WN_ARTICLE_UNUSED_SLOT(8, value) WN_ARTICLE_UNUSED_SLOT(9, value) \
    WN_ARTICLE_UNUSED_SLOT(10, value) WN_ARTICLE_UNUSED_SLOT(11, value) WN_ARTICLE_UNUSED_SLOT(12, value) \
    WN_ARTICLE_UNUSED_SLOT(13, value) WN_ARTICLE_UNUSED_SLOT(14, value) WN_ARTICLE_UNUSED_SLOT(15, value) \
    WN_ARTICLE_UNUSED_SLOT(16, value)

template <class PoolList, class Founder>
void soArticleMediatorImpl<PoolList, Founder>::deactivate() {
    for (s32 i = 0; i < 1; ++i) {
        wnWarioBike* weapon = FT_WARIO_MAN_POOL_BIKE.getInstanceAt(i);
        if (!static_cast<soArticle&>(*weapon).setDeactivateDescendant()) {
            return;
        }
    }
}

template <class PoolList, class Founder>
s32 soArticleMediatorImpl<PoolList, Founder>::getGenerateMaxNum(s32 articleId) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    FT_WARIO_MAN_UNUSED_SLOTS(0)
    default: return 0;
    }
}

template <class PoolList, class Founder>
s32 soArticleMediatorImpl<PoolList, Founder>::getActiveNum(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return ftWarioManSlotActiveNum<ftWarioManBikePool, wnWarioBike, 1>(this, WN_ARTICLE_SLOT_TAGS);
    FT_WARIO_MAN_UNUSED_SLOTS(0)
    default: return 0;
    }
}

template <class PoolList, class Founder>
bool soArticleMediatorImpl<PoolList, Founder>::isGeneratable(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return ftWarioManSlotIsGeneratable<ftWarioManBikePool, 1>(this, WN_ARTICLE_SLOT_TAGS);
    FT_WARIO_MAN_UNUSED_SLOTS(false)
    default: return false;
    }
}

template <class PoolList, class Founder>
soArticle* soArticleMediatorImpl<PoolList, Founder>::generate(s32 articleId, soModuleAccesser* acc) {
    switch (articleId) {
    case 0: return ftWarioManSlotGenerate<ftWarioManBikeActivator, wnWarioBike>(static_cast<ftWarioManBikePool&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    FT_WARIO_MAN_UNUSED_SLOTS(wnGetNullArticle())
    default: return wnGetNullArticle();
    }
}

template <class PoolList, class Founder>
bool soArticleMediatorImpl<PoolList, Founder>::shoot(soModuleAccesser*, soArticle* article) {
    switch (article->getArticleId()) {
    case 0: return wnArticleSlotShoot<wnWarioBike>(article, WN_ARTICLE_SLOT_TAGS);
    FT_WARIO_MAN_UNUSED_SLOTS(true)
    default: return false;
    }
}

template class soArticleMediatorImpl<ftWarioManArticleList, ftWarioMan>;

// Standard modes use the common fighter dispatcher. Every custom request runs preprocessing; only the five
// recognized modes re-enable outside energy (as ftWarioKineticTransactor).
void ftWarioManKineticTransactor::changeKinetic(int mode, void* pools, soModuleAccesser* acc) {
    if (mode <= 0x63) {
        ftKineticTransactor::changeKinetic(mode, pools, acc);
        return;
    }
    Vec2f speed = ftKineticTransactHelper::preHelpProcess(acc, true, true);
    switch (mode) {
    case 0x64: {
        bool result = false;
        changeKineticSub(&result, pools, &speed, acc);
        break;
    }
    case 0x65: ftKineticTransactor::changeKineticHook(soIntToType<0x65>(), pools, acc); break;
    case 0x66: ftKineticTransactor::changeKineticHook(soIntToType<0x66>(), pools, acc); break;
    case 0x67: ftKineticTransactor::changeKineticHook(soIntToType<0x67>(), pools, acc); break;
    case 0x68: ftKineticTransactor::changeKineticHook(soIntToType<0x68>(), pools, acc); break;
    default:
        return;
    }
    ftKineticTransactor::enableOutsideEnergy(acc);
}

// Mode 0x64 keeps the vertical speed in Gravity and the horizontal speed in Stop, enables Damage, and installs
// the bike rider's gravity tuning (as Wario's).
void ftWarioManKineticTransactor::changeKineticSub(bool*, void*, Vec2f* speed, soModuleAccesser* acc) {
    Vec2f initialSpeed = *speed;
    Vec2f gravitySpeed;
    float verticalSpeed = initialSpeed.m_y;
    gravitySpeed.m_x = 0.0f;
    gravitySpeed.m_y = verticalSpeed;
    soKineticUtility::resetEnableEnergy(1, acc, 0, &gravitySpeed, &Vec3f(0.0f, 0.0f, 0.0f));
    Vec2f stopSpeed;
    stopSpeed.m_x = initialSpeed.m_x;
    stopSpeed.m_y = 0.0f;
    soKineticUtility::resetEnableEnergy(3, acc, 6, &stopSpeed, &Vec3f(0.0f, 0.0f, 0.0f));
    acc->getKineticModule().getEnergy(4)->enable();
    ftWarioMan& fighter = dynamic_cast<ftWarioMan&>(acc->getStageObject());
    ftWarioBikeRiderParam* param = fighter.getExtendParam()->bikeRider;
    ftKineticEnergyGravity& gravity = dynamic_cast<ftKineticEnergyGravity&>(
        *acc->getKineticModule().getEnergy(1));
    gravity.m_gravity = -param->gravity;
    gravity.unk1C = param->unk4;
}
