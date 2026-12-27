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
#define FT_METAKNIGHT_ARTICLE_POOLS
#define FT_METAKNIGHT_LINK_FORM
#define WN_WEAPON_BUILDER // The fighter owns the complete Mantle article type.
#define WN_PARAM_CUSTOMIZE_INLINE_DTOR
#define WN_PARAM_ACCESSER_INLINE_DTOR // BYTES: no copy of the base destructor in the original REL
#define FT_COLLISION_ATTACK_FIGHTER_POWER_ARG
#define FT_EFFECT_SCREEN_SINGLETON_HOLDER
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
#define FT_ARTICLE_KIND_INFO ftMetaknightArticleKindInfo
#define SO_KINETIC_ROTATION_FIELDWISE_ZERO // BYTES: so/so_kinetic_energy_normal.h
#define FT_WEAK_KINETIC_ENERGY_DTOR
#define FT_FIGHTER_ANIMCMD_LONG
#define WN_WEAPON_ANIMCMD_LONG
#define SO_KINETIC_ENERGY_INLINE_CTOR
#define SO_KINETIC_ENERGY_ABSTRACT
#define FT_TEAM_TYPED_INTERFACE
#define FT_KINETIC_GENERIC_DTOR_INLINE
#define FT_LINK_ORDER // BYTES: the shared headers in the form that gives the order of the original (ft/builder/ft_class_order.h)
#include <ft/builder/ft_class_order.h>
#include <ft/builder/ft_dol_array_list.h>
#include <ft/metaknight/ft_metaknight_builder.h>
// BYTES: the original REL keeps the parameter accesser's weak copies (Ex setup and destructor) that nothing references.
#pragma force_active on
#include <ft/metaknight/ft_metaknight_extend_param_accesser.h>
#pragma force_active reset
#include <ft/ft_class_info_impl.h>
#include <ft/metaknight/ft_metaknight_status_uniq_process_final_end.h>
#include <gf/gf_task_scheduler.h>
#include <so/collision/so_collision_log.h>
#include <so/so_external_value_accesser.h>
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

#undef WN_ARTICLE_NATIVE_BUILDERS
#define FT_BC ftMetaknightBuildConfig
#include <ft/builder/ft_builder_noinline.h>

// The articles' sound builder teardown inlines this empty destructor (same form as ft_pit.cpp and ft_snake.cpp).
inline soSound3dGeneratorAccesserImpl::~soSound3dGeneratorAccesserImpl() { }

inline soStatusModuleImpl::~soStatusModuleImpl() { }
inline soParamAccesser::~soParamAccesser() { }

// ftManager::setParamPattern selects the shared parameter-table variation.
extern int g_soValueVariation;
inline int soValueAccesser::getValueVariation() { return g_soValueVariation; }

// MATCH-ONLY: never emitted. The original writes ftClassInfo's type information with the class vtables, ahead of everything
// else; some inline function of the original header uses it (a cast is the only use found that has this effect).
static inline ftClassInfo* ftMetaknightNameClassInfo(soNullable* info) { return dynamic_cast<ftClassInfo*>(info); }

// MATCH-ONLY: an inline function in a header of the original casts a stage object to the article class; the cast puts the type
// names of the article among the first data of the unit (link order).
static inline Weapon& ftMetaknightArticleOwner(StageObject& object) { return dynamic_cast<Weapon&>(object); }

// HYPOTHESIS: unnamed status process instances (not yet named in symbols.txt).
extern "C" {
extern soStatusUniqProcess g_ftMetaknightStatusUniqProcessSpecialNSpin;
extern soStatusUniqProcess g_ftMetaknightStatusUniqProcessSpecialSRush;
extern soStatusUniqProcess g_ftMetaknightStatusUniqProcessSpecialSEnd;
extern soStatusUniqProcess g_ftMetaknightStatusUniqProcessFinalHitWait;
extern soStatusUniqProcess g_ftMetaknightStatusUniqProcessFinalAttackGallery;
}

ftMetaknightExtendParamAccesser g_ftMetaknightExtendParamAccesser;

ftClassInfoImpl<Fighter_MetaKnight, ftMetaknight> g_ftClassInfoMetaknight;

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
struct ftMetaknightArticleKind : wnArticleKindInfo {
    ftKind getSubKind() const { return static_cast<ftKind>(subKind); }
    ftMetaknightArticleKind() {
        kind = 0;
        subKind = Fighter_MetaKnight;
    }
};

FT_DEFINE_ARTICLE_HOLDER_IMPL(inline, wnMetaknightMantle, 0, ftMetaknightArticleKind,
    static_cast<const wnMetaknightMantleData*>(g_ftCommonDataAccesser.getWeaponData128(ftMetaknightArticleKind().getSubKind(), &ftArticleDataFlags().get().resourceGroup)))

