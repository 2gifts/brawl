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
#define FT_NOINLINE_SEARCH_BUILDER
#define FT_SOUND_GENERATOR_DTOR_NOINLINE
#define SO_ARRAY_SPLIT_VECTOR_CTOR
#define FT_MODULE_ACCESSER_BUILDER_BASE_BUILD_DATA // BYTES: the original pool keeps 20.0f from the weak getSlopeAngleLimit copy the linker drops (ft/builder/ft_module_accesser_builder.h)
#define FT_BUILDER_HELPERS_WEAK // BYTES: the builder helpers are weak copies inside the destructor tree (ft/builder/ft_builder_noinline.h)
#define FT_DEDEDE_ARTICLE_POOLS
#define FT_DEDEDE_LINK_FORM
#define SO_CATCH_MODULE_CLING_SLOTS // clingCut and setSendCutEvent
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
#define FT_KINETIC_IMPL_DTOR_INLINE
#define FT_ARTICLE_KIND_INFO ftDededeArticleKindInfo
#define FT_WEAK_KINETIC_ENERGY_DTOR
#define FT_FIGHTER_ANIMCMD_LONG
#define WN_WEAPON_ANIMCMD_LONG
#define SO_KINETIC_ENERGY_INLINE_CTOR
#define SO_KINETIC_ENERGY_ABSTRACT
#define FT_TEAM_DTOR_WEAK // BYTES: the fighter team destructor is a weak copy with the empty base teardown inlined (ft/ft_team.h)
#define FT_KINETIC_GENERIC_DTOR_INLINE
#define FT_LINK_ORDER // BYTES: the shared headers in the form that gives the order of the original (ft/builder/ft_class_order.h)
#include <ft/builder/ft_class_order.h>
#include <ft/builder/ft_dol_array_list.h>
#include <ft/dedede/ft_dedede_builder.h>
// BYTES: the original REL keeps the parameter accesser's weak copies (Ex setup and destructor) that nothing references.
#pragma force_active on
#include <ft/dedede/ft_dedede_extend_param_accesser.h>
#pragma force_active reset
#include <ft/ft_class_info_impl.h>
#include <ft/dedede/ft_dedede_transactor.h>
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
#include <so/catch/so_catch_module.h>
#include <ft/ft_kinetic_energy_controller.h>
#include <st/stage.h>
#include <mt/mt_prng.h>
#include <so/capture/so_link_event_capture.h>
#include <so/so_external_value_accesser.h>

#undef WN_ARTICLE_NATIVE_BUILDERS
#define FT_BC ftDededeBuildConfig
#include <ft/builder/ft_builder_noinline.h>

// The articles' sound builder teardown inlines this empty destructor (same form as ft_pit.cpp and ft_snake.cpp).
inline soSound3dGeneratorAccesserImpl::~soSound3dGeneratorAccesserImpl() { }

inline soStatusModuleImpl::~soStatusModuleImpl() { }

// ftManager::setParamPattern selects the shared parameter-table variation.
extern int g_soValueVariation;
inline int soValueAccesser::getValueVariation() { return g_soValueVariation; }

// MATCH-ONLY: never emitted. The original writes ftClassInfo's type information with the class vtables, ahead of everything
// else; some inline function of the original header uses it (a cast is the only use found that has this effect).
static inline ftClassInfo* ftDededeNameClassInfo(soNullable* info) { return dynamic_cast<ftClassInfo*>(info); }

// MATCH-ONLY: an inline function in a header of the original casts a stage object to the article class; the cast puts the type
// names of the article among the first data of the unit (link order).
static inline Weapon& ftDededeArticleOwner(StageObject& object) { return dynamic_cast<Weapon&>(object); }

