// The unit links byte-identical. MWCC emits weak functions, type information and vtables in an order that follows the class
// definitions and the first uses, so the include order (ft/builder/ft_class_order.h), the place of the globals and the
// FT_LINK_ORDER forms of the shared headers are all part of the match.
// The template sweep at the end of the unit visits the class templates last declared first (native order: the
// parameter accesser, the kinetic mediator, the article mediator, the fighter builder, the pool sub).
template <typename Info, typename Next> class soInstancePoolSub;
template <typename Transactor> class soKineticUpdateEnergyHolderHelper;
template <class T> class soArrayFixed;
template <typename BC> class ftFighterBuilder;
template <class PoolList, class AssignmentList, class KindInfo, class Extra> class soArticleMediatorImpl;
template <typename List, typename Transactors> class soKineticMediatorImpl;
#define FT_REL_LINK_EXTERN // BYTES: the fighter REL calls the sora_melee copies of the event-unit and instance-manager constructors (no weak copies here)
// BYTES: the shared vectors live in sora_melee: their constructors, destructors and members are called there, so this unit
// defines none of them (no weak copies, no vtables).
#define SO_ARRAY_VECTOR_PRIMARY_EXTERN
#define SO_ARRAY_EXTERNAL_ABSTRACT_AT
#define SO_ARRAY_EXTERNAL_ABSTRACT_CLEAR
#define SO_ARRAY_EXTERNAL_VECTOR_IS_FULL
#define FT_POOL_ROOT_NONPOLYMORPHIC
#define SO_GENERAL_WORK_BOUNDED_CLEAR
#define SO_INSTANCE_MANAGER_FULL_PROPERTY_DTOR_OUT_OF_LINE
#define FT_SOUND_GENERATOR_DTOR_NOINLINE
#define SO_ARRAY_SPLIT_VECTOR_CTOR
#define FT_MODULE_ACCESSER_BUILDER_BASE_BUILD_DATA // BYTES: the original pool keeps 20.0f from the weak getSlopeAngleLimit copy the linker drops (ft/builder/ft_module_accesser_builder.h)
#define FT_BUILDER_HELPERS_WEAK // BYTES: the builder helpers are weak copies inside the destructor tree (ft/builder/ft_builder_noinline.h)
#define FT_LINK_ARTICLE_POOLS
#define FT_DISGUISE_NULL_ENTRIES_INLINE // BYTES, link order: ft/builder/ft_builder_animcmd.h
// The article pools, the kinetic mediator and the team and kinetic module destructors in the original's form (RTTI names,
// weak copies): wn/wn_article_pool.h, ft/builder/ft_builder_kinetic.h, so/team/so_team.h, so/kinetic/so_kinetic_module_impl.h.
#define WN_ARTICLE_POOL_INSTANCE_NAMES
#define SO_ARRAY_LINE_HIERARCHY_RENAMED
#define FT_KINETIC_MEDIATOR_TEMPLATE_NAME
#define SO_LINE_INVERT_HIERARCHY_IMPLICIT_DTOR
#define FT_KINETIC_MEDIATOR_T_TEMPLATE_NAME
#define FT_KINETIC_MEDIATOR_T_OUT_OF_CLASS
#define SO_LINE_INVERT_HIERARCHY_CLEAR_SPEED
#define SO_TEAM_DTOR_WEAK
#define SO_KINETIC_MODULE_IMPL_DTOR_WEAK
#define FT_ARTICLE_KIND_INFO ftPikachuArticleKindInfo
#define WN_KINETIC_MEDIATOR_INLINE_DTOR
#define FT_WEAK_KINETIC_ENERGY_DTOR
#define FT_FIGHTER_ANIMCMD_LONG
#define WN_WEAPON_ANIMCMD_LONG
#define SO_KINETIC_ENERGY_INLINE_CTOR
#define SO_KINETIC_ENERGY_ABSTRACT
#define FT_TEAM_TYPED_INTERFACE
#define SO_KINETIC_ROTATION_FIELDWISE_ZERO
#define WN_PARAM_ACCESSER_INLINE_DTOR
#define FT_KINETIC_GENERIC_DTOR_INLINE
#define FT_LINK_ORDER // BYTES: the shared headers in the form that gives the order of the original (ft/builder/ft_class_order.h)
#include <ft/builder/ft_class_order.h>
#include <ft/builder/ft_dol_array_list.h>
#include <ft/pikachu/ft_pikachu.h>
// BYTES: the original REL keeps the parameter accesser's weak copies (Ex setup and destructor) that nothing references.
#pragma force_active on
#include <ft/pikachu/ft_pikachu_extend_param_accesser.h>
#pragma force_active reset
#include <ft/ft_class_info_impl.h>
#include <ft/ft_kinetic_energy.h>
#include <ft/ft_kinetic_energy_controller.h>
#include <ft/ft_owner.h>
#include <ft/ft_resource_id_accesser_impl.h>
#include <ft/ft_common_data_accesser.h>
#include <ft/builder/ft_builder_animcmd.h>
#include <ft/builder/ft_builder_article.h>
#include <ft/pikachu/ft_pikachu_status_uniq_process.h>
#include <ft/pikachu/ft_pikachu_transactor.h>
#include <so/article/so_generate_article_manage_module.h>
#include <so/so_value_accesser.h>
#include <wn/wn_article_pool.h>

