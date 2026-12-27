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
#define FT_POKELIZARDON_ARTICLE_POOLS
#define FT_POKELIZARDON_LINK_FORM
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
#define FT_ARTICLE_KIND_INFO ftPokeLizardonArticleKindInfo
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
#include <ft/poke/ft_poke_lizardon_builder.h>
// BYTES: the original REL keeps the parameter accesser's weak copies (Ex setup and destructor) that nothing references.
#pragma force_active on
#include <ft/poke/ft_poke_lizardon_extend_param_accesser.h>
#pragma force_active reset
#include <ft/ft_class_info_impl.h>
#include <ft/poke/ft_poke_lizardon_transactor.h>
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
#define FT_BC ftPokeLizardonBuildConfig
#include <ft/builder/ft_builder_noinline.h>

// The articles' sound builder teardown inlines this empty destructor (same form as ft_pit.cpp and ft_snake.cpp).
inline soSound3dGeneratorAccesserImpl::~soSound3dGeneratorAccesserImpl() { }

inline soStatusModuleImpl::~soStatusModuleImpl() { }

// ftManager::setParamPattern selects the shared parameter-table variation.
extern int g_soValueVariation;
inline int soValueAccesser::getValueVariation() { return g_soValueVariation; }

// MATCH-ONLY: never emitted. The original writes ftClassInfo's type information with the class vtables, ahead of everything
// else; some inline function of the original header uses it (a cast is the only use found that has this effect).
static inline ftClassInfo* ftPokeLizardonNameClassInfo(soNullable* info) { return dynamic_cast<ftClassInfo*>(info); }

// MATCH-ONLY: an inline function in a header of the original casts a stage object to the article class; the cast puts the type
// names of the article among the first data of the unit (link order).
static inline Weapon& ftPokeLizardonArticleOwner(StageObject& object) { return dynamic_cast<Weapon&>(object); }

ftPokeLizardonExtendParamAccesser g_ftPokeLizardonExtendParamAccesser;

ftClassInfoImpl<Fighter_PokeLizardon, ftPokeLizardon> g_ftClassInfoPokeLizardon;

extern soStatusUniqProcess g_ftPokeLizardonStatusUniqProcessBreath;
extern soStatusUniqProcess g_ftPokeLizardonStatusUniqProcessCrushRock;

// HYPOTHESIS: the damage module of this fighter is the actor module; the constructor sets two (kind, value) pairs in it (the
// field names are unknown).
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
struct ftPokeLizardonArticleKind : wnArticleKindInfo {
    ftKind getSubKind() const { return static_cast<ftKind>(subKind); }
    ftPokeLizardonArticleKind() {
        kind = 0;
        subKind = Fighter_PokeLizardon;
    }
};

FT_DEFINE_ARTICLE_HOLDER_IMPL(inline, wnPokeLizardonBreath, 0, ftPokeLizardonArticleKind,
    g_ftCommonDataAccesser.getWeaponData<wnPokeLizardonBreathData>(ftPokeLizardonArticleKind().getSubKind(), &ftArticleDataFlags().get().resourceGroup))
FT_DEFINE_ARTICLE_HOLDER_IMPL(inline, wnPokeLizardonRock, 1, ftPokeLizardonArticleKind,
    g_ftCommonDataAccesser.getWeaponData<wnPokeLizardonRockData>(ftPokeLizardonArticleKind().getSubKind(), &ftArticleDataFlags().get().resourceGroup))
FT_DEFINE_ARTICLE_HOLDER_IMPL(inline, wnPokeLizardonRockStone, 2, ftPokeLizardonArticleKind,
    g_ftCommonDataAccesser.getWeaponData<wnPokeLizardonRockStoneData>(ftPokeLizardonArticleKind().getSubKind(), &ftArticleDataFlags().get().resourceGroup))