// HYPOTHESIS: unnamed status process instances (not yet named in symbols.txt).
extern "C" {
extern soStatusUniqProcess g_ftDededeStatusUniqProcessSpecialN;
extern soStatusUniqProcess g_ftDededeStatusUniqProcessSpecialWaddledeeThrow;
extern soStatusUniqProcess g_ftDededeStatusUniqProcessSpecialSuperJump;
extern soStatusUniqProcess g_ftDededeStatusUniqProcessSpecialJetHammer;
extern soStatusUniqProcess g_ftDededeStatusUniqProcessFinal;
extern soStatusUniqProcess g_ftDededeStatusUniqProcessSpecialNSwallow;
extern soStatusUniqProcess g_ftDededeStatusUniqProcessSpecialNEat;
extern soStatusUniqProcess g_ftDededeStatusUniqProcessSpecialNDrinkItem;
extern soStatusUniqProcess g_ftDededeStatusUniqProcessSpecialNSpit;
extern soStatusUniqProcess g_ftDededeStatusUniqProcessSpecialSuperJumpJump;
}
extern soStatusUniqProcess g_ftDededeStatusUniqProcessSpecialWaddledeeThrowPickup;
extern soStatusUniqProcess g_ftDededeStatusUniqProcessSpecialSuperJumpLanding;
extern soStatusUniqProcess g_ftDededeStatusUniqProcessSpecialSuperJumpHitCeil;
extern soStatusUniqProcess g_ftDededeStatusUniqProcessSpecialSuperJumpTurn;

ftDededeExtendParamAccesser g_ftDededeExtendParamAccesser;

ftClassInfoImpl<Fighter_Dedede, ftDedede> g_ftClassInfoDedede;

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
struct ftDededeArticleKind : wnArticleKindInfo {
    ftKind getSubKind() const { return static_cast<ftKind>(subKind); }
    ftDededeArticleKind() {
        kind = 0;
        subKind = Fighter_Dedede;
    }
};

FT_DEFINE_ARTICLE_HOLDER_IMPL(inline, wnDededeStar, 0, ftDededeArticleKind,
    g_ftCommonDataAccesser.getWeaponData<wnDededeStarData>(ftDededeArticleKind().getSubKind(), &ftArticleDataFlags().get().resourceGroup))
FT_DEFINE_ARTICLE_HOLDER_IMPL(inline, wnDededeJethammer, 1, ftDededeArticleKind,
    g_ftCommonDataAccesser.getWeaponData<wnDededeJethammerData>(ftDededeArticleKind().getSubKind(), &ftArticleDataFlags().get().resourceGroup))
// The data block of the star missile comes through the untyped lookup of sora_melee.
FT_DEFINE_ARTICLE_HOLDER(inline, wnDededeStarmissile, wnDededeStarmissileData, 2, ftDededeArticleKind, getWeaponData66)
FT_DEFINE_ARTICLE_HOLDER_IMPL(inline, wnDededeWaddledooBeam, 3, ftDededeArticleKind,
    g_ftCommonDataAccesser.getWeaponData<wnDededeWaddledooBeamData>(ftDededeArticleKind().getSubKind(), &ftArticleDataFlags().get().resourceGroup))
FT_DEFINE_ARTICLE_HOLDER_IMPL(inline, wnDededeFollower, 4, ftDededeArticleKind,
    g_ftCommonDataAccesser.getWeaponData<wnDededeFollowerData>(ftDededeArticleKind().getSubKind(), &ftArticleDataFlags().get().resourceGroup))