// Quick Attack aim: the controller energy takes the stick speed. The other modes keep a dead flag and update normally.
// Defined before the builder instantiations so the call inlines into updateEnergy.
inline void ftPikachuEnergyModeUpdate<0x64, ftKineticEnergyController>::update(ftKineticEnergyController* energy, soModuleAccesser* acc) {
    volatile bool dead = false;
    bool passed = false;
    ftPikachuKineticTransactor::updateEnergySub(energy, &passed, acc);
}

#undef WN_ARTICLE_NATIVE_BUILDERS
#define FT_BC ftPikachuBuildConfig
#include <ft/builder/ft_builder_noinline.h>

// The articles' sound builder teardown inlines this empty destructor (same form as ft_pit.cpp and ft_snake.cpp).
inline soSound3dGeneratorAccesserImpl::~soSound3dGeneratorAccesserImpl() { }

inline soStatusModuleImpl::~soStatusModuleImpl() { }

// ftManager::setParamPattern selects the shared parameter-table variation.
extern int g_soValueVariation;
inline int soValueAccesser::getValueVariation() { return g_soValueVariation; }

// MATCH-ONLY: never emitted. The original writes ftClassInfo's type information with the class vtables, ahead of everything
// else; some inline function of the original header uses it (a cast is the only use found that has this effect).
static inline ftClassInfo* ftPikachuNameClassInfo(soNullable* info) { return dynamic_cast<ftClassInfo*>(info); }

// MATCH-ONLY: an inline function in a header of the original casts a stage object to the article class; the cast puts the type
// names of the article among the first data of the unit (link order).
static inline Weapon& ftPikachuArticleOwner(StageObject& object) { return dynamic_cast<Weapon&>(object); }

ftPikachuExtendParamAccesser g_ftPikachuExtendParamAccesser;

ftClassInfoImpl<Fighter_Pikachu, ftPikachu> g_ftClassInfoPikachu;

extern "C" {
extern soStatusUniqProcess g_ftPikachuStatusUniqProcessSpecialThunderJolt;
}

// BYTES, link order: as an inline specialization the null array's getter (and pushRange) comes out ahead of the select
// holder's destructor.
template <>
inline soArrayNull<const acAnimCmdConv*>* soAnimCmdNullArrayHolder::getInstance() {
    static soArrayNull<const acAnimCmdConv*> instance;
    return &instance;
}

// ---- the article holders --------------------------------------------------------------------------------------------
// What the constructor of one of the articles is given: the kind record of the owner (kind 0, sub kind Pikachu, copied into the
// descriptor), the heap module and the data block of the fighter kind.
struct ftPikachuArticleKind : wnArticleKindInfo {
    ftPikachuArticleKind() {
        kind = 0;
        subKind = Fighter_Pikachu;
    }
    s32 getSubKind() const { return subKind; }
};

// The data blocks of the articles come from the common data accessor of sora_melee (only declared here).

FT_DEFINE_ARTICLE_HOLDER(inline, wnPikachuThunderJolt, wnPikachuThunderJoltData, 0, ftPikachuArticleKind, getWeaponData30)
FT_DEFINE_ARTICLE_HOLDER_MEMBER(inline, wnPikachuCloud, const wnPikachuCloudData, 1, ftPikachuArticleKind, getWeaponData<wnPikachuCloudData>)
FT_DEFINE_ARTICLE_HOLDER_MEMBER(inline, wnPikachuVortex, const wnPikachuVortexData, 2, ftPikachuArticleKind, getWeaponData<wnPikachuVortexData>)
FT_DEFINE_ARTICLE_HOLDER(inline, wnPikachuThunderJolt2, wnPikachuThunderJolt2Data, 3, ftPikachuArticleKind, getWeaponData31)

