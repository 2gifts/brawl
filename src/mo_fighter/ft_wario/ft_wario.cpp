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
#define FT_WARIO_ARTICLE_POOLS
#define WN_WARIO_BIKE_GENERIC_BUILDER
#define WN_KINETIC_MEDIATOR_OUT_OF_CLASS // BYTES: link order, the bike's mediator is instantiated at the end of the unit
#define WN_WEAPON_NO_COMMON_ENERGIES // the bike; the garlic has them (wn/wario/wn_wario_garlic.h)
#define WN_DAMAGE_ACTOR_INTERFACE
#define WN_KINETIC_MEDIATOR_INLINE_DTOR // BYTES: the garlic teardown expands the null mediator teardown
#define SO_CONTROLLER_LINK_REF_INLINE_DTOR // BYTES: the bike teardown expands these two
#define SO_KINETIC_ROTATION_FIELDWISE_ZERO // BYTES: this unit's getRotation writes the fields
#define WN_KINETIC_GENERIC_BUILDER
#define WN_KINETIC_GENERIC_IN_FIGHTER_TU
#define SO_ARTICLE_CHECK_ACTIVATE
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
#define FT_ARTICLE_KIND_INFO ftWarioArticleKindInfo
#define FT_WEAK_KINETIC_ENERGY_DTOR
#define FT_FIGHTER_ANIMCMD_LONG
#define WN_WEAPON_ANIMCMD_LONG
#define SO_KINETIC_ENERGY_INLINE_CTOR
#define SO_KINETIC_ENERGY_ABSTRACT
#define FT_TEAM_TYPED_INTERFACE
#define FT_KINETIC_IMPL_DTOR_OUT_OF_LINE
#define SO_STATUS_KINETIC_SLOT // the articles: an empty slot between the status and kinetic builders (ft_module_accesser_builder.h)
#define FT_STATUS_NO_TAIL_FOR_WN
#define FT_LINK_ORDER // BYTES: the shared headers in the form that gives the order of the original (ft/builder/ft_class_order.h)
#include <ft/ft_event_unit_instance.h> // before the event system headers (ft/ft_manager.h is included below)
#include <ft/builder/ft_class_order.h>
#include <ft/builder/ft_dol_array_list.h>
#include <ft/wario/ft_wario_builder.h>
// BYTES: the original REL keeps the parameter accesser's weak copies (Ex setup and destructor) that nothing references.
#pragma force_active on
#include <ft/wario/ft_wario_extend_param_accesser.h>
#pragma force_active reset
#include <ft/ft_class_info_impl.h>
#include <ft/ft_manager.h>
#include <ft/builder/ft_builder_article.h>
#include <ft/wario/ft_wario_common.h>
#include <ft/wario/ft_wario_transactor.h>
#include <it/it_gen_archive.h>
// BYTES: the bike teardown expands this.
inline wnKineticEnergyGravity::~wnKineticEnergyGravity() { }
#pragma dont_inline off // it/it_gen_archive.h leaves dont_inline on for everything parsed after it
#include <so/so_value_accesser.h>
#include <ft/ft_common_data_accesser.h>
#include <ft/ft_owner.h>
#include <ft/ft_resource_id_accesser_impl.h>
#include <ac/ac_anim_cmd_impl.h>

// The fighter owns the shared out-of-line kinetic teardown.
#undef WN_ARTICLE_NATIVE_BUILDERS
#define FT_BC ftWarioBuildConfig
#include <ft/builder/ft_builder_noinline.h>
// The articles' sound builder inlines this empty destructor (same form as ft_fox.cpp).
inline soSound3dGeneratorAccesserImpl::~soSound3dGeneratorAccesserImpl() { }

inline soStatusModuleImpl::~soStatusModuleImpl() { }

// ftManager::setParamPattern selects the shared parameter-table variation.
extern int g_soValueVariation;
inline int soValueAccesser::getValueVariation() { return g_soValueVariation; }

// MATCH-ONLY: never emitted. The original writes ftClassInfo's type information with the class vtables, ahead of everything
// else; some inline function of the original header uses it (a cast is the only use found that has this effect).
static inline ftClassInfo* ftWarioNameClassInfo(soNullable* info) { return dynamic_cast<ftClassInfo*>(info); }

