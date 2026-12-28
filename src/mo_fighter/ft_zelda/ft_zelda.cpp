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
#define FT_ZELDA_ARTICLE_POOLS
#define FT_ZELDA_ARTICLES_FULL
#define FT_NOINLINE_SEARCH_BUILDER
#define WN_KINETIC_MEDIATOR_INLINE_DTOR // BYTES: the kinetic module builder destructor inlines the null mediator's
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
#define FT_ARTICLE_KIND_INFO ftZeldaArticleKindInfo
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
#include <ft/ft_event_unit_instance.h> // before the event system headers (ft/ft_manager.h is included below)
#include <ft/builder/ft_class_order.h>
#include <ft/builder/ft_dol_array_list.h>
#include <ft/zelda/ft_zelda_builder.h>
// BYTES: the original REL keeps the parameter accesser's weak copies (Ex setup and destructor) that nothing references.
#pragma force_active on
#include <ft/zelda/ft_zelda_extend_param_accesser.h>
#pragma force_active reset
#include <ft/ft_class_info_impl.h>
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
#include <ft/ft_manager.h>
#include <ft/ft_change_succeed_work.h>
#include <so/so_external_value_accesser.h>
#include <so/collision/so_collision_log.h>
#include <so/so_value_accesser.h>
#include <so/so_module_hyp.h>

#undef WN_ARTICLE_NATIVE_BUILDERS
#define FT_BC ftZeldaBuildConfig
#include <ft/builder/ft_builder_noinline.h>

// The articles' sound builder teardown inlines this empty destructor (same form as ft_pit.cpp and ft_snake.cpp).
inline soSound3dGeneratorAccesserImpl::~soSound3dGeneratorAccesserImpl() { }

inline soStatusModuleImpl::~soStatusModuleImpl() { }

// ftManager::setParamPattern selects the shared parameter-table variation.
extern int g_soValueVariation;
inline int soValueAccesser::getValueVariation() { return g_soValueVariation; }

// MATCH-ONLY: never emitted. The original writes ftClassInfo's type information with the class vtables, ahead of everything
// else; some inline function of the original header uses it (a cast is the only use found that has this effect).
static inline ftClassInfo* ftZeldaNameClassInfo(soNullable* info) { return dynamic_cast<ftClassInfo*>(info); }

// MATCH-ONLY: an inline function in a header of the original casts a stage object to the article class; the cast puts the type
// names of the article among the first data of the unit (link order).
static inline Weapon& ftZeldaArticleOwner(StageObject& object) { return dynamic_cast<Weapon&>(object); }

ftZeldaExtendParamAccesser g_ftZeldaExtendParamAccesser;

ftClassInfoImpl<Fighter_Zelda, ftZelda> g_ftClassInfoZelda;

// HYPOTHESIS: unnamed status process instances (not yet named in symbols.txt).
extern "C" {
extern soStatusUniqProcess g_ftZeldaStatusUniqProcessSpecialN;
extern soStatusUniqProcess g_ftZeldaStatusUniqProcessSpecialS;
extern soStatusUniqProcess g_ftZeldaStatusUniqProcessSpecialHi;
extern soStatusUniqProcess g_ftZeldaStatusUniqProcessSpecialLw;
extern soStatusUniqProcess g_ftZeldaStatusUniqProcessFinal;
extern soStatusUniqProcess g_ftZeldaStatusUniqProcessSpecialHi2;
}
extern soStatusUniqProcess g_ftZeldaStatusUniqProcessSpecialHi3;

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
struct ftZeldaArticleKind : wnArticleKindInfo {
    ftKind getSubKind() const { return static_cast<ftKind>(subKind); }
    ftZeldaArticleKind() {
        kind = 0;
        subKind = Fighter_Zelda;
    }
};


// Keep explicit holder bodies where the pool calls them out of line.
FT_DEFINE_ARTICLE_HOLDER_MEMBER(inline, wnZeldaDein, const wnZeldaDeinData, 0, ftZeldaArticleKind, getWeaponData<wnZeldaDeinData>)
FT_DEFINE_ARTICLE_HOLDER_MEMBER(inline, wnZeldaDeinS, const wnZeldaDeinSData, 1, ftZeldaArticleKind, getWeaponData<wnZeldaDeinSData>)
FT_DEFINE_ARTICLE_HOLDER_MEMBER(inline, wnZeldaLightingBow, const wnZeldaLightingBowData, 2, ftZeldaArticleKind, getWeaponData<wnZeldaLightingBowData>)
FT_DEFINE_ARTICLE_HOLDER_MEMBER(inline, wnZeldaLightingBowArrow, const wnZeldaLightingBowArrowData, 3, ftZeldaArticleKind, getWeaponData<wnZeldaLightingBowArrowData>)

