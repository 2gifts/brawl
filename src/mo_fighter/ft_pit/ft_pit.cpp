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
#define FT_PIT_ARTICLE_POOLS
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
#define FT_ARTICLE_KIND_INFO ftPitArticleKindInfo
#define WN_KINETIC_MEDIATOR_INLINE_DTOR
#define FT_WEAK_KINETIC_ENERGY_DTOR
#define MT_VEC3F_CTOR_NOINLINE
#define FT_FIGHTER_ANIMCMD_LONG
#define WN_WEAPON_ANIMCMD_LONG
#define SO_KINETIC_ENERGY_INLINE_CTOR
#define SO_KINETIC_ENERGY_ABSTRACT
#define FT_TEAM_TYPED_INTERFACE
#define FT_KINETIC_IMPL_DTOR_OUT_OF_LINE
#define WN_WEAPON_BUILDER // the fighter owns the complete bow and arrow types (their weak teardowns are emitted here)
#define WN_PIT_BOW_FULL_BUILDER
#define WN_PIT_IKARUS_FULL_BUILDER // the fighter owns the complete Ikarus type (its holder teardown is emitted here)
// The Ikarus pool of the Final Smash article under the original template names (wn/wn_article_pool_lazy.h).
#define WN_PIT_PARTHENA_LAZY_POOLS
#define WN_ARTICLE_POOL_LAZY_SUB_DTORS_INLINE
#define WN_KINETIC_GENERIC_IN_FIGHTER_TU
#define WN_KINETIC_GENERIC_BUILDER
#define WN_KINETIC_GRAVITY_INLINE_DTOR // BYTES: the Ikarus holder teardown expands the gravity energy teardown
#define WN_WEAPON_BUILDER_ENERGIES_BY_CONFIG // the bow has no movement energies of its own (wn/wn_module_accesser_builder.h)
#define WN_PARAM_CUSTOMIZE_INLINE_DTOR
#define FT_LINK_ORDER // BYTES: the shared headers in the form that gives the order of the original (ft/builder/ft_class_order.h)
#include <ft/ft_event_unit_instance.h> // before the event system headers
#include <ft/builder/ft_class_order.h>
#include <ft/builder/ft_dol_array_list.h>
// The arrow and Ikarus status vectors and the Ikarus hit-part vector: their teardowns are sora_melee's copies.
FT_DOL_ARRAY_VECTOR(soStatusUniqProcess*, 3);
FT_DOL_ARRAY_VECTOR(soStatusUniqProcess*, 5);
FT_DOL_ARRAY_VECTOR(soCollisionHitPart, 1);
FT_DOL_ARRAY_VECTOR(soCollisionHitPart, 11); // the hit module builder calls sora_melee's constructor out of line
FT_DOL_ARRAY_VECTOR(soCollisionAttackPart, 1);
FT_DOL_ARRAY_VECTOR(soCollisionGroup, 4); // the reflector builder calls sora_melee's constructor out of line
#include <ft/pit/ft_pit.h>
// BYTES: the original REL keeps the parameter accesser's weak copies (Ex setup and destructor) that nothing references.
#pragma force_active on
#include <ft/pit/ft_pit_extend_param_accesser.h>
#pragma force_active reset
#include <ft/ft_class_info_impl.h>
#include <ft/ft_reflector_group.h>
#include <ft/pit/ft_pit_transactor.h>
#include <ft/ft_owner.h>
#include <ft/ft_resource_id_accesser_impl.h>
#include <so/article/so_article_mediator.h>
#include <so/so_value_accesser.h>
#include <so/so_slow.h>
#include <ft/ft_util.h>

#define FT_BC ftPitBuildConfig
#include <ft/builder/ft_builder_noinline.h>

// The Ikarus holder teardown expands the observer teardown here and calls soEventObserver<soDamageEventObserver>'s
// directly (as Nikita's unit does).
inline soDamageEventObserver::~soDamageEventObserver() { }
// The arrow teardown expands the controller link teardown (as Mario's and Snake's units do).
inline soControllerModuleLinkRef::~soControllerModuleLinkRef() { }
// The articles' sound builder teardown inlines this empty destructor (same form as ft_mario.cpp and ft_snake.cpp).
inline soSound3dGeneratorAccesserImpl::~soSound3dGeneratorAccesserImpl() { }

inline soStatusModuleImpl::~soStatusModuleImpl() { }

// ftManager::setParamPattern selects the shared parameter-table variation.
extern int g_soValueVariation;
inline int soValueAccesser::getValueVariation() { return g_soValueVariation; }

