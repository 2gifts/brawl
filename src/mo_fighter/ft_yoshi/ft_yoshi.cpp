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
#define FT_YOSHI_ARTICLE_POOLS
#define FT_YOSHI_FULL_ARTICLES
#define FT_YOSHI_LINK_FORM
// MATCH-ONLY: the weapon kinetic builder inlines the empty mediator destructor.
#define WN_KINETIC_MEDIATOR_INLINE_DTOR
// BYTES: the fire breath calls the weak copy of the three-float vector constructor.
#define MT_VEC3F_CTOR_NOINLINE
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
#define FT_ARTICLE_KIND_INFO ftYoshiArticleKindInfo
#define FT_WEAK_KINETIC_ENERGY_DTOR
#define FT_FIGHTER_ANIMCMD_LONG
#define WN_WEAPON_ANIMCMD_LONG
#define SO_KINETIC_ENERGY_INLINE_CTOR
#define SO_KINETIC_ENERGY_ABSTRACT
#define FT_TEAM_TYPED_INTERFACE
#define FT_KINETIC_GENERIC_DTOR_INLINE
#define FT_LINK_ORDER // BYTES: the shared headers in the form that gives the order of the original (ft/builder/ft_class_order.h)
#include <math.h>
#include <ft/builder/ft_class_order.h>
#include <ft/builder/ft_dol_array_list.h>
#include <ft/yoshi/ft_yoshi_builder.h>
// BYTES: the original REL keeps the parameter accesser's weak copies (Ex setup and destructor) that nothing references.
#pragma force_active on
#include <ft/yoshi/ft_yoshi_extend_param_accesser.h>
#pragma force_active reset
#include <ft/ft_class_info_impl.h>
#include <ft/yoshi/ft_yoshi_transactor.h>
#include <ft/ft_kinetic_energy.h>
#include <ft/builder/ft_builder_animcmd.h>
#include <ft/ft_reflector_group.h>
#include <ft/ft_owner.h>
#include <ft/ft_util.h>
#include <ft/ft_resource_id_accesser_impl.h>
#include <ft/builder/ft_builder_article.h>
#include <so/article/so_generate_article_manage_module.h>
#include <wn/wn_article_pool.h>
#include <so/so_external_value_accesser.h>
#include <ft/ft_common_data_accesser.h>
#include <so/so_module_accesser.h>
#include <so/so_heap_module.h>
#include <so/so_value_accesser.h>
#include <ft/yoshi/ft_yoshi_special_lw_param.h>
#include <ft/yoshi/ft_yoshi_special_hi_param.h>
#include <ft/yoshi/ft_yoshi_special_s_utility.h>
#include <so/catch/so_catch_module.h>
#include <ft/yoshi/ft_yoshi_final_param.h>
#include <mt/mt_matrix.h>

#undef WN_ARTICLE_NATIVE_BUILDERS
#define FT_BC ftYoshiBuildConfig
#include <ft/builder/ft_builder_noinline.h>

// The articles' sound builder teardown inlines this empty destructor (same form as ft_pit.cpp and ft_snake.cpp).
inline soSound3dGeneratorAccesserImpl::~soSound3dGeneratorAccesserImpl() { }

inline soStatusModuleImpl::~soStatusModuleImpl() { }

// ftManager::setParamPattern selects the shared parameter-table variation.
extern int g_soValueVariation;
inline int soValueAccesser::getValueVariation() { return g_soValueVariation; }

// MATCH-ONLY: never emitted. The original writes ftClassInfo's type information with the class vtables, ahead of everything
// else; some inline function of the original header uses it (a cast is the only use found that has this effect).
static inline ftClassInfo* ftYoshiNameClassInfo(soNullable* info) { return dynamic_cast<ftClassInfo*>(info); }

// MATCH-ONLY: an inline function in a header of the original casts a stage object to the article class; the cast puts the type
// names of the article among the first data of the unit (link order).
static inline Weapon& ftYoshiArticleOwner(StageObject& object) { return dynamic_cast<Weapon&>(object); }

