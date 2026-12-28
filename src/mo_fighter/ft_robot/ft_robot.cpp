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
#define FT_SOUND_GENERATOR_DTOR_NOINLINE
#define SO_ARRAY_SPLIT_VECTOR_CTOR
#define FT_MODULE_ACCESSER_BUILDER_BASE_BUILD_DATA // BYTES: the original pool keeps 20.0f from the weak getSlopeAngleLimit copy the linker drops (ft/builder/ft_module_accesser_builder.h)
#define FT_BUILDER_HELPERS_WEAK // BYTES: the builder helpers are weak copies inside the destructor tree (ft/builder/ft_builder_noinline.h)
// The article pools, the kinetic mediator and the team and kinetic module destructors in the original's form (RTTI names,
// weak copies): wn/wn_article_pool.h, ft/builder/ft_builder_kinetic.h, so/team/so_team.h, so/kinetic/so_kinetic_module_impl.h.
#define WN_ARTICLE_POOL_INSTANCE_NAMES
#define SO_ARRAY_LINE_HIERARCHY_RENAMED
#define FT_KINETIC_MEDIATOR_TEMPLATE_NAME
#define SO_LINE_INVERT_HIERARCHY_IMPLICIT_DTOR
#define FT_KINETIC_MEDIATOR_T_TEMPLATE_NAME
#define FT_KINETIC_MEDIATOR_T_OUT_OF_CLASS
#define SO_LINE_INVERT_HIERARCHY_CLEAR_SPEED
#define FT_ARTICLE_KIND_INFO ftRobotArticleKindInfo
#define FT_WEAK_KINETIC_ENERGY_DTOR
#define FT_FIGHTER_ANIMCMD_LONG
#define WN_WEAPON_ANIMCMD_LONG
#define SO_KINETIC_ENERGY_INLINE_CTOR
#define SO_KINETIC_ENERGY_ABSTRACT
#define FT_KINETIC_IMPL_DTOR_INLINE
#define SO_STATUS_KINETIC_SLOT // the articles: an empty slot between the status and kinetic builders (ft_module_accesser_builder.h)
#define MT_VEC3F_CTOR_NOINLINE
#define SO_ARTICLE_CHECK_ACTIVATE
#define WN_ARTICLE_COUNT_CHECK_ACTIVATE
#define FT_LINK_ORDER // BYTES: the shared headers in the form that gives the order of the original (ft/builder/ft_class_order.h)
#include <ft/ft_event_unit_instance.h> // before the event system headers (ft/ft_manager.h is included below)
#include <ft/builder/ft_class_order.h>
#include <ft/builder/ft_dol_array_list.h>
#include <ft/robot/ft_robot.h>
// BYTES: the original REL keeps the parameter accesser's weak copies (Ex setup and destructor) that nothing references.
#pragma force_active on
#include <ft/robot/ft_robot_extend_param_accesser.h>
#pragma force_active reset
// The team destructor is a weak copy of the unit (declared never_inline in ft/ft_team.h).
inline ftTeam::~ftTeam() { }
#include <ft/ft_class_info_impl.h>
#include <ft/ft_manager.h>
#include <ft/builder/ft_builder_article.h>
#include <it/it_gen_archive.h>
#pragma dont_inline off // it/it_gen_archive.h leaves dont_inline on for everything parsed after it
#include <so/so_value_accesser.h>
#include <it/it_manager.h>
#include <so/so_slow.h>
#include <so/so_module_hyp.h>
#include <so/so_singleton_holder.h>
#include <so/link/so_link_event_presenter.h>
#include <mt/mt_prng.h>
#include <ft/ft_owner.h>
#include <ft/ft_resource_id_accesser_impl.h>
#include <ft/robot/ft_robot_link_event.h>
#include <ft/robot/ft_robot_status_uniq_process_special_arm_spin.h>
#include <ft/robot/ft_robot_status_uniq_process_final.h>
#include <ft/robot/ft_robot_status_uniq_process_special_beam.h>
#include <ft/robot/ft_robot_status_uniq_process_special_burner.h>
#include <ft/robot/ft_robot_status_uniq_process_special_burner_attack.h>
#include <ft/robot/ft_robot_status_uniq_process_special_burner_start.h>
#include <ft/robot/ft_robot_status_uniq_process_special_gyro.h>
#include <ft/robot/ft_robot_transactor.h>

