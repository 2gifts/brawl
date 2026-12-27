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
#define FT_POOL_ROOT_NONPOLYMORPHIC
#define SO_GENERAL_WORK_BOUNDED_CLEAR
#define FT_BUILDER_HELPERS_WEAK // BYTES: the builder helpers are weak copies inside the destructor tree (ft/builder/ft_builder_noinline.h)
// The article pools, the kinetic mediator and the team and kinetic module destructors in the original's form (RTTI names,
// weak copies): wn/wn_article_pool.h, ft/builder/ft_builder_kinetic.h, so/team/so_team.h, so/kinetic/so_kinetic_module_impl.h.
#define WN_ARTICLE_POOL_INSTANCE_NAMES
#define SO_ARRAY_LINE_HIERARCHY_RENAMED
#define FT_KINETIC_MEDIATOR_TEMPLATE_NAME
#define FT_KINETIC_MEDIATOR_T_TEMPLATE_NAME
#define FT_KINETIC_MEDIATOR_T_OUT_OF_CLASS
#define FT_KINETIC_IMPL_DTOR_INLINE
#define SO_TEAM_DTOR_WEAK // BYTES: a weak copy of the team destructor in the REL
#define FT_ARTICLE_KIND_INFO ftPurinArticleKindInfo
#define FT_FIGHTER_ANIMCMD_LONG
#define WN_WEAPON_ANIMCMD_LONG
#define SO_KINETIC_ENERGY_INLINE_CTOR
#define FT_TEAM_TYPED_INTERFACE
#define FT_LINK_ORDER // BYTES: the shared headers in the form that gives the order of the original (ft/builder/ft_class_order.h)
#include <ft/ft_event_unit_instance.h>
#include <ut/ut_list.h>
#include <ft/builder/ft_class_order.h>
#include <so/so_instance_manager.h>
class soAnimCmdControlUnit;
// BYTES: the fighter's and the accessory's control-unit managers call their empty base destructor (never_inline), while the
// kinetic managers inline theirs, so the form is chosen for this element type only.
template <>
class soInstanceManagerFullProperty<soAnimCmdControlUnit> : public soInstanceManager<soAnimCmdControlUnit>,
                                      public soInstanceManagerPriorityPolicy<soAnimCmdControlUnit>,
                                      public soInstanceManagerAttributePolicy<soAnimCmdControlUnit> {
public:
    // UBFIX: There should have been a virtual dtor in the base class
    ~soInstanceManagerFullProperty() __attribute__((never_inline)) { }
    virtual s32 add(soAnimCmdControlUnit& p1, s32 p2) {
        return add(p1, p2, soAttributeFlag(), -1);
    }

    virtual s32 add(soAnimCmdControlUnit&, s32, soAttributeFlag, s16) = 0;
    virtual u32 capacity() = 0;
    virtual soAnimCmdControlUnit& atIndexFast(s32 index) { return this->at(index); }
    virtual soInstanceUnitFullProperty<soAnimCmdControlUnit>& atUnitIndexFast(s32 index) = 0;
    virtual s32 getIndex(s32 index) const = 0;
};
#include <ft/builder/ft_dol_array_list.h>
#include <ft/purin/ft_purin.h>
// BYTES: the original REL keeps the parameter accesser's weak copies (Ex setup and destructor) that nothing references.
#pragma force_active on
#include <ft/purin/ft_purin_extend_param_accesser.h>
#pragma force_active reset
#include <ft/ft_class_info_impl.h>
#include <ft/ft_owner.h>
#include <so/article/so_generate_article_manage_module.h>
#include <so/damage/so_damage.h>
#include <so/so_value_accesser.h>
#include <ft/purin/ft_purin_status_uniq_process.h>
#include <ft/purin/ft_purin_status_uniq_process_special_n.h>

#define FT_BC ftPurinBuildConfig
#include <ft/builder/ft_builder_noinline.h>

inline soStatusModuleImpl::~soStatusModuleImpl() { }
inline wnSimple::~wnSimple() { }

// ftManager::setParamPattern selects the shared parameter-table variation.
extern int g_soValueVariation;
inline int soValueAccesser::getValueVariation() { return g_soValueVariation; }

// HYPOTHESIS: the original writes ftClassInfo's type information with the class vtables, ahead of everything else, so an inline
// function that names the class comes before the globals. Only its effect on the order is known; it emits no code.
static inline ftClassInfo* ftPurinNameClassInfo(soNullable* info) { return dynamic_cast<ftClassInfo*>(info); }

// HYPOTHESIS: likewise an inline function that casts a stage object to the article class puts the type names of the article among
// the first data of the unit.
static inline Weapon& ftPurinArticleOwner(StageObject& object) { return dynamic_cast<Weapon&>(object); }