// This module's copies of the empty article teardowns are expanded in place.
inline soControllerModuleLinkRef::~soControllerModuleLinkRef() { }
inline wnZeldaLightingBowParamAccesser::~wnZeldaLightingBowParamAccesser() { }
inline wnZeldaLightingBowArrowParamAccesser::~wnZeldaLightingBowArrowParamAccesser() { }
inline wnZeldaLightingBow::~wnZeldaLightingBow() { }
inline wnZeldaLightingBowArrow::~wnZeldaLightingBowArrow() { }

ftZelda::ftZelda(s32 entryId,
                 Heaps::HeapType instHeap,
                 Heaps::HeapType nwModelInstHeap,
                 Heaps::HeapType nwMotionInstHeap) :
    ftFighterBuilder<ftZeldaBuildConfig>(entryId,
                                         Fighter_Zelda,
                                         instHeap,
                                         nwModelInstHeap,
                                         nwMotionInstHeap),
    m_data(g_ftCommonDataAccesser.getData(Fighter_Zelda)),
    unk18674(0),
    unk18675(0) {
    // Register the status processes in action order; entries without a process stay empty.
    soStatusUniqProcess* processes[10] = {0};
    processes[0] = &g_ftZeldaStatusUniqProcessSpecialN;
    processes[1] = &g_ftZeldaStatusUniqProcessSpecialS;
    processes[2] = &g_ftZeldaStatusUniqProcessSpecialHi;
    processes[3] = &g_ftZeldaStatusUniqProcessSpecialLw;
    processes[4] = &g_ftZeldaStatusUniqProcessFinal;
    processes[7] = &g_ftZeldaStatusUniqProcessSpecialHi2;
    processes[8] = &g_ftZeldaStatusUniqProcessSpecialHi3;
    processes[9] = &g_ftZeldaStatusUniqProcessSpecialLw;
    m_moduleAccesser->getStatusModule().addRangeUniqProc(processes, 10);
    // The reflector (Nayru's Love): build the reflector group from the common data record (+0x90) and install it as group 2.
    void* reflectorRecord = *reinterpret_cast<void**>(reinterpret_cast<u8*>(m_data) + 0x90);
    u8 shape[0x20];
    ftReflectorGroupDraft group;
    FT_REFLECTOR_GROUP_CLEAR(group);
    ftUtil::convertReflectorData(reflectorRecord, shape, &group);
    m_moduleAccesser->getCollisionReflectorModule().add(reinterpret_cast<soCollisionReflectorGroupData*>(&group), 2);
    m_moduleAccesser->getCollisionReflectorModule().setStatus(0, 0, 2);
    getPhysicsModule(m_moduleAccesser).unk6C(0x4B);
}

// ---- the fighter -----------------------------------------------------------------------------------------------------
void** ftZelda::getExtendParam() {
    return m_data->extendParam;
}

// HYPOTHESIS: int 0x10000040 is the value the transformation partner hands over (see changeSucceedCore).
void ftZelda::onStart(int startKind) {
    Fighter::onStart(startKind);
    m_moduleAccesser->getWorkManageModule().setInt(0, 0x10000040);
}

void ftZelda::processUpdate() {
    Fighter::processUpdate();
    unk18675 = 0;
    unk18674 = 0;
}

bool ftZelda::notifyEventAnimCmd(acAnimCmd* acmd, soModuleAccesser* moduleAccesser, s32 unk3) {
    s8 group = acmd->getGroup();
    if (!isObserv(group)) {
        return false;
    }
    switch (acmd->getType()) {
    case 5:
        // HYPOTHESIS: command 5 switches to the other fighter of the pair (the transformation).
        if (static_cast<u8>(g_ftManager->getFighterCount(m_entryId)) > 1) {
            int fighterNo = g_ftManager->getFighterNo(m_entryId, m_taskId);
            u8 other = (u8)fighterNo == 0 ? 1 : 0;
            g_ftManager->toChange(m_entryId, other, 1, 0);
        }
        return true;
    }
    return Fighter::notifyEventAnimCmd(acmd, moduleAccesser, unk3);
}