// The fighter owns the shared out-of-line kinetic teardown.
#undef WN_ARTICLE_NATIVE_BUILDERS
#define FT_BC ftRobotBuildConfig
#include <ft/builder/ft_builder_noinline.h>
// The articles' sound builder inlines this empty destructor (same form as ft_fox.cpp).
inline soSound3dGeneratorAccesserImpl::~soSound3dGeneratorAccesserImpl() { }

inline soStatusModuleImpl::~soStatusModuleImpl() { }

// ftManager::setParamPattern selects the shared parameter-table variation.
extern int g_soValueVariation;
inline int soValueAccesser::getValueVariation() { return g_soValueVariation; }

// MATCH-ONLY: never emitted. The original writes ftClassInfo's type information with the class vtables, ahead of everything
// else; some inline function of the original header uses it (a cast is the only use found that has this effect).
static inline ftClassInfo* ftRobotNameClassInfo(soNullable* info) { return dynamic_cast<ftClassInfo*>(info); }

// MATCH-ONLY: an inline function in a header of the original casts a stage object to the article class; the cast puts the type
// names of the article among the first data of the unit (link order).
static inline Weapon& ftRobotArticleOwner(StageObject& object) { return dynamic_cast<Weapon&>(object); }

ftRobotExtendParamAccesser g_ftRobotExtendParamAccesser;

// HYPOTHESIS: item generation sheets of the fighter kind (level 0 and 1) that the TU keeps as records.
itGenSheetKind g_ftRobotGenSheetKind0(static_cast<Stages::srStageKind>(0xff), 0);
itGenSheetKind g_ftRobotGenSheetKind1(static_cast<Stages::srStageKind>(0xff), 1);

ftClassInfoImpl<Fighter_Robot, ftRobot> g_ftClassInfoRobot;

// ---- the article holders --------------------------------------------------------------------------------------------
// Every article is built from the data of the fighter kind; the data lookup is called in the argument list, after the
// descriptor (as in ft_fox.cpp).
#define FT_ROBOT_ARTICLE_HOLDER(W, ID, GETTER) \
    template <> inline wnInstanceHolder<W, FT_ARTICLE_KIND_INFO, soIntToType<ID> >::wnInstanceHolder(soModuleAccesser* acc) : \
        m_instance(ID, ftRobotArticleBuildInfoRef(ftRobotArticleKind(), &acc->getHeapModule()), \
                   reinterpret_cast<const ftRobotArticleDataAccesser*>(&g_ftCommonDataAccesser)->GETTER( \
                       static_cast<ftKind>(ftRobotArticleKind().getSubKind()), &ftArticleDataFlags().get().resourceGroup)) { }

FT_ROBOT_ARTICLE_HOLDER(wnRobotGyro, 0, getGyroData)
FT_ROBOT_ARTICLE_HOLDER(wnRobotBeam, 1, getBeamData)
FT_ROBOT_ARTICLE_HOLDER(wnRobotGyroHolder, 2, getGyroHolderData)
FT_ROBOT_ARTICLE_HOLDER(wnRobotFinalBeam, 3, getFinalBeamData)