// HYPOTHESIS: the original writes ftClassInfo's type information with the class vtables, ahead of everything else, so an inline
// function that names the class comes before the globals. Only its effect on the order is known; it emits no code.
static inline ftClassInfo* ftPitNameClassInfo(soNullable* info) { return dynamic_cast<ftClassInfo*>(info); }

// HYPOTHESIS: likewise an inline function that casts a stage object to the article class puts the type names of the article among
// the first data of the unit.
static inline Weapon& ftPitArticleOwner(StageObject& object) { return dynamic_cast<Weapon&>(object); }

ftPitExtendParamAccesser g_ftPitExtendParamAccesser;

ftClassInfoImpl<Fighter_Pit, ftPit> g_ftClassInfoPit;

// HYPOTHESIS: unnamed status process instances (not yet named in symbols.txt).
extern "C" {
extern soStatusUniqProcess g_ftPitStatusUniqProcessSpecialSRevolve;
extern soStatusUniqProcess g_ftPitStatusUniqProcessSpecialHiFly;
extern soStatusUniqProcess g_ftPitStatusUniqProcessSpecialLwHold;
}

// ---- the article holders --------------------------------------------------------------------------------------------
// Articles borrow the owner's kind record and heap while their constructors run.
// The data lookup receives a separate snapshot of the owner's fighter kind.
#include <ft/builder/ft_builder_article.h>

struct ftPitArticleKind : wnArticleKindInfo {
    ftKind getSubKind() const { return static_cast<ftKind>(subKind); }
    ftPitArticleKind() {
        kind = 0;
        subKind = Fighter_Pit;
    }
};

// The data blocks of the articles come from the common data accessor of sora_melee (only declared here).

FT_DEFINE_ARTICLE_HOLDER(inline, wnPitBow, wnPitBowData, 0, ftPitArticleKind, getWeaponData100)
FT_DEFINE_ARTICLE_HOLDER(inline, wnPitBowArrow, wnPitBowArrowData, 1, ftPitArticleKind, getWeaponData101)
FT_DEFINE_ARTICLE_HOLDER(inline, wnPitParthena, wnPitParthenaData, 2, ftPitArticleKind, getWeaponData103)
// The weak Final Smash teardown is emitted by this unit.
inline wnPitParthena::~wnPitParthena() { }

ftPit::ftPit(s32 entryId,
                 Heaps::HeapType instHeap,
                 Heaps::HeapType nwModelInstHeap,
                 Heaps::HeapType nwMotionInstHeap) :
    ftFighterBuilder<ftPitBuildConfig>(entryId,
                                         Fighter_Pit,
                                         instHeap,
                                         nwModelInstHeap,
                                         nwMotionInstHeap),
    m_data(g_ftCommonDataAccesser.getData(Fighter_Pit)),
    unk297B4(0),
    unk297B5(0) {
    // Register the status processes in action order; entries without a process stay empty.
    soStatusUniqProcess* processes[15] = {0};
    processes[9] = &g_ftPitStatusUniqProcessSpecialSRevolve;
    processes[11] = &g_ftPitStatusUniqProcessSpecialHiFly;
    processes[13] = &g_ftPitStatusUniqProcessSpecialLwHold;
    m_moduleAccesser->getStatusModule().addRangeUniqProc(processes, 15);
    // HYPOTHESIS: the common data record holds the fighter's shield shape group at +0x8c (the Mirror Shield), group 1.
    m_moduleAccesser->getCollisionShieldModule().add(reinterpret_cast<soCollisionShieldGroupData*>(reinterpret_cast<u8*>(m_data) + 0x8c), 1);
    // The reflector group 3 comes straight from the record at +0x98.
    m_moduleAccesser->getCollisionReflectorModule().add(*reinterpret_cast<soCollisionReflectorGroupData**>(reinterpret_cast<u8*>(m_data) + 0x98), 3);
    m_moduleAccesser->getCollisionReflectorModule().setStatus(0, 0, 3);
    // Reflector group 2 (the Mirror Shield's rebound) is built from the record at +0x9c.
    u8 shape[0x20];
    ftReflectorGroupDraft group;
    FT_REFLECTOR_GROUP_CLEAR(group);
    ftUtil::convertReflectorData(*reinterpret_cast<void**>(reinterpret_cast<u8*>(m_data) + 0x9c), shape, &group);
    m_moduleAccesser->getCollisionReflectorModule().add(reinterpret_cast<soCollisionReflectorGroupData*>(&group), 2);
    m_moduleAccesser->getCollisionReflectorModule().setStatus(0, 0, 2);
}