// The absolute value the egg throw and the fire breath call out of line.
namespace ftyoshi {
template <class T> inline T ABS(T x) __attribute__((never_inline)) {
    return __fabsf(x);
}
}

ftYoshiExtendParamAccesser g_ftYoshiExtendParamAccesser;

ftClassInfoImpl<Fighter_Yoshi, ftYoshi> g_ftClassInfoYoshi;

// Registration only uses the globals through their primary soStatusUniqProcess base,
// as with Ness and Lucas. Their concrete classes live in the status units.
extern soStatusUniqProcess g_ftYoshiStatusUniqProcessSpecialSStart;
extern soStatusUniqProcess g_ftYoshiStatusUniqProcessSpecialHi;
extern soStatusUniqProcess g_ftYoshiStatusUniqProcessSpecialLw;
extern soStatusUniqProcess g_ftYoshiStatusUniqProcessFinalStart;
extern soStatusUniqProcess g_ftYoshiStatusUniqProcessSpecialNSwallow;
extern soStatusUniqProcess g_ftYoshiStatusUniqProcessSpecialSLoop;
extern soStatusUniqProcess g_ftYoshiStatusUniqProcessSpecialSEnd;
extern soStatusUniqProcess g_ftYoshiStatusUniqProcessSpecialSTurn;
extern soStatusUniqProcess g_ftYoshiStatusUniqProcessSpecialAirSJump;
extern soStatusUniqProcess g_ftYoshiStatusUniqProcessSpecialAirLw;
extern soStatusUniqProcess g_ftYoshiStatusUniqProcessFinalCommon;
extern soStatusUniqProcess g_ftYoshiStatusUniqProcessGuardOn;
extern soStatusUniqProcess g_ftYoshiStatusUniqProcessGuard;
extern soStatusUniqProcess g_ftYoshiStatusUniqProcessGuardDamage;
extern soStatusUniqProcess g_ftYoshiStatusUniqProcessEscapeFB;
extern soStatusUniqProcess g_ftYoshiStatusUniqProcessJumpAerial;
extern soStatusUniqProcess g_ftStatusUniqProcessAttackAirInheritJumpAerialMotion;
extern soStatusUniqProcess g_ftStatusUniqProcessEscapeAirInheritJumpAerialMotion;
extern soStatusUniqProcess g_ftYoshiStatusUniqProcessCatchPull;

// BYTES, link order: as an inline specialization the null array's getter (and pushRange) comes out ahead of the select
// holder's destructor.
template <>
inline soArrayNull<const acAnimCmdConv*>* soAnimCmdNullArrayHolder::getInstance() {
    static soArrayNull<const acAnimCmdConv*> instance;
    return &instance;
}

// ---- the article holders --------------------------------------------------------------------------------------------
// Every article of the fighter is built from the owner's kind record (kind 0, sub kind Yoshi), its heap module and the data
// block of the fighter kind.
struct ftYoshiArticleKind : wnArticleKindInfo {
    ftKind getSubKind() const { return static_cast<ftKind>(subKind); }
    ftYoshiArticleKind() {
        kind = 0;
        subKind = Fighter_Yoshi;
    }
};

FT_DEFINE_ARTICLE_HOLDER_MEMBER(inline, wnYoshiStar, const wnYoshiStarData, 0, ftYoshiArticleKind, getWeaponData73)
FT_DEFINE_ARTICLE_HOLDER_MEMBER(inline, wnYoshiTamago, const wnYoshiTamagoData, 1, ftYoshiArticleKind, getWeaponData<wnYoshiTamagoData>)
FT_DEFINE_ARTICLE_HOLDER_MEMBER(inline, wnYoshiWing, const wnYoshiWingData, 2, ftYoshiArticleKind, getWeaponData75)
FT_DEFINE_ARTICLE_HOLDER_MEMBER(inline, wnYoshiFireBreath, const wnYoshiFireBreathData, 3, ftYoshiArticleKind, getWeaponData76)
FT_DEFINE_ARTICLE_HOLDER_MEMBER(inline, wnYoshiFireCannon, const wnYoshiFireCannonData, 4, ftYoshiArticleKind, getWeaponData77)