ftPokeLizardon::ftPokeLizardon(s32 entryId,
                 Heaps::HeapType instHeap,
                 Heaps::HeapType nwModelInstHeap,
                 Heaps::HeapType nwMotionInstHeap) :
    ftFighterBuilder<ftPokeLizardonBuildConfig>(entryId,
                                         Fighter_PokeLizardon,
                                         instHeap,
                                         nwModelInstHeap,
                                         nwMotionInstHeap),
    m_data(g_ftCommonDataAccesser.getData(Fighter_PokeLizardon)),
    m_stamina(m_data->extendParam[0], m_moduleAccesser),
    m_eventManage(entryId, m_moduleAccesser, &m_stamina),
    m_unk17FD8(false) {
    soStatusUniqProcess* processes[7] = {0};
    processes[0] = &g_ftPokeLizardonStatusUniqProcessBreath;
    processes[1] = &g_ftPokeLizardonStatusUniqProcessCrushRock;
    m_moduleAccesser->getStatusModule().addRangeUniqProc(processes, 7);

    ftPokeLizardonDamageActorView& damage = dynamic_cast<ftPokeLizardonDamageActorView&>(m_moduleAccesser->getDamageModule());
    // The extend parameter block pointer is read again for each pair: the stores may alias it.
    float scaleA = ((float*)m_data->extendParam[0])[7];
    damage.unkAC = 0x12;
    damage.unkB0 = scaleA;
    float scaleB = ((float*)m_data->extendParam[0])[8];
    damage.unkB4 = 0x11;
    damage.unkB8 = scaleB;
}

// HYPOTHESIS: the motion data of the motion change; bit 3 of its second byte asks for the wing partial animations.
struct ftPokeLizardonMotionDataView {
    u8 unk0;
    u8 m_flags;
};

struct ftPokeLizardonLinkEvent : soLinkEventArgs {
    ftPokeLizardonLinkEvent(int kind) : soLinkEventArgs(kind) { }
};

void ftPokeLizardon::onActivate() {
    m_stamina.activate(fn_27_112BEC(getOwner()));
    m_eventManage.activate();
}

void ftPokeLizardon::onDeactivate() {
    m_eventManage.deactivate();
}

void ftPokeLizardon::onStart(int startKind) {
    soModuleAccesser* acc = m_moduleAccesser;
    ftPokeLizardonTransactor::getInstance()->initTransact(acc);
    Fighter::onStart(startKind);
    m_eventManage.notifyEventPokemonStart(m_taskId);
    if (startKind != 6 && startKind != 7) {
        m_stamina.initStamina();
    }
    float stamina = m_stamina.unkC;
    acc->getWorkManageModule().setFloat(stamina, 0x11000013);
    float staminaMax = m_stamina.unk14;
    acc->getWorkManageModule().setFloat(staminaMax, 0x11000014);
    if (!getOwner()->getSpycloak()) {
        soEffectModule* const effect = &acc->getEffectModule();
        effect->reqFollow(static_cast<EfID>(0x1e0001), 0x14, &Vec3f(0.0f, 0.0f, 0.0f), &Vec3f(0.0f, 0.0f, 0.0f), 1.0f, true, 0x10, 0, -1);
    }
}

// BYTES: the native function addresses the local static's guard, object and destructor registration separately
// instead of from one pooled BSS base. The setting is per function: unit-wide it breaks the pooled constructor and
// __sinit, and an in-class inline definition makes the static weak and moves it to the end of .bss.
#pragma pool_data off
ftPokeLizardonTransactor* ftPokeLizardonTransactor::getInstance() {
    static ftPokeLizardonTransactor instance;
    return &instance;
}
#pragma pool_data reset

void ftPokeLizardon::change(void* work, int kind) {
    soModuleAccesser* acc = m_moduleAccesser;
    ftPokemonChangeWork* changeWork = static_cast<ftPokemonChangeWork*>(work);
    acc->getPostureModule().init(&changeWork->m_pos, changeWork->m_lr);
    acc->getDamageModule().initDamage(changeWork->m_damage);
    onStart(kind);
    fn_27_37794C(m_moduleAccesser, kind, 0x118);
    if (kind == 6) {
        Fighter::changeSucceedCore(work, -1);
    }
}

void ftPokeLizardon::processUpdate() {
    Fighter::processUpdate();
    ftPokeLizardonTransactor::getInstance()->processUpdateTransact(m_moduleAccesser);
    if (soSlow::getInstance()->isEstimate() == true) {
        m_stamina.update();
    }
}

void ftPokeLizardon::notifyEventSetRumble(int kind, bool unk2) {
    m_moduleAccesser->getControllerModule().setRumble(kind, 0, unk2, -1);
}

