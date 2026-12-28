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
#define FT_SONIC_ARTICLE_POOLS
#define FT_SONIC_FULL_ARTICLES
#define FT_SONIC_LINK_FORM
#define WN_KINETIC_GENERIC_IN_FIGHTER_TU
#define WN_KINETIC_GENERIC_BUILDER
#define MT_VEC2F_FROM_VEC3_CTOR_NOINLINE
#define MT_VEC2F_ASSIGN_NOINLINE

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
#define FT_ARTICLE_KIND_INFO ftSonicArticleKindInfo
#define WN_ARTICLE_BUILDER_USER_DTORS
#define WN_KINETIC_MEDIATOR_INLINE_DTOR
#define FT_WEAK_KINETIC_ENERGY_DTOR
#define FT_FIGHTER_ANIMCMD_LONG
#define WN_WEAPON_ANIMCMD_LONG
#define SO_KINETIC_ENERGY_INLINE_CTOR
#define SO_KINETIC_ENERGY_ABSTRACT
#define FT_TEAM_TYPED_INTERFACE
#define SO_KINETIC_ROTATION_FIELDWISE_ZERO
// BYTES, link order: the gimmick observer with its two inline virtual functions (the form of the spring unit), so its type
// information is written at the place of its definition; the normal energy is defined ahead of the article class.
#define SO_GIMMICK_EVENT_OBSERVER_INLINE
#define FT_CLASS_ORDER_KINETIC_NORMAL
#define FT_LINK_ORDER // BYTES: the shared headers in the form that gives the order of the original (ft/builder/ft_class_order.h)
#include <ft/builder/ft_class_order.h>
#include <ft/builder/ft_dol_array_list.h>
#include <ft/sonic/ft_sonic.h>
// BYTES: the original REL keeps the parameter accesser's weak copies (Ex setup and destructor) that nothing references.
#pragma force_active on
#include <ft/sonic/ft_sonic_extend_param_accesser.h>
#pragma force_active reset
#include <ft/ft_class_info_impl.h>
#include <wn/wn_extend_param_accesser.h>
#include <ft/sonic/ft_sonic_transactor.h>
#include <ft/sonic/ft_sonic_status_uniq_process_final_end.h>
#include <ft/sonic/ft_sonic_status_uniq_process_special_lw_hold.h>
#include <ft/sonic/ft_sonic_status_uniq_process_special_s_dash.h>
#include <ft/sonic/ft_sonic_status_uniq_process_special_s_wall_end.h>
#include <so/article/so_article.h>
#include <so/article/so_generate_article_manage_module.h>
#include <so/link/so_link_module_impl.h>
#include <so/work/so_work_manage_module_impl.h>
#include <wn/sonic/wn_sonic_gimmick_jump.h>
#include <wn/sonic/wn_sonic_super_sonic.h>
#include <gf/gf_task_scheduler.h>
#include <math.h>
#include <so/so_kinetic_energy_normal.h>
#include <ft/ft_common_data_accesser.h>
#include <ft/ft_resource_id_accesser_impl.h>
#include <so/article/so_article_mediator.h>
#include <so/so_value_accesser.h>
#include <so/catch/so_catch_module.h>
#include <ft/ft_owner.h>
#include <so/so_module_hyp.h>
#include <so/so_slow.h>
#include <so/team/so_team.h>
#include <so/param/so_param_customize_module_impl.h>

// BYTES: the teardown of the articles expands these empty destructors down to the base call.
inline soControllerModuleLinkRef::~soControllerModuleLinkRef() { }
inline wnKineticEnergyGravity::~wnKineticEnergyGravity() { }
// The fighter owns the shared out-of-line kinetic teardown.
#undef WN_ARTICLE_NATIVE_BUILDERS
#define FT_BC ftSonicBuildConfig
#include <ft/builder/ft_builder_noinline.h>
// The articles' sound builder inlines this empty destructor (same form as ft_fox.cpp).
inline soSound3dGeneratorAccesserImpl::~soSound3dGeneratorAccesserImpl() { }