// MATCH-ONLY: an inline function in a header of the original casts a stage object to the article class; the cast puts the type
// names of the article among the first data of the unit (link order).
static inline Weapon& ftWarioArticleOwner(StageObject& object) { return dynamic_cast<Weapon&>(object); }

ftWarioExtendParamAccesser g_ftWarioExtendParamAccesser;

// HYPOTHESIS: item generation sheets of the fighter kind (level 0 and 1) that the TU keeps as records.
itGenSheetKind g_ftWarioGenSheetKind0(static_cast<Stages::srStageKind>(0xff), 0);
itGenSheetKind g_ftWarioGenSheetKind1(static_cast<Stages::srStageKind>(0xff), 1);

ftClassInfoImpl<Fighter_Wario, ftWario> g_ftClassInfoWario;

// Wario extends the common fighter data with an area set and model settings
// used by the second six-color costume group. Calls through the real area and
// model interfaces establish both the record offsets and the argument types.
struct ftWarioData : ftData {
    soSet<soAreaData> additionalAreas; // +0x94
    u32** costumeNodeConvertData; // +0x9C
    int costumeShadowNode; // +0xA0
};
static_assert(sizeof(ftWarioData) == 0xA4, "Wario data prefix");

// Only the primary status-process view is needed for registration, as in the
// other fighters. Concrete implementations remain in their status units.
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

// ---- the article holders --------------------------------------------------------------------------------------------
struct ftWarioArticleKind : wnArticleKindInfo {
    ftKind getSubKind() const { return static_cast<ftKind>(subKind); }
    ftWarioArticleKind() {
        kind = 0;
        subKind = Fighter_Wario;
    }
};

FT_DEFINE_ARTICLE_HOLDER(inline, wnWarioBike, wnWarioBikeData, 0, ftWarioArticleKind, getWeaponData117)
FT_DEFINE_ARTICLE_HOLDER(inline, wnWarioGarlic, wnWarioGarlicData, 1, ftWarioArticleKind, getWeaponData118)

ftWario::ftWario(s32 entryId,
                 Heaps::HeapType instHeap,
                 Heaps::HeapType nwModelInstHeap,
                 Heaps::HeapType nwMotionInstHeap) :
    ftFighterBuilder<ftWarioBuildConfig>(entryId,
                                         Fighter_Wario,
                                         instHeap,
                                         instHeap, // Wario uses the instance heap for models too.
                                         nwMotionInstHeap),
    m_data(static_cast<ftWarioData*>(g_ftCommonDataAccesser.getData(Fighter_Wario))) {
    // Chomp's open, bite and eating phases share handlers where their behavior
    // agrees. Null entries install no character-specific process.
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

    // Mounting, riding, wheelies, dismounting and the shared bike states.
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

    m_moduleAccesser->getAreaModule().addArea(&m_data->additionalAreas);
    // HYPOTHESIS: colors 6..11 are the classic-costume group. Their distinct
    // node conversion and shadow anchor are explicit in the native setup.
    if (getOwner()->getFighterColor() >= 6 && getOwner()->getFighterColor() <= 11) {
        m_moduleAccesser->getModelModule().setNodeConvertData(m_data->costumeNodeConvertData);
        m_moduleAccesser->getModelModule().setShadowNode(m_data->costumeShadowNode);
    }
}

// The common implementation keeps Waft charge, bike links and transformation
// state consistent between normal Wario and Wario-Man.
ftWarioExtendParam* ftWario::getExtendParam() {
    return reinterpret_cast<ftWarioExtendParam*>(&m_data->extendParam[0]);
}

void ftWario::onActivate() {
    ftWarioExtendParam* param = reinterpret_cast<ftWarioExtendParam*>(&m_data->extendParam[0]);
    g_ftWarioCommon.onActivate(m_moduleAccesser, &m_waftAnim, param->bikeRider->remountCooldownFrames);
}

void ftWario::onDeactivate() {
    g_ftWarioCommon.onDeactivate(m_moduleAccesser, &m_waftAnim);
}