ftDedede::ftDedede(s32 entryId,
                 Heaps::HeapType instHeap,
                 Heaps::HeapType nwModelInstHeap,
                 Heaps::HeapType nwMotionInstHeap) :
    ftFighterBuilder<ftDededeBuildConfig>(entryId,
                                         Fighter_Dedede,
                                         instHeap,
                                         nwModelInstHeap,
                                         nwMotionInstHeap),
    m_data(g_ftCommonDataAccesser.getData(Fighter_Dedede)) {
    // Register the status processes in action order; entries without a process stay empty.
    soStatusUniqProcess* processes[40] = {0};
    processes[0] = &g_ftDededeStatusUniqProcessSpecialN;
    processes[1] = &g_ftDededeStatusUniqProcessSpecialWaddledeeThrow;
    processes[2] = &g_ftDededeStatusUniqProcessSpecialSuperJump;
    processes[3] = &g_ftDededeStatusUniqProcessSpecialJetHammer;
    processes[4] = &g_ftDededeStatusUniqProcessFinal;
    processes[5] = &g_ftDededeStatusUniqProcessSpecialN;
    processes[7] = &g_ftDededeStatusUniqProcessSpecialNSwallow;
    processes[8] = &g_ftDededeStatusUniqProcessSpecialNSwallow;
    processes[9] = &g_ftDededeStatusUniqProcessSpecialNEat;
    processes[10] = &g_ftDededeStatusUniqProcessSpecialNEat;
    processes[11] = &g_ftDededeStatusUniqProcessSpecialNEat;
    processes[12] = &g_ftDededeStatusUniqProcessSpecialNEat;
    processes[13] = &g_ftDededeStatusUniqProcessSpecialNEat;
    processes[14] = &g_ftDededeStatusUniqProcessSpecialNEat;
    processes[15] = &g_ftDededeStatusUniqProcessSpecialNEat;
    processes[16] = &g_ftDededeStatusUniqProcessSpecialNEat;
    processes[17] = &g_ftDededeStatusUniqProcessSpecialNEat;
    processes[18] = &g_ftDededeStatusUniqProcessSpecialNEat;
    processes[19] = &g_ftDededeStatusUniqProcessSpecialNEat;
    processes[20] = &g_ftDededeStatusUniqProcessSpecialNEat;
    processes[21] = &g_ftDededeStatusUniqProcessSpecialNDrinkItem;
    processes[22] = &g_ftDededeStatusUniqProcessSpecialNSpit;
    processes[23] = &g_ftDededeStatusUniqProcessSpecialWaddledeeThrowPickup;
    processes[24] = &g_ftDededeStatusUniqProcessSpecialSuperJumpJump;
    processes[25] = &g_ftDededeStatusUniqProcessSpecialSuperJumpLanding;
    processes[26] = &g_ftDededeStatusUniqProcessSpecialSuperJumpHitCeil;
    processes[28] = &g_ftDededeStatusUniqProcessSpecialSuperJumpTurn;
    processes[29] = &g_ftDededeStatusUniqProcessSpecialJetHammer;
    processes[30] = &g_ftDededeStatusUniqProcessSpecialJetHammer;
    processes[31] = &g_ftDededeStatusUniqProcessSpecialJetHammer;
    processes[32] = &g_ftDededeStatusUniqProcessSpecialJetHammer;
    processes[33] = &g_ftDededeStatusUniqProcessSpecialJetHammer;
    processes[34] = &g_ftDededeStatusUniqProcessSpecialJetHammer;
    processes[35] = &g_ftDededeStatusUniqProcessSpecialJetHammer;
    processes[36] = &g_ftDededeStatusUniqProcessSpecialJetHammer;
    processes[37] = &g_ftDededeStatusUniqProcessSpecialJetHammer;
    processes[38] = &g_ftDededeStatusUniqProcessFinal;
    processes[39] = &g_ftDededeStatusUniqProcessFinal;
    m_moduleAccesser->getStatusModule().addRangeUniqProc(processes, 40);
    // HYPOTHESIS: the common data record points at the fighter's area definitions (+0xb8).
    m_moduleAccesser->getAreaModule().addArea(*reinterpret_cast<soSet<soAreaData>**>(reinterpret_cast<u8*>(m_data) + 0xb8));
}

// The Jet Hammer starts with the model resource of the fighter and the facing.
void ftDedede::onStart(int startKind) {
    m_moduleAccesser->getWorkManageModule().offFlag(0x1200003d);
    m_moduleAccesser->getWorkManageModule().setInt(0, 0x10000042);
    m_moduleAccesser->getWorkManageModule().setInt(-1, 0x10000043);
    m_moduleAccesser->getWorkManageModule().setInt(-1, 0x10000044);
    Fighter::onStart(startKind);
}

bool ftDedede::activeArticle(wnDededeStar* weapon, soModuleAccesser* acc) {
    float lr = acc->getPostureModule().getLr();
    float angle = 20.0f; // BYTES: unused; it puts 20.0 ahead of 0.0 in the constant pool
    int founderTaskId; // BYTES: declared ahead of flip (the register numbers follow the declaration order)
    bool flip;
    Vec3f pos;
    Vec3f offset;
    if (acc->getWorkManageModule().isFlag(0x22000013)) {
        offset.m_x = 0.0f;
        offset.m_y = soValueAccesser::getConstantFloat(acc, 0xfbd, 0);
        offset.m_z = lr * soValueAccesser::getConstantFloat(acc, 0xfbc, 0);
        const char* nodeName = "TopN";
        soModelModule* model = &acc->getModelModule();
        pos = model->getNodeGlobalPosition(model->getNodeId(nodeName), &offset, false, false);
        flip = false;
        acc->getWorkManageModule().offFlag(0x22000013);
    }
    if (acc->getWorkManageModule().isFlag(0x22000014)) {
        offset.m_x = 0.0f;
        offset.m_y = soValueAccesser::getConstantFloat(acc, 0xfbf, 0);
        offset.m_z = lr * soValueAccesser::getConstantFloat(acc, 0xfbe, 0);
        const char* nodeName = "TopN";
        soModelModule* model = &acc->getModelModule();
        pos = model->getNodeGlobalPosition(model->getNodeId(nodeName), &offset, false, false);
        flip = true;
        acc->getWorkManageModule().offFlag(0x22000014);
    }
    soResourceModule& resources = acc->getResourceModule();
    founderTaskId = acc->getStageObject().m_taskId;
    weapon->activate(founderTaskId, resources.getResourceIdAccesser()->getEtcResId(), acc->getTeamModule().getTeam()->getNo(), &pos, 1.0f, 20.0f, flip);
    return false;
}

