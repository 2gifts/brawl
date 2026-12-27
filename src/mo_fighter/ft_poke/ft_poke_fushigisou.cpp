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
#define FT_POKEFUSHIGISOU_ARTICLE_POOLS
#define FT_POKEFUSHIGISOU_LINK_FORM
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
#define FT_ARTICLE_KIND_INFO ftPokeFushigisouArticleKindInfo
#define FT_WEAK_KINETIC_ENERGY_DTOR
#define FT_FIGHTER_ANIMCMD_LONG
#define WN_WEAPON_ANIMCMD_LONG
#define SO_KINETIC_ENERGY_INLINE_CTOR
#define SO_KINETIC_ENERGY_ABSTRACT
#define FT_TEAM_TYPED_INTERFACE
#define FT_KINETIC_GENERIC_DTOR_INLINE
#define FT_LINK_ORDER // BYTES: the shared headers in the form that gives the order of the original (ft/builder/ft_class_order.h)
#include <ft/builder/ft_class_order.h>
#include <so/event/so_event_presenter.h>
class ftEntryEventObserver;
// MATCH-ONLY: the entry presenter's lookup is the one its constructor uses (soEventPresenter::lookupObserverList), not the shared
// updateObserverList body.
template <>
bool soEventPresenter<ftEntryEventObserver>::updateObserverList() { return lookupObserverList(); }
#include <ft/builder/ft_dol_array_list.h>
// The capacities of this fighter whose vectors live in sora_melee (the REL calls their constructors and destructors).
FT_DOL_ARRAY_VECTOR(soCollisionHitPart, 8);
template <>
soArrayVector<ftAnimCmdConvPtr, 283>::~soArrayVector();
#include <ft/poke/ft_poke_fushigisou_builder.h>
#include <ft/ft_entry.h>
#include <ft/ft_extend_param_accesser.h>
// BYTES: the original REL keeps the parameter accesser's weak copies (Ex setup and destructor) that nothing references.
#pragma force_active on
#include <ft/poke/ft_poke_fushigisou_extend_param_accesser.h>
#pragma force_active reset
#include <ft/ft_class_info_impl.h>
#include <ft/poke/ft_poke_fushigisou_transactor.h>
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
#include <so/glow/so_glow_module_simple.h>

#undef WN_ARTICLE_NATIVE_BUILDERS
#define FT_BC ftPokeFushigisouBuildConfig
#include <ft/builder/ft_builder_noinline.h>

// The articles' sound builder teardown inlines this empty destructor (same form as ft_pit.cpp and ft_snake.cpp).
inline soSound3dGeneratorAccesserImpl::~soSound3dGeneratorAccesserImpl() { }

inline soStatusModuleImpl::~soStatusModuleImpl() { }

// ftManager::setParamPattern selects the shared parameter-table variation.
extern int g_soValueVariation;
inline int soValueAccesser::getValueVariation() { return g_soValueVariation; }

// MATCH-ONLY: never emitted. The original writes ftClassInfo's type information with the class vtables, ahead of everything
// else; some inline function of the original header uses it (a cast is the only use found that has this effect).
static inline ftClassInfo* ftPokeFushigisouNameClassInfo(soNullable* info) { return dynamic_cast<ftClassInfo*>(info); }

// MATCH-ONLY: an inline function in a header of the original casts a stage object to the article class; the cast puts the type
// names of the article among the first data of the unit (link order).
static inline Weapon& ftPokeFushigisouArticleOwner(StageObject& object) { return dynamic_cast<Weapon&>(object); }

ftPokeFushigisouExtendParamAccesser g_ftPokeFushigisouExtendParamAccesser;

ftClassInfoImpl<Fighter_PokeFushigisou, ftPokeFushigisou> g_ftClassInfoPokeFushigisou;

// HYPOTHESIS: the damage module of this fighter is the actor module; the constructor sets two (kind, value) pairs in it (the
// field names are unknown). Same view as PokeLizardon's.
class ftPokeLizardonDamageActorView : public soDamageModule {
public:
    u8 unk[0xAC - sizeof(soDamageModule)];
    int unkAC;
    float unkB0;
    int unkB4;
    float unkB8;
};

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
struct ftPokeFushigisouArticleKind : wnArticleKindInfo {
    ftKind getSubKind() const { return static_cast<ftKind>(subKind); }
    ftPokeFushigisouArticleKind() {
        kind = 0;
        subKind = Fighter_PokeFushigisou;
    }
};