void ftPokeLizardon::notifyEventStopRumble(int kind) {
    m_moduleAccesser->getControllerModule().stopRumbleKind(kind, -1);
}

void ftPokeLizardon::onDeadEnd() {
    m_stamina.incStaminaDead();
    Fighter::onDeadEnd();
}

void ftPokeLizardon::notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser) {
    switch (statusKind) {
    case 0x24: case 0x25: case 0x26: case 0x27: case 0x28: case 0x29: case 0x2a:
    case 0x2d: case 0x30: case 0x33:
    case 0x112: case 0x113: case 0x114:
        m_stamina.decStaminaAttack();
        break;
    case 0x117:
        m_eventManage.notifyEventPokemonCollect();
        break;
    }
    fn_27_376A80(&m_eventManage, statusKind, prevStatusKind, statusData);
    Fighter::notifyEventChangeStatus(statusKind, prevStatusKind, statusData, moduleAccesser);
}

void ftPokeLizardon::notifyEventLink(soLinkEventArgs* eventInfo, soModuleAccesser* moduleAccesser, StageObject* stageObject, int unk4) {
    switch (eventInfo->m_eventKind) {
    case 0x455:
        fn_27_377B30(moduleAccesser, eventInfo + 1);
        endFinal(true, true, false);
        break;
    case 0x456:
        if (moduleAccesser->getGenerateArticleManageModule().getActiveNum(1) < 2) {
            moduleAccesser->getWorkManageModule().offFlag(0x22000013);
            moduleAccesser->getGenerateArticleManageModule().shoot(1, 0, true);
        }
        break;
    }
    Fighter::notifyEventLink(eventInfo, moduleAccesser, stageObject, unk4);
}

bool ftPokeLizardon::notifyEventAnimCmd(acAnimCmd* acmd, soModuleAccesser* moduleAccesser, s32 unk3) {
    s8 group = acmd->getGroup();
    if (!isObserv(group)) {
        return false;
    }
    switch (acmd->getType()) {
    case 0x22:
        m_eventManage.notifyEventPokemonChangeCancel();
        return true;
    case 0x2c:
        if (moduleAccesser->getGenerateArticleManageModule().isExist(1)) {
            int taskId = moduleAccesser->getWorkManageModule().getInt(0x10000041);
            ftPokeLizardonLinkEvent event(0x838);
            moduleAccesser->getLinkModule().sendEventNodes(-1, taskId, event);
            moduleAccesser->getWorkManageModule().onFlag(0x22000011);
        }
        return true;
    }
    return Fighter::notifyEventAnimCmd(acmd, moduleAccesser, unk3);
}

void ftPokeLizardon::notifyEventChangeMotion(int motionKind, int unk2, void* motionData, soModuleAccesser* moduleAccesser) {
    soMotionEventObserver::notifyEventChangeMotion(motionKind, unk2, motionData, moduleAccesser);
    if (static_cast<ftPokeLizardonMotionDataView*>(motionData)->m_flags & 0x8) {
        if (!m_unk17FD8) {
            m_unk17FD8 = true;
            moduleAccesser->getMotionModule().addPartialAnimChr(1, 0x1db, 0x10, false, 0.0f, 1.0f, false);
            moduleAccesser->getMotionModule().addPartialAnimChr(2, 0x1dc, 0x2c, false, 0.0f, 1.0f, false);
        }
    } else if (m_unk17FD8 == true) {
        m_unk17FD8 = false;
        moduleAccesser->getMotionModule().removePartialAnimChr(1);
        moduleAccesser->getMotionModule().removePartialAnimChr(2);
    }
}

void ftPokeLizardon::notifyEventCollisionAttack(float power, const soCollisionLog* collisionLog, soModuleAccesser* moduleAccesser) {
    fn_27_377094(&m_eventManage);
    Fighter::notifyEventCollisionAttack(power, collisionLog, moduleAccesser);
}

// HYPOTHESIS: the float at Fighter +0x114 (inside the unnamed block of the shared header) is nonzero after a hit.
bool ftPokeLizardon::notifyEventCollisionAttackCheck(u32 flags) {
    if (0.0f != *reinterpret_cast<float*>(&_272[4])) {
        fn_27_3772A8(&m_eventManage);
    }
    return Fighter::notifyEventCollisionAttackCheck(flags);
}