void ftPit::onStart(int kind) {
    m_moduleAccesser->getWorkManageModule().setFloat(soValueAccesser::getConstantInt(m_moduleAccesser, 0x5DC3, 0), 0x11000013);
    m_moduleAccesser->getWorkManageModule().offFlag(0x1200003D);
    m_moduleAccesser->getWorkManageModule().setFloat(soValueAccesser::getConstantFloat(m_moduleAccesser, 0xFBB, 0), 0x11000014);
    m_moduleAccesser->getWorkManageModule().setFloat(0.0f, 0x11000015);
    m_moduleAccesser->getWorkManageModule().setInt(-1, 0x10000041);
    Fighter::onStart(kind);
}

void ftPit::processUpdate() {
    Fighter::processUpdate();
    if (soSlow::getInstance()->isEstimate() == true) {
        // HYPOTHESIS: 0x11000013 is the accumulated mirror-shield power, decayed by a constant while slowdown is estimated.
        float value = m_moduleAccesser->getWorkManageModule().getFloat(0x11000013);
        value += soValueAccesser::getConstantFloat(m_moduleAccesser, 0xFB7, 0);
        int limit = soValueAccesser::getConstantInt(m_moduleAccesser, 0x5DC3, 0);
        if (value > (float)limit) {
            value = (float)limit;
        }
        m_moduleAccesser->getWorkManageModule().setFloat(value, 0x11000013);
        m_moduleAccesser->getWorkManageModule().setFloat(0.0f, 0x11000015);
        switch (m_moduleAccesser->getStatusModule().getStatusKind()) {
        case 0x11F:
        case 0x115:
            break;
        default: {
            float timer = m_moduleAccesser->getWorkManageModule().getFloat(0x11000014);
            timer += soValueAccesser::getConstantFloat(m_moduleAccesser, 0xFBC, 0);
            if (timer > soValueAccesser::getConstantFloat(m_moduleAccesser, 0xFBB, 0)) {
                timer = soValueAccesser::getConstantFloat(m_moduleAccesser, 0xFBB, 0);
            }
            m_moduleAccesser->getWorkManageModule().setFloat(timer, 0x11000014);
            break;
        }
        }
    }
    unk297B5 = 0;
    unk297B4 = 0;
}

void ftPit::notifyEventChangeSituation(SituationKind kind, SituationKind prevKind, soModuleAccesser* moduleAccesser) {
    Fighter::notifyEventChangeSituation(kind, prevKind, moduleAccesser);
    if (kind != 2) {
        m_moduleAccesser->getWorkManageModule().offFlag(0x1200003D);
    }
}

void ftPit::notifyEventCollisionShield(soCollisionAttackModule* attackModule, float power, soCollisionLog* collisionLog, int groupIndex, float posX, float posY, soModuleAccesser* moduleAccesser) {
    if (groupIndex == 1) {
        int collisionIndex = collisionLog->m_collsionIndex;
        soCollisionAttackData* attackData = attackModule->getData(collisionIndex, collisionLog->m_isAbsolute);
        if (power > m_moduleAccesser->getWorkManageModule().getFloat(0x11000015)) {
            m_moduleAccesser->getWorkManageModule().setFloat(power, 0x11000015);
            m_moduleAccesser->getWorkManageModule().setFloat(m_moduleAccesser->getDamageModule().getDamageLr(posX, posY, attackModule, attackData, collisionIndex, collisionLog->m_isAbsolute), 0x11000016);
        }
    }
    Fighter::notifyEventCollisionShield(attackModule, power, collisionLog, groupIndex, posX, posY, moduleAccesser);
}

bool ftPit::notifyEventCollisionShieldCheck() {
    float power = m_moduleAccesser->getWorkManageModule().getFloat(0x11000015);
    if (power > 0.0f) {
        soValueAccesser::getConstantFloat(m_moduleAccesser, 0xFBD, 0);
        m_moduleAccesser->getStopModule().setHitStop((float)(int)power, 0);
        soModuleAccesser* accesser = m_moduleAccesser;
        ftUtil::setShieldSetoffSpeed(accesser, power, accesser->getWorkManageModule().getFloat(0x11000016));
        float remain = m_moduleAccesser->getWorkManageModule().getFloat(0x11000014) - power;
        if (remain < 0.0f) {
            m_moduleAccesser->getCollisionShieldModule().setStatus(0, 0, 1);
            remain = 0.0f;
        }
        m_moduleAccesser->getWorkManageModule().setFloat(remain, 0x11000014);
        return false;
    }
    return Fighter::notifyEventCollisionShieldCheck();
}