void ftWario::onStart(int startKind) {
    Fighter::onStart(startKind);
    g_ftWarioCommon.onStart(m_moduleAccesser, startKind);
}

void ftWario::toDead(Dead::Reason reason) {
    g_ftWarioCommon.toDead(m_moduleAccesser, reason);
    Fighter::toDead(reason);
}

void ftWario::notifyEventLink(soLinkEventArgs* event, soModuleAccesser* acc, StageObject* sender, int selector) {
    if (!g_ftWarioCommon.notifyEventLink(static_cast<ftWarioLinkEventArgs*>(event), acc, sender, selector))
        Fighter::notifyEventLink(event, acc, sender, selector);
}

void ftWario::notifyEventChangeStatus(int status, int previous, const soStatusData* data, soModuleAccesser* acc) {
    Fighter::notifyEventChangeStatus(status, previous, data, acc);
    g_ftWarioCommon.notifyEventChangeStatus(status, previous, data, acc);
}

bool ftWario::notifyEventAnimCmd(acAnimCmd* command, soModuleAccesser* acc, s32 index) {
    s8 group = command->getGroup();
    if (!isObserv(group)) return false;
    switch (command->getType()) {
    case 5:
        g_ftWarioCommon.toChange(acc, m_entryId, 1, 1);
        return true;
    }
    return Fighter::notifyEventAnimCmd(command, acc, index);
}

// The shared transactor, a weak local static: Wario-Man's unit uses the same object (ft/wario/ft_wario_transactor.h).
inline ftWarioTransactor& ftWarioTransactor::getInstance() {
    static ftWarioTransactor transactor;
    return transactor;
}

// BYTES: the original addresses the local static's guard, object and destructor registration separately instead of
// from one pooled .bss base.
#pragma pool_data off
void ftWario::notifyEventCollisionSearch(soCollisionLog* log, soModuleAccesser* acc) {
    static_cast<ftKirbyCopyAbilityProcess&>(ftWarioTransactor::getInstance()).notifyEventCollisionSearch(log, acc);
    Fighter::notifyEventCollisionSearch(log, acc);
}
#pragma pool_data reset

// Restore the saved fighter state when returning from Wario-Man. The native
// virtual calls preserve overrides of both the start and restoration hooks.
void ftWario::change(void* work, int startKind) {
    onStart(startKind);
    changeSucceedCore(work, 0x130);
}

void ftWario::setupChangeSucceedWork(void* work) {
    Fighter::setupChangeSucceedWork(work);
    g_ftWarioCommon.setupChangeSucceedWork(m_moduleAccesser, work);
}

void ftWario::changeSucceedCore(void* work, int kind) {
    Fighter::changeSucceedCore(work, kind);
    g_ftWarioCommon.changeSucceedCore(m_moduleAccesser, work, kind);
}

void ftWario::processUpdate() {
    Fighter::processUpdate();
    ftWarioExtendParam* param = reinterpret_cast<ftWarioExtendParam*>(&m_data->extendParam[0]);
    g_ftWarioCommon.processUpdate(param->specialLw, m_moduleAccesser, &m_waftAnim);
}

bool ftWario::activeArticle(wnWarioGarlic* article, soModuleAccesser* acc) {
    int founderTaskId;
    Fighter& fighter = dynamic_cast<Fighter&>(acc->getStageObject());
    soResourceModule& resource = acc->getResourceModule();
    founderTaskId = fighter.m_taskId;
    article->activate(founderTaskId, resource.getResourceIdAccesser()->getEtcResId(),
                      fighter.getOwner()->getTeam());
    return true;
}

// ---- the article mediator -------------------------------------------------------------------------------------------
// Slots: 0 Bike, 1 Garlic (the rest are unused).