void ftPokeLizardon::notifyEventOnDamage(soDamage* damage, bool unk2, soModuleAccesser* moduleAccesser) {
    if (unk2 == true) {
        fn_27_3774AC(&m_eventManage);
    }
    Fighter::notifyEventOnDamage(damage, unk2, moduleAccesser);
}

#include <so/resource/so_resource_module_impl.h>
#include <so/resource/so_resource_id_accesser.h>
#include <so/work/so_work_manage_module_impl.h>
// TODO: clean up, give variables real names
namespace jj_9FF0 {


struct Local {
    float x, y, z;
    Local(const Local&);
};

class Object_vptr_0 {
public:
    virtual void isNull__10soNullableCFv();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual Local slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual float slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
};

extern "C" {
extern const char __RTTI__7Fighter[], __RTTI__11StageObject[];
void* __dynamic_cast(void*, long, const void*, const void*, short);
int getTeam__7ftOwnerFv(ftOwner*);
void activate__18wnPokeLizardonRockFUlUliRC5Vec3fff(Weapon*, unsigned, unsigned, int, const Local*, float, float);
}

extern "C" int activeArticle__14ftPokeLizardonFP18wnPokeLizardonRockP16soModuleAccesser(Weapon* self, soModuleAccesser* accesser) {
    Object_vptr_0* node;
    soResourceModule* resource;
    int taskId;
    StageObject* obj;
    const soModuleEnumeration* modules = accesser->m_enumerationStart;
    node = reinterpret_cast<Object_vptr_0*>(modules->m_postureModule);
    obj = accesser->m_stageObject;
    resource = modules->m_resourceModule;
    taskId = obj->m_taskId;
    float vf;
    float cf;
    cf = soValueAccesser::getConstantFloat(accesser, 0xFB1, 0);
    vf = node->slot9();
    Local local = node->slot4();
    Fighter* fighter = static_cast<Fighter*>(__dynamic_cast(obj, 0x3C, __RTTI__7Fighter, __RTTI__11StageObject, 1));
    node = reinterpret_cast<Object_vptr_0*>(getTeam__7ftOwnerFv(fighter->getOwner()));
    int iv = resource->getResourceIdAccesser()->getEtcResId();
    activate__18wnPokeLizardonRockFUlUliRC5Vec3fff(self, taskId, iv, reinterpret_cast<int>(node), &local, vf, cf);
    int value = self->getTaskId();
    accesser->m_enumerationStart->m_workManageModule->setInt(value, 0x10000041);
    return 1;
}
}

// ---- the article mediator -------------------------------------------------------------------------------------------
// Slots: 0 Breath, 1 Rock, 2 RockStone (the rest are unused).
#define FT_POKELIZARDON_UNUSED_SLOTS(value) \
    WN_ARTICLE_UNUSED_SLOT(3, value) WN_ARTICLE_UNUSED_SLOT(4, value) WN_ARTICLE_UNUSED_SLOT(5, value) \
    WN_ARTICLE_UNUSED_SLOT(6, value) WN_ARTICLE_UNUSED_SLOT(7, value) WN_ARTICLE_UNUSED_SLOT(8, value) \
    WN_ARTICLE_UNUSED_SLOT(9, value) WN_ARTICLE_UNUSED_SLOT(10, value) WN_ARTICLE_UNUSED_SLOT(11, value) \
    WN_ARTICLE_UNUSED_SLOT(12, value) WN_ARTICLE_UNUSED_SLOT(13, value) WN_ARTICLE_UNUSED_SLOT(14, value) \
    WN_ARTICLE_UNUSED_SLOT(15, value) WN_ARTICLE_UNUSED_SLOT(16, value)

template <class W> struct ftPokeLizardonArticleActivator;
template <> struct ftPokeLizardonArticleActivator<wnPokeLizardonBreath> {
    static bool activate(wnPokeLizardonBreath* weapon, soModuleAccesser* acc) { return ftPokeLizardonTransactor::getInstance()->activeArticle1(weapon, acc); }
};
template <> struct ftPokeLizardonArticleActivator<wnPokeLizardonRock> {
    static bool activate(wnPokeLizardonRock* weapon, soModuleAccesser* acc) { return ftPokeLizardon::activeArticle(weapon, acc); }
};
template <> struct ftPokeLizardonArticleActivator<wnPokeLizardonRockStone> {
    static bool activate(wnPokeLizardonRockStone* weapon, soModuleAccesser* acc) { return wnPokeLizardonRock::activeArticle(weapon, acc); }
};