ftRobot::ftRobot(s32 entryId,
                 Heaps::HeapType instHeap,
                 Heaps::HeapType nwModelInstHeap,
                 Heaps::HeapType nwMotionInstHeap) :
    ftFighterBuilder<ftRobotBuildConfig>(entryId,
                                        Fighter_Robot,
                                        instHeap,
                                        nwModelInstHeap,
                                        nwMotionInstHeap) {
    m_commonData = g_ftCommonDataAccesser.getData(Fighter_Robot);
    // Register the character-specific status processes in action order (index 6 is unused).
    soStatusUniqProcess* processes[12] = {0};
    processes[0] = &g_ftRobotStatusUniqProcessSpecialBeam;
    processes[1] = &g_ftRobotStatusUniqProcessSpecialArmSpin;
    processes[2] = &g_ftRobotStatusUniqProcessSpecialBurnerStart;
    processes[3] = &g_ftRobotStatusUniqProcessSpecialGyro;
    processes[4] = &g_ftRobotStatusUniqProcessFinal;
    processes[5] = &g_ftRobotStatusUniqProcessSpecialArmSpin;
    processes[7] = &g_ftRobotStatusUniqProcessSpecialBurner;
    processes[8] = &g_ftRobotStatusUniqProcessSpecialBurnerAttack;
    processes[9] = &g_ftRobotStatusUniqProcessSpecialGyro;
    processes[10] = &g_ftRobotStatusUniqProcessSpecialGyro;
    processes[11] = &g_ftRobotStatusUniqProcessSpecialGyro;
    m_moduleAccesser->getStatusModule().addRangeUniqProc(processes, 12);

    // HYPOTHESIS: the common data record points at the reflector shape groups (+0xb0); group index 2 is the one added.
    soCollisionReflectorGroupData* reflectors = *reinterpret_cast<soCollisionReflectorGroupData**>(reinterpret_cast<u8*>(m_commonData) + 0xb0);
    m_moduleAccesser->getCollisionReflectorModule().add(reflectors, 2);
    m_moduleAccesser->getCollisionReflectorModule().setStatus(0, 0, 2);
    getPhysicsModule(m_moduleAccesser).unk54(0);
    static_cast<soSlopeModule*>(m_moduleAccesser->m_enumerationStart->m_slopeModule)->setPartNode(0x5D);
    static_cast<soSlopeModule*>(m_moduleAccesser->m_enumerationStart->m_slopeModule)->setInvalidStatus(6);
}

// ---- the fighter ---------------------------------------------------------------------------------------------------
// Work variables (HYPOTHESIS names, from how the statuses and this class use them):
//   float 0x11000015  Robo Burner fuel (refills on the ground)
//   int   0x10000042  frames left of the Final Smash   int 0x10000043  frames until the next beam volley
//   int   0x10000044  generation counter handed to the beam articles
//   flag  0x12000040  the arm spin partial animation has to be restarted when landing
//   flag  0x12000041  that partial animation is running
//   flag  0x12000042  the Final Smash is active   0x12000043  its beams are firing   0x12000045  volley pending
//   flag  0x12000046  the Final Smash music/camera cue was started   0x12000047  Robo Beam charge does not recover

void ftRobot::onActivate() {
    m_moduleAccesser->getWorkManageModule().setInt(0, 0x10000044);
}

static soGenerateArticleManageModule& ftRobotGetArticleModule(soModuleAccesser* acc) {
    return *static_cast<soGenerateArticleManageModule*>(acc->m_enumerationStart->m_generateArticleManageModule);
}

void ftRobot::onDeactivate() {
    itManager* items;
    int taskId = m_moduleAccesser->getStageObject().m_taskId;
    items = itManager::getInstance();
    // Remove every item created by this fighter, including its launched Gyro.
    items->removeItem1(taskId);
}

void ftRobot::onStart(int param) {
    m_moduleAccesser->getWorkManageModule().offFlag(0x12000040);
    m_moduleAccesser->getWorkManageModule().offFlag(0x12000041);
    m_moduleAccesser->getWorkManageModule().setFloat(soValueAccesser::getConstantFloat(m_moduleAccesser, 0xfbf, 0), 0x11000015);
    m_moduleAccesser->getWorkManageModule().setFloat(0.0f, 0x11000014);
    m_moduleAccesser->getWorkManageModule().offFlag(0x12000042);
    m_moduleAccesser->getWorkManageModule().offFlag(0x12000043);
    m_moduleAccesser->getWorkManageModule().offFlag(0x12000045);
    m_moduleAccesser->getWorkManageModule().setInt(0, 0x10000042);
    m_moduleAccesser->getWorkManageModule().setInt(0, 0x10000043);
    ftRobotGetArticleModule(m_moduleAccesser).removeExist(3, 0);
    m_moduleAccesser->getWorkManageModule().offFlag(0x12000046);
    Fighter::onStart(param);
    m_moduleAccesser->getMotionModule().removePartialAnimChr(2);
    soSingletonHolder<ftRobotTransactor>::getInstance()->initTransact(m_moduleAccesser);
    m_moduleAccesser->getEffectModule().removeCommon(0x1a);
    m_moduleAccesser->getEffectModule().removeCommon(0x26);
    m_moduleAccesser->getEffectModule().removeCommon(0x25);
    if ((u32)(param - 4) <= 1) {
        m_moduleAccesser->getWorkManageModule().onFlag(0x12000047);
    } else {
        m_moduleAccesser->getWorkManageModule().offFlag(0x12000047);
    }
}