ftYoshi::ftYoshi(s32 entryId,
                 Heaps::HeapType instHeap,
                 Heaps::HeapType nwModelInstHeap,
                 Heaps::HeapType nwMotionInstHeap) :
    ftFighterBuilder<ftYoshiBuildConfig>(entryId,
                                         Fighter_Yoshi,
                                         instHeap,
                                         nwModelInstHeap,
                                         nwMotionInstHeap),
    m_data(g_ftCommonDataAccesser.getData(Fighter_Yoshi)) {
    // Null slots install no character-specific process. Other entries install
    // the special moves and Super Dragon phases in action order.
    soStatusUniqProcess* processes[19] = {0};
    processes[1] = &g_ftYoshiStatusUniqProcessSpecialSStart;
    processes[2] = &g_ftYoshiStatusUniqProcessSpecialHi;
    processes[3] = &g_ftYoshiStatusUniqProcessSpecialLw;
    processes[4] = &g_ftYoshiStatusUniqProcessFinalStart;
    processes[5] = &g_ftYoshiStatusUniqProcessSpecialNSwallow;
    processes[6] = &g_ftYoshiStatusUniqProcessSpecialNSwallow;
    processes[7] = &g_ftYoshiStatusUniqProcessSpecialSLoop;
    processes[8] = &g_ftYoshiStatusUniqProcessSpecialSEnd;
    processes[9] = &g_ftYoshiStatusUniqProcessSpecialSTurn;
    processes[10] = &g_ftYoshiStatusUniqProcessSpecialAirSJump;
    processes[11] = &g_ftYoshiStatusUniqProcessSpecialAirLw;
    processes[12] = &g_ftYoshiStatusUniqProcessSpecialAirLw;
    processes[14] = &g_ftYoshiStatusUniqProcessFinalCommon;
    processes[15] = &g_ftYoshiStatusUniqProcessFinalCommon;
    processes[16] = &g_ftYoshiStatusUniqProcessFinalCommon;
    processes[17] = &g_ftYoshiStatusUniqProcessFinalCommon;
    processes[18] = &g_ftYoshiStatusUniqProcessFinalCommon;
    m_moduleAccesser->getStatusModule().addRangeUniqProc(processes, 19);

    // Yoshi's egg shield, aerial jump and tongue capture override common
    // fighter statuses as well as the dedicated special-move action range.
    m_moduleAccesser->getStatusModule().setUniqProc(Fighter::Status::Guard_On, &g_ftYoshiStatusUniqProcessGuardOn);
    m_moduleAccesser->getStatusModule().setUniqProc(Fighter::Status::Guard, &g_ftYoshiStatusUniqProcessGuard);
    m_moduleAccesser->getStatusModule().setUniqProc(Fighter::Status::Guard_Damage, &g_ftYoshiStatusUniqProcessGuardDamage);
    m_moduleAccesser->getStatusModule().setUniqProc(Fighter::Status::Escape_F, &g_ftYoshiStatusUniqProcessEscapeFB);
    m_moduleAccesser->getStatusModule().setUniqProc(Fighter::Status::Escape_B, &g_ftYoshiStatusUniqProcessEscapeFB);
    m_moduleAccesser->getStatusModule().setUniqProc(Fighter::Status::Jump_Aerial, &g_ftYoshiStatusUniqProcessJumpAerial);
    m_moduleAccesser->getStatusModule().setUniqProc(Fighter::Status::Attack_Air, &g_ftStatusUniqProcessAttackAirInheritJumpAerialMotion);
    m_moduleAccesser->getStatusModule().setUniqProc(Fighter::Status::Escape_Air, &g_ftStatusUniqProcessEscapeAirInheritJumpAerialMotion);
    m_moduleAccesser->getStatusModule().setUniqProc(Fighter::Status::Catch_Pull, &g_ftYoshiStatusUniqProcessCatchPull);
    m_moduleAccesser->getStatusModule().setUniqProc(Fighter::Status::Catch_Dash_Pull, &g_ftYoshiStatusUniqProcessCatchPull);
}