inline soStatusModuleImpl::~soStatusModuleImpl() { }

// ftManager::setParamPattern selects the shared parameter-table variation.
extern int g_soValueVariation;
inline int soValueAccesser::getValueVariation() { return g_soValueVariation; }

// MATCH-ONLY: never emitted. The original writes ftClassInfo's type information with the class vtables, ahead of everything
// else; some inline function of the original header uses it (a cast is the only use found that has this effect).
static inline ftClassInfo* ftSonicNameClassInfo(soNullable* info) { return dynamic_cast<ftClassInfo*>(info); }

// MATCH-ONLY: an inline function in a header of the original casts a stage object to the article class; the cast puts the type
// names of the article among the first data of the unit (link order).
static inline Weapon& ftSonicArticleOwner(StageObject& object) { return dynamic_cast<Weapon&>(object); }

ftSonicExtendParamAccesser g_ftSonicExtendParamAccesser;

ftClassInfoImpl<Fighter_Sonic, ftSonic> g_ftClassInfoSonic;

// ---- the article holders --------------------------------------------------------------------------------------------
// What the constructor of one of the articles is given: the kind record of the owner (kind 0, sub kind Sonic, copied into
// the descriptor), the heap module and the data block of the fighter kind.
struct ftSonicArticleKind : wnArticleKindInfo {
    ftSonicArticleKind() {
        kind = 0;
        subKind = Fighter_Sonic;
    }
    ftKind getSubKind() const { return static_cast<ftKind>(subKind); }
};

#include <ft/builder/ft_builder_article.h>
FT_DEFINE_ARTICLE_HOLDER_MEMBER(inline, wnSonicGimmickJump, const wnSonicGimmickJumpData, 0, ftSonicArticleKind, getWeaponData129)
FT_DEFINE_ARTICLE_HOLDER_MEMBER(inline, wnSonicSuperSonic, const wnSonicSuperSonicData, 1, ftSonicArticleKind, getWeaponData130)

ftSonic::ftSonic(s32 entryId,
                 Heaps::HeapType instHeap,
                 Heaps::HeapType nwModelInstHeap,
                 Heaps::HeapType nwMotionInstHeap) :
    ftFighterBuilder<ftSonicBuildConfig>(entryId,
                                         Fighter_Sonic,
                                         instHeap,
                                         nwModelInstHeap,
                                         nwMotionInstHeap),
    m_commonData(g_ftCommonDataAccesser.getData(Fighter_Sonic)) {
    // Sonic overrides four of the 21 consecutive character action slots.
    soStatusUniqProcess* processes[21] = {0};
    processes[12] = &g_ftSonicStatusUniqProcessSpecialSDash;
    processes[15] = &g_ftSonicStatusUniqProcessSpecialSWallEnd;
    processes[18] = &g_ftSonicStatusUniqProcessSpecialLwHold;
    processes[20] = &g_ftSonicStatusUniqProcessFinalEnd;
    m_moduleAccesser->getStatusModule().addRangeUniqProc(processes, 21);
    // HYPOTHESIS: selects the physics preset used by Sonic's movement.
    getPhysicsModule(m_moduleAccesser).unk6C(0x32);
}

// ---- fighter events ---------------------------------------------------------------------------------------------------
// HYPOTHESIS: work flag 0x1200003d/0x1200003e are the spin dash bookkeeping flags (one follows the Spycloak), 0x22000011 is
// raised by an attack in the spin dash status (0x11e) and consumed by the attack check.

// ---- the fighter overrides ------------------------------------------------------------------------------------------

void ftSonic::onStart(int param) {
    Fighter::onStart(param);
    m_moduleAccesser->getCollisionHitModule().setStatusNodeDefault(0x13, 3, 0);
    m_moduleAccesser->getCollisionHitModule().resetStatusAll(0);
    getPhysicsModule(m_moduleAccesser).unk94();
    if (getOwner()->getSpycloak()) {
        m_moduleAccesser->getWorkManageModule().onFlag(0x1200003e);
    } else {
        m_moduleAccesser->getWorkManageModule().offFlag(0x1200003e);
    }
}