void ftRobot::processUpdate() {
    soModuleAccesser* acc = m_moduleAccesser;
    if (soSlow::getInstance()->isEstimate() == 1 && acc->getStopModule().isStop() == 0 && acc->getSlowModule().isSkip() == 0) {
        if (!acc->getWorkManageModule().isFlag(0x12000042)) {
            soSingletonHolder<ftRobotTransactor>::getInstance()->processUpdateSpecialNTransact(acc);
        }
        updateSpecialHi(acc);
    }
    Fighter::processUpdate();
}

void ftRobot::processFixPosition() {
    soModuleAccesser* acc = m_moduleAccesser;
    if (soSlow::getInstance()->isAdjust() == 1 && acc->getStopModule().isStop() == 0) {
        if (acc->getSlowModule().isSkip() == 0) {
            if (acc->getWorkManageModule().isFlag(0x12000042)) {
                updateFinal(acc);
            }
            soSingletonHolder<ftRobotTransactor>::getInstance()->processUpdateEffectTransact(acc);
        }
        if (m_moduleAccesser->getWorkManageModule().isFlag(0x12000041) && m_moduleAccesser->getMotionModule().isEndPartial(2)) {
            m_moduleAccesser->getMotionModule().removePartialAnimChr(2);
            m_moduleAccesser->getWorkManageModule().offFlag(0x12000041);
        }
    }
    Fighter::processFixPosition();
}

void ftRobot::notifyEventCollisionAttackFighter(soCollisionLog* collisionLog, soModuleAccesser* acc) {
    if (acc->getStatusModule().getStatusKind() == 0x113) {
        g_ftRobotStatusUniqProcessSpecialArmSpin.setEventCollisionAttack(acc);
    }
}

void ftRobot::notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* acc) {
    if (acc->getWorkManageModule().isFlag(0x12000042)) {
        const soModuleEnumeration* modules = acc->m_enumerationStart;
        soGenerateArticleManageModule& articles = *static_cast<soGenerateArticleManageModule*>(modules->m_generateArticleManageModule);
        modules->m_collisionHitModule->setWhole(2, 0);
        // Damage, capture and related interruptions remove the Final Smash beam.
        switch (statusKind) {
        case 0x3d:
        case 0x3e:
        case 0x3f:
        case 0x40:
        case 0x41:
        case 0x42:
        case 0x43:
        case 0x44:
        case 0x45:
        case 0x46:
        case 0x47:
        case 0x48:
        case 0x49:
        case 0x5c:
        case 0x5d:
        case 0x5e:
        case 0x6e:
        case 0x6f:
        case 0x70:
        case 0xbd:
        case 0xcc:
        case 0xcd:
        case 0xce:
        case 0xcf:
        case 0xd0:
        case 0xd1:
        case 0xd2:
        case 0xd3:
        case 0xd4:
        case 0xd5:
        case 0xd6:
        case 0xd7:
        case 0xd8:
        case 0xd9:
        case 0xda:
        case 0xdb:
        case 0xe6:
        case 0xe7:
        case 0xe8:
        case 0xe9:
        case 0xea:
        case 0xeb:
        case 0xec:
        case 0xed:
        case 0xee:
        case 0xef:
        case 0xf0:
            articles.removeExist(3, 0);
            acc->getControllerModule().stopRumbleKind(2, 8);
            break;
        default:
            if (articles.isGeneratable(3)) {
                soArticle* beam = articles.generate(3, false, false);
                if (!beam->isNull()) {
                    articles.entry(beam);
                }
            }
            break;
        }
    }
    Fighter::notifyEventChangeStatus(statusKind, prevStatusKind, statusData, acc);
}