template <int S, int L>
inline bool ftPokeLizardonShootSlot1(soModuleAccesser* acc, soArticle* article, const soIntToType<S>&, const soIntToType<L>&) {
    wnPokeLizardonRock& rock = dynamic_cast<wnPokeLizardonRock&>(*article);
    rock.shoot(acc->getWorkManageModule().isFlag(0x22000013));
    return false;
}

// Defined in the order of the original code.
template <class AssignmentList, class KindInfo, class Extra>
soArticle* soArticleMediatorImpl<ftPokeLizardonArticleList, AssignmentList, KindInfo, Extra>::generate(s32 articleId, soModuleAccesser* acc) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerate<ftPokeLizardonArticleActivator<wnPokeLizardonBreath> >(static_cast<ftPokeLizardonBreathLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerate<ftPokeLizardonArticleActivator<wnPokeLizardonRock> >(static_cast<ftPokeLizardonRockLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotGenerate<ftPokeLizardonArticleActivator<wnPokeLizardonRockStone> >(static_cast<ftPokeLizardonRockStoneLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    FT_POKELIZARDON_UNUSED_SLOTS(wnGetNullArticle())
    default: return wnGetNullArticle();
    }
}

template <class AssignmentList, class KindInfo, class Extra>
bool soArticleMediatorImpl<ftPokeLizardonArticleList, AssignmentList, KindInfo, Extra>::isGeneratable(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return isGeneratableSlot<ftPokeLizardonBreathLevel>(WN_ARTICLE_SLOT_TAGS);
    case 1: return isGeneratableSlot<ftPokeLizardonRockLevel>(WN_ARTICLE_SLOT_TAGS);
    case 2: return isGeneratableSlot<ftPokeLizardonRockStoneLevel>(WN_ARTICLE_SLOT_TAGS);
    FT_POKELIZARDON_UNUSED_SLOTS(false)
    default: return false;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftPokeLizardonArticleList, AssignmentList, KindInfo, Extra>::getActiveNum(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return getActiveNumSlot<ftPokeLizardonBreathLevel>(WN_ARTICLE_SLOT_TAGS);
    case 1: return getActiveNumSlot<ftPokeLizardonRockLevel>(WN_ARTICLE_SLOT_TAGS);
    case 2: return getActiveNumSlot<ftPokeLizardonRockStoneLevel>(WN_ARTICLE_SLOT_TAGS);
    FT_POKELIZARDON_UNUSED_SLOTS(0)
    default: return 0;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftPokeLizardonArticleList, AssignmentList, KindInfo, Extra>::getGenerateMaxNum(s32 articleId) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerateMaxNum(5, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerateMaxNum(2, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotGenerateMaxNum(4, WN_ARTICLE_SLOT_TAGS);
    FT_POKELIZARDON_UNUSED_SLOTS(0)
    default: return 0;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
bool soArticleMediatorImpl<ftPokeLizardonArticleList, AssignmentList, KindInfo, Extra>::shoot(soModuleAccesser* acc, soArticle* article) {
    switch (article->getArticleId()) {
    case 0: return shootSlot<wnPokeLizardonBreath>(article, WN_ARTICLE_SLOT_TAGS);
    case 1: return ftPokeLizardonShootSlot1(acc, article, WN_ARTICLE_SLOT_TAGS);
    case 2: return shootSlot<wnPokeLizardonRockStone>(article, WN_ARTICLE_SLOT_TAGS);
    FT_POKELIZARDON_UNUSED_SLOTS(true)
    default: return false;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
void soArticleMediatorImpl<ftPokeLizardonArticleList, AssignmentList, KindInfo, Extra>::deactivate() {
    m_pools.deactivate();
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftPokeLizardonArticleList, AssignmentList, KindInfo, Extra>::getMediateNum() { return 3; }

template <class AssignmentList, class KindInfo, class Extra>
void soArticleMediatorImpl<ftPokeLizardonArticleList, AssignmentList, KindInfo, Extra>::setAutoRecycle(bool enabled) { m_autoRecycle = enabled; }
