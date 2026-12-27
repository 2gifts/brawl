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
#define FT_MARIO_ARTICLE_POOLS
#define FT_NOINLINE_SEARCH_BUILDER
#define FT_DISGUISE_NULL_ENTRIES_INLINE // BYTES, link order: ft/builder/ft_builder_animcmd.h
#define WN_STATUS_PROC_ARG_HOLDER_DTOR_NOINLINE
#define WN_PARAM_CUSTOMIZE_INLINE_DTOR
// F.L.U.D.D.'s water pool under the original template names (wn/wn_article_pool_lazy.h): this unit owns its holder teardown.
#define WN_MARIO_PUMP_LAZY_POOLS
#define WN_ARTICLE_POOL_LAZY_SUB_DTORS_INLINE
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
#define FT_ARTICLE_KIND_INFO ftMarioArticleKindInfo
#define SO_KINETIC_ROTATION_FIELDWISE_ZERO // BYTES: so/so_kinetic_energy_normal.h
#define WN_KINETIC_MEDIATOR_INLINE_DTOR
#define FT_WEAK_KINETIC_ENERGY_DTOR
#define FT_FIGHTER_ANIMCMD_LONG
#define WN_WEAPON_ANIMCMD_LONG
#define SO_KINETIC_ENERGY_INLINE_CTOR
#define SO_KINETIC_ENERGY_ABSTRACT
#define FT_TEAM_TYPED_INTERFACE
// The general form of the article holder's constructor is the fireball's, the one the builder calls out of line (five
// fireballs). BYTES, link order: it is defined inside the class, or it would come out after the fighter's own functions.
#define FT_ARTICLE_HOLDER_INIT (1, ftMarioArticleBuildInfo(ftMarioArticleKind(), static_cast<soHeapModule*>(acc->m_enumerationStart->m_heapModule)), \
               static_cast<const wnMarioFireballData*>(g_ftCommonDataAccesser.getWeaponData7(static_cast<ftKind>(ftMarioArticleKind().getSubKind()), &ftArticleDataFlags().get().resourceGroup)))
#define FT_KINETIC_GENERIC_DTOR_INLINE
#define SO_ARTICLE_CHECK_ACTIVATE
#define WN_ARTICLE_COUNT_CHECK_ACTIVATE
#define FT_LINK_ORDER // BYTES: the shared headers in the form that gives the order of the original (ft/builder/ft_class_order.h)
#include <ft/builder/ft_class_order.h>
#include <ft/builder/ft_dol_array_list.h>
#include <ft/mario/ft_mario.h>
// BYTES: the original REL keeps the parameter accessers' weak copies (Ex setup and destructor) that nothing references.
#pragma force_active on
#include <ft/mario/ft_mario_extend_param_accesser.h>
#pragma force_active reset
#include <ft/ft_class_info_impl.h>
#include <ft/mario/ft_mario_transactor.h>
#include <ft/ft_kinetic_energy.h>
#include <ft/builder/ft_builder_animcmd.h>
#include <ft/ft_reflector_group.h>
#include <ft/ft_owner.h>
#include <ft/ft_util.h>
#include <ft/ft_resource_id_accesser_impl.h>
#include <ft/builder/ft_builder_article.h>
#include <so/article/so_generate_article_manage_module.h>
#include <wn/wn_article_pool.h>
#include <so/link/so_link_event_presenter.h>

#undef WN_ARTICLE_NATIVE_BUILDERS
#define FT_BC ftMarioBuildConfig
#include <ft/builder/ft_builder_noinline.h>

// The articles' sound builder teardown inlines this empty destructor (same form as ft_pit.cpp and ft_snake.cpp).
inline soSound3dGeneratorAccesserImpl::~soSound3dGeneratorAccesserImpl() { }

inline soStatusModuleImpl::~soStatusModuleImpl() { }

// The Pump's controller teardown inlines this destructor.
inline soControllerModuleLinkRef::~soControllerModuleLinkRef() { }

