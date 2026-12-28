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
#define FT_DONKEY_ARTICLE_POOLS
#define FT_DONKEY_LINK_FORM
#define SO_CATCH_MODULE_CLING_SLOTS // clingCut and setSendCutEvent
#define WN_KINETIC_MEDIATOR_INLINE_DTOR // BYTES: the kinetic module builder destructor of the weapons inlines the null mediator teardown
#define FT_PARAM_ACCESSER_TYPED_DTOR
#define FT_NO_REFLECTOR_INSTANTIATION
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
#define FT_ARTICLE_KIND_INFO ftDonkeyArticleKindInfo
#define SO_KINETIC_ROTATION_FIELDWISE_ZERO // BYTES: so/so_kinetic_energy_normal.h
#define FT_WEAK_KINETIC_ENERGY_DTOR
#define FT_FIGHTER_ANIMCMD_LONG
#define WN_WEAPON_ANIMCMD_LONG
#define SO_KINETIC_ENERGY_INLINE_CTOR
#define SO_KINETIC_ENERGY_ABSTRACT
#define FT_TEAM_TYPED_INTERFACE
#define FT_KINETIC_GENERIC_DTOR_INLINE
#define FT_LINK_ORDER // BYTES: the shared headers in the form that gives the order of the original (ft/builder/ft_class_order.h)
#include <so/so_null.h>
#include <ft/ft_class_info.h>
#include <gf/gf_task.h>
#include <ft/builder/ft_class_order.h>
#include <ft/builder/ft_dol_array_list.h>
#include <ft/donkey/ft_donkey_builder.h>
// BYTES: the original REL keeps the parameter accesser's weak copies (Ex setup and destructor) that nothing references.
#pragma force_active on
#include <ft/donkey/ft_donkey_extend_param_accesser.h>
#pragma force_active reset
#include <ft/ft_class_info_impl.h>
#include <ft/donkey/ft_donkey_transactor.h>
#include <ft/ft_kinetic_energy.h>
#include <ft/builder/ft_builder_animcmd.h>
#include <ft/ft_reflector_group.h>
#include <ft/ft_owner.h>
#include <ft/ft_util.h>
#include <ft/ft_resource_id_accesser_impl.h>
#include <ft/builder/ft_builder_article.h>
#include <so/article/so_generate_article_manage_module.h>
#include <wn/wn_article_pool.h>
#include <so/so_slow.h>
#include <so/so_value_accesser.h>
#include <so/catch/so_catch_module.h>

#undef WN_ARTICLE_NATIVE_BUILDERS
#define FT_BC ftDonkeyBuildConfig
#include <ft/builder/ft_builder_noinline.h>

// The articles' sound builder teardown inlines this empty destructor (same form as ft_pit.cpp and ft_snake.cpp).
inline soSound3dGeneratorAccesserImpl::~soSound3dGeneratorAccesserImpl() { }

inline soStatusModuleImpl::~soStatusModuleImpl() { }

// ftManager::setParamPattern selects the shared parameter-table variation.
extern int g_soValueVariation;
inline int soValueAccesser::getValueVariation() { return g_soValueVariation; }

// MATCH-ONLY: never emitted. The original writes ftClassInfo's type information with the class vtables, ahead of everything
// else; some inline function of the original header uses it (a cast is the only use found that has this effect).
static inline ftClassInfo* ftDonkeyNameClassInfo(soNullable* info) { return dynamic_cast<ftClassInfo*>(info); }

// MATCH-ONLY: an inline function in a header of the original casts a stage object to the article class; the cast puts the type
// names of the article among the first data of the unit (link order).
static inline Weapon& ftDonkeyArticleOwner(StageObject& object) { return dynamic_cast<Weapon&>(object); }

