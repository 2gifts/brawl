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
#define FT_SHEIK_ARTICLE_POOLS
#define FT_SHEIK_FULL_ARTICLES
#define FT_SHEIK_LINK_FORM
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
#define FT_ARTICLE_KIND_INFO ftSheikArticleKindInfo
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
#include <ft/zelda/ft_sheik_builder.h>
// BYTES: the original REL keeps the parameter accesser's weak copies (Ex setup and destructor) that nothing references.
#pragma force_active on
#include <ft/zelda/ft_sheik_extend_param_accesser.h>
#pragma force_active reset
#include <ft/ft_class_info_impl.h>
#include <ft/zelda/ft_sheik_transactor.h>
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
#define FT_BC ftSheikBuildConfig
#include <ft/builder/ft_builder_noinline.h>

// The articles' sound builder teardown inlines this empty destructor (same form as ft_pit.cpp and ft_snake.cpp).
inline soSound3dGeneratorAccesserImpl::~soSound3dGeneratorAccesserImpl() { }

inline soStatusModuleImpl::~soStatusModuleImpl() { }

// ftManager::setParamPattern selects the shared parameter-table variation.
extern int g_soValueVariation;
inline int soValueAccesser::getValueVariation() { return g_soValueVariation; }

// MATCH-ONLY: never emitted. The original writes ftClassInfo's type information with the class vtables, ahead of everything
// else; some inline function of the original header uses it (a cast is the only use found that has this effect).
static inline ftClassInfo* ftSheikNameClassInfo(soNullable* info) { return dynamic_cast<ftClassInfo*>(info); }

// MATCH-ONLY: an inline function in a header of the original casts a stage object to the article class; the cast puts the type
// names of the article among the first data of the unit (link order).
static inline Weapon& ftSheikArticleOwner(StageObject& object) { return dynamic_cast<Weapon&>(object); }

ftSheikExtendParamAccesser g_ftSheikExtendParamAccesser;

ftClassInfoImpl<Fighter_Sheik, ftSheik> g_ftClassInfoSheik;

extern soStatusUniqProcess g_ftSheikStatusUniqProcessSpecialN;
extern soStatusUniqProcess g_ftSheikStatusUniqProcessSpecialNShoot;
extern soStatusUniqProcess g_ftSheikStatusUniqProcessSpecialSStart;
extern soStatusUniqProcess g_ftSheikStatusUniqProcessSpecialSLoop;
extern soStatusUniqProcess g_ftSheikStatusUniqProcessSpecialHiStart;
extern soStatusUniqProcess g_ftSheikStatusUniqProcessSpecialHiMove;
extern soStatusUniqProcess g_ftSheikStatusUniqProcessSpecialHiEnd;
extern soStatusUniqProcess g_ftSheikStatusUniqProcessSpecialLw;
extern soStatusUniqProcess g_ftZeldaStatusUniqProcessFinal;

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
struct ftSheikArticleKind : wnArticleKindInfo {
    ftKind getSubKind() const { return static_cast<ftKind>(subKind); }
    ftSheikArticleKind() {
        kind = 0;
        subKind = Fighter_Sheik;
    }
};

// The data blocks of the held needle, the chain and the vanish come from the common data accessor of sora_melee (only
// declared here).

FT_DEFINE_ARTICLE_HOLDER_MEMBER(inline, wnSheikNeedle, const wnSheikNeedleData, 0, ftSheikArticleKind, getWeaponData<wnSheikNeedleData>)
FT_DEFINE_ARTICLE_HOLDER(inline, wnSheikNeedleHave, wnSheikNeedleHaveData, 1, ftSheikArticleKind, getWeaponData86)
FT_DEFINE_ARTICLE_HOLDER(inline, wnSheikIronWire, wnSheikIronWireData, 2, ftSheikArticleKind, getWeaponData87)
FT_DEFINE_ARTICLE_HOLDER(inline, wnSheikFusin, wnSheikFusinData, 3, ftSheikArticleKind, getWeaponData88)
FT_DEFINE_ARTICLE_HOLDER_MEMBER(inline, wnZeldaLightingBow, const wnZeldaLightingBowData, 4, ftSheikArticleKind, getWeaponData<wnZeldaLightingBowData>)
FT_DEFINE_ARTICLE_HOLDER_MEMBER(inline, wnZeldaLightingBowArrow, const wnZeldaLightingBowArrowData, 5, ftSheikArticleKind, getWeaponData<wnZeldaLightingBowArrowData>)