FT_DEFINE_ARTICLE_HOLDER_IMPL(inline, wnPokeFushigisouLeafCutter, 0, ftPokeFushigisouArticleKind,
    static_cast<const wnPokeFushigisouLeafCutterData*>(g_ftCommonDataAccesser.getWeaponData38(ftPokeFushigisouArticleKind().getSubKind(), &ftArticleDataFlags().get().resourceGroup)))
FT_DEFINE_ARTICLE_HOLDER_IMPL(inline, wnPokeFushigisouSeed, 1, ftPokeFushigisouArticleKind,
    g_ftCommonDataAccesser.getWeaponData<wnPokeFushigisouSeedData>(ftPokeFushigisouArticleKind().getSubKind(), &ftArticleDataFlags().get().resourceGroup))
FT_DEFINE_ARTICLE_HOLDER_IMPL(inline, wnPokeFushigisouVine, 2, ftPokeFushigisouArticleKind,
    static_cast<const wnPokeFushigisouVineData*>(g_ftCommonDataAccesser.getWeaponData40(ftPokeFushigisouArticleKind().getSubKind(), &ftArticleDataFlags().get().resourceGroup)))

ftPokeFushigisou::ftPokeFushigisou(s32 entryId,
                 Heaps::HeapType instHeap,
                 Heaps::HeapType nwModelInstHeap,
                 Heaps::HeapType nwMotionInstHeap) :
    ftFighterBuilder<ftPokeFushigisouBuildConfig>(entryId,
                                         Fighter_PokeFushigisou,
                                         instHeap,
                                         nwModelInstHeap,
                                         nwMotionInstHeap),
    m_data(g_ftCommonDataAccesser.getData(Fighter_PokeFushigisou)),
    m_stamina(m_data->extendParam[0], m_moduleAccesser),
    m_eventManage(entryId, m_moduleAccesser, &m_stamina),
    m_logGroups(2, 0),
    // HYPOTHESIS: the share module takes the vector as an soArray<int> (the s32 elements are the same words).
    m_logGroupShare(reinterpret_cast<soArray<int>*>(&m_logGroups), 2) {
    ftPokeLizardonDamageActorView& damage = dynamic_cast<ftPokeLizardonDamageActorView&>(m_moduleAccesser->getDamageModule());
    // The extend parameter block pointer is read again for each pair: the stores may alias it.
    float scaleA = ((float*)m_data->extendParam[0])[7];
    damage.unkAC = 0x5;
    damage.unkB0 = scaleA;
    float scaleB = ((float*)m_data->extendParam[0])[8];
    damage.unkB4 = 0x12;
    damage.unkB8 = scaleB;
}

void ftPokeFushigisou::onActivate() {
    m_stamina.activate(fn_27_112BEC(getOwner()));
    m_eventManage.activate();
}

void ftPokeFushigisou::onDeactivate() {
    m_eventManage.deactivate();
}

void ftPokeFushigisou::onStart(int startKind) {
    soModuleAccesser* acc = m_moduleAccesser;
    Fighter::onStart(startKind);
    m_eventManage.notifyEventPokemonStart(m_taskId);
    if (startKind != 6 && startKind != 7) {
        m_stamina.initStamina();
    }
    float stamina = m_stamina.unkC;
    acc->getWorkManageModule().setFloat(stamina, 0x11000013);
    float staminaMax = m_stamina.unk14;
    acc->getWorkManageModule().setFloat(staminaMax, 0x11000014);
}

void ftPokeFushigisou::change(void* work, int kind) {
    ftPokemonChangeWork* changeWork = static_cast<ftPokemonChangeWork*>(work);
    m_moduleAccesser->getPostureModule().init(&changeWork->m_pos, changeWork->m_lr);
    m_moduleAccesser->getDamageModule().initDamage(changeWork->m_damage);
    onStart(kind);
    fn_27_37794C(m_moduleAccesser, kind, 0x11a);
    if (kind == 6) {
        Fighter::changeSucceedCore(work, -1);
    }
}

void ftPokeFushigisou::notifyEventSetRumble(int kind, bool unk2) {
    m_moduleAccesser->getControllerModule().setRumble(kind, 0, unk2, -1);
}