void** ftYoshi::getExtendParam() { return m_data->extendParam; }

void ftYoshi::onDeactivate() {
    deleteGuardColorAnim();
}

void ftYoshi::onStart(int kind) {
    Fighter::onStart(kind);
    soWorkManageModule& work = m_moduleAccesser->getWorkManageModule();
    work.setInt(0, 0x10000040);
    ftYoshiSpecialHiParam* param = static_cast<ftYoshiSpecialHiParam*>(m_data->extendParam[1]);
    work.setFloat(param->fallSpeedMax, 0x11000013);
}

void ftYoshi::processUpdate() {
    Fighter::processUpdate();
    soWorkManageModule& work = m_moduleAccesser->getWorkManageModule();
    // The airborne Egg Throw boost loses strength across repeated uses. Touching
    // ground replenishes both the use counter and the stored boost value.
    if (work.getInt(0x10000040) != 0 &&
        m_moduleAccesser->getSituationModule().getKind() == Situation_Ground) {
        work.setInt(0, 0x10000040);
        ftYoshiSpecialHiParam* param = static_cast<ftYoshiSpecialHiParam*>(m_data->extendParam[1]);
        work.setFloat(param->fallSpeedMax, 0x11000013);
    }
}

// HYPOTHESIS: original link-event type and field spelling. The Yoshi event-8 receiver
// establishes the inherited acknowledgment byte and node at +8.
struct ftYoshiCaptureLinkEvent : soLinkEventArgs {
    int captureNode;
};

void ftYoshi::notifyEventLink(soLinkEventArgs* event, soModuleAccesser* acc,
                            StageObject* sender, int selector) {
    soStatusModule& status = acc->getStatusModule();
    soModelModule& model = acc->getModelModule();
    switch (event->m_eventKind) {
    case 8:
        if (status.getStatusKind() == 0x112) {
            ftYoshiCaptureLinkEvent& capture = static_cast<ftYoshiCaptureLinkEvent&>(*event);
            capture.captureNode = model.getCorrectNodeId(0x12C);
            capture._0x4 = true;
            soCatchModule& catchModule = *static_cast<soCatchModule*>(acc->m_enumerationStart->m_catchModule);
            catchModule.setCatch(-1);
            // HYPOTHESIS: 0x117 transfers Egg Lay's captured target to the egg state.
            status.changeStatusRequest(0x117, acc);
            break;
        }
        // Other capture states retain the common fighter link response.
    default:
        Fighter::notifyEventLink(event, acc, sender, selector);
        break;
    }
}

void ftYoshi::notifyEventCollisionAttackFighter(soCollisionLog*, soModuleAccesser* acc) {
    int status = acc->getStatusModule().getStatusKind();
    if (status == 0x113 || static_cast<unsigned>(status - 0x119) <= 3)
        ftYoshiStatusUniqProcessSpecialSUtility::procHit(acc);
}

void ftYoshi::notifyEventChangeSituation(SituationKind kind, SituationKind previous,
                                       soModuleAccesser* acc) {
    int jumpCount = m_moduleAccesser->getWorkManageModule().getInt(0x10000001);
    Fighter::notifyEventChangeSituation(kind, previous, acc);
    if (acc->getStatusModule().getStatusKind() == Fighter::Status::Jump_Aerial) {
        // Native performs this lookup before restoring the saved jump count;
        // its return value is unused. Keep the call's observable side effects.
        soValueAccesser::getConstantInt(acc, 0x59DB, 0);
        m_moduleAccesser->getWorkManageModule().setInt(jumpCount, 0x10000001);
    }
}