// HYPOTHESIS: unnamed status process instances (not yet named in symbols.txt); the repeated ones are the null placeholders of the
// unused status ranges.
extern soStatusUniqProcess g_ftDonkeyStatusUniqProcessFinal;
extern soStatusUniqProcess g_ftDonkeyStatusUniqProcessFinalEnd;
extern "C" {
extern soStatusUniqProcess g_ftDonkeyStatusUniqProcessSpecialS;
extern soStatusUniqProcess g_ftDonkeyStatusUniqProcessSpecialHi;
extern soStatusUniqProcess g_ftDonkeyStatusUniqProcessSuperLiftCommon;
extern soStatusUniqProcess g_ftDonkeyStatusUniqProcessSuperLiftWalk;
extern soStatusUniqProcess g_ftDonkeyStatusUniqProcessShoulderStart;
extern soStatusUniqProcess g_ftDonkeyStatusUniqProcessShoulderCommon;
extern soStatusUniqProcess g_ftDonkeyStatusUniqProcessShoulderWalk;
extern soStatusUniqProcess g_ftDonkeyStatusUniqProcessThrowCommon;
extern soStatusUniqProcess g_ftDonkeyStatusUniqProcessSpecialNAttack;
extern soStatusUniqProcess g_ftDonkeyStatusUniqProcessSpecialLwLoop;
extern soStatusUniqProcess g_ftDonkeyStatusUniqProcessFinalLoop;
extern soStatusUniqProcess g_ftDonkeyStatusUniqProcessItemLift;
extern soStatusUniqProcess g_ftDonkeyStatusUniqProcessCatchWait;
}

ftDonkeyExtendParamAccesser g_ftDonkeyExtendParamAccesser;

ftClassInfoImpl<Fighter_Donkey, ftDonkey> g_ftClassInfoDonkey;

// BYTES, link order: as an inline specialization the null array's getter (and pushRange) comes out ahead of the select
// holder's destructor.
template <>
inline soArrayNull<const acAnimCmdConv*>* soAnimCmdNullArrayHolder::getInstance() {
    static soArrayNull<const acAnimCmdConv*> instance;
    return &instance;
}

// ---- the article holders --------------------------------------------------------------------------------------------
// Articles borrow the owner's kind record and heap while their constructors run.
// The data lookup receives a separate snapshot of the owner's fighter kind.
struct ftDonkeyArticleKind : wnArticleKindInfo {
    ftKind getSubKind() const { return static_cast<ftKind>(subKind); }
    ftDonkeyArticleKind() {
        kind = 0;
        subKind = Fighter_Donkey;
    }
};

FT_DEFINE_ARTICLE_HOLDER_IMPL(inline, wnDonkeyBarrelConga, 0, ftDonkeyArticleKind,
    g_ftCommonDataAccesser.getWeaponData<wnDonkeyBarrelCongaData>(ftDonkeyArticleKind().getSubKind(), &ftArticleDataFlags().get().resourceGroup))
FT_DEFINE_ARTICLE_HOLDER_IMPL(inline, wnDonkeySoundEffect, 1, ftDonkeyArticleKind,
    g_ftCommonDataAccesser.getWeaponData<wnDonkeySoundEffectData>(ftDonkeyArticleKind().getSubKind(), &ftArticleDataFlags().get().resourceGroup))

