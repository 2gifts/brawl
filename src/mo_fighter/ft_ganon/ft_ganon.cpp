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
#define FT_GANON_ARTICLE_POOLS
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
#define FT_ARTICLE_KIND_INFO ftGanonArticleKindInfo
#define WN_KINETIC_MEDIATOR_INLINE_DTOR
#define FT_WEAK_KINETIC_ENERGY_DTOR
#define FT_FIGHTER_ANIMCMD_LONG
#define WN_WEAPON_ANIMCMD_LONG
#define SO_KINETIC_ENERGY_INLINE_CTOR
#define SO_KINETIC_ENERGY_ABSTRACT
#define FT_TEAM_TYPED_INTERFACE
#define WN_PARAM_ACCESSER_INLINE_DTOR
#define SO_CATCH_MODULE_CLING_SLOTS
#define MT_VEC3F_CTOR_NOINLINE // BYTES: the simple article's activation calls the constructor
#define FT_LINK_ORDER // BYTES: the shared headers in the form that gives the order of the original (ft/builder/ft_class_order.h)
#include <ft/builder/ft_class_order.h>
#include <ft/builder/ft_dol_array_list.h>
#include <ft/ganon/ft_ganon.h>
// BYTES: the original REL keeps the parameter accesser's weak copy (its destructor) which nothing references.
#pragma force_active on
#include <ft/ganon/ft_ganon_extend_param_accesser.h>
#pragma force_active reset
#include <ft/ft_class_info_impl.h>
#include <wn/wn_extend_param_accesser.h>
#include <ft/ganon/ft_ganon_status_uniq_process_ganon_kick.h>
#include <ft/ft_common_data_accesser.h>
#include <ft/ft_owner.h>
#include <ft/ft_resource_id_accesser_impl.h>
#include <so/article/so_article_mediator.h>
#include <so/catch/so_catch_module.h>
#include <so/so_value_accesser.h>

#undef WN_ARTICLE_NATIVE_BUILDERS
#define FT_BC ftGanonBuildConfig
#include <ft/builder/ft_builder_noinline.h>

// The articles' sound builder teardown inlines this empty destructor (same form as ft_pit.cpp and ft_snake.cpp).
inline soSound3dGeneratorAccesserImpl::~soSound3dGeneratorAccesserImpl() { }

// The beast's damage observer base is torn down inside its weak destructor (as in ft_pit.cpp).
inline soDamageEventObserver::~soDamageEventObserver() { }

// The simple article's teardown is a copy in each fighter that pools one (as in ft_purin.cpp).
inline wnSimple::~wnSimple() { }

inline soStatusModuleImpl::~soStatusModuleImpl() { }

// ftManager::setParamPattern selects the shared parameter-table variation.
extern int g_soValueVariation;
inline int soValueAccesser::getValueVariation() { return g_soValueVariation; }

// MATCH-ONLY: never emitted. The original writes ftClassInfo's type information with the class vtables, ahead of everything
// else; some inline function of the original header uses it (a cast is the only use found that has this effect).
static inline ftClassInfo* ftGanonNameClassInfo(soNullable* info) { return dynamic_cast<ftClassInfo*>(info); }

// MATCH-ONLY: an inline function in a header of the original casts a stage object to the article class; the cast puts the type
// names of the article among the first data of the unit (link order).
static inline Weapon& ftGanonArticleOwner(StageObject& object) { return dynamic_cast<Weapon&>(object); }

ftGanonExtendParamAccesser g_ftGanonExtendParamAccesser;

ftClassInfoImpl<Fighter_Ganon, ftGanon> g_ftClassInfoGanon;

// HYPOTHESIS: unnamed status process instances (not yet named in symbols.txt); the two Warlock Punch
// entries live in module 27 (sora_melee) because Kirby copies the move.
extern "C" {
extern soStatusUniqProcess g_ftGanonStatusUniqProcessGanonPunch;
extern soStatusUniqProcess g_ftGanonStatusUniqProcessGanonPunchTurn;
extern soStatusUniqProcess g_ftGanonStatusUniqProcessSpecialHiCling;
extern soStatusUniqProcess g_ftGanonStatusUniqProcessSpecialHiThrow;
extern soStatusUniqProcess g_ftGanonStatusUniqProcessSpecialS;
extern soStatusUniqProcess g_ftGanonStatusUniqProcessSpecialSCatch;
extern soStatusUniqProcess g_ftGanonStatusUniqProcessSpecialAirSCatch;
extern soStatusUniqProcess g_ftGanonStatusUniqProcessSpecialAirSFall;
extern soStatusUniqProcess g_ftGanonStatusUniqProcessSpecialAirSEnd;
extern soStatusUniqProcess g_ftGanonStatusUniqProcessFinalStart;
extern soStatusUniqProcess g_ftGanonStatusUniqProcessFinalAttack;
extern soStatusUniqProcess g_ftGanonStatusUniqProcessFinalEnd;
}