// HYPOTHESIS: the follower (a Waddle Dee) is generated at a random item position, or at the model's origin offset by the
// parameters when the work flag 0x22000012 is set; the flag 0x1200003d marks that the generation was requested and
// is cleared here. The follower faces left half of the time.
bool ftDedede::activeArticle1(wnDededeJethammer* weapon, soModuleAccesser* acc) {
    soResourceModule& resources = acc->getResourceModule();
    int founderTaskId = acc->getStageObject().m_taskId;
    float lr = acc->getPostureModule().getLr();
    int modelResId = resources.getResourceIdAccesser()->getMdlResId();
    weapon->activate(founderTaskId, modelResId, lr);
    return true;
}

// HYPOTHESIS: the work flags 0x22000013/0x22000014 mark the two throw directions of the Star Spit; the star starts at the
// model node "TopN" moved by the parameter offsets (the second one follows the facing), and the used flag is cleared.
bool ftDedede::activeArticle2(wnDededeFollower* weapon, soModuleAccesser* acc) {
    Fighter& fighter = dynamic_cast<Fighter&>(acc->getStageObject());
    // BYTES: one task id per branch, declared up here in this order (the register numbers follow it).
    int generatedTaskId;
    int founderTaskId;
    if (acc->getWorkManageModule().isFlag(0x1200003d)) {
        int kind = acc->getWorkManageModule().getInt(0x20000006);
        Vec3f pos(0.0f, 0.0f, 0.0f);
        if (acc->getWorkManageModule().isFlag(0x22000012)) {
            Vec3f offset(0.0f, 0.0f, 0.0f);
            if (acc->getSituationModule().getKind() == 2) {
                offset.m_y = soValueAccesser::getConstantFloat(acc, 0xfc8, 0);
                offset.m_z = soValueAccesser::getConstantFloat(acc, 0xfc7, 0) * acc->getPostureModule().getLr();
            } else {
                offset.m_y = soValueAccesser::getConstantFloat(acc, 0xfc6, 0);
                offset.m_z = soValueAccesser::getConstantFloat(acc, 0xfc5, 0) * acc->getPostureModule().getLr();
            }
            pos = acc->getModelModule().getNodeGlobalPosition(0, &offset, true, false);
        } else {
            g_Stage->getRandItemPos(&pos);
        }
        float dir = 1.0f;
        if (randf() < 0.5f) {
            dir = -1.0f;
        }
        acc->getWorkManageModule().offFlag(0x1200003d);
        soResourceModule& resources = acc->getResourceModule();
        generatedTaskId = fighter.m_taskId;
        weapon->activate(generatedTaskId, resources.getResourceIdAccesser()->getEtcResId(), fighter.getOwner()->getTeam(), &pos, dir, kind, true);
        return true;
    } else {
        int kind = acc->getWorkManageModule().getInt(0x20000000);
        soResourceModule& resources = acc->getResourceModule();
        founderTaskId = fighter.m_taskId;
        weapon->activate(founderTaskId, resources.getResourceIdAccesser()->getEtcResId(), fighter.getOwner()->getTeam(), &Vec3f(0.0f, 0.0f, 0.0f), 0.0f, kind, false);
    }
    return true;
}

