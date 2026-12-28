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
// F.L.U.D.D.'s water pool under the original template names (wn/wn_article_pool_lazy.h): this unit owns its holder teardown.
#define WN_MARIO_PUMP_LAZY_POOLS
#define WN_ARTICLE_POOL_LAZY_SUB_DTORS_INLINE
#define WN_PARAM_CUSTOMIZE_INLINE_DTOR
#define WN_WEAPON_BUILDER_ENERGIES_BY_CONFIG // the cape and the Pump have no movement energies (wn/wn_module_accesser_builder.h)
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
#define WN_KINETIC_MEDIATOR_INLINE_DTOR
#define FT_WEAK_KINETIC_ENERGY_DTOR
#define FT_FIGHTER_ANIMCMD_LONG
#define WN_WEAPON_ANIMCMD_LONG
#define SO_KINETIC_ENERGY_INLINE_CTOR
#define SO_KINETIC_ENERGY_ABSTRACT
#define FT_TEAM_TYPED_INTERFACE
#define FT_KINETIC_IMPL_DTOR_OUT_OF_LINE
#define FT_NOINLINE_SEARCH_BUILDER
#define SO_KINETIC_ROTATION_FIELDWISE_ZERO // BYTES: getRotation stores its three zeros in place (so/so_kinetic_energy_normal.h)
#define FT_LINK_ORDER_CTOR_FIRST // BYTES: the constructor comes before the destructors of its builders (ft/builder/ft_builder_animcmd.h)
#define FT_LINK_ORDER // BYTES: the shared headers in the form that gives the order of the original (ft/builder/ft_class_order.h)
#include <ft/ft_event_unit_instance.h>
#include <ft/builder/ft_class_order.h>
#include <ft/builder/ft_dol_array_list.h>
#include <ft/mario/ft_mario.h>
// BYTES: the original REL keeps the parameter accesser's weak copies (Ex setup and destructor) that nothing references.
#pragma force_active on
#include <ft/mario/ft_mario_extend_param_accesser.h>
#pragma force_active reset
#include <ft/ft_class_info_impl.h>
#include <ft/ft_reflector_group.h>
#include <ft/mario/ft_mario_transactor.h>
#include <ft/ft_kinetic_energy.h>
#include <ft/ft_owner.h>
#include <ac/ac_anim_cmd_impl.h>
#include <ft/ft_resource_id_accesser_impl.h>
#include <so/article/so_generate_article_manage_module.h>
#include <so/so_value_accesser.h>

// The fighter owns the shared out-of-line kinetic teardown.
#undef WN_ARTICLE_NATIVE_BUILDERS
#define FT_BC ftMarioBuildConfig
#include <ft/builder/ft_builder_noinline.h>
// The articles' sound builder inlines this empty destructor (same form as ft_fox.cpp).
inline soSound3dGeneratorAccesserImpl::~soSound3dGeneratorAccesserImpl() { }

inline soControllerModuleLinkRef::~soControllerModuleLinkRef() { }
inline soStatusModuleImpl::~soStatusModuleImpl() { }

// ftManager::setParamPattern selects the shared parameter-table variation.
extern int g_soValueVariation;
inline int soValueAccesser::getValueVariation() { return g_soValueVariation; }

// HYPOTHESIS: the original writes ftClassInfo's type information with the class vtables, ahead of everything else, so an inline
// function that names the class comes before the globals. Only its effect on the order is known; it emits no code.
static inline ftClassInfo* ftMarioNameClassInfo(soNullable* info) { return dynamic_cast<ftClassInfo*>(info); }

// HYPOTHESIS: likewise an inline function that casts a stage object to the article class puts the type names of the article among
// the first data of the unit.
static inline Weapon& ftMarioArticleOwner(StageObject& object) { return dynamic_cast<Weapon&>(object); }

ftMarioExtendParamAccesser g_ftMarioExtendParamAccesser;
ftMarioDExtendParamAccesser g_ftMarioDExtendParamAccesser;

ftClassInfoImpl<Fighter_Mario, ftMario> g_ftClassInfoMario;
ftClassInfoImpl<Fighter_MarioD, ftMarioD> g_ftClassInfoMarioD;

// BYTES: this command-pointer vector uses the shared sora_melee destructor.
template <> soArrayVector<ftAnimCmdConvPtr, 281>::~soArrayVector();

// HYPOTHESIS: unnamed status process instances (not yet named in symbols.txt).
extern "C" {
extern soStatusUniqProcess g_ftMarioStatusUniqProcessSpecialN;
extern soStatusUniqProcess g_ftMarioStatusUniqProcessSpecialS;
extern soStatusUniqProcess g_ftMarioStatusUniqProcessSpecialHi;
extern soStatusUniqProcess g_ftMarioStatusUniqProcessSpecialLwShoot;
}