// ---- the article holders --------------------------------------------------------------------------------------------
// What the constructor of one of the articles is given: the kind record of the owner (kind 0, sub kind Ganon, copied into the
// descriptor), the heap module and the data block of the fighter kind.
// HYPOTHESIS: the original builds these in the holder constructor itself.
struct ftGanonArticleDataTag {
    bool m_unused;
    bool m_resourceGroup;
    ftGanonArticleDataTag() : m_unused(false), m_resourceGroup(false) { }
};

struct ftGanonArticleKind : wnArticleKindInfo {
    ftGanonArticleKind() {
        kind = 0;
        subKind = Fighter_Ganon;
    }
    s32 getSubKind() const { return subKind; } // HYPOTHESIS: accessor spelling (the lookup reads the kind through a call, as in ft_captain.cpp)
};

// The descriptor keeps the address of the kind temporary of the caller.
struct ftGanonArticleBuildInfo : wnArticleBuildInfo {
    ftGanonArticleBuildInfo(const wnArticleKindInfo& kindArg, soHeapModule* heap) {
        kindInfo = &kindArg;
        heapModule = heap;
    }
};

// The beast is built from the data of the fighter kind.
template <>
inline wnInstanceHolder<wnGanonBeast, ftGanonArticleKindInfo, soIntToType<0> >::wnInstanceHolder(soModuleAccesser* acc) :
    m_instance(0, ftGanonArticleBuildInfo(ftGanonArticleKind(), static_cast<soHeapModule*>(acc->m_enumerationStart->m_heapModule)),
               g_ftCommonDataAccesser.getWeaponData<wnGanonBeastData>(ftGanonArticleKind().getSubKind(), &ftGanonArticleDataTag().m_resourceGroup)) { }

// The simple article (the shared generic article) is built from the simple data of the fighter kind.
struct ftGanonSimpleKind : wnSimpleKindInfo {
    ftGanonSimpleKind() : wnSimpleKindInfo(Fighter_Ganon) { }
    s32 getSubKind() const { return subKind; } // HYPOTHESIS: accessor spelling, as the article kind's
};
template <>
inline wnInstanceHolder<wnSimple, ftGanonArticleKindInfo, soIntToType<1> >::wnInstanceHolder(soModuleAccesser* acc) :
    m_instance(1, wnSimpleConstructionInfo(wnSimpleKindInfo(Fighter_Ganon), acc->m_enumerationStart->m_heapModule),
               g_ftCommonDataAccesser.getSimpleData(static_cast<ftKind>(ftGanonSimpleKind().getSubKind()),
                                                    &ftGanonArticleDataTag().m_resourceGroup), false) { }

ftGanon::ftGanon(s32 entryId,
                 Heaps::HeapType instHeap,
                 Heaps::HeapType nwModelInstHeap,
                 Heaps::HeapType nwMotionInstHeap) :
    ftFighterBuilder<ftGanonBuildConfig>(entryId,
                                         Fighter_Ganon,
                                         instHeap,
                                         nwModelInstHeap,
                                         nwMotionInstHeap),
    m_data(g_ftCommonDataAccesser.getData(Fighter_Ganon)) {
    // Register the status processes in action order; entries 2 and 12 have no process.
    soStatusUniqProcess* processes[16] = {0};
    processes[0] = &g_ftGanonStatusUniqProcessGanonPunch;
    processes[1] = &g_ftGanonStatusUniqProcessSpecialS;
    processes[3] = &g_ftGanonStatusUniqProcessGanonKick;
    processes[4] = &g_ftGanonStatusUniqProcessFinalStart;
    processes[5] = &g_ftGanonStatusUniqProcessGanonPunchTurn;
    processes[6] = &g_ftGanonStatusUniqProcessSpecialSCatch;
    processes[7] = &g_ftGanonStatusUniqProcessSpecialAirSCatch;
    processes[8] = &g_ftGanonStatusUniqProcessSpecialAirSFall;
    processes[9] = &g_ftGanonStatusUniqProcessSpecialAirSEnd;
    processes[10] = &g_ftGanonStatusUniqProcessSpecialHiCling;
    processes[11] = &g_ftGanonStatusUniqProcessSpecialHiThrow;
    processes[13] = &g_ftGanonStatusUniqProcessGanonKickEnd;
    processes[14] = &g_ftGanonStatusUniqProcessFinalAttack;
    processes[15] = &g_ftGanonStatusUniqProcessFinalEnd;
    m_moduleAccesser->getStatusModule().addRangeUniqProc(processes, 16);
}

// HYPOTHESIS: extend param group 3 (ftData + 0x88) holds the Wizard's Foot parameters.
float* ftGanon::getGanonKickParam() { return static_cast<float*>(g_ftCommonDataAccesser.getData(Fighter_Ganon)->extendParam[3]); }