// ftManager::setParamPattern selects the shared parameter-table variation.
extern int g_soValueVariation;
inline int soValueAccesser::getValueVariation() { return g_soValueVariation; }

// MATCH-ONLY: never emitted. The original writes ftClassInfo's type information with the class vtables, ahead of everything
// else; some inline function of the original header uses it (a cast is the only use found that has this effect).
static inline ftClassInfo* ftMarioNameClassInfo(soNullable* info) { return dynamic_cast<ftClassInfo*>(info); }

// MATCH-ONLY: an inline function in a header of the original casts a stage object to the article class; the cast puts the type
// names of the article among the first data of the unit (link order).
static inline Weapon& ftMarioArticleOwner(StageObject& object) { return dynamic_cast<Weapon&>(object); }

ftMarioExtendParamAccesser g_ftMarioExtendParamAccesser;
ftMarioDExtendParamAccesser g_ftMarioDExtendParamAccesser;

ftClassInfoImpl<Fighter_Mario, ftMario> g_ftClassInfoMario;
ftClassInfoImpl<Fighter_MarioD, ftMarioD> g_ftClassInfoMarioD;

// HYPOTHESIS: unnamed status process instances (not yet named in symbols.txt).
extern "C" {
extern soStatusUniqProcess g_ftMarioStatusUniqProcessSpecialN;
extern soStatusUniqProcess g_ftMarioStatusUniqProcessSpecialS;
extern soStatusUniqProcess g_ftMarioStatusUniqProcessSpecialHi;
extern soStatusUniqProcess g_ftMarioStatusUniqProcessSpecialLwShoot;
}

// ---- the article holders --------------------------------------------------------------------------------------------
// The data blocks of the articles come from the common data accessor of sora_melee (only declared here).

// The kind record of the owner (kind 0, sub kind Mario) and the heap the articles are built from.
// The descriptor keeps the address of the caller's kind temporary (taken by reference: a by-value copy would add a
// stack slot the holder and builder frames do not have).
struct ftMarioArticleKind : wnArticleKindInfo {
    ftMarioArticleKind() {
        kind = 0;
        subKind = Fighter_Mario;
    }
    s32 getSubKind() const { return subKind; } // HYPOTHESIS: accessor spelling, as in ft_snake
};
struct ftMarioArticleBuildInfo : wnArticleBuildInfo {
    ftMarioArticleBuildInfo(const ftMarioArticleKind& kindArg, soHeapModule* heap) {
        kindInfo = &kindArg;
        heapModule = heap;
    }
};

// BYTES, link order: as an inline specialization the null array's getter (and pushRange) comes out ahead of the select
// holder's destructor.
template <>
inline soArrayNull<const acAnimCmdConv*>* soAnimCmdNullArrayHolder::getInstance() {
    static soArrayNull<const acAnimCmdConv*> instance;
    return &instance;
}

// The other holders are inlined into the builder.
template <>
inline wnInstanceHolder<wnMarioMantle, ftMarioArticleKindInfo, soIntToType<0> >::wnInstanceHolder(soModuleAccesser* acc) :
    m_instance(0, ftMarioArticleBuildInfo(ftMarioArticleKind(), static_cast<soHeapModule*>(acc->m_enumerationStart->m_heapModule)),
               static_cast<const wnMarioMantleData*>(g_ftCommonDataAccesser.getWeaponData8(static_cast<ftKind>(ftMarioArticleKind().getSubKind()), &ftArticleDataFlags().get().resourceGroup))) { }
template <>
inline wnInstanceHolder<wnMarioPump, ftMarioArticleKindInfo, soIntToType<2> >::wnInstanceHolder(soModuleAccesser* acc) :
    m_instance(2, ftMarioArticleBuildInfo(ftMarioArticleKind(), static_cast<soHeapModule*>(acc->m_enumerationStart->m_heapModule)),
               static_cast<const wnMarioPumpData*>(g_ftCommonDataAccesser.getWeaponData9(static_cast<ftKind>(ftMarioArticleKind().getSubKind()), &ftArticleDataFlags().get().resourceGroup))) { }