void ftSonic::processCollision() {
    if (m_moduleAccesser->getStatusModule().getStatusKind() == 0x112) {
        soSingletonHolder<ftSonicTransactor>::getInstance()->processCollision(m_moduleAccesser);
    }
    StageObject::processCollision();
}

void ftSonic::processUpdate() {
    Fighter::processUpdate();
    if (m_moduleAccesser->getStatusModule().getStatusKind() == 0x116 && m_moduleAccesser->getLinkModule().isModelConstraint() == true) {
        soLinkModule& link = m_moduleAccesser->getLinkModule();
        soPostureModule& posture = m_moduleAccesser->getPostureModule();
        Vec3f pos = link.getModelConstraintTargetNodePosition();
        posture.setPos(&pos);
    }
}

// Status 0x114 (HYPOTHESIS: the loop de loop / spring exit) puts the fighter at the offset of the fighter data from the
// posture; status 0x116 spawns the article of slot 1 (the Sonic spring) and links it to the fighter.
void ftSonic::notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser) {
    Fighter::notifyEventChangeStatus(statusKind, prevStatusKind, statusData, moduleAccesser);
    if (statusKind == 0x114) {
        Vec2f pos(moduleAccesser->getPostureModule().getPos());
        float* params = *reinterpret_cast<float**>(*reinterpret_cast<u8**>(reinterpret_cast<u8*>(m_commonData) + 0x94) + 0x34);
        int side = moduleAccesser->getPostureModule().getLr() < 0.0f ? -1 : 1;
        pos.m_x += params[1] * (float)side;
        pos.m_y += params[2] * moduleAccesser->getPostureModule().getScale();
        moduleAccesser->getWorkManageModule().setFloat(pos.m_x, 0x21000004);
        moduleAccesser->getWorkManageModule().setFloat(pos.m_y, 0x21000005);
    } else if (statusKind == 0x116) {
        m_moduleAccesser->getGenerateArticleManageModule().removeExist(1, 0);
        soArticle* article = m_moduleAccesser->getGenerateArticleManageModule().generate(1, false, false);
        soLinkModule& link = m_moduleAccesser->getLinkModule();
        if (link.link(6, article->getTaskId())) {
            m_moduleAccesser->getGenerateArticleManageModule().entry(article);
        }
    }
}

void ftSonic::notifyEventCollisionAttackFighter(soCollisionLog* collisionLog, soModuleAccesser* moduleAccesser) {
    if (collisionLog != NULL) {
        StageObject* stageObj = dynamic_cast<StageObject*>(gfTaskScheduler::getInstance()->getTask(collisionLog->m_taskId));
        // Hits on stage gimmicks (yakumono) do not count.
        if (stageObj == NULL || stageObj->soGetKind() == StageObject_Yakumono) {
            return;
        }
        if (m_moduleAccesser->getStatusModule().getStatusKind() == 0x11e) {
            m_moduleAccesser->getWorkManageModule().onFlag(0x22000011);
        }
    }
}