ftDonkey::ftDonkey(s32 entryId,
                 Heaps::HeapType instHeap,
                 Heaps::HeapType nwModelInstHeap,
                 Heaps::HeapType nwMotionInstHeap) :
    ftFighterBuilder<ftDonkeyBuildConfig>(entryId,
                                         Fighter_Donkey,
                                         instHeap,
                                         nwModelInstHeap,
                                         nwMotionInstHeap),
    m_data(g_ftCommonDataAccesser.getData(Fighter_Donkey)) {
    // Register the status processes in action order.
    soStatusUniqProcess* processes[35] = {0};
    processes[1] = &g_ftDonkeyStatusUniqProcessSpecialS;
    processes[2] = &g_ftDonkeyStatusUniqProcessSpecialHi;
    processes[4] = &g_ftDonkeyStatusUniqProcessFinal;
    processes[5] = &g_ftDonkeyStatusUniqProcessSuperLiftCommon;
    processes[6] = &g_ftDonkeyStatusUniqProcessSuperLiftWalk;
    processes[7] = &g_ftDonkeyStatusUniqProcessSuperLiftCommon;
    processes[8] = &g_ftDonkeyStatusUniqProcessSuperLiftCommon;
    processes[9] = &g_ftDonkeyStatusUniqProcessSuperLiftCommon;
    processes[10] = &g_ftDonkeyStatusUniqProcessSuperLiftCommon;
    processes[11] = &g_ftDonkeyStatusUniqProcessSuperLiftCommon;
    processes[12] = &g_ftDonkeyStatusUniqProcessSuperLiftCommon;
    processes[13] = &g_ftDonkeyStatusUniqProcessSuperLiftCommon;
    processes[14] = &g_ftDonkeyStatusUniqProcessShoulderStart;
    processes[15] = &g_ftDonkeyStatusUniqProcessShoulderCommon;
    processes[16] = &g_ftDonkeyStatusUniqProcessShoulderWalk;
    processes[17] = &g_ftDonkeyStatusUniqProcessShoulderCommon;
    processes[18] = &g_ftDonkeyStatusUniqProcessShoulderCommon;
    processes[19] = &g_ftDonkeyStatusUniqProcessShoulderCommon;
    processes[20] = &g_ftDonkeyStatusUniqProcessShoulderCommon;
    processes[21] = &g_ftDonkeyStatusUniqProcessShoulderCommon;
    processes[22] = &g_ftDonkeyStatusUniqProcessShoulderCommon;
    processes[23] = &g_ftDonkeyStatusUniqProcessShoulderCommon;
    processes[24] = &g_ftDonkeyStatusUniqProcessThrowCommon;
    processes[25] = &g_ftDonkeyStatusUniqProcessThrowCommon;
    processes[26] = &g_ftDonkeyStatusUniqProcessThrowCommon;
    processes[27] = &g_ftDonkeyStatusUniqProcessThrowCommon;
    processes[30] = &g_ftDonkeyStatusUniqProcessSpecialNAttack;
    processes[31] = &g_ftDonkeyStatusUniqProcessSpecialLwLoop;
    processes[33] = &g_ftDonkeyStatusUniqProcessFinalLoop;
    processes[34] = &g_ftDonkeyStatusUniqProcessFinalEnd;
    m_moduleAccesser->getStatusModule().addRangeUniqProc(processes, 35);
    m_moduleAccesser->getStatusModule().setUniqProc(0x97, &g_ftDonkeyStatusUniqProcessItemLift);
    m_moduleAccesser->getStatusModule().setUniqProc(0x39, &g_ftDonkeyStatusUniqProcessCatchWait);
    m_moduleAccesser->getStatusModule().setUniqProc(0x3A, &g_ftDonkeyStatusUniqProcessCatchWait);
}

// ---- the fighter overrides ------------------------------------------------------------------------------------------
// HYPOTHESIS: the works 0x10000040 / 0x10000041 / 0x10000042 hold the state of the barrel conga (the effect of the drum and
// the pending-change flag 0x1200003d); the common effect 0x1a is the drum.
void ftDonkey::onStart(int startKind) {
    if (startKind == 8) {
        if (m_moduleAccesser->getWorkManageModule().isFlag(0x1200003d)) {
            int effectHandle = m_moduleAccesser->getWorkManageModule().getInt(0x10000041);
            m_moduleAccesser->getEffectModule().remove(effectHandle);
        }
    }
    m_moduleAccesser->getWorkManageModule().setInt(0, 0x10000040);
    m_moduleAccesser->getWorkManageModule().setInt(0, 0x10000041);
    m_moduleAccesser->getWorkManageModule().offFlag(0x1200003d);
    m_moduleAccesser->getEffectModule().removeCommon(0x1a);
    m_moduleAccesser->getWorkManageModule().setInt(-1, 0x10000042);
    Fighter::onStart(startKind);
}