#define FT_WARIO_UNUSED_SLOTS(value) \
    WN_ARTICLE_UNUSED_SLOT(2, value) WN_ARTICLE_UNUSED_SLOT(3, value) WN_ARTICLE_UNUSED_SLOT(4, value) \
    WN_ARTICLE_UNUSED_SLOT(5, value) WN_ARTICLE_UNUSED_SLOT(6, value) WN_ARTICLE_UNUSED_SLOT(7, value) \
    WN_ARTICLE_UNUSED_SLOT(8, value) WN_ARTICLE_UNUSED_SLOT(9, value) WN_ARTICLE_UNUSED_SLOT(10, value) \
    WN_ARTICLE_UNUSED_SLOT(11, value) WN_ARTICLE_UNUSED_SLOT(12, value) WN_ARTICLE_UNUSED_SLOT(13, value) \
    WN_ARTICLE_UNUSED_SLOT(14, value) WN_ARTICLE_UNUSED_SLOT(15, value) WN_ARTICLE_UNUSED_SLOT(16, value)

template <class W> struct ftWarioArticleActivator;
template <> struct ftWarioArticleActivator<wnWarioBike> {
    static bool activate(wnWarioBike* weapon, soModuleAccesser* acc) { return g_ftWarioCommon.activeArticle(weapon, acc); }
};
template <> struct ftWarioArticleActivator<wnWarioGarlic> {
    static bool activate(wnWarioGarlic* weapon, soModuleAccesser* acc) { return ftWario::activeArticle(weapon, acc); }
};

// Defined in the order of the original code.
template <class AssignmentList, class KindInfo, class Extra>
soArticle* soArticleMediatorImpl<ftWarioArticleList, AssignmentList, KindInfo, Extra>::generate(s32 articleId, soModuleAccesser* acc) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerate<ftWarioArticleActivator<wnWarioBike> >(static_cast<ftWarioBikeLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerate<ftWarioArticleActivator<wnWarioGarlic> >(static_cast<ftWarioGarlicLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    FT_WARIO_UNUSED_SLOTS(wnGetNullArticle())
    default: return wnGetNullArticle();
    }
}

template <class AssignmentList, class KindInfo, class Extra>
bool soArticleMediatorImpl<ftWarioArticleList, AssignmentList, KindInfo, Extra>::isGeneratable(soModuleAccesser* acc, s32 articleId) {
    switch (articleId) {
    case 0: return isGeneratableSlot<ftWarioBikeLevel>(WN_ARTICLE_SLOT_TAGS);
    case 1: return isGeneratableSlot<ftWarioGarlicLevel>(WN_ARTICLE_SLOT_TAGS);
    FT_WARIO_UNUSED_SLOTS(false)
    default: return false;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftWarioArticleList, AssignmentList, KindInfo, Extra>::getActiveNum(soModuleAccesser* acc, s32 articleId) {
    switch (articleId) {
    case 0: return getActiveNumSlot<ftWarioBikeLevel>(WN_ARTICLE_SLOT_TAGS);
    case 1: return getActiveNumSlot<ftWarioGarlicLevel>(WN_ARTICLE_SLOT_TAGS);
    FT_WARIO_UNUSED_SLOTS(0)
    default: return 0;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftWarioArticleList, AssignmentList, KindInfo, Extra>::getGenerateMaxNum(s32 articleId) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    FT_WARIO_UNUSED_SLOTS(0)
    default: return 0;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
bool soArticleMediatorImpl<ftWarioArticleList, AssignmentList, KindInfo, Extra>::shoot(soModuleAccesser* acc, soArticle* article) {
    switch (article->getArticleId()) {
    case 0: return shootSlot<wnWarioBike>(article, WN_ARTICLE_SLOT_TAGS);
    case 1: return shootSlot<wnWarioGarlic>(article, WN_ARTICLE_SLOT_TAGS);
    FT_WARIO_UNUSED_SLOTS(true)
    default: return false;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
void soArticleMediatorImpl<ftWarioArticleList, AssignmentList, KindInfo, Extra>::deactivate() {
    m_pools.deactivate();
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftWarioArticleList, AssignmentList, KindInfo, Extra>::getMediateNum() { return 2; }

template <class AssignmentList, class KindInfo, class Extra>
void soArticleMediatorImpl<ftWarioArticleList, AssignmentList, KindInfo, Extra>::setAutoRecycle(bool enabled) { m_autoRecycle = enabled; }