void ftZelda::notifyEventCollisionSearch(soCollisionLog* collisionLog, soModuleAccesser* moduleAccesser) {
    Fighter::notifyEventCollisionSearch(collisionLog, moduleAccesser);
    soWorkManageModule& work = m_moduleAccesser->getWorkManageModule();
    int count = work.getInt(0x20000000);
    if (count < 8) {
        work.setInt(collisionLog->m_taskId, 0x20000001 + count);
        work.setInt(collisionLog->_35, 0x20000009 + count);
        work.setInt(collisionLog->m_collsionIndex, 0x20000011 + count);
        ++count;
    }
    work.setInt(count, 0x20000000);
}

bool ftZelda::notifyEventCollisionSearchCheck() {
    return Fighter::notifyEventCollisionSearchCheck();
}

void ftZelda::notifyEventCollisionReflector(soCollisionAttackModule* attackModule, float power, soCollisionLog* collisionLog, int groupIndex, float posX, float posY, soModuleAccesser* moduleAccesser) {
    if (groupIndex == 2) {
        if (power >= m_moduleAccesser->getCollisionReflectorModule().getAttackLimit(groupIndex)) {
            unk18675 = 1;
            return;
        }
        unk18674 = 1;
    }
    Fighter::notifyEventCollisionReflector(attackModule, power, collisionLog, groupIndex, posX, posY, moduleAccesser);
}

bool ftZelda::notifyEventCollisionReflectorCheck() {
    if (unk18674 == 1) {
        return true;
    }
    if (unk18675 == 1) {
        m_moduleAccesser->getCollisionReflectorModule().setStatus(0, 0, 2);
    }
    return Fighter::notifyEventCollisionReflectorCheck();
}

void ftZelda::change(void* work, int startKind) {
    onStart(startKind);
    changeSucceedCore(work, 0x11B);
}

void ftZelda::changeSucceedCore(void* work, int status) {
    Fighter::changeSucceedCore(work, status);
    m_moduleAccesser->getWorkManageModule().setInt(static_cast<ftChangeSucceedWork*>(work)->unk100[0], 0x10000040);
}

// The dummy fighter that stands in during the transformation falls with the parameters of the down special.
void ftZelda::setupChangeSucceedWork(void* work) {
    soPostureModule* posture;
    Fighter::setupChangeSucceedWork(work);
    soModuleAccesser* acc = m_moduleAccesser;
    float* param = static_cast<float*>(m_data->extendParam[3]);
    wnDummyFighterKineticSettingData hurt;
    hurt.point[0][0] = 0.0f;
    hurt.point[1][0] = soValueAccesser::getConstantFloat(acc, 0xbd6, 0);
    hurt.point[2][0] = 0.0f;
    hurt.point[3][0] = soValueAccesser::getConstantFloat(acc, 0xbd8, 0);
    hurt.point[0][1] = -param[2];
    hurt.point[1][1] = soValueAccesser::getConstantFloat(acc, 0xbd1, 0);
    hurt.point[2][1] = param[3];
    hurt.point[3][1] = param[3];
    wnDummyFighterKineticSettingData hit;
    hit.point[0][0] = 0.0f;
    hit.point[1][0] = soValueAccesser::getConstantFloat(acc, 0xbbc, 0);
    hit.point[2][0] = 0.0f;
    hit.point[3][0] = -1.0f;
    hit.point[0][1] = 0.0f;
    hit.point[1][1] = 0.0f;
    hit.point[2][1] = 0.0f;
    hit.point[3][1] = 0.0f;
    Vec2f* speed = &acc->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(0xFFFF));
    posture = &acc->getPostureModule();
    static_cast<ftChangeSucceedWork*>(work)->activateDummyFighter(&posture->getPos(), posture->getScale(), posture->getLr(), speed, &hit.point[0][0], &hurt.point[0][0], 0xe0013);
    static_cast<ftChangeSucceedWork*>(work)->unk100[0] = acc->getWorkManageModule().getInt(0x10000040);
}