bool ftSonic::notifyEventCollisionAttackCheck(u32 flags) {
    Fighter::notifyEventCollisionAttackCheck(flags);
    if (m_moduleAccesser->getStatusModule().getStatusKind() == 0x11e && m_moduleAccesser->getWorkManageModule().isFlag(0x22000011)) {
        m_moduleAccesser->getWorkManageModule().offFlag(0x22000011);
        m_moduleAccesser->getWorkManageModule().subInt(soValueAccesser::getConstantInt(m_moduleAccesser, 0x5dc9, 0), 0x20000003);
        m_moduleAccesser->getWorkManageModule().subFloat(soValueAccesser::getConstantFloat(m_moduleAccesser, 0xfca, 0), 0x21000005);
        if (m_moduleAccesser->getWorkManageModule().getFloat(0x21000005) < 0.0f) {
            m_moduleAccesser->getWorkManageModule().setFloat(0.0f, 0x21000005);
        }
        m_moduleAccesser->getWorkManageModule().subFloat(soValueAccesser::getConstantFloat(m_moduleAccesser, 0xfca, 0), 0x21000004);
        if (m_moduleAccesser->getWorkManageModule().getFloat(0x21000004) < 0.0f) {
            m_moduleAccesser->getWorkManageModule().setFloat(0.0f, 0x21000004);
        }
        soKineticEnergyNormal* energy;
        if (m_moduleAccesser->getSituationModule().getKind() == 0) {
            energy = dynamic_cast<soKineticEnergyNormal*>(m_moduleAccesser->getKineticModule().getEnergy(3));
        } else {
            energy = dynamic_cast<soKineticEnergyNormal*>(m_moduleAccesser->getKineticModule().getEnergy(2));
        }
        if (energy == NULL) {
            return false;
        }
        Vec2f speed = energy->getSpeed();
        double wideX = fabs(speed.m_x);
        float absX = wideX;
        if (absX <= soValueAccesser::getConstantFloat(m_moduleAccesser, 0xfca, 0)) {
            speed.m_x = 0.0f;
        } else {
            soModuleAccesser* acc = m_moduleAccesser;
            float sign = speed.m_x < 0.0f ? -1 : 1;
            float step = soValueAccesser::getConstantFloat(acc, 0xfca, 0);
            step *= sign;
            speed.m_x -= step;
        }
        energy->m_speed = speed;
    }
    return false;
}

void ftSonic::notifyEventCollisionSearch(soCollisionLog* collisionLog, soModuleAccesser* moduleAccesser) {
    Fighter::notifyEventCollisionSearch(collisionLog, moduleAccesser);
    soSingletonHolder<ftSonicTransactor>::getInstance()->notifyEventCollisionSearch(collisionLog, moduleAccesser);
}

bool ftSonic::activeArticle(wnSonicGimmickJump* weapon, soModuleAccesser* acc) {
    // BYTES: declare the saved ID before the other persistent locals.
    int founderTaskId;
    Fighter& fighter = dynamic_cast<Fighter&>(acc->getStageObject());
    Vec2f pos(acc->getPostureModule().getPos());
    bool flag = true;
    if (!acc->getWorkManageModule().isFlag(0x22000010)) {
        flag = false;
    }
    soResourceModule& resourceModule = acc->getResourceModule();
    founderTaskId = acc->getStageObject().m_taskId;
    float lr = acc->getPostureModule().getLr();
    weapon->activate(founderTaskId, resourceModule.getResourceIdAccesser()->getEtcResId(), fighter.getOwner()->getTeam(), &pos, lr, flag);
    return true;
}

bool ftSonic::activeArticle1(wnSonicSuperSonic* weapon, soModuleAccesser* acc) {
    // BYTES: declare the saved ID before the other persistent locals.
    int founderTaskId;
    Fighter& fighter = dynamic_cast<Fighter&>(acc->getStageObject());
    Vec2f pos(acc->getPostureModule().getPos());
    soSituationModule& situation = acc->getSituationModule();
    soPostureModule& posture = acc->getPostureModule();
    soResourceModule& resourceModule = acc->getResourceModule();
    founderTaskId = acc->getStageObject().m_taskId;
    weapon->activate(founderTaskId,
                     dynamic_cast<ftResourceIdAccesserImpl&>(*resourceModule.getResourceIdAccesser()).getFinalResId(),
                     fighter.getOwner()->getTeam(),
                     &pos,
                     posture.getLr(),
                     static_cast<SituationKind>(situation.getKind()),
                     static_cast<wnSonicSuperSonicEffectList*>(soValueAccesser::getConstantIndefinite(acc, 0xA802, 0)));
    return true;
}