ftPikachu::ftPikachu(s32 entryId,
                 Heaps::HeapType instHeap,
                 Heaps::HeapType nwModelInstHeap,
                 Heaps::HeapType nwMotionInstHeap) :
    ftFighterBuilder<ftPikachuBuildConfig>(entryId,
                                         Fighter_Pikachu,
                                         instHeap,
                                         nwModelInstHeap,
                                         nwMotionInstHeap),
    m_data(g_ftCommonDataAccesser.getData(Fighter_Pikachu)) {
    // Register the status processes in action order.
    soStatusUniqProcess* processes[14];
    processes[0] = &g_ftPikachuStatusUniqProcessSpecialThunderJolt;
    processes[1] = &g_ftPikachuStatusUniqProcessSpecialSkullBash;
    processes[2] = &g_ftPikachuStatusUniqProcessSpecialQuickAttackStart;
    processes[3] = &g_ftPikachuStatusUniqProcessSpecialThunder;
    processes[4] = &g_ftPikachuStatusUniqProcessSpecialVortexStart;
    processes[5] = &g_ftPikachuStatusUniqProcessSpecialQuickAttackWarp;
    processes[6] = &g_ftPikachuStatusUniqProcessSpecialQuickAttackEnd;
    processes[7] = &g_ftPikachuStatusUniqProcessSpecialSkullBashHold;
    processes[8] = &g_ftPikachuStatusUniqProcessSpecialSkullBashWeak;
    processes[9] = &g_ftPikachuStatusUniqProcessSpecialSkullBashAttack;
    processes[10] = &g_ftPikachuStatusUniqProcessSpecialSkullBashEnd;
    processes[11] = &g_ftPikachuStatusUniqProcessSpecialThunderHit;
    processes[12] = &g_ftPikachuStatusUniqProcessSpecialVortexAttack;
    processes[13] = &g_ftPikachuStatusUniqProcessSpecialVortexEnd;
    m_moduleAccesser->getStatusModule().addRangeUniqProc(processes, 14);
}

void ftPikachu::onActivate() {
    m_moduleAccesser->getWorkManageModule().setInt(0, 0x10000042);
}

void ftPikachu::notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser) {
    Fighter::notifyEventChangeStatus(statusKind, prevStatusKind, statusData, moduleAccesser);
    if (prevStatusKind == 0x2c) {
        moduleAccesser->getEffectModule().killAll(2, true, true);
    }
}

void ftPikachu::notifyEventCollisionAttackFighter(soCollisionLog* collisionLog, soModuleAccesser* moduleAccesser) {
    switch (moduleAccesser->getStatusModule().getStatusKind()) {
    case 0x11b:
        ftPikachuStatusUniqProcessSpecialSkullBashAttack::stop(moduleAccesser);
        break;
    }
}

void** ftPikachu::getExtendParam() { return m_data->extendParam; }

// The Thunder block of the common fighter data.
void* ftPikachu::getThunderParam() {
    return g_ftCommonDataAccesser.getData(Fighter_Pikachu)->extendParam[3];
}

// The Thunder Jolt starts through the transactor of the fighter with the effect resource of the fighter.
// BYTES: the instance is the shared holder's weak static: it comes after the null array's in .bss.
bool ftPikachu::activeArticle(wnPikachuThunderJolt* weapon, soModuleAccesser* acc) {
    return soSingletonHolder<ftPikachuTransactor>::getInstance()->activeArticle(weapon, acc, acc->getResourceModule().getResourceIdAccesser()->getEtcResId());
}

// The cloud of Thunder starts at the fighter and is remembered in the fighter's work area.
bool ftPikachu::activeArticle(wnPikachuCloud* weapon, soModuleAccesser* acc) {
    // BYTES: declare the saved ID before the other persistent locals.
    s32 founderTaskId;
    ftPikachu& pikachu = dynamic_cast<ftPikachu&>(acc->getStageObject());
    founderTaskId = pikachu.m_taskId;
    int team = pikachu.getOwner()->getTeam();
    Vec3f position = acc->getPostureModule().getPos();
    int etcResId = acc->getResourceModule().getResourceIdAccesser()->getEtcResId();
    weapon->activate(founderTaskId, team, &position, etcResId, &pikachu);
    pikachu.rec_cloud_pointer(weapon);
    return false;
}