// While the gyro is out the arms keep the "holding" animation; landing starts the partial animation of the second hand.
void ftRobot::notifyEventChangeSituation(SituationKind kind, SituationKind prevKind, soModuleAccesser* acc) {
    switch (acc->getStatusModule().getStatusKind()) {
    case 0x115:
    case 0x11b:
    case 0x11c:
    case 0x11d:
        if (kind == 2) {
            ftRobotGyroLinkEvent event(0x83d);
            acc->getLinkModule().sendEventNodes(-1, event, 0);
        } else {
            ftRobotGyroLinkEvent event(0x83c);
            acc->getLinkModule().sendEventNodes(-1, event, 0);
        }
        break;
    }
    if (acc->getWorkManageModule().isFlag(0x12000040) && kind == 0) {
        m_moduleAccesser->getMotionModule().removePartialAnimChr(2);
        acc->getMotionModule().addPartialAnimChr(2, 0x1d9, 0x60, 0, 0.0f, 1.0f, 0);
        acc->getWorkManageModule().offFlag(0x12000040);
        acc->getWorkManageModule().onFlag(0x12000041);
    }
    Fighter::notifyEventChangeSituation(kind, prevKind, acc);
}

void ftRobot::notifyEventOnDamage(soDamage* damage, bool flag, soModuleAccesser* acc) {
    Fighter::notifyEventOnDamage(damage, flag, acc);
}

bool ftRobot::activeArticle(wnRobotGyro* weapon, soModuleAccesser* acc) {
    Fighter& founder = dynamic_cast<Fighter&>(*acc->m_stageObject);
    const soModuleEnumeration* modules = acc->m_enumerationStart;
    soPostureModule& posture = *modules->m_postureModule;
    soResourceModule& resources = *modules->m_resourceModule;
    s32 founderTaskId = founder.m_taskId;
    weapon->activate(founderTaskId, resources.getResourceIdAccesser()->getMdlResId(),
                     founder.getOwner()->getTeam(), Vec3f(0.0f, 0.0f, 0.0f),
                     posture.getLr(), modules->m_workManageModule->getFloat(0x11000014));
    return true;
}

// The SDK's team module is opaque. Only these observed virtual slots are used;
// neither view is constructed, and no fields or replacement vtables are emitted.
class ftRobotTeamAbiView {
public:
    virtual ~ftRobotTeamAbiView();
    virtual void reserved0C();
    virtual s32 getTeam(); // +0x10
};
class ftRobotTeamModuleAbiView {
public:
    virtual ~ftRobotTeamModuleAbiView();
    virtual void reserved0C();
    virtual ftRobotTeamAbiView* getTeam(); // +0x10
};

bool ftRobot::activeArticle(wnRobotGyroHolder* weapon, soModuleAccesser* acc) {
    Fighter& founder = dynamic_cast<Fighter&>(*acc->m_stageObject);
    (void)founder.getOwner()->getFighterColor();
    const soModuleEnumeration* modules = acc->m_enumerationStart;
    soPostureModule& posture = *modules->m_postureModule;
    void* teamModule = modules->m_teamModule;
    soResourceModule& resources = *modules->m_resourceModule;
    s32 founderTaskId = acc->m_stageObject->m_taskId;
    weapon->activate(founderTaskId, resources.getResourceIdAccesser()->getMdlResId(),
                     reinterpret_cast<ftRobotTeamModuleAbiView*>(teamModule)->getTeam()->getTeam(),
                     posture.getLr(), Vec3f(0.0f, 0.0f, 0.0f),
                     modules->m_situationModule->getKind());
    return true;
}