ftSheik::ftSheik(s32 entryId,
                 Heaps::HeapType instHeap,
                 Heaps::HeapType nwModelInstHeap,
                 Heaps::HeapType nwMotionInstHeap) :
    ftFighterBuilder<ftSheikBuildConfig>(entryId,
                                         Fighter_Sheik,
                                         instHeap,
                                         nwModelInstHeap,
                                         nwMotionInstHeap),
    m_data(g_ftCommonDataAccesser.getData(Fighter_Sheik)) {
    // Register the status processes in action order; entries without a process stay empty.
    soStatusUniqProcess* processes[13] = {0};
    processes[0] = &g_ftSheikStatusUniqProcessSpecialN;
    processes[1] = &g_ftSheikStatusUniqProcessSpecialSStart;
    processes[2] = &g_ftSheikStatusUniqProcessSpecialHiStart;
    processes[3] = &g_ftSheikStatusUniqProcessSpecialLw;
    processes[4] = &g_ftZeldaStatusUniqProcessFinal;
    processes[5] = &g_ftSheikStatusUniqProcessSpecialN;
    processes[6] = &g_ftSheikStatusUniqProcessSpecialNShoot;
    processes[7] = &g_ftSheikStatusUniqProcessSpecialN;
    processes[8] = &g_ftSheikStatusUniqProcessSpecialSLoop;
    processes[10] = &g_ftSheikStatusUniqProcessSpecialHiMove;
    processes[11] = &g_ftSheikStatusUniqProcessSpecialHiEnd;
    processes[12] = &g_ftSheikStatusUniqProcessSpecialLw;
    m_moduleAccesser->getStatusModule().addRangeUniqProc(processes, 13);
}

// ---- the fighter -----------------------------------------------------------------------------------------------------
void** ftSheik::getExtendParam() {
    return m_data->extendParam;
}

// HYPOTHESIS: the work 0x10000040 counts the frames since the transformation (carried over by changeSucceedCore) and the
// effect 0x1a is the glow of the change.
void ftSheik::onStart(int startKind) {
    Fighter::onStart(startKind);
    m_moduleAccesser->getWorkManageModule().setInt(0, 0x10000040);
    m_moduleAccesser->getWorkManageModule().offFlag(0x1200003d);
    m_moduleAccesser->getEffectModule().removeCommon(0x1a);
}

// The chain (subkind 0x46) tells the fighter when it caught a ledge (0x83b), when it is pulled back (0x83c) and when
// it ends (0x83e), as Link's hookshot does.
struct ftSheikLinkEventView {
    int kind;
    bool done;
    int value;
};

void ftSheik::notifyEventLink(soLinkEventArgs* eventInfo, soModuleAccesser* moduleAccesser, StageObject* stageObj, int unk4) {
    ftSheikLinkEventView* event = reinterpret_cast<ftSheikLinkEventView*>(eventInfo);
    switch (stageObj->soGetSubKind()) {
    case 0x46:
        switch (event->kind) {
        case 0x83b: {
            int* constant = static_cast<int*>(soValueAccesser::getConstantIndefinite(moduleAccesser, 0xA80E, 0));
            moduleAccesser->getWorkManageModule().setInt(*constant, 0x20000001);
            moduleAccesser->getWorkManageModule().setInt(2, 0x20000000);
            moduleAccesser->getStatusModule().changeStatusRequest(0x81, moduleAccesser);
            if (moduleAccesser->getGenerateArticleManageModule().isExist(2) == true) {
                soLinkModule& link = moduleAccesser->getLinkModule();
                if (link.link(3, moduleAccesser->getGenerateArticleManageModule().getArticle(2)->getTaskId()) == true) {
                    soLinkModule& linkAgain = moduleAccesser->getLinkModule();
                    linkAgain.setModelConstraintPosOrt(3, moduleAccesser->getModelModule().getCorrectNodeId(0x12e), event->value, 5, false);
                }
            }
            break;
        }
        case 0x83c:
            if (moduleAccesser->getGroundModule().isStCliff(0)) {
                moduleAccesser->getStatusModule().changeStatusRequest(0x75, moduleAccesser);
            } else {
                moduleAccesser->getStatusModule().changeStatusRequest(0x7b, moduleAccesser);
            }
            break;
        case 0x83e:
            moduleAccesser->getStatusModule().changeStatusRequest(0x83, moduleAccesser);
            break;
        }
        break;
    }
    Fighter::notifyEventLink(eventInfo, moduleAccesser, stageObj, unk4);
}