ftMetaknight::ftMetaknight(s32 entryId,
                 Heaps::HeapType instHeap,
                 Heaps::HeapType nwModelInstHeap,
                 Heaps::HeapType nwMotionInstHeap) :
    ftFighterBuilder<ftMetaknightBuildConfig>(entryId,
                                         Fighter_MetaKnight,
                                         instHeap,
                                         nwModelInstHeap,
                                         nwMotionInstHeap),
    m_data(g_ftCommonDataAccesser.getData(Fighter_MetaKnight)) {
    // Register the status processes in action order.
    soStatusUniqProcess* processes[16] = {0};
    processes[5] = &g_ftMetaknightStatusUniqProcessSpecialNSpin;
    processes[7] = &g_ftMetaknightStatusUniqProcessSpecialSRush;
    processes[8] = &g_ftMetaknightStatusUniqProcessSpecialSEnd;
    processes[13] = &g_ftMetaknightStatusUniqProcessFinalHitWait;
    processes[14] = &g_ftMetaknightStatusUniqProcessFinalEnd;
    processes[15] = &g_ftMetaknightStatusUniqProcessFinalAttackGallery;
    m_moduleAccesser->getStatusModule().addRangeUniqProc(processes, 16);
}

// ---- the fighter overrides ------------------------------------------------------------------------------------------
void ftMetaknight::notifyEventChangeSituation(SituationKind kind, SituationKind prevKind, soModuleAccesser* moduleAccesser) {
    // HYPOTHESIS: the flag 0x1200003d marks a pending fighter change, cleared whenever the situation is not the air.
    if (kind != 2) {
        moduleAccesser->getWorkManageModule().offFlag(0x1200003d);
    }
    // HYPOTHESIS: status 0x9b hides record 2 on the ground and shows it again in the air.
    switch (moduleAccesser->getStatusModule().getStatusKind()) {
    case 0x9b:
        if (kind == 0) {
            moduleAccesser->getVisibilityModule().setStatusDefault(2, 0, true);
        } else if (kind == 2) {
            moduleAccesser->getVisibilityModule().setStatusDefault(2, 1, true);
        }
        break;
    }
    Fighter::notifyEventChangeSituation(kind, prevKind, moduleAccesser);
}

// The Mantle starts at the stage object of the fighter with its team and the model and texture resources.
// HYPOTHESIS: an inline step between the article event and the mantle; the registers of the arguments show that there is one.
// The name is ours.
static inline void activateMantle(wnMetaknightMantle* weapon, int founderTaskId, soResourceModule& resources, Fighter& fighter) {
    weapon->activate(founderTaskId, resources.getResourceIdAccesser()->getMdlResId(), resources.getResourceIdAccesser()->getTexResId(), fighter.getOwner()->getTeam());
}

bool ftMetaknight::activeArticle(wnMetaknightMantle* weapon, soModuleAccesser* acc) {
    Fighter& fighter = dynamic_cast<Fighter&>(acc->getStageObject());
    activateMantle(weapon, acc->getStageObject().m_taskId, acc->getResourceModule(), fighter);
    return true;
}

// The first successful Final Smash hit stops the two external movement energies,
// starts the capture rumble, and hands the struck fighter to the link process.
void ftMetaknight::notifyEventCollisionAttackFighter(float power, soCollisionLog* collisionLog, soModuleAccesser* moduleAccesser) {
    if (collisionLog != NULL && m_moduleAccesser->getStatusModule().getStatusKind() == 0x116) {
        StageObject* target = dynamic_cast<StageObject*>(
            gfTaskScheduler::getInstance()->getTaskById(gfTask::Category_Fighter, collisionLog->m_taskId));
        if (target != NULL && soExternalValueAccesser::getCollisionHitModule(target)->getStatus(
                collisionLog->m_collsionIndex, collisionLog->_35) == 0) {
            if (!moduleAccesser->getWorkManageModule().isFlag(0x22000010)) {
                moduleAccesser->getWorkManageModule().onFlag(0x22000010);
                moduleAccesser->getKineticModule().getEnergy(5)->disable();
                moduleAccesser->getKineticModule().getEnergy(6)->disable();
                moduleAccesser->getControllerModule().setRumble(12, 0, false, -1);
            }
            g_ftMetaknightStatusUniqProcessFinalEnd.notifyEventCollisionAttackFighter(power, collisionLog, moduleAccesser);
        }
    }
}

// HYPOTHESIS: the Final Smash end status keeps the hit state; its entry points are in the status process unit.

bool ftMetaknight::notifyEventCollisionAttackCheck(u32 flags) {
    if (m_moduleAccesser->getStatusModule().getStatusKind() == 0x116) {
        g_ftMetaknightStatusUniqProcessFinalEnd.notifyEventCollisionAttackCheck(m_moduleAccesser);
    }
    return Fighter::notifyEventCollisionAttackCheck(flags);
}