void ftGanon::notifyEventCollisionAttackFighter(soCollisionLog* collisionLog, soModuleAccesser* moduleAccesser) {
    switch (moduleAccesser->getStatusModule().getStatusKind()) {
    case 0x115:
        g_ftGanonStatusUniqProcessGanonKick.onHit(moduleAccesser);
        break;
    }
}

// The Final Smash status process (ft_ganon_status_uniq_process_final.cpp) ends the transformation on this event; only
// its static hook is needed here.
class ftGanonStatusUniqProcessFinalAttack {
public:
    static void check_final_end(soLinkEventArgs* event, soModuleAccesser* moduleAccesser, StageObject* sender, int unk);
};

// HYPOTHESIS: the catch request (event 8) of a fighter Ganondorf grabs with the Flame Choke (statuses 0x113/0x114): the
// receiver marks it done and, for requests 0xe7/0xe8, answers with the node it is held by.
struct ftGanonLinkEventCatch : soLinkEventArgs {
    int m_nodeId;    // +0x8
    int m_request;   // +0xC
    int unk10;
    int unk14;
    int unk18;
    bool unk1C;
};

// HYPOTHESIS: the cut event (0xe) of the cling; unk5 set means the victim was released without an end status.
struct ftGanonLinkEventCut : soLinkEventArgs {
    bool unk5;
};

void ftGanon::notifyEventLink(soLinkEventArgs* eventInfo, soModuleAccesser* moduleAccesser, StageObject* stageObj, int unk4) {
    int status = moduleAccesser->getStatusModule().getStatusKind();
    switch (eventInfo->m_eventKind) {
    case 4:
        ftGanonStatusUniqProcessFinalAttack::check_final_end(eventInfo, moduleAccesser, stageObj, unk4);
        break;
    case 8: {
        ftGanonLinkEventCatch* event = static_cast<ftGanonLinkEventCatch*>(eventInfo);
        if (event->m_request == 0xe6 && status == 0x114) {
            moduleAccesser->getStatusModule().changeStatusRequest(0x11c, moduleAccesser);
            event->_0x4 = true;
            event->unk1C = false;
            static_cast<soCatchModule*>(moduleAccesser->m_enumerationStart->m_catchModule)->setCatch(stageObj->m_taskId);
            return;
        }
        if (status == 0x113 && event->m_request == 0xe7) {
            moduleAccesser->getStatusModule().changeStatusRequest(0x118, moduleAccesser);
            event->_0x4 = true;
            event->m_nodeId = moduleAccesser->getModelModule().getCorrectNodeId(0x12c);
            return;
        }
        if (status == 0x113 && event->m_request == 0xe8) {
            moduleAccesser->getStatusModule().changeStatusRequest(0x119, moduleAccesser);
            event->_0x4 = true;
            event->m_nodeId = moduleAccesser->getModelModule().getCorrectNodeId(0x12c);
            return;
        }
        break;
    }
    case 0xe:
        switch (status) {
        case 0x11c:
        case 0x11d: {
            soCatchModule* catchModule = static_cast<soCatchModule*>(m_moduleAccesser->m_enumerationStart->m_catchModule);
            catchModule->setSendCutEvent(false);
            static_cast<soCatchModule*>(m_moduleAccesser->m_enumerationStart->m_catchModule)->clingCut(false);
            if (!static_cast<ftGanonLinkEventCut*>(eventInfo)->unk5) {
                m_moduleAccesser->getStatusModule().changeStatusRequest(0x3b, m_moduleAccesser);
            }
            return;
        }
        }
        break;
    }
    Fighter::notifyEventLink(eventInfo, moduleAccesser, stageObj, unk4);
}

// The beast of the Final Smash starts where the fighter stands, facing its way, on the team of its owner.
bool ftGanon::activeArticle(wnGanonBeast* weapon, soModuleAccesser* acc) {
    soPostureModule& posture = acc->getPostureModule();
    Fighter& fighter = dynamic_cast<Fighter&>(acc->getStageObject());
    soResourceModule& resources = acc->getResourceModule();
    int founderTaskId = acc->getStageObject().getTaskId();
    float lr = posture.getLr();
    Vec3f pos = posture.getPos();
    weapon->activate(founderTaskId, dynamic_cast<ftResourceIdAccesserImpl&>(*resources.getResourceIdAccesser()).getFinalResId(),
        fighter.getOwner()->getTeam(), &pos, lr);
    acc->getWorkManageModule().setInt(weapon->getTaskId(), 0x20000000);
    return true;
}