void ftSonic::notifyEventLink(soLinkEventArgs* eventInfo, soModuleAccesser* moduleAccesser, StageObject* stageObj, int unk4) {
    switch (eventInfo->m_eventKind) {
    case 0x455:
        m_moduleAccesser->getStatusModule().changeStatusRequest(0x126, m_moduleAccesser);
        break;
    case 6:
        m_moduleAccesser->getWorkManageModule().offFlag(0x1200003d);
        break;
    }
    Fighter::notifyEventLink(eventInfo, moduleAccesser, stageObj, unk4);
}

void ftSonic::notifyEventChangeSituation(SituationKind kind, SituationKind prevKind, soModuleAccesser* moduleAccesser) {
    int saved = m_moduleAccesser->getWorkManageModule().getInt(0x10000001);
    Fighter::notifyEventChangeSituation(kind, prevKind, moduleAccesser);
    switch (m_moduleAccesser->getStatusModule().getStatusKind()) {
    case 0x11d:
    case 0x11e:
    case 0x11f:
    case 0x120:
    case 0x122:
    case 0x124:
    case 0x125:
        m_moduleAccesser->getWorkManageModule().setInt(saved, 0x10000001);
        break;
    }
    if (kind == 3) {
        m_moduleAccesser->getWorkManageModule().offFlag(0x1200003d);
    }
}

void ftSonic::analyzeSeal(void* seal) {
    // HYPOTHESIS: the seal record starts with its kind; kind 0x41 carries a float that is halved into the glow time.
    s32* record = reinterpret_cast<s32*>(seal);
    if (record[0] == 0x41) {
        float amount = *reinterpret_cast<float*>(&record[1]);
        int frames = (int)(amount / 2.0f);
        reinterpret_cast<ftSonicGlowView*>(m_moduleAccesser->m_enumerationStart->m_glowModule)->setGlow(0x117, frames);
    }
}

void ftSonic::notifyEventOnDamage(soDamage* damage, bool unk, soModuleAccesser* moduleAccesser) {
    Fighter::notifyEventOnDamage(damage, unk, moduleAccesser);
    if (unk == true) {
        m_moduleAccesser->getWorkManageModule().offFlag(0x1200003d);
    }
}

void ftSonic::onSetMetal(bool metal, float health, int frames) {
    if (metal == true) {
        soEffectModule& effect = m_moduleAccesser->getEffectModule();
        int kind = soValueAccesser::getValueInt(m_moduleAccesser, 0x10000036, 0) + 0x30000a;
        effect.killKind(kind, true, true);
    }
}

void ftSonic::notifyEventChangeMotion(int motionKind, int prevMotionKind, void* motionData, soModuleAccesser* moduleAccesser) {
    soMotionEventObserver::notifyEventChangeMotion(motionKind, prevMotionKind, motionData, moduleAccesser);
    if ((u32)(motionKind - 0x14e) <= 1) {
        reinterpret_cast<ftSonicVisibilityView*>(m_moduleAccesser->m_enumerationStart->m_visibilityModule)->notifyEventChangeMotion(motionKind, prevMotionKind, motionData, moduleAccesser);
    }
}

// ---- the article mediator -------------------------------------------------------------------------------------------
// Slots: 0 the spring, 1 Super Sonic (the rest are unused).

#define FT_SONIC_UNUSED_SLOTS(value) \
    WN_ARTICLE_UNUSED_SLOT(2, value) WN_ARTICLE_UNUSED_SLOT(3, value) \
    WN_ARTICLE_UNUSED_SLOT(4, value) WN_ARTICLE_UNUSED_SLOT(5, value) WN_ARTICLE_UNUSED_SLOT(6, value) \
    WN_ARTICLE_UNUSED_SLOT(7, value) WN_ARTICLE_UNUSED_SLOT(8, value) WN_ARTICLE_UNUSED_SLOT(9, value) \
    WN_ARTICLE_UNUSED_SLOT(10, value) WN_ARTICLE_UNUSED_SLOT(11, value) WN_ARTICLE_UNUSED_SLOT(12, value) \
    WN_ARTICLE_UNUSED_SLOT(13, value) WN_ARTICLE_UNUSED_SLOT(14, value) WN_ARTICLE_UNUSED_SLOT(15, value) \
    WN_ARTICLE_UNUSED_SLOT(16, value)