// BYTES: defined after its first user (see ft/ft_change_succeed_work.h).
inline wnDummyFighterKineticSettingData::wnDummyFighterKineticSettingData() { }

// HYPOTHESIS: the record at +0x80 of the common data holds the offsets (in the facing direction and up) of the fireball from
// the node of the head.
struct ftZeldaDeinOffset {
    u8 unk0[0xC];
    float m_x;
    float m_y;
};

// Din's Fire starts at the head node of the fighter, moved by the offset of the data record.
bool ftZelda::activeArticle(wnZeldaDein* weapon, soModuleAccesser* acc) {
    Fighter& fighter = dynamic_cast<Fighter&>(acc->getStageObject());
    const char* name = "HeadN";
    soModelModule& model = acc->getModelModule();
    Vec3f pos = model.getNodeGlobalPosition(model.getNodeId(name), false);
    const ftZeldaDeinOffset* offset = *reinterpret_cast<const ftZeldaDeinOffset* const*>(reinterpret_cast<const u8*>(g_ftCommonDataAccesser.getData(Fighter_Zelda)) + 0x80);
    pos.m_x += offset->m_x * acc->getPostureModule().getLr();
    pos.m_y += offset->m_y;
    pos.m_z = 0.0f;
    int founderTaskId = acc->getStageObject().m_taskId;
    weapon->activate(founderTaskId, fighter.getOwner()->getTeam(), acc->getPostureModule().getLr(), &pos);
    return true;
}

// The light bow of the Final Smash starts at the stage object of the fighter with its team.
bool ftZelda::activeArticle(wnZeldaLightingBow* weapon, soModuleAccesser* acc) {
    soResourceModule& resources = acc->getResourceModule();
    int founderTaskId = acc->getStageObject().m_taskId;
    weapon->activate(founderTaskId, dynamic_cast<ftResourceIdAccesserImpl&>(*resources.getResourceIdAccesser()).getFinalResId(), acc->getTeamModule().getTeam()->getNo(), 0x45);
    return true;
}

// The light arrow of the Final Smash starts the same way.
bool ftZelda::activeArticle(wnZeldaLightingBowArrow* weapon, soModuleAccesser* acc) {
    soResourceModule& resources = acc->getResourceModule();
    int founderTaskId = acc->getStageObject().m_taskId;
    weapon->activate(founderTaskId, dynamic_cast<ftResourceIdAccesserImpl&>(*resources.getResourceIdAccesser()).getFinalResId(), acc->getTeamModule().getTeam()->getNo(), 0x63);
    return true;
}

// ---- the article mediator -------------------------------------------------------------------------------------------
// Slots: 0 Din's Fire, 1 the small Din's Fire, 2 the light bow, 3 the light arrow (the rest are unused).
#define FT_ZELDA_UNUSED_SLOTS(value) \
    WN_ARTICLE_UNUSED_SLOT(4, value) WN_ARTICLE_UNUSED_SLOT(5, value) WN_ARTICLE_UNUSED_SLOT(6, value) \
    WN_ARTICLE_UNUSED_SLOT(7, value) WN_ARTICLE_UNUSED_SLOT(8, value) WN_ARTICLE_UNUSED_SLOT(9, value) \
    WN_ARTICLE_UNUSED_SLOT(10, value) WN_ARTICLE_UNUSED_SLOT(11, value) WN_ARTICLE_UNUSED_SLOT(12, value) \
    WN_ARTICLE_UNUSED_SLOT(13, value) WN_ARTICLE_UNUSED_SLOT(14, value) WN_ARTICLE_UNUSED_SLOT(15, value) \
    WN_ARTICLE_UNUSED_SLOT(16, value)

template <class W> struct ftZeldaArticleActivator;
template <> struct ftZeldaArticleActivator<wnZeldaDein> {
    static bool activate(wnZeldaDein* weapon, soModuleAccesser* acc) { return ftZelda::activeArticle(weapon, acc); }
};
template <> struct ftZeldaArticleActivator<wnZeldaDeinS> {
    static bool activate(wnZeldaDeinS* weapon, soModuleAccesser* acc) { return weapon->activeArticle(acc); }
};
template <> struct ftZeldaArticleActivator<wnZeldaLightingBow> {
    static bool activate(wnZeldaLightingBow* weapon, soModuleAccesser* acc) { return ftZelda::activeArticle(weapon, acc); }
};
template <> struct ftZeldaArticleActivator<wnZeldaLightingBowArrow> {
    static bool activate(wnZeldaLightingBowArrow* weapon, soModuleAccesser* acc) { return ftZelda::activeArticle(weapon, acc); }
};