// The follower is thrown from the model node "RHaveN" at the depth of the ground; the work flag 0x22000014 scales the
// throw speed and 0x22000016 throws it as the final follower.
bool ftDedede::shootArticle(wnDededeFollower* weapon, soModuleAccesser* acc) {
    const char* nodeName = "RHaveN";
    soModelModule* model = &acc->getModelModule();
    Vec3f pos;
    pos = model->getNodeGlobalPosition(model->getNodeId(nodeName), false);
    pos.m_z = acc->getGroundModule().getZ();
    bool isFinal = false;
    if (acc->getWorkManageModule().isFlag(0x22000016)) {
        isFinal = true;
    }
    float speed;
    if (acc->getWorkManageModule().isFlag(0x22000014)) {
        speed = soValueAccesser::getConstantFloat(acc, 0xFAA, 0) * soValueAccesser::getConstantFloat(acc, 0xFAB, 0);
    } else {
        speed = soValueAccesser::getConstantFloat(acc, 0xFAA, 0);
    }
    float value = acc->getWorkManageModule().getFloat(0x21000004);
    weapon->toShoot(&pos, acc->getPostureModule().getLr(), speed, value, isFinal);
    return true;
}


// BYTES: an inline function. Its local static is a weak object at the end of .bss, and the function addresses the guard,
// the object and the destructor registration separately.
inline ftDededeTransactor* ftDededeTransactor::getInstance() {
    static ftDededeTransactor instance;
    return &instance;
}
// MATCH-ONLY: never emitted. The original has the getter here, ahead of every function that calls it, while its local
// static sits at the end of .bss with the weak ones: an inline function first used at this point (the user is gone).
static ftDededeTransactor* ftDededeTransactorFirstUse() { return ftDededeTransactor::getInstance(); }

#pragma push
#pragma opt_dead_assignments off
// Events from the fighter that Dedede inhales and from the followers.
// HYPOTHESIS: statuses 0x112/0x117 are the inhale, 0x119/0x11a the catch, 0x11b-0x126 the held states and 0x128 the spit.
void ftDedede::notifyEventLink(soLinkEventArgs* eventInfo, soModuleAccesser* moduleAccesser, StageObject* stageObj, int unk4) {
    soStatusModule& status = moduleAccesser->getStatusModule();
    status.getStatusKind();
    // HYPOTHESIS: event 0x18 (the throw parameters of the inhaled fighter) has the same layout as the capture event.
    soLinkEventCapture* event = static_cast<soLinkEventCapture*>(eventInfo);
    switch (eventInfo->m_eventKind) {
    case 8:
        if (status.getStatusKind() == 0x112 || status.getStatusKind() == 0x117) {
            float scl = soExternalValueAccesser::getScl(stageObj);
            if (scl <= moduleAccesser->getPostureModule().getScale()) {
                status.changeStatusRequest(0x119, m_moduleAccesser);
                event->m_catchNode = m_moduleAccesser->getModelModule().getCorrectNodeId(300);
                event->_0x4 = true;
            }
            return;
        }
        break;
    case 0x14:
        status.changeStatusRequest(0x11a, m_moduleAccesser);
        break;
    case 9:
        if (status.getStatusKind() >= 0x11b && status.getStatusKind() <= 0x126) {
            static_cast<soCatchModule*>(m_moduleAccesser->m_enumerationStart->m_catchModule)->setSendCutEvent(false);
            static_cast<soCatchModule*>(m_moduleAccesser->m_enumerationStart->m_catchModule)->catchCut(false, true);
            if (moduleAccesser->getSituationModule().getKind() == 0) {
                status.changeStatusRequest(0, m_moduleAccesser);
            } else {
                status.changeStatusRequest(0xe, m_moduleAccesser);
            }
            return;
        }
        if (status.getStatusKind() != 0x119 && status.getStatusKind() != 0x11a && status.getStatusKind() == 0x128) {
            if (moduleAccesser->getWorkManageModule().isFlag(0x22000016)) {
                static_cast<soCatchModule*>(moduleAccesser->m_enumerationStart->m_catchModule)->setSendCutEvent(false);
                static_cast<soCatchModule*>(moduleAccesser->m_enumerationStart->m_catchModule)->catchCut(false, false);
            } else {
                static_cast<soCatchModule*>(m_moduleAccesser->m_enumerationStart->m_catchModule)->setSendCutEvent(false);
                static_cast<soCatchModule*>(m_moduleAccesser->m_enumerationStart->m_catchModule)->catchCut(false, true);
                if (moduleAccesser->getSituationModule().getKind() == 0) {
                    status.changeStatusRequest(0, m_moduleAccesser);
                } else {
                    status.changeStatusRequest(0xe, m_moduleAccesser);
                }
            }
            return;
        }
        break;
    case 0x18:
        moduleAccesser->getWorkManageModule().setFloat(event->m_offsetX, 0x21000006);
        moduleAccesser->getWorkManageModule().setFloat(event->m_offsetY, 0x21000007);
        moduleAccesser->getWorkManageModule().onFlag(0x22000017);
        break;
    case Link::Event_Disconnect_Parent:
        if (unk4 == 1 && dynamic_cast<Weapon&>(*stageObj).soGetSubKind() == 0x33) {
            if (dynamic_cast<wnDededeFollower&>(*stageObj).isFinal()) {
                m_moduleAccesser->getWorkManageModule().subInt(1, 0x10000042);
            } else {
                m_moduleAccesser->getWorkManageModule().subInt(1, 0x10000040);
            }
        }
        break;
    }
    Fighter::notifyEventLink(eventInfo, moduleAccesser, stageObj, unk4);
}
#pragma pop