bool ftSheik::notifyEventAnimCmd(acAnimCmd* acmd, soModuleAccesser* moduleAccesser, s32 unk3) {
    s8 group = acmd->getGroup();
    if (!isObserv(group)) {
        return false;
    }
    switch (acmd->getType()) {
    case 5:
        // HYPOTHESIS: command 5 switches to Zelda (the transformation).
        if (static_cast<u8>(g_ftManager->getFighterCount(m_entryId)) > 1) {
            int fighterNo = g_ftManager->getFighterNo(m_entryId, m_taskId);
            u8 other = (u8)fighterNo == 0 ? 1 : 0;
            g_ftManager->toChange(m_entryId, other, 1, 0);
        }
        return true;
    }
    return Fighter::notifyEventAnimCmd(acmd, moduleAccesser, unk3);
}

// The needles remember up to eight hit targets (task, collision group and index), as Zelda's search does.
void ftSheik::notifyEventCollisionSearch(soCollisionLog* collisionLog, soModuleAccesser* moduleAccesser) {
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

bool ftSheik::notifyEventCollisionSearchCheck() {
    return Fighter::notifyEventCollisionSearchCheck();
}

void ftSheik::change(void* work, int startKind) {
    onStart(startKind);
    changeSucceedCore(work, 0x11e);
}

// The frame count is carried over from Zelda; from the sixth frame on the transformation glow is requested again.
void ftSheik::changeSucceedCore(void* work, int status) {
    Fighter::changeSucceedCore(work, status);
    soModuleAccesser* acc = m_moduleAccesser;
    soWorkManageModule* workModule = acc->m_enumerationStart->m_workManageModule;
    workModule->setInt(static_cast<ftChangeSucceedWork*>(work)->unk100[0], 0x10000040);
    if (workModule->getInt(0x10000040) >= 6) {
        workModule->onFlag(0x1200003d);
        acc->getEffectModule().reqCommon(0x1a, 0.0f);
    }
}

// The dummy fighter that stands in during the transformation falls with the parameters of the down special.
void ftSheik::setupChangeSucceedWork(void* work) {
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
    soPostureModule& posture = acc->getPostureModule();
    static_cast<ftChangeSucceedWork*>(work)->activateDummyFighter(&posture.getPos(), posture.getScale(), posture.getLr(), speed, &hit.point[0][0], &hurt.point[0][0], 0xe0013);
    static_cast<ftChangeSucceedWork*>(work)->unk100[0] = acc->getWorkManageModule().getInt(0x10000040);
}

// BYTES: defined after its first user (see ft/ft_change_succeed_work.h).
inline wnDummyFighterKineticSettingData::wnDummyFighterKineticSettingData() { }

// The needles start through the transactor with the effect resource of the fighter.
// BYTES: plain static functions around the transactor's accessor: they are inlined into the article mediator and dropped
// by the linker, and the accessor's weak copy comes out after its first user.
bool ftSheik::activeArticle(wnSheikNeedle* weapon, soModuleAccesser* acc) {
    u32 etcResId = acc->getResourceModule().getResourceIdAccesser()->getEtcResId();
    return soSingletonHolder<ftSheikTransactor>::getInstance()->activeArticle1(weapon, acc, etcResId);
}

bool ftSheik::activeArticle(wnSheikNeedleHave* weapon, soModuleAccesser* acc) {
    u32 etcResId = acc->getResourceModule().getResourceIdAccesser()->getEtcResId();
    return soSingletonHolder<ftSheikTransactor>::getInstance()->activeArticle2(weapon, acc, etcResId);
}

// The chain starts from the fighter with its resource, team and facing, and is linked to the fighter (link 6).
// HYPOTHESIS: the last argument tells the chain it was thrown from the air status 0x10c.
bool ftSheik::activeArticle(wnSheikIronWire* weapon, soModuleAccesser* acc) {
    int founderTaskId;
    bool fromAir = acc->getStatusModule().getStatusKind() == 0x10c;
    soTeamModule& teams = acc->getTeamModule();
    soResourceModule& resources = acc->getResourceModule();
    founderTaskId = acc->getStageObject().m_taskId;
    float lr = acc->getPostureModule().getLr();
    int team = teams.getTeam()->getNo();
    weapon->activate(founderTaskId, resources.getResourceIdAccesser()->getEtcResId(), team, lr, fromAir);
    acc->getLinkModule().link(6, weapon->m_taskId);
    return true;
}

// The vanish (Fusin) starts at the fighter, moved by the offset of the third extend parameter group.
bool ftSheik::activeArticle(wnSheikFusin* weapon, soModuleAccesser* acc) {
    ftSheik& sheik = dynamic_cast<ftSheik&>(acc->getStageObject());
    Vec3f pos = acc->getPostureModule().getPos();
    pos.m_x += static_cast<float*>(sheik.m_data->extendParam[2])[0x34 / 4];
    pos.m_y += static_cast<float*>(sheik.m_data->extendParam[2])[0x38 / 4];
    soTeamModule& teams = acc->getTeamModule();
    int founderTaskId = acc->getStageObject().m_taskId;
    float lr = acc->getPostureModule().getLr();
    weapon->activate(founderTaskId, teams.getTeam()->getNo(), &pos, lr);
    return false;
}

// The light bow of the Final Smash starts at the stage object of the fighter with its team.
bool ftSheik::activeArticle(wnZeldaLightingBow* weapon, soModuleAccesser* acc) {
    soResourceModule& resources = acc->getResourceModule();
    int founderTaskId = acc->getStageObject().m_taskId;
    weapon->activate(founderTaskId, dynamic_cast<ftResourceIdAccesserImpl&>(*resources.getResourceIdAccesser()).getFinalResId(), acc->getTeamModule().getTeam()->getNo(), 0x1e);
    return true;
}

// The light arrow of the Final Smash starts the same way.
bool ftSheik::activeArticle(wnZeldaLightingBowArrow* weapon, soModuleAccesser* acc) {
    // HYPOTHESIS: the unused cast is in the native code.
    dynamic_cast<Fighter&>(acc->getStageObject());
    soResourceModule& resources = acc->getResourceModule();
    int founderTaskId = acc->getStageObject().m_taskId;
    weapon->activate(founderTaskId, dynamic_cast<ftResourceIdAccesserImpl&>(*resources.getResourceIdAccesser()).getFinalResId(), acc->getTeamModule().getTeam()->getNo(), 0x39);
    return true;
}

// ---- the article mediator -------------------------------------------------------------------------------------------
// Slots: 0 Needle, 1 NeedleHave, 2 IronWire, 3 Fusin, 4 LightingBow, 5 LightingBowArrow (the rest are unused).
#define FT_SHEIK_UNUSED_SLOTS(value) \
    WN_ARTICLE_UNUSED_SLOT(6, value) \
    WN_ARTICLE_UNUSED_SLOT(7, value) WN_ARTICLE_UNUSED_SLOT(8, value) WN_ARTICLE_UNUSED_SLOT(9, value) \
    WN_ARTICLE_UNUSED_SLOT(10, value) WN_ARTICLE_UNUSED_SLOT(11, value) WN_ARTICLE_UNUSED_SLOT(12, value) \
    WN_ARTICLE_UNUSED_SLOT(13, value) WN_ARTICLE_UNUSED_SLOT(14, value) WN_ARTICLE_UNUSED_SLOT(15, value) \
    WN_ARTICLE_UNUSED_SLOT(16, value)

template <class W> struct ftSheikArticleActivator {
    static bool activate(W* weapon, soModuleAccesser* acc) { return ftSheik::activeArticle(weapon, acc); }
};

// Defined in the order of the original code.
template <class AssignmentList, class KindInfo, class Extra>
soArticle* soArticleMediatorImpl<ftSheikArticleList, AssignmentList, KindInfo, Extra>::generate(s32 articleId, soModuleAccesser* acc) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerate<ftSheikArticleActivator<wnSheikNeedle> >(static_cast<ftSheikNeedleLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerate<ftSheikArticleActivator<wnSheikNeedleHave> >(static_cast<ftSheikNeedleHaveLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotGenerate<ftSheikArticleActivator<wnSheikIronWire> >(static_cast<ftSheikIronWireLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 3: return wnArticleSlotGenerate<ftSheikArticleActivator<wnSheikFusin> >(static_cast<ftSheikFusinLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 4: return wnArticleSlotGenerate<ftSheikArticleActivator<wnZeldaLightingBow> >(static_cast<ftSheikLightingBowLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 5: return wnArticleSlotGenerate<ftSheikArticleActivator<wnZeldaLightingBowArrow> >(static_cast<ftSheikLightingBowArrowLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    FT_SHEIK_UNUSED_SLOTS(wnGetNullArticle())
    default: return wnGetNullArticle();
    }
}

template <class AssignmentList, class KindInfo, class Extra>
bool soArticleMediatorImpl<ftSheikArticleList, AssignmentList, KindInfo, Extra>::isGeneratable(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return isGeneratableSlot<ftSheikNeedleLevel>(WN_ARTICLE_SLOT_TAGS);
    case 1: return isGeneratableSlot<ftSheikNeedleHaveLevel>(WN_ARTICLE_SLOT_TAGS);
    case 2: return isGeneratableSlot<ftSheikIronWireLevel>(WN_ARTICLE_SLOT_TAGS);
    case 3: return isGeneratableSlot<ftSheikFusinLevel>(WN_ARTICLE_SLOT_TAGS);
    case 4: return isGeneratableSlot<ftSheikLightingBowLevel>(WN_ARTICLE_SLOT_TAGS);
    case 5: return isGeneratableSlot<ftSheikLightingBowArrowLevel>(WN_ARTICLE_SLOT_TAGS);
    FT_SHEIK_UNUSED_SLOTS(false)
    default: return false;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftSheikArticleList, AssignmentList, KindInfo, Extra>::getActiveNum(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return getActiveNumSlot<ftSheikNeedleLevel>(WN_ARTICLE_SLOT_TAGS);
    case 1: return getActiveNumSlot<ftSheikNeedleHaveLevel>(WN_ARTICLE_SLOT_TAGS);
    case 2: return getActiveNumSlot<ftSheikIronWireLevel>(WN_ARTICLE_SLOT_TAGS);
    case 3: return getActiveNumSlot<ftSheikFusinLevel>(WN_ARTICLE_SLOT_TAGS);
    case 4: return getActiveNumSlot<ftSheikLightingBowLevel>(WN_ARTICLE_SLOT_TAGS);
    case 5: return getActiveNumSlot<ftSheikLightingBowArrowLevel>(WN_ARTICLE_SLOT_TAGS);
    FT_SHEIK_UNUSED_SLOTS(0)
    default: return 0;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftSheikArticleList, AssignmentList, KindInfo, Extra>::getGenerateMaxNum(s32 articleId) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerateMaxNum(8, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    case 3: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    case 4: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    case 5: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    FT_SHEIK_UNUSED_SLOTS(0)
    default: return 0;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
bool soArticleMediatorImpl<ftSheikArticleList, AssignmentList, KindInfo, Extra>::shoot(soModuleAccesser* acc, soArticle* article) {
    switch (article->getArticleId()) {
    case 0: return shootSlot<wnSheikNeedle>(article, WN_ARTICLE_SLOT_TAGS);
    case 1: return shootSlot<wnSheikNeedleHave>(article, WN_ARTICLE_SLOT_TAGS);
    case 2: return shootSlot<wnSheikIronWire>(article, WN_ARTICLE_SLOT_TAGS);
    case 3: return shootSlot<wnSheikFusin>(article, WN_ARTICLE_SLOT_TAGS);
    case 4: return shootSlot<wnZeldaLightingBow>(article, WN_ARTICLE_SLOT_TAGS);
    case 5: return shootSlot<wnZeldaLightingBowArrow>(article, WN_ARTICLE_SLOT_TAGS);
    FT_SHEIK_UNUSED_SLOTS(true)
    default: return false;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
void soArticleMediatorImpl<ftSheikArticleList, AssignmentList, KindInfo, Extra>::deactivate() {
    m_pools.deactivate();
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftSheikArticleList, AssignmentList, KindInfo, Extra>::getMediateNum() { return 6; }

template <class AssignmentList, class KindInfo, class Extra>
void soArticleMediatorImpl<ftSheikArticleList, AssignmentList, KindInfo, Extra>::setAutoRecycle(bool enabled) { m_autoRecycle = enabled; }