bool ftYoshi::activeArticle(wnYoshiStar* article, soModuleAccesser* acc) {
    ftYoshiSpecialLwParam* param = static_cast<ftYoshiSpecialLwParam*>(
        g_ftCommonDataAccesser.getData(Fighter_Yoshi)->extendParam[2]);
    Fighter& fighter = dynamic_cast<Fighter&>(acc->getStageObject());
    Vec3f position = acc->getModelModule().getNodeGlobalPosition(1, false);
    soGenerateArticleManageModule& articles = *static_cast<soGenerateArticleManageModule*>(
        acc->m_enumerationStart->m_generateArticleManageModule);
    // The second landing star travels away from the opposite side of Yoshi.
    float direction = articles.isExist(0) ? -1.0f : 1.0f;
    position.m_x += param->starOffsetX * direction;
    position.m_y += param->starOffsetY;
    int founderTaskId = acc->getStageObject().m_taskId;
    article->activate(founderTaskId, fighter.getOwner()->getTeam(), direction, &position);
    return true;
}

// The egg's transactor is the local static of an inline function: a weak static, at the end of .bss behind the null
// array's, and addressed apart from the pooled data of the unit.
inline ftYoshiTransactor& ftYoshiGetTransactor() {
    static ftYoshiTransactor transactor;
    return transactor;
}

bool ftYoshi::activeArticle1(wnYoshiTamago* article, soModuleAccesser* acc) {
    return ftYoshiGetTransactor().activeArticle1(article, acc, acc->getResourceModule().getResourceIdAccesser()->getEtcResId());
}

bool ftYoshi::activeArticle(wnYoshiTamago* article, soModuleAccesser* acc) {
    ftYoshiSpecialHiParam* param = static_cast<ftYoshiSpecialHiParam*>(
        g_ftCommonDataAccesser.getData(Fighter_Yoshi)->extendParam[1]);
    soWorkManageModule& work = acc->getWorkManageModule();
    soControllerModule& input = acc->getControllerModule();
    float scale = acc->getPostureModule().getScale();
    float lr = acc->getPostureModule().getLr();
    Vec3f position = acc->getPostureModule().getPos();
    position.m_x += lr * (param->throwOffsetX * scale);
    position.m_y += param->throwOffsetY * scale;

    // Horizontal input tilts the arc away from its default angle. Keep the
    // ordered comparisons, including their behavior for non-finite input.
    float stick = input.getStickX();
    float angle = ftyoshi::ABS(stick) / param->throwStickFull;
    if (angle > 1.0f) angle = 1.0f;
    angle *= param->throwStickAngle;
    if (angle < param->throwAngleDeadzone) angle = 0.0f;
    angle *= stick < 0.0f ? -1.0f : 1.0f;
    if (lr == 1.0f) angle = param->throwBaseAngle - angle;
    else angle = (3.1415927f - param->throwBaseAngle) - angle;

    // HYPOTHESIS: this animation-command work value is throw strength/hold
    // time. The egg consumes the last argument as a spin factor, not life.
    float strength = work.getInt(0x20000000);
    Vec2f speed;
    speed.m_x = (param->throwSpeed + strength * param->throwStrengthSpeed) * static_cast<float>(cos(angle));
    speed.m_y = (param->throwSpeed + strength * param->throwStrengthSpeed) * static_cast<float>(sin(angle));
    float spin = param->throwSpin + strength * param->throwStrengthSpin;
    article->shoot(&position, &speed, spin);
    return false;
}

bool ftYoshi::activeArticle(wnYoshiWing* article, soModuleAccesser* acc) {
    int founderTaskId;
    Fighter& fighter = dynamic_cast<Fighter&>(acc->getStageObject());
    soResourceModule& resource = acc->getResourceModule();
    founderTaskId = fighter.m_taskId;
    article->activate(founderTaskId, resource.getResourceIdAccesser()->getMdlResId(),
                      fighter.getOwner()->getTeam());
    return true;
}