void ftPokeFushigisou::notifyEventStopRumble(int kind) {
    m_moduleAccesser->getControllerModule().stopRumbleKind(kind, -1);
}

void ftPokeFushigisou::onDeadEnd() {
    m_stamina.incStaminaDead();
    Fighter::onDeadEnd();
}

void ftPokeFushigisou::processUpdate() {
    Fighter::processUpdate();
    if (soSlow::getInstance()->isEstimate() == true) {
        m_stamina.update();
    }
}

bool ftPokeFushigisou::notifyEventAnimCmd(acAnimCmd* acmd, soModuleAccesser* moduleAccesser, s32 unk3) {
    s8 group = acmd->getGroup();
    if (!isObserv(group)) {
        return false;
    }
    switch (acmd->getType()) {
    case 0x22:
        m_eventManage.notifyEventPokemonChangeCancel();
        return true;
    }
    return Fighter::notifyEventAnimCmd(acmd, moduleAccesser, unk3);
}

void ftPokeFushigisou::notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser) {
    switch (statusKind) {
    case 0x24: case 0x25: case 0x26: case 0x27: case 0x28: case 0x29: case 0x2a:
    case 0x2d: case 0x30: case 0x33:
    case 0x112: case 0x113: case 0x114:
        m_stamina.decStaminaAttack();
        // HYPOTHESIS: 0x112 starts the vine grab, which begins a new shared log group.
        if (statusKind == 0x112) {
            m_logGroupShare.reset();
        }
        break;
    case 0x119:
        m_eventManage.notifyEventPokemonCollect();
        break;
    }
    fn_27_376A80(&m_eventManage, statusKind, prevStatusKind, statusData);
    Fighter::notifyEventChangeStatus(statusKind, prevStatusKind, statusData, moduleAccesser);
}

// The tether events of the vine grab (the same as Olimar's Pikmin chain).
struct ftPokeFushigisouLinkArgs : soLinkEventArgs {
    int unk8;
};

void ftPokeFushigisou::notifyEventLink(soLinkEventArgs* eventInfo, soModuleAccesser* moduleAccesser, StageObject* stageObject, int unk4) {
    switch (eventInfo->m_eventKind) {
    case 0x455:
        fn_27_377B30(moduleAccesser, eventInfo + 1);
        endFinal(true, true, false);
        break;
    case 0x83b: {
        int* value = static_cast<int*>(soValueAccesser::getConstantIndefinite(moduleAccesser, 0xA80E, 0));
        moduleAccesser->getWorkManageModule().setInt(*value, 0x20000001);
        moduleAccesser->getStatusModule().changeStatusRequest(0x81, moduleAccesser);
        if (moduleAccesser->getGenerateArticleManageModule().isExist(2) == true) {
            if (moduleAccesser->getLinkModule().link(3, moduleAccesser->getGenerateArticleManageModule().getArticle(2)->getTaskId()) == true) {
                moduleAccesser->getLinkModule().setModelConstraintPosOrt(3, moduleAccesser->getModelModule().getCorrectNodeId(0x12e), static_cast<ftPokeFushigisouLinkArgs*>(eventInfo)->unk8, 5, false);
            }
        }
        break;
    }
    case 0x83c:
        if (moduleAccesser->getGroundModule().isStCliff(0) != 0) {
            moduleAccesser->getStatusModule().changeStatusRequest(0x75, moduleAccesser);
        } else {
            moduleAccesser->getStatusModule().changeStatusRequest(0x7b, moduleAccesser);
        }
        break;
    case 0x83e:
        moduleAccesser->getStatusModule().changeStatusRequest(0x83, moduleAccesser);
        break;
    }
    Fighter::notifyEventLink(eventInfo, moduleAccesser, stageObject, unk4);
}

void ftPokeFushigisou::notifyEventCollisionAttack(float power, const soCollisionLog* collisionLog, soModuleAccesser* moduleAccesser) {
    fn_27_377094(&m_eventManage);
    Fighter::notifyEventCollisionAttack(power, collisionLog, moduleAccesser);
}

// HYPOTHESIS: the float at Fighter +0x114 (inside the unnamed block of the shared header) is nonzero after a hit.
bool ftPokeFushigisou::notifyEventCollisionAttackCheck(u32 flags) {
    if (0.0f != *reinterpret_cast<float*>(&_272[4])) {
        fn_27_3772A8(&m_eventManage);
    }
    return Fighter::notifyEventCollisionAttackCheck(flags);
}