// The removal of an article goes straight to the stage object.
void ftDedede::notifyArticleEventRemove(int unk1, int* unk2) { StageObject::notifyArticleEventRemove(unk1, unk2); }

void ftDedede::notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser) {
    switch (statusKind) {
    case 0x115: {
        soLinkEventArgs eventArgs(0x83a);
        moduleAccesser->getLinkModule().sendEventNodes(1, eventArgs, 0);
        break;
    }
    case 0x12f: {
        soLinkEventArgs eventArgs(0x83b);
        moduleAccesser->getLinkModule().sendEventNodes(1, eventArgs, 0);
        break;
    }
    case 0x130: {
        soLinkEventArgs eventArgs(0x83c);
        moduleAccesser->getLinkModule().sendEventNodes(1, eventArgs, 0);
        break;
    }
    case 0x131: {
        soLinkEventArgs eventArgs(0x83d);
        moduleAccesser->getLinkModule().sendEventNodes(1, eventArgs, 0);
        break;
    }
    case 0x132: {
        soLinkEventArgs eventArgs(0x83e);
        moduleAccesser->getLinkModule().sendEventNodes(1, eventArgs, 0);
        break;
    }
    case 0x133: {
        soLinkEventArgs eventArgs(0x83f);
        moduleAccesser->getLinkModule().sendEventNodes(1, eventArgs, 0);
        break;
    }
    case 0x134: {
        soLinkEventArgs eventArgs(0x840);
        moduleAccesser->getLinkModule().sendEventNodes(1, eventArgs, 0);
        break;
    }
    case 0x135: {
        soLinkEventArgs eventArgs(0x841);
        moduleAccesser->getLinkModule().sendEventNodes(1, eventArgs, 0);
        break;
    }
    case 0x136: {
        soLinkEventArgs eventArgs(0x842);
        moduleAccesser->getLinkModule().sendEventNodes(1, eventArgs, 0);
        break;
    }
    case 0x137: {
        soLinkEventArgs eventArgs(0x843);
        moduleAccesser->getLinkModule().sendEventNodes(1, eventArgs, 0);
        break;
    }
    }
    switch (prevStatusKind) {
    case 0x116:
    case 0x138:
    case 0x139:
        if (statusKind != 0x138 && statusKind != 0x139) {
            soLinkEventArgs eventArgs(0x83c);
            moduleAccesser->getLinkModule().sendEventNodes(-1, eventArgs, 0);
        }
        break;
    }
    Fighter::notifyEventChangeStatus(statusKind, prevStatusKind, statusData, moduleAccesser);
}

void ftDedede::notifyEventChangeSituation(SituationKind kind, SituationKind prevKind, soModuleAccesser* moduleAccesser) {
    switch (moduleAccesser->getStatusModule().getStatusKind()) {
    case 0x113:
    case 0x129:
        if (kind == 0) {
            soLinkEventArgs eventArgs(0x838);
            moduleAccesser->getLinkModule().sendEventNodes(1, eventArgs, 0);
        } else {
            soLinkEventArgs eventArgs(0x839);
            moduleAccesser->getLinkModule().sendEventNodes(1, eventArgs, 0);
        }
        break;
    case 0x115:
    case 0x12F:
    case 0x130:
    case 0x131:
    case 0x132:
    case 0x133:
    case 0x134:
    case 0x135:
    case 0x136:
    case 0x137:
        if (kind == 0) {
            soLinkEventArgs eventArgs(0x838);
            moduleAccesser->getLinkModule().sendEventNodes(1, eventArgs, 0);
        } else {
            soLinkEventArgs eventArgs(0x839);
            moduleAccesser->getLinkModule().sendEventNodes(1, eventArgs, 0);
        }
        break;
    }
    Fighter::notifyEventChangeSituation(kind, prevKind, moduleAccesser);
}