bool ftYoshi::activeArticle(wnYoshiFireBreath* article, soModuleAccesser* acc) {
    // BYTES: declare the saved ID before the other persistent locals.
    int founderTaskId;
    Fighter& fighter = dynamic_cast<Fighter&>(acc->getStageObject());
    ftYoshiFinalParam* param = static_cast<ftYoshiFinalParam*>(
        g_ftCommonDataAccesser.getData(Fighter_Yoshi)->extendParam[3]);
    float lr = acc->getPostureModule().getLr();
    Vec3f position;
    Vec3f mouthOffset(0.0f, param->unk44, param->unk40);
    Matrix mouthMatrix(true);
    acc->getModelModule().getNodeGlobalMtx(0x26, &mouthMatrix, false);
    mouthMatrix.mulVec(&mouthOffset, &position);
    Vec3f mouthPosition = acc->getModelModule().getNodeGlobalPosition(0x26, false);
    Vec3fAdd(&position, &position, &mouthPosition);
    soWorkManageModule& work = acc->getWorkManageModule();
    float angle = work.getFloat(0x21000008);
    founderTaskId = fighter.m_taskId;
    lr = acc->getPostureModule().getLr();
    article->activate(founderTaskId, fighter.getOwner()->getTeam(), &position, lr, angle);

    // Successive flames sweep around a center angle. Reverse the next step
    // after reaching either edge, retaining the native overshoot for this shot.
    float step = work.getFloat(0x21000009);
    angle += param->unk3C * step;
    if (ftyoshi::ABS(param->unk34 - angle) >= param->unk38) step = -step;
    work.setFloat(angle, 0x21000008);
    work.setFloat(step, 0x21000009);
    return false;
}

bool ftYoshi::activeArticle(wnYoshiFireCannon* article, soModuleAccesser* acc) {
    // BYTES: declare the saved ID before the other persistent locals.
    int founderTaskId;
    Fighter& fighter = dynamic_cast<Fighter&>(acc->getStageObject());
    ftYoshiFinalParam* param = static_cast<ftYoshiFinalParam*>(
        g_ftCommonDataAccesser.getData(Fighter_Yoshi)->extendParam[3]);
    float lr = acc->getPostureModule().getLr();
    Vec3f position = acc->getModelModule().getNodeGlobalPosition(0x26, false);
    position.m_x += param->unk50 * lr;
    position.m_y += param->unk54;
    founderTaskId = fighter.m_taskId;
    article->activate(founderTaskId, 0xFFFF, fighter.getOwner()->getTeam(), &position, lr, param->unk4C);
    return false;
}

// Guard statuses create this animation once and remove it on exit. The work
// flag is kept separate from the bundle's own resource-ownership flags.
// MATCH-ONLY: the native register order of the guard colour functions needs the propagation pass off.
#pragma push
#pragma opt_propagation off
// BYTES: the animation file and the model reach the animation object as copies on the stack, in the order of by-value
// parameters of an inline function.
static inline void ftYoshiCreateAnimObj(soAnimObj* obj, nw4r::g3d::ResFile file, nw4r::g3d::ResMdl mdl, soHeapModule& heap) {
    obj->create(file, mdl, heap.getNWMotionInstanceHeap(), NULL);
}

void ftYoshi::createGuardColorAnim() {
    soModuleAccesser* acc = m_moduleAccesser;
    if (!acc->getWorkManageModule().isFlag(0x1200003D)) {
        soResourceModule& resource = acc->getResourceModule();
        nw4r::g3d::ResFile animation(resource.getFile(
            resource.getResourceIdAccesser()->getMdlResId(), Data_Type_Anim, 0));
        const soModuleEnumeration& modules = *acc->m_enumerationStart;
        soHeapModule& heap = *static_cast<soHeapModule*>(modules.m_heapModule);
        ftYoshiCreateAnimObj(&m_guardColorAnim, animation, nw4r::g3d::ResMdl(modules.m_modelModule->getScnMdl()->m_resMdl), heap);
        m_guardColorAnim.set(acc->getModelModule().getScnMdl());
        acc->getWorkManageModule().onFlag(0x1200003D);
    }
}

void ftYoshi::deleteGuardColorAnim() {
    soModuleAccesser* acc = m_moduleAccesser;
    if (acc->getWorkManageModule().isFlag(0x1200003D)) {
        m_guardColorAnim.remove();
        m_guardColorAnim.destroy();
        acc->getWorkManageModule().offFlag(0x1200003D);
    }
}