bool ftGanon::activeArticle(wnSimple* weapon, soModuleAccesser* acc) {
    int founderTaskId;
    soResourceModule& resources = acc->getResourceModule();
    founderTaskId = acc->getStageObject().m_taskId;
    weapon->activate(founderTaskId, resources.getResourceIdAccesser()->getEtcResId(),
        static_cast<const wnSimpleData*>(g_ftCommonDataAccesser.getData(Fighter_Ganon)->extendParam[5]),
        true, false, Vec3f(0.0f, 0.0f, 0.0f), 0xffff, 0xffff, 0, true, false, -1, 0, false, 2, 0, false);
    return true;
}

// ---- the article mediator -------------------------------------------------------------------------------------------
// Slots: 0 Beast, 1 Simple (the rest are unused).

#define FT_GANON_UNUSED_SLOTS(value) \
    WN_ARTICLE_UNUSED_SLOT(2, value) WN_ARTICLE_UNUSED_SLOT(3, value) WN_ARTICLE_UNUSED_SLOT(4, value) \
    WN_ARTICLE_UNUSED_SLOT(5, value) WN_ARTICLE_UNUSED_SLOT(6, value) WN_ARTICLE_UNUSED_SLOT(7, value) \
    WN_ARTICLE_UNUSED_SLOT(8, value) WN_ARTICLE_UNUSED_SLOT(9, value) WN_ARTICLE_UNUSED_SLOT(10, value) \
    WN_ARTICLE_UNUSED_SLOT(11, value) WN_ARTICLE_UNUSED_SLOT(12, value) WN_ARTICLE_UNUSED_SLOT(13, value) \
    WN_ARTICLE_UNUSED_SLOT(14, value) WN_ARTICLE_UNUSED_SLOT(15, value) WN_ARTICLE_UNUSED_SLOT(16, value)

template <class W> struct ftGanonArticleActivator;
template <> struct ftGanonArticleActivator<wnGanonBeast> {
    static bool activate(wnGanonBeast* weapon, soModuleAccesser* acc) { return ftGanon::activeArticle(weapon, acc); }
};
template <> struct ftGanonArticleActivator<wnSimple> {
    static bool activate(wnSimple* weapon, soModuleAccesser* acc) { return ftGanon::activeArticle(weapon, acc); }
};

// Defined in the order of the original code.
template <class AssignmentList, class KindInfo, class Extra>
soArticle* soArticleMediatorImpl<ftGanonArticleList, AssignmentList, KindInfo, Extra>::generate(s32 articleId, soModuleAccesser* acc) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerate<ftGanonArticleActivator<wnGanonBeast> >(static_cast<ftGanonBeastLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerate<ftGanonArticleActivator<wnSimple> >(static_cast<ftGanonSimpleLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    FT_GANON_UNUSED_SLOTS(wnGetNullArticle())
    default: return wnGetNullArticle();
    }
}

template <class AssignmentList, class KindInfo, class Extra>
bool soArticleMediatorImpl<ftGanonArticleList, AssignmentList, KindInfo, Extra>::isGeneratable(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return isGeneratableSlot<ftGanonBeastLevel>(WN_ARTICLE_SLOT_TAGS);
    case 1: return isGeneratableSlot<ftGanonSimpleLevel>(WN_ARTICLE_SLOT_TAGS);
    FT_GANON_UNUSED_SLOTS(false)
    default: return false;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftGanonArticleList, AssignmentList, KindInfo, Extra>::getActiveNum(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return getActiveNumSlot<ftGanonBeastLevel>(WN_ARTICLE_SLOT_TAGS);
    case 1: return getActiveNumSlot<ftGanonSimpleLevel>(WN_ARTICLE_SLOT_TAGS);
    FT_GANON_UNUSED_SLOTS(0)
    default: return 0;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftGanonArticleList, AssignmentList, KindInfo, Extra>::getGenerateMaxNum(s32 articleId) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    FT_GANON_UNUSED_SLOTS(0)
    default: return 0;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
bool soArticleMediatorImpl<ftGanonArticleList, AssignmentList, KindInfo, Extra>::shoot(soModuleAccesser* acc, soArticle* article) {
    switch (article->getArticleId()) {
    case 0: return shootSlot<wnGanonBeast>(article, WN_ARTICLE_SLOT_TAGS);
    case 1: return shootSlot<wnSimple>(article, WN_ARTICLE_SLOT_TAGS);
    FT_GANON_UNUSED_SLOTS(true)
    default: return false;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
void soArticleMediatorImpl<ftGanonArticleList, AssignmentList, KindInfo, Extra>::deactivate() {
    m_pools.deactivate();
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftGanonArticleList, AssignmentList, KindInfo, Extra>::getMediateNum() { return 2; }

template <class AssignmentList, class KindInfo, class Extra>
void soArticleMediatorImpl<ftGanonArticleList, AssignmentList, KindInfo, Extra>::setAutoRecycle(bool enabled) { m_autoRecycle = enabled; }