template <>
inline wnInstanceHolder<wnMarioHugeFlame, ftMarioArticleKindInfo, soIntToType<3> >::wnInstanceHolder(soModuleAccesser* acc) :
    m_instance(3, ftMarioArticleBuildInfo(ftMarioArticleKind(), static_cast<soHeapModule*>(acc->m_enumerationStart->m_heapModule)),
               static_cast<const wnMarioHugeFlameData*>(g_ftCommonDataAccesser.getWeaponData11(static_cast<ftKind>(ftMarioArticleKind().getSubKind()), &ftArticleDataFlags().get().resourceGroup))) { }

ftMario::ftMario(s32 entryId,
                 Heaps::HeapType instHeap,
                 Heaps::HeapType nwModelInstHeap,
                 Heaps::HeapType nwMotionInstHeap) :
    ftFighterBuilder<ftMarioBuildConfig>(entryId,
                                         Fighter_Mario,
                                         instHeap,
                                         nwModelInstHeap,
                                         nwMotionInstHeap),
    m_data(g_ftCommonDataAccesser.getData(Fighter_Mario)),
    unk2DBD4(0) {
    // Register the status processes in action order; entries without a process stay empty.
    soStatusUniqProcess* processes[7] = {0};
    processes[0] = &g_ftMarioStatusUniqProcessSpecialN;
    processes[1] = &g_ftMarioStatusUniqProcessSpecialS;
    processes[2] = &g_ftMarioStatusUniqProcessSpecialHi;
    processes[6] = &g_ftMarioStatusUniqProcessSpecialLwShoot;
    m_moduleAccesser->getStatusModule().addRangeUniqProc(processes, 7);
    // The cape: build the reflector group from the common data record (+0x8c) and install it as group 2.
    void* reflectorRecord = *reinterpret_cast<void**>(reinterpret_cast<u8*>(m_data) + 0x8c);
    u8 shape[0x20];
    ftReflectorGroupDraft group;
    FT_REFLECTOR_GROUP_CLEAR(group);
    ftUtil::convertReflectorData(reflectorRecord, shape, &group);
    m_moduleAccesser->getCollisionReflectorModule().add(reinterpret_cast<soCollisionReflectorGroupData*>(&group), 2);
    m_moduleAccesser->getCollisionReflectorModule().setStatus(0, 0, 2);
}

ftMario::~ftMario() { }

// ---- the fighter overrides ------------------------------------------------------------------------------------------
// Work 0x10000040 / 0x10000041 hold the charge of the Pump and the frames the Pump article is kept after its owner lost it.
// HYPOTHESIS: meaning of the works.
void ftMario::onStart(int startKind) {
    // HYPOTHESIS: the flag 0x1200003d marks a pending fighter change, cleared on every start.
    m_moduleAccesser->getWorkManageModule().offFlag(0x1200003d);
    m_moduleAccesser->getWorkManageModule().setInt(0, 0x10000040);
    m_moduleAccesser->getWorkManageModule().setInt(0, 0x10000041);
    Fighter::onStart(startKind);
    // HYPOTHESIS: the common effect 0x1a is the Pump spray.
    m_moduleAccesser->getEffectModule().removeCommon(0x1a);
}

void ftMario::onDeadEnd() {
    m_moduleAccesser->getWorkManageModule().setInt(0, 0x10000041);
    m_moduleAccesser->getGenerateArticleManageModule().removeExist(2, 0);
    Fighter::onDeadEnd();
}

// While the Pump article exists its countdown runs down; at the last frame the Pump changes to its end status.
void ftMario::processUpdate() {
    Fighter::processUpdate();
    if (m_moduleAccesser->getGenerateArticleManageModule().isExist(2) == true) {
        int count = m_moduleAccesser->getWorkManageModule().getInt(0x10000041);
        if (count > 0) {
            if (count - 1 == 0) {
                m_moduleAccesser->getGenerateArticleManageModule().changeStatus(2, 2, 0);
            }
            m_moduleAccesser->getWorkManageModule().setInt(count - 1, 0x10000041);
        }
    }
    unk2DBD4 = 0;
}