void ftPit::notifyEventCollisionReflector(soCollisionAttackModule* attackModule, float power, soCollisionLog* collisionLog, int groupIndex, float posX, float posY, soModuleAccesser* moduleAccesser) {
    if (groupIndex >= 2) {
        unk297B0 = groupIndex;
        if (power >= m_moduleAccesser->getCollisionReflectorModule().getAttackLimit(groupIndex)) {
            unk297B5 = 1;
            return;
        }
        unk297B4 = 1;
    }
    Fighter::notifyEventCollisionReflector(attackModule, power, collisionLog, groupIndex, posX, posY, moduleAccesser);
}

bool ftPit::notifyEventCollisionReflectorCheck() {
    if (unk297B4 == 1) {
        if (unk297B0 == 3) {
            m_moduleAccesser->getEffectModule().reqFollow(static_cast<EfID>(0x180010), 0x2C, &Vec3f(0.0f, 0.0f, 0.0f), &Vec3f(0.0f, 0.0f, 0.0f), 1.0f, false, 1, 0, -1);
            int soundHandle = m_moduleAccesser->getWorkManageModule().getInt(0x10000041);
            if (soundHandle == -1 || !m_moduleAccesser->getSoundModule().isPlay(soundHandle)) {
                int handle = m_moduleAccesser->getSoundModule().playSE(static_cast<SndID>(0x2C8), false, false, 0);
                m_moduleAccesser->getWorkManageModule().setInt(handle, 0x10000041);
            }
        }
    } else if (unk297B5 == 1) {
        m_moduleAccesser->getCollisionReflectorModule().setStatus(0, 0, unk297B0);
    }
    return Fighter::notifyEventCollisionReflectorCheck();
}

void ftPit::notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser) {
    Fighter::notifyEventChangeStatus(statusKind, prevStatusKind, statusData, moduleAccesser);
    if (moduleAccesser->getItemManageModule().isHaveItem(0) == true) {
        soVisibilityModule& visibility = moduleAccesser->getVisibilityModule();
        if (visibility.get(1) != 3) {
            visibility.set(1, 2);
        }
    }
}

// The bow starts through the transactor with the model and texture resource of the fighter.
bool ftPit::activeArticle(wnPitBow* weapon, soModuleAccesser* acc) {
    soResourceModule& resources = acc->getResourceModule();
    return ftPitTransactor::getInstance()->activeArticle(weapon, acc, resources.getResourceIdAccesser()->getMdlResId(), resources.getResourceIdAccesser()->getTexResId(), true, false);
}

// Inline: its local static is a weak object that comes last in the unit's .bss, as in the original.
inline ftPitTransactor* ftPitTransactor::getInstance() {
    static ftPitTransactor instance;
    return &instance;
}

// The army of the Final Smash starts at the stage object of the fighter with its team and the scale.
bool ftPit::activeArticle1(wnPitParthena* weapon, soModuleAccesser* acc) {
    Fighter& fighter = dynamic_cast<Fighter&>(acc->getStageObject());
    soResourceModule& resources = acc->getResourceModule();
    int founderTaskId = acc->getStageObject().m_taskId;
    weapon->activate(founderTaskId, dynamic_cast<ftResourceIdAccesserImpl&>(*resources.getResourceIdAccesser()).getFinalResId(), fighter.getOwner()->getTeam(), acc->getPostureModule().getScale());
    return true;
}

void ftPit::notifyEventLink(soLinkEventArgs* eventInfo, soModuleAccesser* moduleAccesser, StageObject* stageObj, int unk4) {
    switch (eventInfo->m_eventKind) {
    case 0x3C:
        if (stageObj->soGetKind() == 2 && stageObj->soGetSubKind() == 0x7E) {
            moduleAccesser->getEffectModule().clearScreen(0, 0);
            endFinal(true, true, false);
        }
        break;
    }
    Fighter::notifyEventLink(eventInfo, moduleAccesser, stageObj, unk4);
}

// ---- the article mediator -------------------------------------------------------------------------------------------
// Slots: 0 Bow, 1 BowArrow, 2 Parthena (the rest are unused).
#define FT_PIT_UNUSED_SLOTS(value) \
    WN_ARTICLE_UNUSED_SLOT(3, value) WN_ARTICLE_UNUSED_SLOT(4, value) WN_ARTICLE_UNUSED_SLOT(5, value) \
    WN_ARTICLE_UNUSED_SLOT(6, value) WN_ARTICLE_UNUSED_SLOT(7, value) WN_ARTICLE_UNUSED_SLOT(8, value) \
    WN_ARTICLE_UNUSED_SLOT(9, value) WN_ARTICLE_UNUSED_SLOT(10, value) WN_ARTICLE_UNUSED_SLOT(11, value) \
    WN_ARTICLE_UNUSED_SLOT(12, value) WN_ARTICLE_UNUSED_SLOT(13, value) WN_ARTICLE_UNUSED_SLOT(14, value) \
    WN_ARTICLE_UNUSED_SLOT(15, value) WN_ARTICLE_UNUSED_SLOT(16, value)