// The Final Smash vortex: the fighter's work area keeps the article's task, the vortex starts at the fighter.
bool ftPikachu::activeArticle(wnPikachuVortex* weapon, soModuleAccesser* acc) {
    // BYTES: the task id is declared before the cast so it keeps r30 and the fighter keeps r29.
    s32 founderTaskId;
    Fighter& fighter = dynamic_cast<Fighter&>(acc->getStageObject());
    acc->getWorkManageModule().setInt(weapon->m_taskId, 0x20000003);
    founderTaskId = fighter.m_taskId;
    int finalResId = dynamic_cast<ftResourceIdAccesserImpl&>(*acc->getResourceModule().getResourceIdAccesser()).getFinalResId();
    int team = fighter.getOwner()->getTeam();
    Vec3f position;
    position = acc->getPostureModule().getPos();
    weapon->activate(founderTaskId, finalResId, team, &Vec3f(position));
    return true;
}

void ftPikachu::rec_cloud_pointer(wnPikachuCloud* cloud) {
    m_moduleAccesser->getWorkManageModule().setInt(reinterpret_cast<int>(cloud), 0x10000043);
}

void ftPikachu::rec_cloud_pointer1(soModuleAccesser* acc, wnPikachuCloud* cloud) {
    acc->getWorkManageModule().setInt(reinterpret_cast<int>(cloud), 0x10000043);
}

wnPikachuCloud* ftPikachu::get_cloud_pointer(soModuleAccesser* acc) {
    return reinterpret_cast<wnPikachuCloud*>(acc->getWorkManageModule().getInt(0x10000043));
}

// ftPikachu::notify_thunder_reflect / adjust_camera_subject: forward this+0x60 to the thunder-hit process handlers.
void ftPikachu::notify_thunder_reflect() { ftPikachuStatusUniqProcessSpecialThunderHit::notifyReflect(m_moduleAccesser); }

void ftPikachu::adjust_camera_subject(soCameraModule* source) { ftPikachuStatusUniqProcessSpecialVortexAttack::adjust_camera_subject(m_moduleAccesser, source); }

// ---- the article mediator -------------------------------------------------------------------------------------------
// Slots: 0 Thunder Jolt (3), 1 the cloud of Thunder (2), 2 the vortex of Volt Tackle, 3 the second stage of the Thunder Jolt (3);
// 4..16 unused.
#define FT_PIKACHU_UNUSED_SLOTS(value) \
    WN_ARTICLE_UNUSED_SLOT(4, value) WN_ARTICLE_UNUSED_SLOT(5, value) WN_ARTICLE_UNUSED_SLOT(6, value) \
    WN_ARTICLE_UNUSED_SLOT(7, value) WN_ARTICLE_UNUSED_SLOT(8, value) WN_ARTICLE_UNUSED_SLOT(9, value) \
    WN_ARTICLE_UNUSED_SLOT(10, value) WN_ARTICLE_UNUSED_SLOT(11, value) WN_ARTICLE_UNUSED_SLOT(12, value) \
    WN_ARTICLE_UNUSED_SLOT(13, value) WN_ARTICLE_UNUSED_SLOT(14, value) WN_ARTICLE_UNUSED_SLOT(15, value) \
    WN_ARTICLE_UNUSED_SLOT(16, value)

template <class W> struct ftPikachuArticleActivator;
template <> struct ftPikachuArticleActivator<wnPikachuThunderJolt> {
    static bool activate(wnPikachuThunderJolt* weapon, soModuleAccesser* acc) { return ftPikachu::activeArticle(weapon, acc); }
};
template <> struct ftPikachuArticleActivator<wnPikachuCloud> {
    static bool activate(wnPikachuCloud* weapon, soModuleAccesser* acc) { return ftPikachu::activeArticle(weapon, acc); }
};
template <> struct ftPikachuArticleActivator<wnPikachuVortex> {
    static bool activate(wnPikachuVortex* weapon, soModuleAccesser* acc) { return ftPikachu::activeArticle(weapon, acc); }
};
template <> struct ftPikachuArticleActivator<wnPikachuThunderJolt2> {
    static bool activate(wnPikachuThunderJolt2* weapon, soModuleAccesser* acc) { return wnPikachuThunderJolt::activeArticle(weapon, acc); }
};