// The transactor of the fighter (the code is in sora_melee) drives the glow of the fully charged Giant Punch.
// BYTES: the guard, the object and the destructor registration are addressed separately instead of from one pooled BSS base.
#pragma pool_data off
inline ftDonkeyTransactor* ftDonkeyTransactorInstance() {
    static ftDonkeyTransactor instance;
    return &instance;
}

void ftDonkey::processUpdate() {
    Fighter::processUpdate();
    ftDonkeyTransactorInstance()->processUpdate(m_moduleAccesser);
}
#pragma pool_data reset

// A link event during the carry statuses 0x120..0x129 (the cargo is thrown or let go) returns the fighter to the status 0x3b.
void ftDonkey::notifyEventLink(soLinkEventArgs* event, soModuleAccesser* acc, StageObject* object, int eventType) {
    soStatusModule& status = acc->getStatusModule();
    int kind = status.getStatusKind();
    switch (event->m_eventKind) {
    case 0x453:
        if (kind >= 0x120 && kind <= 0x129) {
            status.changeStatusRequest(0x3B, m_moduleAccesser);
            return;
        }
        break;
    case 9:
        if (kind >= 0x120 && kind <= 0x129) {
            static_cast<soCatchModule*>(acc->m_enumerationStart->m_catchModule)->setSendCutEvent(false);
            status.changeStatusRequest(0x3B, m_moduleAccesser);
            return;
        }
        break;
    }
    Fighter::notifyEventLink(event, acc, object, eventType);
}

// While the fighter is held by an opponent in the statuses 0x120..0x129 the grab is released.
bool ftDonkey::notifyEventCaptureStatus(soModuleAccesser* moduleAccesser, int taskId, int unk2, int unk3) {
    int status = moduleAccesser->getStatusModule().getStatusKind();
    if (status >= 0x120 && status <= 0x129) {
        moduleAccesser->getStatusModule().changeStatusRequest(-1, moduleAccesser);
    }
    return Fighter::notifyEventCaptureStatus(moduleAccesser, taskId, unk2, unk3);
}

// The conga barrel of the Final Smash starts at the stage object of the fighter with its team.
bool ftDonkey::activeArticle(wnDonkeyBarrelConga* weapon, soModuleAccesser* acc) {
    Fighter& fighter = dynamic_cast<Fighter&>(acc->getStageObject());
    soResourceModule& resources = acc->getResourceModule();
    int founderTaskId = fighter.m_taskId;
    weapon->activate(founderTaskId, resources.getResourceIdAccesser()->getEtcResId(), fighter.getOwner()->getTeam());
    return true;
}

// The drum sound article starts at the node 5 of the fighter, shaped by the four float works 0x21000005..8.
bool ftDonkey::activeArticle(wnDonkeySoundEffect* weapon, soModuleAccesser* acc) {
    Fighter& fighter = dynamic_cast<Fighter&>(acc->getStageObject());
    Vec3f pos = acc->getModelModule().getNodeGlobalPosition(5, false);
    pos.m_z = 0.0f;
    soWorkManageModule& work = acc->getWorkManageModule();
    // BYTES: a reference to the task id (register order: the work module reuses the register of the accesser)
    const int& founderTaskId = fighter.m_taskId;
    weapon->activate(founderTaskId, fighter.getOwner()->getTeam(), &pos, work.getFloat(0x21000005), work.getFloat(0x21000006), work.getFloat(0x21000007), work.getFloat(0x21000008), work.isFlag(0x22000011));
    return false;
}