void ftDedede::notifyEventCollisionSearch(soCollisionLog* collisionLog, soModuleAccesser* moduleAccesser) {
    ftDededeTransactor::getInstance()->notifyEventCollisionSearch(collisionLog, moduleAccesser);
    Fighter::notifyEventCollisionSearch(collisionLog, moduleAccesser);
}

bool ftDedede::notifyEventCollisionSearchCheck() {
    if (ftDededeTransactor::getInstance()->notifyEventCollisionSearchCheck(m_moduleAccesser) == true) {
        return true;
    }
    return Fighter::notifyEventCollisionSearchCheck();
}

// ---- the article mediator -------------------------------------------------------------------------------------------
// Slots: 0 Star, 1 Jethammer, 2 Starmissile, 3 WaddledooBeam, 4 Follower (the rest are unused).
#define FT_DEDEDE_UNUSED_SLOTS(value) \
    WN_ARTICLE_UNUSED_SLOT(5, value) WN_ARTICLE_UNUSED_SLOT(6, value) WN_ARTICLE_UNUSED_SLOT(7, value) \
    WN_ARTICLE_UNUSED_SLOT(8, value) WN_ARTICLE_UNUSED_SLOT(9, value) WN_ARTICLE_UNUSED_SLOT(10, value) \
    WN_ARTICLE_UNUSED_SLOT(11, value) WN_ARTICLE_UNUSED_SLOT(12, value) WN_ARTICLE_UNUSED_SLOT(13, value) \
    WN_ARTICLE_UNUSED_SLOT(14, value) WN_ARTICLE_UNUSED_SLOT(15, value) WN_ARTICLE_UNUSED_SLOT(16, value)

template <class W> struct ftDededeArticleActivator;
template <> struct ftDededeArticleActivator<wnDededeStar> {
    static bool activate(wnDededeStar* weapon, soModuleAccesser* acc) { return ftDedede::activeArticle(weapon, acc); }
};
template <> struct ftDededeArticleActivator<wnDededeJethammer> {
    static bool activate(wnDededeJethammer* weapon, soModuleAccesser* acc) { return ftDedede::activeArticle1(weapon, acc); }
};
template <> struct ftDededeArticleActivator<wnDededeStarmissile> {
    static bool activate(wnDededeStarmissile* weapon, soModuleAccesser* acc) {
        u32 etcResId = acc->getResourceModule().getResourceIdAccesser()->getEtcResId();
        return ftDededeTransactor::getInstance()->activeArticle(weapon, acc, etcResId);
    }
};
template <> struct ftDededeArticleActivator<wnDededeWaddledooBeam> {
    static bool activate(wnDededeWaddledooBeam* weapon, soModuleAccesser* acc) { return wnDededeFollower::activeArticle(weapon, acc); }
};
template <> struct ftDededeArticleActivator<wnDededeFollower> {
    static bool activate(wnDededeFollower* weapon, soModuleAccesser* acc) { return ftDedede::activeArticle2(weapon, acc); }
};

template <int S, int L>
inline bool ftDededeShootSlot1(soArticle* article, const soIntToType<S>&, const soIntToType<L>&) {
    (void)dynamic_cast<wnDededeJethammer&>(*article);
    return false;
}

template <int S, int L>
inline bool ftDededeShootSlot4(soModuleAccesser* acc, soArticle* article, const soIntToType<S>&, const soIntToType<L>&) {
    return ftDedede::shootArticle(&dynamic_cast<wnDededeFollower&>(*article), acc);
}