// Defined in the order of the original code.
template <class AssignmentList, class KindInfo, class Extra>
soArticle* soArticleMediatorImpl<ftPikachuArticleList, AssignmentList, KindInfo, Extra>::generate(s32 articleId, soModuleAccesser* acc) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerate<ftPikachuArticleActivator<wnPikachuThunderJolt> >(static_cast<ftPikachuThunderJoltLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerate<ftPikachuArticleActivator<wnPikachuCloud> >(static_cast<ftPikachuCloudLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotGenerate<ftPikachuArticleActivator<wnPikachuVortex> >(static_cast<ftPikachuVortexLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 3: return wnArticleSlotGenerate<ftPikachuArticleActivator<wnPikachuThunderJolt2> >(static_cast<ftPikachuThunderJolt2Level&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    FT_PIKACHU_UNUSED_SLOTS(wnGetNullArticle())
    default: return wnGetNullArticle();
    }
}

template <class AssignmentList, class KindInfo, class Extra>
bool soArticleMediatorImpl<ftPikachuArticleList, AssignmentList, KindInfo, Extra>::isGeneratable(soModuleAccesser* acc, s32 articleId) {
    switch (articleId) {
    case 0: return isGeneratableSlot<ftPikachuThunderJoltLevel>(WN_ARTICLE_SLOT_TAGS);
    case 1: return isGeneratableSlot<ftPikachuCloudLevel>(WN_ARTICLE_SLOT_TAGS);
    case 2: return isGeneratableSlot<ftPikachuVortexLevel>(WN_ARTICLE_SLOT_TAGS);
    case 3: return isGeneratableSlot<ftPikachuThunderJolt2Level>(WN_ARTICLE_SLOT_TAGS);
    FT_PIKACHU_UNUSED_SLOTS(false)
    default: return false;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftPikachuArticleList, AssignmentList, KindInfo, Extra>::getActiveNum(soModuleAccesser* acc, s32 articleId) {
    switch (articleId) {
    case 0: return getActiveNumSlot<ftPikachuThunderJoltLevel>(WN_ARTICLE_SLOT_TAGS);
    case 1: return getActiveNumSlot<ftPikachuCloudLevel>(WN_ARTICLE_SLOT_TAGS);
    case 2: return getActiveNumSlot<ftPikachuVortexLevel>(WN_ARTICLE_SLOT_TAGS);
    case 3: return getActiveNumSlot<ftPikachuThunderJolt2Level>(WN_ARTICLE_SLOT_TAGS);
    FT_PIKACHU_UNUSED_SLOTS(0)
    default: return 0;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftPikachuArticleList, AssignmentList, KindInfo, Extra>::getGenerateMaxNum(s32 articleId) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerateMaxNum(3, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerateMaxNum(2, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    case 3: return wnArticleSlotGenerateMaxNum(3, WN_ARTICLE_SLOT_TAGS);
    FT_PIKACHU_UNUSED_SLOTS(0)
    default: return 0;
    }
}

// Shooting only type-checks the articles; the unused slots accept anything.
template <class AssignmentList, class KindInfo, class Extra>
bool soArticleMediatorImpl<ftPikachuArticleList, AssignmentList, KindInfo, Extra>::shoot(soModuleAccesser* acc, soArticle* article) {
    switch (article->getArticleId()) {
    case 0: return shootSlot<wnPikachuThunderJolt>(article, WN_ARTICLE_SLOT_TAGS);
    case 1: return shootSlot<wnPikachuCloud>(article, WN_ARTICLE_SLOT_TAGS);
    case 2: return shootSlot<wnPikachuVortex>(article, WN_ARTICLE_SLOT_TAGS);
    case 3: return shootSlot<wnPikachuThunderJolt2>(article, WN_ARTICLE_SLOT_TAGS);
    FT_PIKACHU_UNUSED_SLOTS(true)
    default: return false;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
void soArticleMediatorImpl<ftPikachuArticleList, AssignmentList, KindInfo, Extra>::deactivate() {
    m_pools.deactivate();
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftPikachuArticleList, AssignmentList, KindInfo, Extra>::getMediateNum() { return 4; }

template <class AssignmentList, class KindInfo, class Extra>
void soArticleMediatorImpl<ftPikachuArticleList, AssignmentList, KindInfo, Extra>::setAutoRecycle(bool enabled) { m_autoRecycle = enabled; }