// ---- the article mediator -------------------------------------------------------------------------------------------
// Slots: 0 BarrelConga, 1 SoundEffect (the rest are unused).
#define FT_DONKEY_UNUSED_SLOTS(value) \
    WN_ARTICLE_UNUSED_SLOT(2, value) WN_ARTICLE_UNUSED_SLOT(3, value) WN_ARTICLE_UNUSED_SLOT(4, value) \
    WN_ARTICLE_UNUSED_SLOT(5, value) WN_ARTICLE_UNUSED_SLOT(6, value) WN_ARTICLE_UNUSED_SLOT(7, value) \
    WN_ARTICLE_UNUSED_SLOT(8, value) WN_ARTICLE_UNUSED_SLOT(9, value) WN_ARTICLE_UNUSED_SLOT(10, value) \
    WN_ARTICLE_UNUSED_SLOT(11, value) WN_ARTICLE_UNUSED_SLOT(12, value) WN_ARTICLE_UNUSED_SLOT(13, value) \
    WN_ARTICLE_UNUSED_SLOT(14, value) WN_ARTICLE_UNUSED_SLOT(15, value) WN_ARTICLE_UNUSED_SLOT(16, value)

template <class W> struct ftDonkeyArticleActivator {
    static bool activate(W* weapon, soModuleAccesser* acc) { return ftDonkey::activeArticle(weapon, acc); }
};

// Defined in the order of the original code.
template <class AssignmentList, class KindInfo, class Extra>
soArticle* soArticleMediatorImpl<ftDonkeyArticleList, AssignmentList, KindInfo, Extra>::generate(s32 articleId, soModuleAccesser* acc) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerate<ftDonkeyArticleActivator<wnDonkeyBarrelConga> >(static_cast<ftDonkeyBarrelCongaLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerate<ftDonkeyArticleActivator<wnDonkeySoundEffect> >(static_cast<ftDonkeySoundEffectLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    FT_DONKEY_UNUSED_SLOTS(wnGetNullArticle())
    default: return wnGetNullArticle();
    }
}

template <class AssignmentList, class KindInfo, class Extra>
bool soArticleMediatorImpl<ftDonkeyArticleList, AssignmentList, KindInfo, Extra>::isGeneratable(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return isGeneratableSlot<ftDonkeyBarrelCongaLevel>(WN_ARTICLE_SLOT_TAGS);
    case 1: return isGeneratableSlot<ftDonkeySoundEffectLevel>(WN_ARTICLE_SLOT_TAGS);
    FT_DONKEY_UNUSED_SLOTS(false)
    default: return false;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftDonkeyArticleList, AssignmentList, KindInfo, Extra>::getActiveNum(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return getActiveNumSlot<ftDonkeyBarrelCongaLevel>(WN_ARTICLE_SLOT_TAGS);
    case 1: return getActiveNumSlot<ftDonkeySoundEffectLevel>(WN_ARTICLE_SLOT_TAGS);
    FT_DONKEY_UNUSED_SLOTS(0)
    default: return 0;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftDonkeyArticleList, AssignmentList, KindInfo, Extra>::getGenerateMaxNum(s32 articleId) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerateMaxNum(4, WN_ARTICLE_SLOT_TAGS);
    FT_DONKEY_UNUSED_SLOTS(0)
    default: return 0;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
bool soArticleMediatorImpl<ftDonkeyArticleList, AssignmentList, KindInfo, Extra>::shoot(soModuleAccesser* acc, soArticle* article) {
    switch (article->getArticleId()) {
    case 0: return shootSlot<wnDonkeyBarrelConga>(article, WN_ARTICLE_SLOT_TAGS);
    case 1: return shootSlot<wnDonkeySoundEffect>(article, WN_ARTICLE_SLOT_TAGS);
    FT_DONKEY_UNUSED_SLOTS(true)
    default: return false;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
void soArticleMediatorImpl<ftDonkeyArticleList, AssignmentList, KindInfo, Extra>::deactivate() {
    m_pools.deactivate();
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftDonkeyArticleList, AssignmentList, KindInfo, Extra>::getMediateNum() { return 2; }

template <class AssignmentList, class KindInfo, class Extra>
void soArticleMediatorImpl<ftDonkeyArticleList, AssignmentList, KindInfo, Extra>::setAutoRecycle(bool enabled) { m_autoRecycle = enabled; }