void ftPokeFushigisou::notifyEventOnDamage(soDamage* damage, bool unk2, soModuleAccesser* moduleAccesser) {
    if (unk2 == true) {
        fn_27_3774AC(&m_eventManage);
    }
    Fighter::notifyEventOnDamage(damage, unk2, moduleAccesser);
}

// Razor Leaf leaves from in front of the fighter (the offsets differ in the air), angled up while flag 0x22000011 is set.
bool ftPokeFushigisou::activeArticle(wnPokeFushigisouLeafCutter* weapon, soModuleAccesser* acc) {
    Vec3f pos = acc->getPostureModule().getPos();
    float lr = acc->getPostureModule().getLr();
    float speed = soValueAccesser::getConstantFloat(acc, 0xfa4, 0);
    float scale = acc->getPostureModule().getScale();
    Vec2f offset;
    if (acc->getSituationModule().getKind() == 2) {
        offset.m_x = soValueAccesser::getConstantFloat(acc, 0xfa7, 0);
        offset.m_y = soValueAccesser::getConstantFloat(acc, 0xfa8, 0);
    } else {
        offset.m_x = soValueAccesser::getConstantFloat(acc, 0xfa5, 0);
        offset.m_y = soValueAccesser::getConstantFloat(acc, 0xfa6, 0);
    }
    pos.m_x += lr * (scale * offset.m_x);
    pos.m_y += scale * offset.m_y;
    pos.m_z = 0.0f;
    float angle;
    if (acc->getWorkManageModule().isFlag(0x22000011)) {
        angle = soValueAccesser::getConstantFloat(acc, 0xfa3, 0);
    } else {
        angle = soValueAccesser::getConstantFloat(acc, 0xfa2, 0);
    }
    Vec3f start = pos;
    soResourceModule& resource = acc->getResourceModule();
    int taskId = acc->m_stageObject->m_taskId;
    weapon->activate(taskId, resource.getResourceIdAccesser()->getEtcResId(), acc->getTeamModule().getTeam()->getNo(),
                     &start, lr, angle, speed);
    return false;
}

// BYTES: the transactor singleton is the local static of an inline getter (a weak object at the end of .bss, after the null
// array's); the getter itself is expanded here.
inline ftPokeFushigisouTransactor* ftPokeFushigisouTransactor::getInstance() {
    static ftPokeFushigisouTransactor instance;
    return &instance;
}

bool ftPokeFushigisou::activeArticle(wnPokeFushigisouSeed* weapon, soModuleAccesser* acc) {
    return ftPokeFushigisouTransactor::getInstance()->activeArticle1(weapon, acc, 0);
}

// The vine leaves from model node 0x1e and stays attached to the fighter in status 0x114.
bool ftPokeFushigisou::activeArticle(wnPokeFushigisouVine* weapon, soModuleAccesser* acc) {
    Fighter& owner = dynamic_cast<Fighter&>(*acc->m_stageObject);
    Vec3f pos = acc->getModelModule().getNodeGlobalPosition(0x1e, false);
    float lr = acc->getPostureModule().getLr();
    int statusKind = acc->getStatusModule().getStatusKind();
    soResourceModule& resource = acc->getResourceModule();
    const int& taskId = (int)owner.m_taskId;
    weapon->activate(taskId, resource.getResourceIdAccesser()->getMdlResId(),
                     resource.getResourceIdAccesser()->getTexResId(), 1, 0,
                     owner.getOwner()->getTeam(), lr, &pos, statusKind == 0x114);
    return true;
}

#include <so/resource/so_resource_module_impl.h>
#include <so/resource/so_resource_id_accesser.h>
// ---- the article mediator -------------------------------------------------------------------------------------------
// Slots: 0 LeafCutter, 1 Seed, 2 Vine (the rest are unused).
#define FT_POKEFUSHIGISOU_UNUSED_SLOTS(value) \
    WN_ARTICLE_UNUSED_SLOT(3, value) WN_ARTICLE_UNUSED_SLOT(4, value) WN_ARTICLE_UNUSED_SLOT(5, value) \
    WN_ARTICLE_UNUSED_SLOT(6, value) WN_ARTICLE_UNUSED_SLOT(7, value) WN_ARTICLE_UNUSED_SLOT(8, value) \
    WN_ARTICLE_UNUSED_SLOT(9, value) WN_ARTICLE_UNUSED_SLOT(10, value) WN_ARTICLE_UNUSED_SLOT(11, value) \
    WN_ARTICLE_UNUSED_SLOT(12, value) WN_ARTICLE_UNUSED_SLOT(13, value) WN_ARTICLE_UNUSED_SLOT(14, value) \
    WN_ARTICLE_UNUSED_SLOT(15, value) WN_ARTICLE_UNUSED_SLOT(16, value)