template <class W> struct ftPitArticleActivator;
template <> struct ftPitArticleActivator<wnPitBow> {
    static bool activate(wnPitBow* weapon, soModuleAccesser* acc) { return ftPit::activeArticle(weapon, acc); }
};
template <> struct ftPitArticleActivator<wnPitBowArrow> {
    static bool activate(wnPitBowArrow* weapon, soModuleAccesser* acc) {
        u32 etcResId = acc->getResourceModule().getResourceIdAccesser()->getEtcResId();
        return ftPitTransactor::getInstance()->activeArticle1(weapon, acc, etcResId);
    }
};
template <> struct ftPitArticleActivator<wnPitParthena> {
    static bool activate(wnPitParthena* weapon, soModuleAccesser* acc) { return ftPit::activeArticle1(weapon, acc); }
};

template <int S, int L>
inline bool ftPitShootSlot1(soModuleAccesser* acc, soArticle* article, const soIntToType<S>&, const soIntToType<L>&) {
    return ftPitTransactor::getInstance()->shootArticle(&dynamic_cast<wnPitBowArrow&>(*article), acc);
}

// Defined in the order of the original code.
template <class AssignmentList, class KindInfo, class Extra>
soArticle* soArticleMediatorImpl<ftPitArticleList, AssignmentList, KindInfo, Extra>::generate(s32 articleId, soModuleAccesser* acc) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerate<ftPitArticleActivator<wnPitBow> >(static_cast<ftPitBowLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerate<ftPitArticleActivator<wnPitBowArrow> >(static_cast<ftPitBowArrowLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotGenerate<ftPitArticleActivator<wnPitParthena> >(static_cast<ftPitParthenaLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    FT_PIT_UNUSED_SLOTS(wnGetNullArticle())
    default: return wnGetNullArticle();
    }
}

template <class AssignmentList, class KindInfo, class Extra>
bool soArticleMediatorImpl<ftPitArticleList, AssignmentList, KindInfo, Extra>::isGeneratable(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return isGeneratableSlot<ftPitBowLevel>(WN_ARTICLE_SLOT_TAGS);
    case 1: return isGeneratableSlot<ftPitBowArrowLevel>(WN_ARTICLE_SLOT_TAGS);
    case 2: return isGeneratableSlot<ftPitParthenaLevel>(WN_ARTICLE_SLOT_TAGS);
    FT_PIT_UNUSED_SLOTS(false)
    default: return false;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftPitArticleList, AssignmentList, KindInfo, Extra>::getActiveNum(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return getActiveNumSlot<ftPitBowLevel>(WN_ARTICLE_SLOT_TAGS);
    case 1: return getActiveNumSlot<ftPitBowArrowLevel>(WN_ARTICLE_SLOT_TAGS);
    case 2: return getActiveNumSlot<ftPitParthenaLevel>(WN_ARTICLE_SLOT_TAGS);
    FT_PIT_UNUSED_SLOTS(0)
    default: return 0;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftPitArticleList, AssignmentList, KindInfo, Extra>::getGenerateMaxNum(s32 articleId) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerateMaxNum(4, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    FT_PIT_UNUSED_SLOTS(0)
    default: return 0;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
bool soArticleMediatorImpl<ftPitArticleList, AssignmentList, KindInfo, Extra>::shoot(soModuleAccesser* acc, soArticle* article) {
    switch (article->getArticleId()) {
    case 0: return shootSlot<wnPitBow>(article, WN_ARTICLE_SLOT_TAGS);
    case 1: return ftPitShootSlot1(acc, article, WN_ARTICLE_SLOT_TAGS);
    case 2: return shootSlot<wnPitParthena>(article, WN_ARTICLE_SLOT_TAGS);
    FT_PIT_UNUSED_SLOTS(true)
    default: return false;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
void soArticleMediatorImpl<ftPitArticleList, AssignmentList, KindInfo, Extra>::deactivate() {
    m_pools.deactivate();
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftPitArticleList, AssignmentList, KindInfo, Extra>::getMediateNum() { return 3; }

template <class AssignmentList, class KindInfo, class Extra>
void soArticleMediatorImpl<ftPitArticleList, AssignmentList, KindInfo, Extra>::setAutoRecycle(bool enabled) { m_autoRecycle = enabled; }