void ftYoshi::updateGuardColorAnim() {
    soModuleAccesser* acc = m_moduleAccesser;
    if (acc->getWorkManageModule().isFlag(0x1200003D)) {
        soWorkManageModule& work = acc->getWorkManageModule();
        // HYPOTHESIS: constant 0xCA1 is the reference shield strength. Native
        // code maps the depleted fraction to a 0..100 animation frame without
        // clamping; preserve values outside that range as well.
        float referenceStrength = soValueAccesser::getConstantFloat(acc, 0xCA1, 0);
        float shieldStrength = work.getFloat(0x11000003);
        float frame = 100.0f * (1.0f - shieldStrength / referenceStrength);
        m_guardColorAnim.setFrame(frame);
    }
}

#pragma pop

// ---- the article mediator -------------------------------------------------------------------------------------------
// Slots: 0 Star, 1 Egg, 2 Wing, 3 Fire breath, 4 Fire cannon (the rest are unused).
#define FT_YOSHI_UNUSED_SLOTS(value) \
    WN_ARTICLE_UNUSED_SLOT(5, value) WN_ARTICLE_UNUSED_SLOT(6, value) \
    WN_ARTICLE_UNUSED_SLOT(7, value) WN_ARTICLE_UNUSED_SLOT(8, value) WN_ARTICLE_UNUSED_SLOT(9, value) \
    WN_ARTICLE_UNUSED_SLOT(10, value) WN_ARTICLE_UNUSED_SLOT(11, value) WN_ARTICLE_UNUSED_SLOT(12, value) \
    WN_ARTICLE_UNUSED_SLOT(13, value) WN_ARTICLE_UNUSED_SLOT(14, value) WN_ARTICLE_UNUSED_SLOT(15, value) \
    WN_ARTICLE_UNUSED_SLOT(16, value)

// The egg is generated through activeArticle1 (activeArticle is the throw).
template <class W> struct ftYoshiArticleActivator;
template <> struct ftYoshiArticleActivator<wnYoshiStar> {
    static bool activate(wnYoshiStar* weapon, soModuleAccesser* acc) { return ftYoshi::activeArticle(weapon, acc); }
};
template <> struct ftYoshiArticleActivator<wnYoshiTamago> {
    static bool activate(wnYoshiTamago* weapon, soModuleAccesser* acc) { return ftYoshi::activeArticle1(weapon, acc); }
};
template <> struct ftYoshiArticleActivator<wnYoshiWing> {
    static bool activate(wnYoshiWing* weapon, soModuleAccesser* acc) { return ftYoshi::activeArticle(weapon, acc); }
};
template <> struct ftYoshiArticleActivator<wnYoshiFireBreath> {
    static bool activate(wnYoshiFireBreath* weapon, soModuleAccesser* acc) { return ftYoshi::activeArticle(weapon, acc); }
};
template <> struct ftYoshiArticleActivator<wnYoshiFireCannon> {
    static bool activate(wnYoshiFireCannon* weapon, soModuleAccesser* acc) { return ftYoshi::activeArticle(weapon, acc); }
};