template <class W> struct ftPokeFushigisouArticleActivator {
    static bool activate(W* weapon, soModuleAccesser* acc) { return ftPokeFushigisou::activeArticle(weapon, acc); }
};

// Defined in the order of the original code.
template <class AssignmentList, class KindInfo, class Extra>
soArticle* soArticleMediatorImpl<ftPokeFushigisouArticleList, AssignmentList, KindInfo, Extra>::generate(s32 articleId, soModuleAccesser* acc) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerate<ftPokeFushigisouArticleActivator<wnPokeFushigisouLeafCutter> >(static_cast<ftPokeFushigisouLeafCutterLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerate<ftPokeFushigisouArticleActivator<wnPokeFushigisouSeed> >(static_cast<ftPokeFushigisouSeedLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotGenerate<ftPokeFushigisouArticleActivator<wnPokeFushigisouVine> >(static_cast<ftPokeFushigisouVineLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    FT_POKEFUSHIGISOU_UNUSED_SLOTS(wnGetNullArticle())
    default: return wnGetNullArticle();
    }
}

template <class AssignmentList, class KindInfo, class Extra>
bool soArticleMediatorImpl<ftPokeFushigisouArticleList, AssignmentList, KindInfo, Extra>::isGeneratable(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return isGeneratableSlot<ftPokeFushigisouLeafCutterLevel>(WN_ARTICLE_SLOT_TAGS);
    case 1: return isGeneratableSlot<ftPokeFushigisouSeedLevel>(WN_ARTICLE_SLOT_TAGS);
    case 2: return isGeneratableSlot<ftPokeFushigisouVineLevel>(WN_ARTICLE_SLOT_TAGS);
    FT_POKEFUSHIGISOU_UNUSED_SLOTS(false)
    default: return false;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftPokeFushigisouArticleList, AssignmentList, KindInfo, Extra>::getActiveNum(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return getActiveNumSlot<ftPokeFushigisouLeafCutterLevel>(WN_ARTICLE_SLOT_TAGS);
    case 1: return getActiveNumSlot<ftPokeFushigisouSeedLevel>(WN_ARTICLE_SLOT_TAGS);
    case 2: return getActiveNumSlot<ftPokeFushigisouVineLevel>(WN_ARTICLE_SLOT_TAGS);
    FT_POKEFUSHIGISOU_UNUSED_SLOTS(0)
    default: return 0;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftPokeFushigisouArticleList, AssignmentList, KindInfo, Extra>::getGenerateMaxNum(s32 articleId) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerateMaxNum(2, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerateMaxNum(3, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    FT_POKEFUSHIGISOU_UNUSED_SLOTS(0)
    default: return 0;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
bool soArticleMediatorImpl<ftPokeFushigisouArticleList, AssignmentList, KindInfo, Extra>::shoot(soModuleAccesser* acc, soArticle* article) {
    switch (article->getArticleId()) {
    case 0: return shootSlot<wnPokeFushigisouLeafCutter>(article, WN_ARTICLE_SLOT_TAGS);
    case 1: return shootSlot<wnPokeFushigisouSeed>(article, WN_ARTICLE_SLOT_TAGS);
    case 2: return shootSlot<wnPokeFushigisouVine>(article, WN_ARTICLE_SLOT_TAGS);
    FT_POKEFUSHIGISOU_UNUSED_SLOTS(true)
    default: return false;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
void soArticleMediatorImpl<ftPokeFushigisouArticleList, AssignmentList, KindInfo, Extra>::deactivate() {
    m_pools.deactivate();
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftPokeFushigisouArticleList, AssignmentList, KindInfo, Extra>::getMediateNum() { return 3; }

template <class AssignmentList, class KindInfo, class Extra>
void soArticleMediatorImpl<ftPokeFushigisouArticleList, AssignmentList, KindInfo, Extra>::setAutoRecycle(bool enabled) { m_autoRecycle = enabled; }