// Defined in the order of the original code.
template <class AssignmentList, class KindInfo, class Extra>
soArticle* soArticleMediatorImpl<ftDededeArticleList, AssignmentList, KindInfo, Extra>::generate(s32 articleId, soModuleAccesser* acc) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerate<ftDededeArticleActivator<wnDededeStar> >(static_cast<ftDededeStarLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerate<ftDededeArticleActivator<wnDededeJethammer> >(static_cast<ftDededeJethammerLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotGenerate<ftDededeArticleActivator<wnDededeStarmissile> >(static_cast<ftDededeStarmissileLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 3: return wnArticleSlotGenerate<ftDededeArticleActivator<wnDededeWaddledooBeam> >(static_cast<ftDededeWaddledooBeamLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 4: return wnArticleSlotGenerate<ftDededeArticleActivator<wnDededeFollower> >(static_cast<ftDededeFollowerLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    FT_DEDEDE_UNUSED_SLOTS(wnGetNullArticle())
    default: return wnGetNullArticle();
    }
}

template <class AssignmentList, class KindInfo, class Extra>
bool soArticleMediatorImpl<ftDededeArticleList, AssignmentList, KindInfo, Extra>::isGeneratable(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return isGeneratableSlot<ftDededeStarLevel>(WN_ARTICLE_SLOT_TAGS);
    case 1: return isGeneratableSlot<ftDededeJethammerLevel>(WN_ARTICLE_SLOT_TAGS);
    case 2: return isGeneratableSlot<ftDededeStarmissileLevel>(WN_ARTICLE_SLOT_TAGS);
    case 3: return isGeneratableSlot<ftDededeWaddledooBeamLevel>(WN_ARTICLE_SLOT_TAGS);
    case 4: return isGeneratableSlot<ftDededeFollowerLevel>(WN_ARTICLE_SLOT_TAGS);
    FT_DEDEDE_UNUSED_SLOTS(false)
    default: return false;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftDededeArticleList, AssignmentList, KindInfo, Extra>::getActiveNum(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return getActiveNumSlot<ftDededeStarLevel>(WN_ARTICLE_SLOT_TAGS);
    case 1: return getActiveNumSlot<ftDededeJethammerLevel>(WN_ARTICLE_SLOT_TAGS);
    case 2: return getActiveNumSlot<ftDededeStarmissileLevel>(WN_ARTICLE_SLOT_TAGS);
    case 3: return getActiveNumSlot<ftDededeWaddledooBeamLevel>(WN_ARTICLE_SLOT_TAGS);
    case 4: return getActiveNumSlot<ftDededeFollowerLevel>(WN_ARTICLE_SLOT_TAGS);
    FT_DEDEDE_UNUSED_SLOTS(0)
    default: return 0;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftDededeArticleList, AssignmentList, KindInfo, Extra>::getGenerateMaxNum(s32 articleId) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerateMaxNum(2, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    case 3: return wnArticleSlotGenerateMaxNum(4, WN_ARTICLE_SLOT_TAGS);
    case 4: return wnArticleSlotGenerateMaxNum(19, WN_ARTICLE_SLOT_TAGS);
    FT_DEDEDE_UNUSED_SLOTS(0)
    default: return 0;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
bool soArticleMediatorImpl<ftDededeArticleList, AssignmentList, KindInfo, Extra>::shoot(soModuleAccesser* acc, soArticle* article) {
    switch (article->getArticleId()) {
    case 0: return shootSlot<wnDededeStar>(article, WN_ARTICLE_SLOT_TAGS);
    case 1: return ftDededeShootSlot1(article, WN_ARTICLE_SLOT_TAGS);
    case 2: return shootSlot<wnDededeStarmissile>(article, WN_ARTICLE_SLOT_TAGS);
    case 3: return shootSlot<wnDededeWaddledooBeam>(article, WN_ARTICLE_SLOT_TAGS);
    case 4: return ftDededeShootSlot4(acc, article, WN_ARTICLE_SLOT_TAGS);
    FT_DEDEDE_UNUSED_SLOTS(true)
    default: return false;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
void soArticleMediatorImpl<ftDededeArticleList, AssignmentList, KindInfo, Extra>::deactivate() {
    m_pools.deactivate();
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftDededeArticleList, AssignmentList, KindInfo, Extra>::getMediateNum() { return 5; }

template <class AssignmentList, class KindInfo, class Extra>
void soArticleMediatorImpl<ftDededeArticleList, AssignmentList, KindInfo, Extra>::setAutoRecycle(bool enabled) { m_autoRecycle = enabled; }