// ---- the article holders --------------------------------------------------------------------------------------------
FT_DEFINE_ARTICLE_HOLDER_MEMBER(inline, wnMarioMantle, const wnMarioMantleData, 0, ftMarioArticleKind, getWeaponData8)
FT_DEFINE_ARTICLE_HOLDER_MEMBER(inline, wnMarioPump, const wnMarioPumpData, 2, ftMarioArticleKind, getWeaponData9)
FT_DEFINE_ARTICLE_HOLDER_MEMBER(inline, wnMarioHugeFlame, const wnMarioHugeFlameData, 3, ftMarioArticleKind, getWeaponData11)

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
    // The cape: build the reflector group from the common data record and install it as group 2.
    void* reflectorRecord = m_data->extendParam[4];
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
bool ftMario::activeArticle(wnMarioFireball* weapon, soModuleAccesser* acc) {
    ftMarioTransactor* transactor = soSingletonHolder<ftMarioTransactor>::getInstance();
    u32 etcResId = acc->getResourceModule().getResourceIdAccesser()->getEtcResId();
    return transactor->activeArticle1(weapon, acc, etcResId, 0x1b);
}

// The cape starts at the stage object of the fighter with its team and the situation.
bool ftMario::activeArticle1(wnMarioMantle* weapon, soModuleAccesser* acc) {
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

bool ftMario::activeArticle2(wnMarioPump* weapon, soModuleAccesser* acc) {
    return activatePump(weapon, acc);
}

// The Final Smash flame starts at the stage object of the fighter with its team and the facing.
bool ftMario::activeArticle3(wnMarioHugeFlame* weapon, soModuleAccesser* acc) {
    Fighter& fighter = dynamic_cast<Fighter&>(acc->getStageObject());
    soResourceModule& resources = acc->getResourceModule();
    int founderTaskId = acc->getStageObject().m_taskId;
    weapon->activate(founderTaskId, dynamic_cast<ftResourceIdAccesserImpl&>(*resources.getResourceIdAccesser()).getFinalResId(), fighter.getOwner()->getTeam(), acc->getPostureModule().getLr());
    return true;
}

// HYPOTHESIS: nothing calls this function and the linker dropped it from the original REL. What is known is that a function at
// this place uses the inline StageObject::isActive: the weak copy of it comes out here.
bool ftMario::isActiveArticle(wnMarioHugeFlame* weapon) {
    return weapon->StageObject::isActive();
}

// The Final Smash flame flies off from the position of the fighter.
bool ftMario::shootArticle(wnMarioHugeFlame* weapon, soModuleAccesser* acc) {
    Vec3f position = acc->getPostureModule().getPos();
    weapon->toFly(&position);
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
    static bool activate(wnMarioMantle* weapon, soModuleAccesser* acc) { return ftMario::activeArticle1(weapon, acc); }
};
template <> struct ftMarioArticleActivator<wnMarioFireball> {
    static bool activate(wnMarioFireball* weapon, soModuleAccesser* acc) { return ftMario::activeArticle(weapon, acc); }
};
template <> struct ftMarioArticleActivator<wnMarioPump> {
    static bool activate(wnMarioPump* weapon, soModuleAccesser* acc) { return ftMario::activeArticle2(weapon, acc); }
};
template <> struct ftMarioArticleActivator<wnMarioHugeFlame> {
    static bool activate(wnMarioHugeFlame* weapon, soModuleAccesser* acc) { return ftMario::activeArticle3(weapon, acc); }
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

// Shooting only type-checks the articles, except the Final Smash flame.
template <int S, int L>
inline bool ftMarioShootSlot3(soArticle* article, soModuleAccesser* acc, const soIntToType<S>&, const soIntToType<L>&) {
    return ftMario::shootArticle(&dynamic_cast<wnMarioHugeFlame&>(*article), acc);
}

template <class AssignmentList, class KindInfo, class Extra>
bool soArticleMediatorImpl<ftMarioArticleList, AssignmentList, KindInfo, Extra>::shoot(soModuleAccesser* acc, soArticle* article) {
    switch (article->getArticleId()) {
    case 0: return shootSlot<wnMarioMantle>(article, WN_ARTICLE_SLOT_TAGS);
    case 1: return shootSlot<wnMarioFireball>(article, WN_ARTICLE_SLOT_TAGS);
    case 2: return shootSlot<wnMarioPump>(article, WN_ARTICLE_SLOT_TAGS);
    case 3: return ftMarioShootSlot3(article, acc, WN_ARTICLE_SLOT_TAGS);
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