template <class W> struct ftSonicArticleActivator;
template <> struct ftSonicArticleActivator<wnSonicGimmickJump> {
    static bool activate(wnSonicGimmickJump* weapon, soModuleAccesser* acc) { return ftSonic::activeArticle(weapon, acc); }
};
template <> struct ftSonicArticleActivator<wnSonicSuperSonic> {
    static bool activate(wnSonicSuperSonic* weapon, soModuleAccesser* acc) { return ftSonic::activeArticle1(weapon, acc); }
};

// Shooting the spring launches it; Super Sonic is only type-checked.
template <int S, int L>
inline bool ftSonicShootSlot0(soArticle* article, const soIntToType<S>&, const soIntToType<L>&) {
    dynamic_cast<wnSonicGimmickJump&>(*article).shoot();
    return true;
}

// Defined in the order of the original code.
template <class AssignmentList, class KindInfo, class Extra>
soArticle* soArticleMediatorImpl<ftSonicArticleList, AssignmentList, KindInfo, Extra>::generate(s32 articleId, soModuleAccesser* acc) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerate<ftSonicArticleActivator<wnSonicGimmickJump> >(static_cast<ftSonicGimmickJumpLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerate<ftSonicArticleActivator<wnSonicSuperSonic> >(static_cast<ftSonicSuperSonicLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    FT_SONIC_UNUSED_SLOTS(wnGetNullArticle())
    default: return wnGetNullArticle();
    }
}

template <class AssignmentList, class KindInfo, class Extra>
bool soArticleMediatorImpl<ftSonicArticleList, AssignmentList, KindInfo, Extra>::isGeneratable(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return isGeneratableSlot<ftSonicGimmickJumpLevel>(WN_ARTICLE_SLOT_TAGS);
    case 1: return isGeneratableSlot<ftSonicSuperSonicLevel>(WN_ARTICLE_SLOT_TAGS);
    FT_SONIC_UNUSED_SLOTS(false)
    default: return false;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftSonicArticleList, AssignmentList, KindInfo, Extra>::getActiveNum(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return getActiveNumSlot<ftSonicGimmickJumpLevel>(WN_ARTICLE_SLOT_TAGS);
    case 1: return getActiveNumSlot<ftSonicSuperSonicLevel>(WN_ARTICLE_SLOT_TAGS);
    FT_SONIC_UNUSED_SLOTS(0)
    default: return 0;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftSonicArticleList, AssignmentList, KindInfo, Extra>::getGenerateMaxNum(s32 articleId) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    FT_SONIC_UNUSED_SLOTS(0)
    default: return 0;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
bool soArticleMediatorImpl<ftSonicArticleList, AssignmentList, KindInfo, Extra>::shoot(soModuleAccesser* acc, soArticle* article) {
    switch (article->getArticleId()) {
    case 0: return ftSonicShootSlot0(article, WN_ARTICLE_SLOT_TAGS);
    case 1: return shootSlot<wnSonicSuperSonic>(article, WN_ARTICLE_SLOT_TAGS);
    FT_SONIC_UNUSED_SLOTS(true)
    default: return false;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
void soArticleMediatorImpl<ftSonicArticleList, AssignmentList, KindInfo, Extra>::deactivate() {
    m_pools.deactivate();
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftSonicArticleList, AssignmentList, KindInfo, Extra>::getMediateNum() { return 2; }

template <class AssignmentList, class KindInfo, class Extra>
void soArticleMediatorImpl<ftSonicArticleList, AssignmentList, KindInfo, Extra>::setAutoRecycle(bool enabled) { m_autoRecycle = enabled; }