ftPurinExtendParamAccesser g_ftPurinExtendParamAccesser;

ftClassInfoImpl<Fighter_Jigglypuff, ftPurin> g_ftClassInfoPurin;

// The costume accessory uses the shared simple article, built from the data of the owner's kind.
#include <ft/builder/ft_builder_article.h>
template <>
inline wnInstanceHolder<wnSimple, ftPurinArticleKindInfo, soIntToType<0> >::wnInstanceHolder(soModuleAccesser* acc) :
    m_instance(0, wnSimpleConstructionInfo(wnSimpleKindInfo(Fighter_Purin), acc->m_enumerationStart->m_heapModule),
               g_ftCommonDataAccesser.getSimpleData(static_cast<ftKind>(wnSimpleKindInfo(Fighter_Purin).subKind),
                                                    &ftArticleDataFlags().get().resourceGroup),
               false) { }

ftPurin::ftPurin(s32 entryId,
                 Heaps::HeapType instHeap,
                 Heaps::HeapType nwModelInstHeap,
                 Heaps::HeapType nwMotionInstHeap) :
    ftFighterBuilder<ftPurinBuildConfig>(entryId,
                                         Fighter_Jigglypuff,
                                         instHeap,
                                         nwModelInstHeap,
                                         nwMotionInstHeap),
    m_data(g_ftCommonDataAccesser.getData(Fighter_Jigglypuff)) {
    // Register the fourteen character-specific status processes in action order.
    soStatusUniqProcess* processes[14];
    processes[0] = &g_ftPurinStatusUniqProcessSpecialNStart;
    processes[1] = &g_ftPurinStatusUniqProcessSpecialS;
    processes[2] = &g_ftPurinStatusUniqProcessSpecialHi;
    processes[3] = &g_ftPurinStatusUniqProcessSpecialLw;
    processes[4] = &g_ftPurinStatusUniqProcessFinal;
    processes[5] = &g_ftPurinStatusUniqProcessSpecialNHold;
    processes[6] = &g_ftPurinStatusUniqProcessSpecialNHoldMax;
    processes[7] = &g_ftPurinStatusUniqProcessSpecialNRoll;
    processes[8] = &g_ftPurinStatusUniqProcessSpecialNRollAir;
    processes[9] = &g_ftPurinStatusUniqProcessSpecialNTurn;
    processes[10] = &g_ftPurinStatusUniqProcessSpecialNEnd;
    processes[11] = &g_ftPurinStatusUniqProcessSpecialNHitEnd;
    processes[12] = &g_ftPurinStatusUniqProcessFinal;
    processes[13] = &g_ftPurinStatusUniqProcessFinal;
    m_moduleAccesser->getStatusModule().addRangeUniqProc(processes, 14);
}

void ftPurin::onStart(int kind) {
    // Costume variant 2 replaces article zero when the fighter starts.
    if (static_cast<int>(getOwner()->getFighterColor()) == 2) {
        soGenerateArticleManageModule& articles =
            *static_cast<soGenerateArticleManageModule*>(m_moduleAccesser->m_enumerationStart->m_generateArticleManageModule);
        articles.removeExist(0, 0);
        soArticle* article = static_cast<soGenerateArticleManageModule*>(
            m_moduleAccesser->m_enumerationStart->m_generateArticleManageModule)->generate(0, false, false);
        if (!article->isNull()) {
            static_cast<soGenerateArticleManageModule*>(
                m_moduleAccesser->m_enumerationStart->m_generateArticleManageModule)->entry(article);
        }
    }
    Fighter::onStart(kind);
}

void ftPurin::notifyEventChangeSituation(SituationKind kind, SituationKind previous, soModuleAccesser* acc) {
    switch (acc->getStatusModule().getStatusKind()) {
    case 0x114:
        // Pound consumes this reset request in its aerial speed update.
        acc->getWorkManageModule().onFlag(0x22000012);
        break;
    }
    Fighter::notifyEventChangeSituation(kind, previous, acc);
}

void ftPurin::notifyEventCollisionAttackFighter(soCollisionLog* log, soModuleAccesser* acc) {
    // HYPOTHESIS: byte 0x21 selects the collision result; only value 1
    // requests the Rollout hit response. Its enum identity is unresolved.
    if (log->m_kind == 1) {
        switch (acc->getStatusModule().getStatusKind()) {
        case 0x119:
        case 0x11a:
            acc->getWorkManageModule().onFlag(0x22000012);
            break;
        }
    }
}