void ftMario::notifyEventChangeSituation(SituationKind kind, SituationKind prevKind, soModuleAccesser* moduleAccesser) {
    Fighter::notifyEventChangeSituation(kind, prevKind, moduleAccesser);
    if (kind != 2) {
        m_moduleAccesser->getWorkManageModule().offFlag(0x1200003d);
    }
}

void ftMario::notifyEventLink(soLinkEventArgs* eventInfo, soModuleAccesser* moduleAccesser, StageObject* stageObj, int unk4) {
    switch (eventInfo->m_eventKind) {
    case 0x3c:
        if (stageObj->soGetKind() == 2) {
            switch (stageObj->soGetSubKind()) {
            case 0x4c:
                endFinal(false, true, false);
                break;
            }
        }
        break;
    }
    Fighter::notifyEventLink(eventInfo, moduleAccesser, stageObj, unk4);
}

// The reflector (the cape) keeps a flag for the frame: the hit was too weak for it.
void ftMario::notifyEventCollisionReflector(soCollisionAttackModule* attackModule, float power, soCollisionLog* collisionLog, int groupIndex, float posX, float posY, soModuleAccesser* moduleAccesser) {
    if ((s32)groupIndex == 2) {
        if (power >= m_moduleAccesser->getCollisionReflectorModule().getAttackLimit(groupIndex)) {
            unk2DBD4 = 1;
            return;
        }
    }
    Fighter::notifyEventCollisionReflector(attackModule, power, collisionLog, groupIndex, posX, posY, moduleAccesser);
}

bool ftMario::notifyEventCollisionReflectorCheck() {
    if (unk2DBD4 == 1) {
        m_moduleAccesser->getCollisionReflectorModule().setStatus(0, 0, 2);
    }
    return Fighter::notifyEventCollisionReflectorCheck();
}

// The animation command ')' shows the visibility record 1 (HYPOTHESIS: the Pump on the back).
bool ftMario::notifyEventAnimCmd(acAnimCmd* cmd, soModuleAccesser* acc, s32 index) {
    bool result;
    s8 group = cmd->getGroup();
    if (!isObserv(group)) {
        result = false;
    } else {
        switch (cmd->getType()) {
        case ')':
            acc->getVisibilityModule().set(1, 1);
            result = true;
            break;
        default:
            result = Fighter::notifyEventAnimCmd(cmd, acc, index);
            break;
        }
    }
    return result;
}

// The fireball starts through the transactor with the effect resource of the fighter at model node 0x1b.
// BYTES: the transactor is the shared holder's weak static, which comes after the null array's in .bss.
bool ftMario::activeArticle(wnMarioFireball* weapon, soModuleAccesser* acc) {
    ftMarioTransactor* transactor = soSingletonHolder<ftMarioTransactor>::getInstance();
    u32 etcResId = acc->getResourceModule().getResourceIdAccesser()->getEtcResId();
    return transactor->activeArticle1(weapon, acc, etcResId, 0x1b);
}

// The cape starts at the stage object of the fighter with its team and the situation.
bool ftMario::activeArticle(wnMarioMantle* weapon, soModuleAccesser* acc) {
    Fighter& fighter = dynamic_cast<Fighter&>(acc->getStageObject());
    soResourceModule& resources = acc->getResourceModule();
    int founderTaskId = acc->getStageObject().m_taskId;
    weapon->activate(founderTaskId, resources.getResourceIdAccesser()->getEtcResId(), fighter.getOwner()->getTeam(), acc->getSituationModule().getKind());
    return true;
}