// Defined in the order of the original code.
template <class AssignmentList, class KindInfo, class Extra>
soArticle* soArticleMediatorImpl<ftZeldaArticleList, AssignmentList, KindInfo, Extra>::generate(s32 articleId, soModuleAccesser* acc) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerate<ftZeldaArticleActivator<wnZeldaDein> >(static_cast<ftZeldaDeinLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerate<ftZeldaArticleActivator<wnZeldaDeinS> >(static_cast<ftZeldaDeinSLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotGenerate<ftZeldaArticleActivator<wnZeldaLightingBow> >(static_cast<ftZeldaLightingBowLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 3: return wnArticleSlotGenerate<ftZeldaArticleActivator<wnZeldaLightingBowArrow> >(static_cast<ftZeldaLightingBowArrowLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    FT_ZELDA_UNUSED_SLOTS(wnGetNullArticle())
    default: return wnGetNullArticle();
    }
}

template <class AssignmentList, class KindInfo, class Extra>
bool soArticleMediatorImpl<ftZeldaArticleList, AssignmentList, KindInfo, Extra>::isGeneratable(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return isGeneratableSlot<ftZeldaDeinLevel>(WN_ARTICLE_SLOT_TAGS);
    case 1: return isGeneratableSlot<ftZeldaDeinSLevel>(WN_ARTICLE_SLOT_TAGS);
    case 2: return isGeneratableSlot<ftZeldaLightingBowLevel>(WN_ARTICLE_SLOT_TAGS);
    case 3: return isGeneratableSlot<ftZeldaLightingBowArrowLevel>(WN_ARTICLE_SLOT_TAGS);
    FT_ZELDA_UNUSED_SLOTS(false)
    default: return false;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftZeldaArticleList, AssignmentList, KindInfo, Extra>::getActiveNum(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return getActiveNumSlot<ftZeldaDeinLevel>(WN_ARTICLE_SLOT_TAGS);
    case 1: return getActiveNumSlot<ftZeldaDeinSLevel>(WN_ARTICLE_SLOT_TAGS);
    case 2: return getActiveNumSlot<ftZeldaLightingBowLevel>(WN_ARTICLE_SLOT_TAGS);
    case 3: return getActiveNumSlot<ftZeldaLightingBowArrowLevel>(WN_ARTICLE_SLOT_TAGS);
    FT_ZELDA_UNUSED_SLOTS(0)
    default: return 0;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftZeldaArticleList, AssignmentList, KindInfo, Extra>::getGenerateMaxNum(s32 articleId) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerateMaxNum(3, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerateMaxNum(3, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    case 3: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    FT_ZELDA_UNUSED_SLOTS(0)
    default: return 0;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
bool soArticleMediatorImpl<ftZeldaArticleList, AssignmentList, KindInfo, Extra>::shoot(soModuleAccesser* acc, soArticle* article) {
    switch (article->getArticleId()) {
    case 0: return shootSlot<wnZeldaDein>(article, WN_ARTICLE_SLOT_TAGS);
    case 1: return shootSlot<wnZeldaDeinS>(article, WN_ARTICLE_SLOT_TAGS);
    case 2: return shootSlot<wnZeldaLightingBow>(article, WN_ARTICLE_SLOT_TAGS);
    case 3: return shootSlot<wnZeldaLightingBowArrow>(article, WN_ARTICLE_SLOT_TAGS);
    FT_ZELDA_UNUSED_SLOTS(true)
    default: return false;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
void soArticleMediatorImpl<ftZeldaArticleList, AssignmentList, KindInfo, Extra>::deactivate() {
    m_pools.deactivate();
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftZeldaArticleList, AssignmentList, KindInfo, Extra>::getMediateNum() { return 4; }

template <class AssignmentList, class KindInfo, class Extra>
void soArticleMediatorImpl<ftZeldaArticleList, AssignmentList, KindInfo, Extra>::setAutoRecycle(bool enabled) { m_autoRecycle = enabled; }