bool ftPurin::notifyEventCollisionAttackCheck(u32 flags) {
    soModuleAccesser* acc = m_moduleAccesser;
    switch (acc->getStatusModule().getStatusKind()) {
    case 0x119:
    case 0x11a:
        if (acc->getWorkManageModule().isFlag(0x22000012)) {
            acc->getWorkManageModule().offFlag(0x22000012);
            if (ftPurinStatusUniqProcessSpecialNUtility::ftProcHitSpecialNPurin(acc) == true) {
                return true;
            }
        }
        break;
    }
    return Fighter::notifyEventCollisionAttackCheck(flags);
}

void ftPurin::notifyEventOnDamage(soDamage* damage, bool flag, soModuleAccesser* acc) {
    switch (acc->getStatusModule().getStatusKind()) {
    case 0x117:
    case 0x118:
    case 0x119:
    case 0x11a:
    case 0x11b:
    case 0x11c:
    case 0x11d:
        // Read the five unsigned attribute bits; the SDK enum bitfield is signed.
        if ((*reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(&damage->m_attackData) + 0x30) & 0x1f) == soCollisionAttackData::Attribute_Turn) {
            ftPurinStatusUniqProcessSpecialNUtility::ftProcDamageTurnPurinSpecialN(acc);
        }
        break;
    }
    Fighter::notifyEventOnDamage(damage, flag, acc);
}

bool ftPurin::activeArticle(wnSimple* article, soModuleAccesser* acc) {
    // BYTES: declaration order retains the founder ID in its native register.
    s32 founderTaskId;
    ftData* data = g_ftCommonDataAccesser.getData(Fighter_Purin);
    // HYPOTHESIS: source member name. Offset 0x64 contains the simple-article
    // data table; its first element is consumed by this accessory activator.
    wnSimpleData** articleData = *reinterpret_cast<wnSimpleData***>(data->unk58 + 0x0c);
    soResourceModule& resources = acc->getResourceModule();
    founderTaskId = acc->getStageObject().m_taskId;
    article->activate(founderTaskId, resources.getResourceIdAccesser()->getMdlResId(),
        articleData[0], false, true, Vec3f(0.0f, 0.0f, 0.0f), 0xffff, 0xffff,
        0, true, false, -1, 0, true, 2, 0, true);
    return true;
}

// ---- the article mediator -------------------------------------------------------------------------------------------
// Slot 0 is the accessory (the rest are unused).
struct ftPurinArticleActivator {
    static bool activate(wnSimple* article, soModuleAccesser* acc) { return ftPurin::activeArticle(article, acc); }
};

// Defined in the order of the original code.
template <class AssignmentList, class KindInfo, class Extra>
soArticle* soArticleMediatorImpl<ftPurinArticleList, AssignmentList, KindInfo, Extra>::generate(s32 articleId, soModuleAccesser* acc) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerate<ftPurinArticleActivator>(static_cast<ftPurinSimpleLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    WN_ARTICLE_UNUSED_SLOTS_FROM_1(wnGetNullArticle())
    default: return wnGetNullArticle();
    }
}

template <class AssignmentList, class KindInfo, class Extra>
bool soArticleMediatorImpl<ftPurinArticleList, AssignmentList, KindInfo, Extra>::isGeneratable(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return isGeneratableSlot<ftPurinSimpleLevel>(WN_ARTICLE_SLOT_TAGS);
    WN_ARTICLE_UNUSED_SLOTS_FROM_1(false)
    default: return false;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftPurinArticleList, AssignmentList, KindInfo, Extra>::getActiveNum(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return getActiveNumSlot<ftPurinSimpleLevel>(WN_ARTICLE_SLOT_TAGS);
    WN_ARTICLE_UNUSED_SLOTS_FROM_1(0)
    default: return 0;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftPurinArticleList, AssignmentList, KindInfo, Extra>::getGenerateMaxNum(s32 articleId) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    WN_ARTICLE_UNUSED_SLOTS_FROM_1(0)
    default: return 0;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
bool soArticleMediatorImpl<ftPurinArticleList, AssignmentList, KindInfo, Extra>::shoot(soModuleAccesser*, soArticle* article) {
    switch (article->getArticleId()) {
    case 0: return shootSlot<wnSimple>(article, WN_ARTICLE_SLOT_TAGS);
    WN_ARTICLE_UNUSED_SLOTS_FROM_1(true)
    default: return false;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
void soArticleMediatorImpl<ftPurinArticleList, AssignmentList, KindInfo, Extra>::deactivate() {
    m_pools.deactivate();
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftPurinArticleList, AssignmentList, KindInfo, Extra>::getMediateNum() { return 1; }

template <class AssignmentList, class KindInfo, class Extra>
void soArticleMediatorImpl<ftPurinArticleList, AssignmentList, KindInfo, Extra>::setAutoRecycle(bool enabled) { m_autoRecycle = enabled; }