// The Pump starts with the model resource of the fighter.
// HYPOTHESIS: original helper spelling.
// MATCH-ONLY: the inline helper retains the native callback's argument lifetimes.
static inline bool activatePump(wnMarioPump* weapon, soModuleAccesser* acc) {
    Fighter& fighter = dynamic_cast<Fighter&>(acc->getStageObject());
    soResourceModule& resources = acc->getResourceModule();
    int founderTaskId = acc->getStageObject().m_taskId;
    weapon->activate(founderTaskId, resources.getResourceIdAccesser()->getMdlResId(), fighter.getOwner()->getTeam(), resources.getResourceIdAccesser()->getEtcResId());
    return true;
}

bool ftMario::activeArticle(wnMarioPump* weapon, soModuleAccesser* acc) {
    return activatePump(weapon, acc);
}


// The Final Smash flame starts at the stage object of the fighter with its team and the facing.
bool ftMario::activeArticle(wnMarioHugeFlame* weapon, soModuleAccesser* acc) {
    Fighter& fighter = dynamic_cast<Fighter&>(acc->getStageObject());
    soResourceModule& resources = acc->getResourceModule();
    int founderTaskId = acc->getStageObject().m_taskId;
    weapon->activate(founderTaskId, dynamic_cast<ftResourceIdAccesserImpl&>(*resources.getResourceIdAccesser()).getFinalResId(), fighter.getOwner()->getTeam(), acc->getPostureModule().getLr());
    // MATCH-ONLY, link order: a direct call of this inline function, unused, leaves its weak copy right after the fighter's
    // own functions as in the original (the caller there is not known).
    fighter.StageObject::isActive();
    return true;
}

// ---- the article mediator -------------------------------------------------------------------------------------------
// Slots: 0 cape, 1 fireball, 2 Pump, 3 Final Smash flame (the rest are unused).
#define FT_MARIO_UNUSED_SLOTS(value) \
    WN_ARTICLE_UNUSED_SLOT(4, value) WN_ARTICLE_UNUSED_SLOT(5, value) WN_ARTICLE_UNUSED_SLOT(6, value) \
    WN_ARTICLE_UNUSED_SLOT(7, value) WN_ARTICLE_UNUSED_SLOT(8, value) WN_ARTICLE_UNUSED_SLOT(9, value) \
    WN_ARTICLE_UNUSED_SLOT(10, value) WN_ARTICLE_UNUSED_SLOT(11, value) WN_ARTICLE_UNUSED_SLOT(12, value) \
    WN_ARTICLE_UNUSED_SLOT(13, value) WN_ARTICLE_UNUSED_SLOT(14, value) WN_ARTICLE_UNUSED_SLOT(15, value) \
    WN_ARTICLE_UNUSED_SLOT(16, value)

template <class W> struct ftMarioArticleActivator;
template <> struct ftMarioArticleActivator<wnMarioMantle> {
    static bool activate(wnMarioMantle* weapon, soModuleAccesser* acc) { return ftMario::activeArticle(weapon, acc); }
};
template <> struct ftMarioArticleActivator<wnMarioFireball> {
    static bool activate(wnMarioFireball* weapon, soModuleAccesser* acc) { return ftMario::activeArticle(weapon, acc); }
};
template <> struct ftMarioArticleActivator<wnMarioPump> {
    static bool activate(wnMarioPump* weapon, soModuleAccesser* acc) { return ftMario::activeArticle(weapon, acc); }
};
template <> struct ftMarioArticleActivator<wnMarioHugeFlame> {
    static bool activate(wnMarioHugeFlame* weapon, soModuleAccesser* acc) { return ftMario::activeArticle(weapon, acc); }
};