// Defined in the order of the original code.
template <class AssignmentList, class KindInfo, class Extra>
soArticle* soArticleMediatorImpl<ftYoshiArticleList, AssignmentList, KindInfo, Extra>::generate(s32 articleId, soModuleAccesser* acc) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerate<ftYoshiArticleActivator<wnYoshiStar> >(static_cast<ftYoshiStarLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerate<ftYoshiArticleActivator<wnYoshiTamago> >(static_cast<ftYoshiTamagoLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotGenerate<ftYoshiArticleActivator<wnYoshiWing> >(static_cast<ftYoshiWingLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 3: return wnArticleSlotGenerate<ftYoshiArticleActivator<wnYoshiFireBreath> >(static_cast<ftYoshiFireBreathLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 4: return wnArticleSlotGenerate<ftYoshiArticleActivator<wnYoshiFireCannon> >(static_cast<ftYoshiFireCannonLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    FT_YOSHI_UNUSED_SLOTS(wnGetNullArticle())
    default: return wnGetNullArticle();
    }
}

template <class AssignmentList, class KindInfo, class Extra>
bool soArticleMediatorImpl<ftYoshiArticleList, AssignmentList, KindInfo, Extra>::isGeneratable(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return isGeneratableSlot<ftYoshiStarLevel>(WN_ARTICLE_SLOT_TAGS);
    case 1: return isGeneratableSlot<ftYoshiTamagoLevel>(WN_ARTICLE_SLOT_TAGS);
    case 2: return isGeneratableSlot<ftYoshiWingLevel>(WN_ARTICLE_SLOT_TAGS);
    case 3: return isGeneratableSlot<ftYoshiFireBreathLevel>(WN_ARTICLE_SLOT_TAGS);
    case 4: return isGeneratableSlot<ftYoshiFireCannonLevel>(WN_ARTICLE_SLOT_TAGS);
    FT_YOSHI_UNUSED_SLOTS(false)
    default: return false;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftYoshiArticleList, AssignmentList, KindInfo, Extra>::getActiveNum(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return getActiveNumSlot<ftYoshiStarLevel>(WN_ARTICLE_SLOT_TAGS);
    case 1: return getActiveNumSlot<ftYoshiTamagoLevel>(WN_ARTICLE_SLOT_TAGS);
    case 2: return getActiveNumSlot<ftYoshiWingLevel>(WN_ARTICLE_SLOT_TAGS);
    case 3: return getActiveNumSlot<ftYoshiFireBreathLevel>(WN_ARTICLE_SLOT_TAGS);
    case 4: return getActiveNumSlot<ftYoshiFireCannonLevel>(WN_ARTICLE_SLOT_TAGS);
    FT_YOSHI_UNUSED_SLOTS(0)
    default: return 0;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftYoshiArticleList, AssignmentList, KindInfo, Extra>::getGenerateMaxNum(s32 articleId) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerateMaxNum(2, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerateMaxNum(4, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    case 3: return wnArticleSlotGenerateMaxNum(4, WN_ARTICLE_SLOT_TAGS);
    case 4: return wnArticleSlotGenerateMaxNum(2, WN_ARTICLE_SLOT_TAGS);
    FT_YOSHI_UNUSED_SLOTS(0)
    default: return 0;
    }
}

// Shooting only type-checks the articles, except the egg: the throw is the fighter's work and takes the held egg.
template <int S, int L>
inline bool ftYoshiShootSlot1(soModuleAccesser* acc, soArticle* article, const soIntToType<S>&, const soIntToType<L>&) {
    return ftYoshi::activeArticle(&dynamic_cast<wnYoshiTamago&>(*article), acc);
}

template <class AssignmentList, class KindInfo, class Extra>
bool soArticleMediatorImpl<ftYoshiArticleList, AssignmentList, KindInfo, Extra>::shoot(soModuleAccesser* acc, soArticle* article) {
    switch (article->getArticleId()) {
    case 0: return shootSlot<wnYoshiStar>(article, WN_ARTICLE_SLOT_TAGS);
    case 1: return ftYoshiShootSlot1(acc, article, WN_ARTICLE_SLOT_TAGS);
    case 2: return shootSlot<wnYoshiWing>(article, WN_ARTICLE_SLOT_TAGS);
    case 3: return shootSlot<wnYoshiFireBreath>(article, WN_ARTICLE_SLOT_TAGS);
    case 4: return shootSlot<wnYoshiFireCannon>(article, WN_ARTICLE_SLOT_TAGS);
    FT_YOSHI_UNUSED_SLOTS(true)
    default: return false;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
void soArticleMediatorImpl<ftYoshiArticleList, AssignmentList, KindInfo, Extra>::deactivate() {
    m_pools.deactivate();
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftYoshiArticleList, AssignmentList, KindInfo, Extra>::getMediateNum() { return 5; }

template <class AssignmentList, class KindInfo, class Extra>
void soArticleMediatorImpl<ftYoshiArticleList, AssignmentList, KindInfo, Extra>::setAutoRecycle(bool enabled) { m_autoRecycle = enabled; }