// Statuses outside the listed ones reset the visibility record 2 when it is shown.
void ftMetaknight::notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser) {
    Fighter::notifyEventChangeStatus(statusKind, prevStatusKind, statusData, moduleAccesser);
    switch (statusKind) {
    case 0x1a: case 0x1b: case 0x1c:
    case 0x1e: case 0x1f: case 0x20:
    case 0x10c: case 0x10e: case 0x10f: case 0x115:
    case 0x11b: case 0x11c: case 0x11f: case 0x121:
        break;
    default:
        if (moduleAccesser->getVisibilityModule().get(2) == 2) {
            moduleAccesser->getVisibilityModule().setStatusDefault(2, 0, true);
        }
        break;
    }
}

// These two motions fix the ground collision rhombus while they play.
void ftMetaknight::notifyEventChangeMotion(int motionKind, int prevMotionKind, void* motionData, soModuleAccesser* moduleAccesser) {
    soMotionEventObserver::notifyEventChangeMotion(motionKind, prevMotionKind, motionData, moduleAccesser);
    if (motionKind >= 0x1be) {
        return;
    }
    if (motionKind < 0x1bc) {
        return;
    }
    return moduleAccesser->getGroundModule().setShapeFlag(soGroundShapeImpl::Shape_Rhombus_Modify_Flag_Fix, true, 0);
}

// ---- the article mediator -------------------------------------------------------------------------------------------
// Slots: 0 Mantle (the rest are unused).
#define FT_METAKNIGHT_UNUSED_SLOTS(value) \
    WN_ARTICLE_UNUSED_SLOT(1, value) WN_ARTICLE_UNUSED_SLOT(2, value) WN_ARTICLE_UNUSED_SLOT(3, value) \
    WN_ARTICLE_UNUSED_SLOT(4, value) WN_ARTICLE_UNUSED_SLOT(5, value) WN_ARTICLE_UNUSED_SLOT(6, value) \
    WN_ARTICLE_UNUSED_SLOT(7, value) WN_ARTICLE_UNUSED_SLOT(8, value) WN_ARTICLE_UNUSED_SLOT(9, value) \
    WN_ARTICLE_UNUSED_SLOT(10, value) WN_ARTICLE_UNUSED_SLOT(11, value) WN_ARTICLE_UNUSED_SLOT(12, value) \
    WN_ARTICLE_UNUSED_SLOT(13, value) WN_ARTICLE_UNUSED_SLOT(14, value) WN_ARTICLE_UNUSED_SLOT(15, value) \
    WN_ARTICLE_UNUSED_SLOT(16, value)

template <class W> struct ftMetaknightArticleActivator {
    static bool activate(W* weapon, soModuleAccesser* acc) { return ftMetaknight::activeArticle(weapon, acc); }
};

// Defined in the order of the original code.
template <class AssignmentList, class KindInfo, class Extra>
soArticle* soArticleMediatorImpl<ftMetaknightArticleList, AssignmentList, KindInfo, Extra>::generate(s32 articleId, soModuleAccesser* acc) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerate<ftMetaknightArticleActivator<wnMetaknightMantle> >(static_cast<ftMetaknightMantleLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    FT_METAKNIGHT_UNUSED_SLOTS(wnGetNullArticle())
    default: return wnGetNullArticle();
    }
}

template <class AssignmentList, class KindInfo, class Extra>
bool soArticleMediatorImpl<ftMetaknightArticleList, AssignmentList, KindInfo, Extra>::isGeneratable(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return isGeneratableSlot<ftMetaknightMantleLevel>(WN_ARTICLE_SLOT_TAGS);
    FT_METAKNIGHT_UNUSED_SLOTS(false)
    default: return false;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftMetaknightArticleList, AssignmentList, KindInfo, Extra>::getActiveNum(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return getActiveNumSlot<ftMetaknightMantleLevel>(WN_ARTICLE_SLOT_TAGS);
    FT_METAKNIGHT_UNUSED_SLOTS(0)
    default: return 0;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftMetaknightArticleList, AssignmentList, KindInfo, Extra>::getGenerateMaxNum(s32 articleId) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    FT_METAKNIGHT_UNUSED_SLOTS(0)
    default: return 0;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
bool soArticleMediatorImpl<ftMetaknightArticleList, AssignmentList, KindInfo, Extra>::shoot(soModuleAccesser* acc, soArticle* article) {
    switch (article->getArticleId()) {
    case 0: return shootSlot<wnMetaknightMantle>(article, WN_ARTICLE_SLOT_TAGS);
    FT_METAKNIGHT_UNUSED_SLOTS(true)
    default: return false;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
void soArticleMediatorImpl<ftMetaknightArticleList, AssignmentList, KindInfo, Extra>::deactivate() {
    m_pools.deactivate();
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftMetaknightArticleList, AssignmentList, KindInfo, Extra>::getMediateNum() { return 1; }

template <class AssignmentList, class KindInfo, class Extra>
void soArticleMediatorImpl<ftMetaknightArticleList, AssignmentList, KindInfo, Extra>::setAutoRecycle(bool enabled) { m_autoRecycle = enabled; }