// Defined in the order of the original code.
template <class AssignmentList, class KindInfo, class Extra>
soArticle* soArticleMediatorImpl<ftMarioArticleList, AssignmentList, KindInfo, Extra>::generate(s32 articleId, soModuleAccesser* acc) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerate<ftMarioArticleActivator<wnMarioMantle> >(static_cast<ftMarioMantleLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerate<ftMarioArticleActivator<wnMarioFireball> >(static_cast<ftMarioFireballLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotGenerate<ftMarioArticleActivator<wnMarioPump> >(static_cast<ftMarioPumpLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 3: return wnArticleSlotGenerate<ftMarioArticleActivator<wnMarioHugeFlame> >(static_cast<ftMarioHugeFlameLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    FT_MARIO_UNUSED_SLOTS(wnGetNullArticle())
    default: return wnGetNullArticle();
    }
}

template <class AssignmentList, class KindInfo, class Extra>
bool soArticleMediatorImpl<ftMarioArticleList, AssignmentList, KindInfo, Extra>::isGeneratable(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return isGeneratableSlot<ftMarioMantleLevel>(WN_ARTICLE_SLOT_TAGS);
    case 1: return isGeneratableSlot<ftMarioFireballLevel>(WN_ARTICLE_SLOT_TAGS);
    case 2: return isGeneratableSlot<ftMarioPumpLevel>(WN_ARTICLE_SLOT_TAGS);
    case 3: return isGeneratableSlot<ftMarioHugeFlameLevel>(WN_ARTICLE_SLOT_TAGS);
    FT_MARIO_UNUSED_SLOTS(false)
    default: return false;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftMarioArticleList, AssignmentList, KindInfo, Extra>::getActiveNum(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return getActiveNumSlot<ftMarioMantleLevel>(WN_ARTICLE_SLOT_TAGS);
    case 1: return getActiveNumSlot<ftMarioFireballLevel>(WN_ARTICLE_SLOT_TAGS);
    case 2: return getActiveNumSlot<ftMarioPumpLevel>(WN_ARTICLE_SLOT_TAGS);
    case 3: return getActiveNumSlot<ftMarioHugeFlameLevel>(WN_ARTICLE_SLOT_TAGS);
    FT_MARIO_UNUSED_SLOTS(0)
    default: return 0;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftMarioArticleList, AssignmentList, KindInfo, Extra>::getGenerateMaxNum(s32 articleId) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerateMaxNum(5, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    case 3: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    FT_MARIO_UNUSED_SLOTS(0)
    default: return 0;
    }
}

// Shooting only type-checks the articles, except the Final Smash flame, which flies off from the position of the fighter.
template <int S, int L>
inline bool ftMarioShootSlot3(soModuleAccesser* acc, soArticle* article, const soIntToType<S>&, const soIntToType<L>&) {
    wnMarioHugeFlame& flame = dynamic_cast<wnMarioHugeFlame&>(*article);
    Vec3f pos = acc->getPostureModule().getPos();
    flame.toFly(&pos);
    return true;
}

template <class AssignmentList, class KindInfo, class Extra>
bool soArticleMediatorImpl<ftMarioArticleList, AssignmentList, KindInfo, Extra>::shoot(soModuleAccesser* acc, soArticle* article) {
    switch (article->getArticleId()) {
    case 0: return shootSlot<wnMarioMantle>(article, WN_ARTICLE_SLOT_TAGS);
    case 1: return shootSlot<wnMarioFireball>(article, WN_ARTICLE_SLOT_TAGS);
    case 2: return shootSlot<wnMarioPump>(article, WN_ARTICLE_SLOT_TAGS);
    case 3: return ftMarioShootSlot3(acc, article, WN_ARTICLE_SLOT_TAGS);
    FT_MARIO_UNUSED_SLOTS(true)
    default: return false;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
void soArticleMediatorImpl<ftMarioArticleList, AssignmentList, KindInfo, Extra>::deactivate() {
    m_pools.deactivate();
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftMarioArticleList, AssignmentList, KindInfo, Extra>::getMediateNum() { return 4; }

template <class AssignmentList, class KindInfo, class Extra>
void soArticleMediatorImpl<ftMarioArticleList, AssignmentList, KindInfo, Extra>::setAutoRecycle(bool enabled) { m_autoRecycle = enabled; }