bool ftRobot::activeArticle(wnRobotFinalBeam* weapon, soModuleAccesser* acc) {
    float lr = acc->getPostureModule().getLr();
    Vec3f position(0.0f, 0.0f, 0.0f);
    s32 selection = 0;
    if (soValueAccesser::getConstantInt(acc, 0x5DCB, 0) > 1) {
        selection = randi(soValueAccesser::getConstantInt(acc, 0x5DCB, 0));
        if (selection == 0 || selection == 2) {
            acc->getControllerModule().setRumble(2, 0, false, 8);
        }
    }
    soTeamModule& teamModule = acc->getTeamModule();
    soResourceModule& resources = acc->getResourceModule();
    s32 founderTaskId = acc->getStageObject().getTaskId();
    weapon->activate(founderTaskId, resources.getResourceIdAccesser()->getEtcResId(),
                     teamModule.getTeam()->getNo(),
                     &position, lr, soValueAccesser::getConstantInt(acc, 0x5DCB, 0), selection);
    return true;
}

void ftRobot::notifyEventLink(soLinkEventArgs* eventInfo, soModuleAccesser* acc, StageObject* object, int unk4) {
    switch (eventInfo->m_eventKind) {
    case 0x456:
        if (acc->getWorkManageModule().isFlag(0x12000042)) {
            acc->getControllerModule().setRumble(0xe, 0, false, 8);
        }
        break;
    }
    Fighter::notifyEventLink(eventInfo, acc, object, unk4);
}

void ftRobot::notifyArticleEventRemove(int unk1, int* unk2) {
    StageObject::notifyArticleEventRemove(unk1, unk2);
}

// The Robo Burner fuel refills while standing on the ground.
void ftRobot::updateSpecialHi(soModuleAccesser* acc) {
    if (acc->getSituationModule().getKind() == 0) {
        if (acc->getWorkManageModule().getFloat(0x11000015) < soValueAccesser::getConstantFloat(acc, 0xfbf, 0)) {
            acc->getWorkManageModule().addFloat(soValueAccesser::getConstantFloat(acc, 0xfcc, 0), 0x11000015);
        }
    }
}

// Final Smash (Diffusion Beam) driver, run every frame while flag 0x12000042 is set: R.O.B. is invincible, the beam
// article is started once the opening animation raises flag 0x12000044, then the volleys follow until the timer
// (int 0x10000042) runs out.
void ftRobot::updateFinal(soModuleAccesser* acc) {
    soGenerateArticleManageModule& articles = acc->getGenerateArticleManageModule();
    acc->getDamageModule().setReactionMul(soValueAccesser::getConstantFloat(acc, 0xfd4, 0));
    acc->getCollisionHitModule().setWhole(2, 0);
    if (acc->getWorkManageModule().isFlag(0x12000043) && acc->getWorkManageModule().getInt(0x10000042) > 0) {
        acc->getWorkManageModule().subInt(1, 0x10000042);
        soWorkManageModule& timerWork = acc->getWorkManageModule();
        int cueFrames = soValueAccesser::getConstantInt(acc, 0x5dca, 0);
        if (timerWork.getInt(0x10000042) <= cueFrames && !acc->getWorkManageModule().isFlag(0x12000046)) {
            acc->getWorkManageModule().onFlag(0x12000046);
            acc->getEffectModule().reqCommon(0x25, 0.0f);
        }
        if (acc->getWorkManageModule().getInt(0x10000042) == 0) {
            acc->getWorkManageModule().offFlag(0x12000042);
            acc->getWorkManageModule().offFlag(0x12000043);
            acc->getWorkManageModule().offFlag(0x12000045);
            articles.removeExist(3, 0);
            acc->getCollisionHitModule().setWhole(0, 0);
            acc->getEffectModule().removeCommon(0x26);
            acc->getEffectModule().removeCommon(0x25);
            endFinal(true, true, false);
            acc->getControllerModule().stopRumbleKind(2, 8);
        } else if (acc->getWorkManageModule().getInt(0x10000042) == 1) {
            ftRobotGyroLinkEvent event(0x838);
            acc->getLinkModule().sendEventNodes(1, event, 0);
        }
    }
    if (acc->getWorkManageModule().isFlag(0x12000044)) {
        soArticle* beam = articles.generate(3, false, false);
        if (!beam->isNull()) {
            articles.entry(beam);
        }
        acc->getWorkManageModule().offFlag(0x12000044);
        acc->getWorkManageModule().onFlag(0x12000045);
    }
    if (acc->getWorkManageModule().isFlag(0x12000045) && soValueAccesser::getConstantInt(acc, 0x5dcb, 0) > 1) {
        acc->getWorkManageModule().subInt(1, 0x10000043);
        if (acc->getWorkManageModule().getInt(0x10000043) <= 0) {
            ftRobotFinalLinkEvent event(0x839);
            acc->getLinkModule().sendEventNodes(1, event, 0);
            acc->getControllerModule().stopRumbleKind(2, 8);
            if (event.result != 1) {
                acc->getControllerModule().setRumble(2, 0, false, 8);
            }
            m_moduleAccesser->getWorkManageModule().setInt(soValueAccesser::getConstantInt(acc, 0x5dcc, 0), 0x10000043);
        }
    }
}

// HYPOTHESIS: a motion whose data has flag 8 set makes the physics module run its slot 0x4c with 1.
void ftRobot::notifyEventChangeMotion(int motionKind, int prevMotionKind, void* motionData, soModuleAccesser* acc) {
    soMotionEventObserver::notifyEventChangeMotion(motionKind, prevMotionKind, motionData, acc);
    if (static_cast<u8*>(motionData)[1] & 0x8) {
        getPhysicsModule(m_moduleAccesser).unk4C(1);
    }
}

// HYPOTHESIS: layout of the seal record: a kind and a float amount.
struct ftRobotSealInfo {
    s32 kind;
    float amount;
};

void ftRobot::analyzeSeal(void* sealInfo) {
    ftRobotSealInfo* info = static_cast<ftRobotSealInfo*>(sealInfo);
    if (info->kind == 0x3f) {
        s32 generation = (s32)(info->amount / 2.0f);
        m_moduleAccesser->getWorkManageModule().setInt(generation, 0x10000044);
    }
}

bool ftRobot::notifyEventAnimCmd(acAnimCmd* cmd, soModuleAccesser* acc, s32 index) {
    bool result;
    s8 group = cmd->getGroup();
    if (!isObserv(group)) {
        result = false;
    } else {
        switch (cmd->getType()) {
        case ')':
            acc->getVisibilityModule().set(0, 1);
            result = true;
            break;
        default:
            result = Fighter::notifyEventAnimCmd(cmd, acc, index);
            break;
        }
    }
    return result;
}

// ---- the article mediator -------------------------------------------------------------------------------------------
// Slots: 0 Gyro, 1 Beam, 2 GyroHolder, 3 FinalBeam (the rest are unused).

#define FT_ROBOT_UNUSED_SLOTS(value) \
    WN_ARTICLE_UNUSED_SLOT(4, value) WN_ARTICLE_UNUSED_SLOT(5, value) WN_ARTICLE_UNUSED_SLOT(6, value) \
    WN_ARTICLE_UNUSED_SLOT(7, value) WN_ARTICLE_UNUSED_SLOT(8, value) WN_ARTICLE_UNUSED_SLOT(9, value) \
    WN_ARTICLE_UNUSED_SLOT(10, value) WN_ARTICLE_UNUSED_SLOT(11, value) WN_ARTICLE_UNUSED_SLOT(12, value) \
    WN_ARTICLE_UNUSED_SLOT(13, value) WN_ARTICLE_UNUSED_SLOT(14, value) WN_ARTICLE_UNUSED_SLOT(15, value) \
    WN_ARTICLE_UNUSED_SLOT(16, value)

template <class W> struct ftRobotArticleActivator {
    static bool activate(W* weapon, soModuleAccesser* acc) { return ftRobot::activeArticle(weapon, acc); }
};
template <> struct ftRobotArticleActivator<wnRobotBeam> {
    static bool activate(wnRobotBeam* weapon, soModuleAccesser* acc) {
        return soSingletonHolder<ftRobotTransactor>::getInstance()->activeArticle1(
            weapon, acc, acc->getResourceModule().getResourceIdAccesser()->getEtcResId());
    }
};

// Defined in the order of the original code.
template <class AssignmentList, class KindInfo, class Extra>
soArticle* soArticleMediatorImpl<ftRobotArticleList, AssignmentList, KindInfo, Extra>::generate(s32 articleId, soModuleAccesser* acc) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerate<ftRobotArticleActivator<wnRobotGyro> >(static_cast<ftRobotGyroLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerate<ftRobotArticleActivator<wnRobotBeam> >(static_cast<ftRobotBeamLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotGenerate<ftRobotArticleActivator<wnRobotGyroHolder> >(static_cast<ftRobotGyroHolderLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 3: return wnArticleSlotGenerate<ftRobotArticleActivator<wnRobotFinalBeam> >(static_cast<ftRobotFinalBeamLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    FT_ROBOT_UNUSED_SLOTS(wnGetNullArticle())
    default: return wnGetNullArticle();
    }
}

template <class AssignmentList, class KindInfo, class Extra>
bool soArticleMediatorImpl<ftRobotArticleList, AssignmentList, KindInfo, Extra>::isGeneratable(soModuleAccesser* acc, s32 articleId) {
    switch (articleId) {
    case 0: return isGeneratableSlot<ftRobotGyroLevel>(WN_ARTICLE_SLOT_TAGS);
    case 1: return isGeneratableSlot<ftRobotBeamLevel>(WN_ARTICLE_SLOT_TAGS);
    case 2: return isGeneratableSlot<ftRobotGyroHolderLevel>(WN_ARTICLE_SLOT_TAGS);
    case 3: return isGeneratableSlot<ftRobotFinalBeamLevel>(WN_ARTICLE_SLOT_TAGS);
    FT_ROBOT_UNUSED_SLOTS(false)
    default: return false;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftRobotArticleList, AssignmentList, KindInfo, Extra>::getActiveNum(soModuleAccesser* acc, s32 articleId) {
    switch (articleId) {
    case 0: return getActiveNumSlot<ftRobotGyroLevel>(WN_ARTICLE_SLOT_TAGS);
    case 1: return getActiveNumSlot<ftRobotBeamLevel>(WN_ARTICLE_SLOT_TAGS);
    case 2: return getActiveNumSlot<ftRobotGyroHolderLevel>(WN_ARTICLE_SLOT_TAGS);
    case 3: return getActiveNumSlot<ftRobotFinalBeamLevel>(WN_ARTICLE_SLOT_TAGS);
    FT_ROBOT_UNUSED_SLOTS(0)
    default: return 0;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftRobotArticleList, AssignmentList, KindInfo, Extra>::getGenerateMaxNum(s32 articleId) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerateMaxNum(2, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    case 3: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    FT_ROBOT_UNUSED_SLOTS(0)
    default: return 0;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
bool soArticleMediatorImpl<ftRobotArticleList, AssignmentList, KindInfo, Extra>::shoot(soModuleAccesser* acc, soArticle* article) {
    switch (article->getArticleId()) {
    case 0: return shootSlot<wnRobotGyro>(article, WN_ARTICLE_SLOT_TAGS);
    case 1: return shootSlot<wnRobotBeam>(article, WN_ARTICLE_SLOT_TAGS);
    case 2: return shootSlot<wnRobotGyroHolder>(article, WN_ARTICLE_SLOT_TAGS);
    case 3: return shootSlot<wnRobotFinalBeam>(article, WN_ARTICLE_SLOT_TAGS);
    FT_ROBOT_UNUSED_SLOTS(true)
    default: return false;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
void soArticleMediatorImpl<ftRobotArticleList, AssignmentList, KindInfo, Extra>::deactivate() {
    m_pools.deactivate();
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftRobotArticleList, AssignmentList, KindInfo, Extra>::getMediateNum() { return 4; }

template <class AssignmentList, class KindInfo, class Extra>
void soArticleMediatorImpl<ftRobotArticleList, AssignmentList, KindInfo, Extra>::setAutoRecycle(bool enabled) { m_autoRecycle = enabled; }
