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
#define FT_GAMEWATCH_ARTICLE_POOLS
#define FT_PARAM_ACCESSER_TYPED_DTOR
#define FT_NO_REFLECTOR_INSTANTIATION
#define MT_VEC3F_CTOR_NOINLINE
#define MT_VEC3F_FROM_ARRAY_CTOR_NOINLINE
#define WN_KINETIC_MEDIATOR_INLINE_DTOR // BYTES: the article teardown expands the null mediator teardown
#define SO_ARTICLE_CHECK_ACTIVATE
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
#define FT_ARTICLE_KIND_INFO ftGameWatchArticleKindInfo
#define FT_WEAK_KINETIC_ENERGY_DTOR
#define FT_FIGHTER_ANIMCMD_LONG
#define WN_WEAPON_ANIMCMD_LONG
#define SO_KINETIC_ENERGY_INLINE_CTOR
#define SO_KINETIC_ENERGY_ABSTRACT
#define FT_TEAM_TYPED_INTERFACE
#define FT_KINETIC_IMPL_DTOR_OUT_OF_LINE
#define SO_STATUS_KINETIC_SLOT // the articles: an empty slot between the status and kinetic builders (ft_module_accesser_builder.h)
#define FT_STATUS_NO_TAIL_FOR_WN
#define FT_LINK_ORDER // BYTES: the shared headers in the form that gives the order of the original (ft/builder/ft_class_order.h)
#include <so/so_null.h>
#include <ft/ft_class_info.h> // link order: ftClassInfo stands between soNullable and gfTask in the type information
#include <ft/ft_event_unit_instance.h> // before the event system headers (ft/ft_manager.h is included below)
#include <ft/builder/ft_class_order.h>
#include <ft/builder/ft_dol_array_list.h>
#include <so/anim/so_anim_obj.h>
#include <ft/gamewatch/ft_gamewatch.h>
// BYTES: the original REL keeps the parameter accesser's weak copies (Ex setup and destructor) that nothing references.
#pragma force_active on
#include <ft/gamewatch/ft_gamewatch_extend_param_accesser.h>
#pragma force_active reset
#include <ft/ft_class_info_impl.h>
#include <ft/ft_manager.h>
#include <ft/builder/ft_builder_article.h>
#include <ft/gamewatch/ft_gamewatch_transactor.h>
#include <it/it_gen_archive.h>
#include <it/it_manager.h>
#pragma dont_inline off // it/it_gen_archive.h leaves dont_inline on for everything parsed after it
#include <so/so_value_accesser.h>
#include <ft/ft_common_data_accesser.h>
#include <ft/ft_owner.h>
#include <ft/ft_resource_id_accesser_impl.h>
#include <ac/ac_anim_cmd_impl.h>
#include <math.h>
#include <so/collision/so_collision_log.h>
#include <so/so_slow.h>
#include <wn/gamewatch/wn_game_watch_octopus_link_event_collision.h>

// The fighter owns the shared out-of-line kinetic teardown.
#undef WN_ARTICLE_NATIVE_BUILDERS
#define FT_BC ftGameWatchBuildConfig
#include <ft/builder/ft_builder_noinline.h>
// The articles' sound builder inlines this empty destructor (same form as ft_fox.cpp).
inline soSound3dGeneratorAccesserImpl::~soSound3dGeneratorAccesserImpl() { }

inline soStatusModuleImpl::~soStatusModuleImpl() { }

// ftManager::setParamPattern selects the shared parameter-table variation.
extern int g_soValueVariation;
inline int soValueAccesser::getValueVariation() { return g_soValueVariation; }

// MATCH-ONLY: an inline function in a header of the original casts a stage object to the article class; the cast puts the type
// names of the article among the first data of the unit (link order).
static inline Weapon& ftGameWatchArticleOwner(StageObject& object) { return dynamic_cast<Weapon&>(object); }

// The status process instances of the other units of the module.
extern soStatusUniqProcess g_ftGamewatchStatusUniqProcessSpecialS;
extern soStatusUniqProcess g_ftGamewatchStatusUniqProcessSpecialHiStart;
extern soStatusUniqProcess g_ftGamewatchStatusUniqProcessFinalStart;
extern soStatusUniqProcess g_ftGamewatchStatusUniqProcessSpecialHiFall;
extern soStatusUniqProcess g_ftGamewatchStatusUniqProcessSpecialLwCatch;
extern soStatusUniqProcess g_ftGamewatchStatusUniqProcessSpecialLwShoot;
extern soStatusUniqProcess g_ftGameWatchStatusUniqProcessFinalWalk;
extern soStatusUniqProcess g_ftGameWatchStatusUniqProcessFinalDash;
extern soStatusUniqProcess g_ftGameWatchStatusUniqProcessFinalRun;
extern soStatusUniqProcess g_ftGameWatchStatusUniqProcessFinalRunBrake;
extern soStatusUniqProcess g_ftGameWatchStatusUniqProcessFinalTurn;
extern soStatusUniqProcess g_ftGameWatchStatusUniqProcessFinalTurnRun;
extern soStatusUniqProcess g_ftGameWatchStatusUniqProcessFinalLanding;
extern soStatusUniqProcess g_ftGameWatchStatusUniqProcessFinalSwim;
extern soStatusUniqProcess g_ftGamewatchStatusUniqProcessSpecialLw;

// HYPOTHESIS: the turn module's second interface is not declared yet; the constructor calls slot 0x30 of its vtable with 1
// (MATCH-ONLY placeholder virtuals put the called slot where the original has it).
struct ftTurnIface {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10(int arg);
};
static inline void ftTurnModuleCall30(void* module, int arg) {
    static_cast<ftTurnIface*>(module)->slot10(arg);
}

ftGameWatchExtendParamAccesser g_ftGameWatchExtendParamAccesser;

// HYPOTHESIS: the item generation sheets of no stage (0xff) at levels 0 and 1 (as in ft_ike); nothing here reads them.
static itGenSheetKind s_genSheetKindLevel0(Stages::srStageKind(0xff), 0);
static itGenSheetKind s_genSheetKindLevel1(Stages::srStageKind(0xff), 1);

ftClassInfoImpl<Fighter_GameWatch, ftGameWatch> g_ftClassInfoGameWatch;

// MATCH-ONLY: never emitted. Some inline function of the original names ftClassInfo's type information after the class info
// object; a cast is the only use found that puts the record between gfTask's and soNullable's.
static inline ftClassInfo* ftGameWatchNameClassInfo(soNullable* info) { return dynamic_cast<ftClassInfo*>(info); }

// ---- the article holders --------------------------------------------------------------------------------------------
struct ftGameWatchArticleKind : wnArticleKindInfo {
    ftGameWatchArticleKind() {
        kind = 0;
        subKind = Fighter_GameWatch;
    }
    s32 getSubKind() const { return subKind; } // HYPOTHESIS: accessor spelling (as in ft_dedede.cpp)
};

// Every article of the fighter is built from the data of the fighter kind.
FT_DEFINE_ARTICLE_HOLDER(inline, wnGameWatchSausage, wnGameWatchSausageData, 0, ftGameWatchArticleKind, getWeaponData135)
FT_DEFINE_ARTICLE_HOLDER_MEMBER(inline, wnGameWatchRescue, const wnGameWatchRescueData, 1, ftGameWatchArticleKind, getWeaponData<wnGameWatchRescueData>)
FT_DEFINE_ARTICLE_HOLDER_MEMBER(inline, wnGameWatchParachute, const wnGameWatchParachuteData, 2, ftGameWatchArticleKind, getWeaponData<wnGameWatchParachuteData>)
FT_DEFINE_ARTICLE_HOLDER_MEMBER(inline, wnGameWatchPanel, const wnGameWatchPanelData, 3, ftGameWatchArticleKind, getWeaponData<wnGameWatchPanelData>)
FT_DEFINE_ARTICLE_HOLDER_MEMBER(inline, wnGameWatchOil, const wnGameWatchOilData, 4, ftGameWatchArticleKind, getWeaponData<wnGameWatchOilData>)
FT_DEFINE_ARTICLE_HOLDER_MEMBER(inline, wnGameWatchOctopus, const wnGameWatchOctopusData, 5, ftGameWatchArticleKind, getWeaponData<wnGameWatchOctopusData>)
FT_DEFINE_ARTICLE_HOLDER_MEMBER(inline, wnGameWatchNormalWeapon, const wnGameWatchNormalWeaponData, 6, ftGameWatchArticleKind, getWeaponData<wnGameWatchNormalWeaponData>)

ftGameWatch::ftGameWatch(s32 entryId,
                 Heaps::HeapType instHeap,
                 Heaps::HeapType nwModelInstHeap,
                 Heaps::HeapType nwMotionInstHeap) :
    ftFighterBuilder<ftGameWatchBuildConfig>(entryId,
                                         Fighter_GameWatch,
                                         instHeap,
                                         nwModelInstHeap,
                                         nwMotionInstHeap),
    m_data(g_ftCommonDataAccesser.getData(Fighter_GameWatch)), m_animObj() {
    // Register the status processes in action order; entries without a process stay empty.
    soStatusUniqProcess* processes[39] = {0};
    processes[1] = &g_ftGamewatchStatusUniqProcessSpecialS;
    processes[2] = &g_ftGamewatchStatusUniqProcessSpecialHiStart;
    processes[4] = &g_ftGamewatchStatusUniqProcessFinalStart;
    processes[5] = &g_ftGamewatchStatusUniqProcessSpecialHiFall;
    processes[7] = &g_ftGamewatchStatusUniqProcessSpecialLw;
    processes[8] = &g_ftGamewatchStatusUniqProcessSpecialLwCatch;
    processes[9] = &g_ftGamewatchStatusUniqProcessSpecialLwShoot;
    processes[12] = &g_ftGameWatchStatusUniqProcessFinalWalk;
    processes[13] = &g_ftGameWatchStatusUniqProcessFinalDash;
    processes[14] = &g_ftGameWatchStatusUniqProcessFinalRun;
    processes[15] = &g_ftGameWatchStatusUniqProcessFinalRunBrake;
    processes[16] = &g_ftGameWatchStatusUniqProcessFinalTurn;
    processes[17] = &g_ftGameWatchStatusUniqProcessFinalTurn;
    processes[18] = &g_ftGameWatchStatusUniqProcessFinalTurnRun;
    processes[25] = &g_ftGameWatchStatusUniqProcessFinalLanding;
    processes[26] = &g_ftGameWatchStatusUniqProcessFinalLanding;
    processes[27] = &g_ftGameWatchStatusUniqProcessFinalSwim;
    processes[28] = &g_ftGameWatchStatusUniqProcessFinalSwim;
    processes[29] = &g_ftGameWatchStatusUniqProcessFinalSwim;
    processes[30] = &g_ftGameWatchStatusUniqProcessFinalWalk;
    processes[31] = &g_ftGameWatchStatusUniqProcessFinalDash;
    processes[32] = &g_ftGameWatchStatusUniqProcessFinalRun;
    processes[33] = &g_ftGameWatchStatusUniqProcessFinalRunBrake;
    processes[34] = &g_ftGameWatchStatusUniqProcessFinalTurn;
    processes[35] = &g_ftGameWatchStatusUniqProcessFinalTurn;
    processes[36] = &g_ftGameWatchStatusUniqProcessFinalTurnRun;
    processes[37] = &g_ftGameWatchStatusUniqProcessFinalSwim;
    m_moduleAccesser->getStatusModule().addRangeUniqProc(processes, 39);
    // HYPOTHESIS: the common data record (+0x8c) holds a sphere (node index as a float, centre, radius) that is installed as the
    // shape of the absorber (the bucket of Oil Panic), group 0.
    const float* sphere = *reinterpret_cast<const float**>(reinterpret_cast<u8*>(m_data) + 0x8c);
    soCollisionShieldData shape;
    soCollisionShieldGroupData group;
    shape.setOffset(0, sphere[1]);
    shape.setOffset(1, sphere[2]);
    shape.setOffset(2, sphere[3]);
    shape.setOffset(3, sphere[1]);
    shape.setOffset(4, sphere[2]);
    shape.setOffset(5, sphere[3]);
    shape.m_size = sphere[4];
    shape.m_nodeIndex = (u32)sphere[0];
    shape.m_shapeType = 1;
    group.m_flags = 0;
    group.m_shieldDataSet = soSet<soCollisionShieldData>(&shape, 1);
    soCollisionShieldModule& absorber = m_moduleAccesser->getCollisionAbsorberModule();
    absorber.add(&group, 0);
    absorber.setStatus(0, 0, 0);
    ftTurnModuleCall30(m_moduleAccesser->m_enumerationStart->m_turnModule, 1);
}

void* ftGameWatch::getExtendParam() { return reinterpret_cast<u8*>(m_data) + 0x7C; }

// The costume animation (Mr. Game & Watch's colors are frames of one animation) starts with the fighter.
void ftGameWatch::onActivate() {
    soModuleAccesser* moduleAccesser = m_moduleAccesser;
    moduleAccesser->getModelModule().setScaleZ(soValueAccesser::getConstantFloat(moduleAccesser, 0xFB7, 0)); // flat
    if (!getOwner()->getSpycloak()) {
        u8 color = getOwner()->getFighterColor();
        if (color != 0xD && color != 0xC) {
            soResourceModule& resource = *moduleAccesser->m_enumerationStart->m_resourceModule;
            nw4r::g3d::ResFile file(resource.getFile(resource.getResourceIdAccesser()->getMdlResId(), static_cast<ARCNodeType>(4), 0));
            soHeapModule& heap = *static_cast<soHeapModule*>(moduleAccesser->m_enumerationStart->m_heapModule);
            m_animObj.create(nw4r::g3d::ResFile(file), (*moduleAccesser->m_enumerationStart->m_modelModule).getScnMdl()->GetResMdl(), heap.getNWMotionInstanceHeap(), NULL);
            m_animObj.set(moduleAccesser->getModelModule().getScnMdl());
            m_animObj.setFrame(color);
        }
    }
    moduleAccesser->getMotionModule().setNoComp(true);
    soWorkManageModule& work = *moduleAccesser->m_enumerationStart->m_workManageModule;
    work.setFloat(0.0f, 0x11000013);
    work.setFloat(0.0f, 0x21000006);
    work.setInt(0, 0x10000046);
}

void ftGameWatch::onDeactivate() {
    m_animObj.remove();
    m_animObj.destroy();
}

void ftGameWatch::processHit() {
    soModuleAccesser* moduleAccesser = m_moduleAccesser;
    if (soSlow::getInstance()->isEstimate() == true) {
        int statusKind = moduleAccesser->getStatusModule().getStatusKind();
        if (statusKind >= 0x11d && statusKind < 0x138) {
            Vec3f position = moduleAccesser->getModelModule().getNodeGlobalPosition(14, false);
            float surfaceY;
            if (moduleAccesser->getAreaModule().getEnviromentElementChecker()->testWater((Vec2f*)&position, &surfaceY) == true &&
                !moduleAccesser->getWorkManageModule().isFlag(0x12000041)) {
                Vec2f speed = moduleAccesser->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(0xffff));
                if (moduleAccesser->getSituationModule().getKind() == 0) {
                    moduleAccesser->getStatusModule().changeStatusRequest(0x12f, moduleAccesser);
                    moduleAccesser->getWorkManageModule().onFlag(0x12000041);
                } else if (speed.m_y < 0.0f) {
                    moduleAccesser->getStatusModule().changeStatusRequest(0x12d, moduleAccesser);
                    moduleAccesser->getWorkManageModule().onFlag(0x12000041);
                }
            }
        }
    }
    Fighter::processHit();
}

void ftGameWatch::notifyEventOnDamage(soDamage* damage, bool unk2, soModuleAccesser* moduleAccesser) {
    Fighter::notifyEventOnDamage(damage, unk2, moduleAccesser);
    m_moduleAccesser->getWorkManageModule().offFlag(0x1200003e);
}

void ftGameWatch::notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser) {
    Fighter::notifyEventChangeStatus(statusKind, prevStatusKind, statusData, moduleAccesser);
    if (statusKind != prevStatusKind) {
        soGenerateArticleManageModule& articles = moduleAccesser->getGenerateArticleManageModule();
        switch (prevStatusKind) {
        case 0x24:
        case 0x25:
            if (statusKind != 0x24 && statusKind != 0x25) articles.removeExist(6, 0);
            break;
        case 0x29:
            articles.removeExist(6, 0);
            break;
        case 0x2a:
        case 0x2b:
        case 0x2c:
            if (statusKind != 0x2a && statusKind != 0x2b && statusKind != 0x2c) articles.removeExist(6, 0);
            break;
        case 0x33:
        case 0x18:
            if (statusKind != 0x33 && statusKind != 0x18) articles.removeExist(6, 0);
            break;
        case 0x116:
            if (statusKind < 0x11d || statusKind > 0x138) {
                moduleAccesser->getVisibilityModule().setWhole(1);
                articles.removeExist(5, 0);
                endFinal(true, true, false);
            }
            break;
        }
        if (prevStatusKind >= 0x11d && prevStatusKind <= 0x138 && (statusKind < 0x11d || statusKind > 0x138)) {
            moduleAccesser->getWorkManageModule().offFlag(0x12000041);
            moduleAccesser->getVisibilityModule().setWhole(1);
            articles.removeExist(5, 0);
            endFinal(true, true, false);
        }
    }
}

void ftGameWatch::notifyEventLink(soLinkEventArgs* eventInfo, soModuleAccesser* moduleAccesser, StageObject* stageObject, int unk4) {
    if (stageObject->soGetKind() == 2 && stageObject->soGetSubKind() == 0x7a) {
        switch (eventInfo->m_eventKind) {
        case 0x838:
            moduleAccesser->getWorkManageModule().offFlag(0x12000040);
            return;
        case 0x839: {
            wnGameWatchOctopusLinkEventCollision* collision = static_cast<wnGameWatchOctopusLinkEventCollision*>(eventInfo);
            m_moduleAccesser->getStopModule().setHitStop((int)collision->m_power, collision->unkC);
            moduleAccesser->getControllerModule().setRumble(13, 0, false, -1);
            return;
        }
        case 0x83a:
            moduleAccesser->getStatusModule().changeStatusRequest(0x138, moduleAccesser);
            return;
        }
    }
    switch (eventInfo->m_eventKind) {
    case 6:
        moduleAccesser->getWorkManageModule().offFlag(0x1200003e);
        break;
    }
    Fighter::notifyEventLink(eventInfo, moduleAccesser, stageObject, unk4);
}

// Oil Panic: an absorbed hit fills the bucket. HYPOTHESIS: the table behind the common data +0x88 holds the scale of the stored
// power (+0x14) and its cap (+0x1C); the work holds the number of stored hits (0x11000013) and their power (0x11000014).
void ftGameWatch::notifyEventCollisionAbsorber(soCollisionAttackModule* attackModule, float power, soCollisionLog* collisionLog, int groupIndex, float posX, float posY, soModuleAccesser* moduleAccesser) {
    if (groupIndex == 0) {
        soWorkManageModule& work = moduleAccesser->getWorkManageModule();
        soStatusModule& status = moduleAccesser->getStatusModule();
        if (work.getFloat(0x11000013) < 3.0f) {
            const float* table = *reinterpret_cast<const float**>(reinterpret_cast<u8*>(m_data) + 0x88);
            float value = power * table[5];
            if (value > table[7]) {
                value = table[7];
            }
            work.addFloat(value, 0x11000014);
            work.addFloat(1.0f, 0x11000013);
            status.changeStatusRequest(0x11a, moduleAccesser);
            // The effect flows from the hit to the bucket.
            Vec3f offset(0.0f, 2.0f, -1.0f);
            Vec3f pos = moduleAccesser->getModelModule().getNodeGlobalPosition(0x1d, &offset, false, false);
            Vec3f diff;
            Vec3f rot;
            Vec3fSub(&diff, &pos, &Vec3f(&collisionLog->m_pos.m_x));
            float angle = atan2f(diff.m_y, diff.m_x);
            rot.m_x = 0.0f;
            rot.m_y = 0.0f;
            rot.m_z = angle;
            float lengthSq = diff.m_z * diff.m_z + (diff.m_x * diff.m_x + diff.m_y * diff.m_y);
            float length;
            if ((float)fabs(lengthSq) <= 1.17549435e-38f) {
                length = 0.0f;
            } else {
                length = lengthSq * rsqrtf(lengthSq);
            }
            float scale = length / 10.0f;
            moduleAccesser->getEffectModule().req((EfID)0x7a, &Vec3f(&collisionLog->m_pos.m_x), &rot, scale, 0, -1);
            if (work.getFloat(0x11000013) >= 3.0f && !work.isFlag(0x1200003d)) {
                work.onFlag(0x1200003d);
                moduleAccesser->getEffectModule().reqCommon(0x1a, 0.0f);
            }
        }
    }
}

void ftGameWatch::notifyEventChangeSituation(SituationKind kind, SituationKind prevKind, soModuleAccesser* moduleAccesser) {
    Fighter::notifyEventChangeSituation(kind, prevKind, moduleAccesser);
    if (kind != Situation_Air && moduleAccesser->getStatusModule().getStatusKind() != 0x114) {
        m_moduleAccesser->getWorkManageModule().offFlag(0x1200003e);
    }
}

void ftGameWatch::notifyEventCollisionAttackFighter(soCollisionLog* collisionLog, soModuleAccesser* moduleAccesser) {
    if (moduleAccesser->getMotionModule().getKind() == 0x1d6 &&
        !moduleAccesser->getWorkManageModule().isFlag(0x1200003f) &&
        collisionLog->m_taskCategory == 0xa) {
        moduleAccesser->getWorkManageModule().onFlag(0x1200003f);
        Vec3f offset(0.0f, 5.0f, 0.0f);
        Vec3f position = moduleAccesser->getModelModule().getNodeGlobalPosition(0x1d, &offset, false, false);
        float facing = moduleAccesser->getPostureModule().getLr();
        itManager::getInstance()->createItem(&position, facing, static_cast<itKind>(0x40), 0, -1, NULL, 0, 0xffff, 0, 0xffff);
    }
    Fighter::notifyEventCollisionAttackFighter(collisionLog, moduleAccesser);
}

// The sausage starts through the transactor with the model resource of the fighter.
bool ftGameWatch::activeArticle(wnGameWatchSausage* weapon, soModuleAccesser* acc) {
    ftGameWatchTransactor& transactor = *soSingletonHolder<ftGameWatchTransactor>::getInstance();
    return transactor.activeArticle(weapon, acc, acc->getResourceModule().getResourceIdAccesser()->getMdlResId());
}

// The rescue article starts at the position of the fighter with its team and color.
bool ftGameWatch::activeArticle(wnGameWatchRescue* weapon, soModuleAccesser* acc) {
    Fighter& fighter = dynamic_cast<Fighter&>(acc->getStageObject());
    Vec3f position = acc->getPostureModule().getPos();
    soResourceModule& resources = acc->getResourceModule();
    int founderTaskId = fighter.m_taskId;
    weapon->activate(founderTaskId, resources.getResourceIdAccesser()->getMdlResId(), fighter.getOwner()->getTeam(), position, fighter.getOwner()->getFighterColor());
    return true;
}

// The parachute starts with the team and color of the fighter.
bool ftGameWatch::activeArticle(wnGameWatchParachute* weapon, soModuleAccesser* acc) {
    Fighter& fighter = dynamic_cast<Fighter&>(acc->getStageObject());
    soResourceModule& resources = acc->getResourceModule();
    int founderTaskId = fighter.m_taskId;
    weapon->activate(founderTaskId, resources.getResourceIdAccesser()->getMdlResId(), fighter.getOwner()->getTeam(), fighter.getOwner()->getFighterColor());
    return true;
}

// The panel starts with the facing, the selector kept in the work of the fighter and its color.
bool ftGameWatch::activeArticle(wnGameWatchPanel* weapon, soModuleAccesser* acc) {
    // BYTES: declare the saved ID before the other persistent locals.
    int founderTaskId;
    Fighter& fighter = dynamic_cast<Fighter&>(acc->getStageObject());
    soWorkManageModule& work = acc->getWorkManageModule();
    soPostureModule& posture = acc->getPostureModule();
    soResourceModule& resources = acc->getResourceModule();
    founderTaskId = fighter.m_taskId;
    weapon->activate(founderTaskId, resources.getResourceIdAccesser()->getMdlResId(), fighter.getOwner()->getTeam(), posture.getLr(), work.getInt(0x10000043), fighter.getOwner()->getFighterColor());
    return true;
}

// The oil starts with the team and color of the fighter.
bool ftGameWatch::activeArticle(wnGameWatchOil* weapon, soModuleAccesser* acc) {
    Fighter& fighter = dynamic_cast<Fighter&>(acc->getStageObject());
    soResourceModule& resources = acc->getResourceModule();
    int founderTaskId = fighter.m_taskId;
    weapon->activate(founderTaskId, resources.getResourceIdAccesser()->getMdlResId(), fighter.getOwner()->getTeam(), fighter.getOwner()->getFighterColor());
    return true;
}

// The octopus starts at the position of the fighter with its facing, a constant and its color.
bool ftGameWatch::activeArticle(wnGameWatchOctopus* weapon, soModuleAccesser* acc) {
    // BYTES: declare the saved ID before the other persistent locals.
    int founderTaskId;
    Fighter& fighter = dynamic_cast<Fighter&>(acc->getStageObject());
    soPostureModule& posture = acc->getPostureModule();
    soResourceModule& resources = acc->getResourceModule();
    founderTaskId = fighter.m_taskId;
    weapon->activate(founderTaskId, resources.getResourceIdAccesser()->getMdlResId(), fighter.getOwner()->getTeam(), posture.getPos(), posture.getLr(), soValueAccesser::getConstantFloat(acc, 0xdb2, 0), fighter.getOwner()->getFighterColor());
    return true;
}

// The side special weapon starts with the selector kept in the work of the fighter and its color.
bool ftGameWatch::activeArticle(wnGameWatchNormalWeapon* weapon, soModuleAccesser* acc) {
    Fighter& fighter = dynamic_cast<Fighter&>(acc->getStageObject());
    soWorkManageModule& work = acc->getWorkManageModule();
    soResourceModule& resources = acc->getResourceModule();
    int founderTaskId = fighter.m_taskId;
    weapon->activate(founderTaskId, resources.getResourceIdAccesser()->getMdlResId(), fighter.getOwner()->getTeam(), work.getInt(0x10000045), fighter.getOwner()->getFighterColor());
    return true;
}

void ftGameWatch::analyzeSeal(void* seal) {
    ftOwnerSeal* record = static_cast<ftOwnerSeal*>(seal);
    if (record->m_kind == 0x3d) {
        int count = static_cast<int>(record->m_value / 2.0f);
        m_moduleAccesser->getWorkManageModule().setInt(count, 0x10000046);
    }
}

// ---- the article mediator -------------------------------------------------------------------------------------------
// Slots: 0 Sausage, 1 Rescue, 2 Parachute, 3 Panel, 4 Oil, 5 Octopus, 6 NormalWeapon (the rest are unused).

#define FT_GAMEWATCH_UNUSED_SLOTS(value) \
    WN_ARTICLE_UNUSED_SLOT(7, value) WN_ARTICLE_UNUSED_SLOT(8, value) WN_ARTICLE_UNUSED_SLOT(9, value) \
    WN_ARTICLE_UNUSED_SLOT(10, value) WN_ARTICLE_UNUSED_SLOT(11, value) WN_ARTICLE_UNUSED_SLOT(12, value) \
    WN_ARTICLE_UNUSED_SLOT(13, value) WN_ARTICLE_UNUSED_SLOT(14, value) WN_ARTICLE_UNUSED_SLOT(15, value) \
    WN_ARTICLE_UNUSED_SLOT(16, value)

template <class W> struct ftGameWatchArticleActivator {
    static bool activate(W* weapon, soModuleAccesser* acc) { return ftGameWatch::activeArticle(weapon, acc); }
};

// Defined in the order of the original code.
template <class AssignmentList, class KindInfo, class Extra>
soArticle* soArticleMediatorImpl<ftGameWatchArticleList, AssignmentList, KindInfo, Extra>::generate(s32 articleId, soModuleAccesser* acc) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerate<ftGameWatchArticleActivator<wnGameWatchSausage> >(static_cast<ftGameWatchSausageLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerate<ftGameWatchArticleActivator<wnGameWatchRescue> >(static_cast<ftGameWatchRescueLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotGenerate<ftGameWatchArticleActivator<wnGameWatchParachute> >(static_cast<ftGameWatchParachuteLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 3: return wnArticleSlotGenerate<ftGameWatchArticleActivator<wnGameWatchPanel> >(static_cast<ftGameWatchPanelLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 4: return wnArticleSlotGenerate<ftGameWatchArticleActivator<wnGameWatchOil> >(static_cast<ftGameWatchOilLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 5: return wnArticleSlotGenerate<ftGameWatchArticleActivator<wnGameWatchOctopus> >(static_cast<ftGameWatchOctopusLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 6: return wnArticleSlotGenerate<ftGameWatchArticleActivator<wnGameWatchNormalWeapon> >(static_cast<ftGameWatchNormalWeaponLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    FT_GAMEWATCH_UNUSED_SLOTS(wnGetNullArticle())
    default: return wnGetNullArticle();
    }
}

template <class AssignmentList, class KindInfo, class Extra>
bool soArticleMediatorImpl<ftGameWatchArticleList, AssignmentList, KindInfo, Extra>::isGeneratable(soModuleAccesser* acc, s32 articleId) {
    switch (articleId) {
    case 0: return isGeneratableSlot<ftGameWatchSausageLevel>(WN_ARTICLE_SLOT_TAGS);
    case 1: return isGeneratableSlot<ftGameWatchRescueLevel>(WN_ARTICLE_SLOT_TAGS);
    case 2: return isGeneratableSlot<ftGameWatchParachuteLevel>(WN_ARTICLE_SLOT_TAGS);
    case 3: return isGeneratableSlot<ftGameWatchPanelLevel>(WN_ARTICLE_SLOT_TAGS);
    case 4: return isGeneratableSlot<ftGameWatchOilLevel>(WN_ARTICLE_SLOT_TAGS);
    case 5: return isGeneratableSlot<ftGameWatchOctopusLevel>(WN_ARTICLE_SLOT_TAGS);
    case 6: return isGeneratableSlot<ftGameWatchNormalWeaponLevel>(WN_ARTICLE_SLOT_TAGS);
    FT_GAMEWATCH_UNUSED_SLOTS(false)
    default: return false;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftGameWatchArticleList, AssignmentList, KindInfo, Extra>::getActiveNum(soModuleAccesser* acc, s32 articleId) {
    switch (articleId) {
    case 0: return getActiveNumSlot<ftGameWatchSausageLevel>(WN_ARTICLE_SLOT_TAGS);
    case 1: return getActiveNumSlot<ftGameWatchRescueLevel>(WN_ARTICLE_SLOT_TAGS);
    case 2: return getActiveNumSlot<ftGameWatchParachuteLevel>(WN_ARTICLE_SLOT_TAGS);
    case 3: return getActiveNumSlot<ftGameWatchPanelLevel>(WN_ARTICLE_SLOT_TAGS);
    case 4: return getActiveNumSlot<ftGameWatchOilLevel>(WN_ARTICLE_SLOT_TAGS);
    case 5: return getActiveNumSlot<ftGameWatchOctopusLevel>(WN_ARTICLE_SLOT_TAGS);
    case 6: return getActiveNumSlot<ftGameWatchNormalWeaponLevel>(WN_ARTICLE_SLOT_TAGS);
    FT_GAMEWATCH_UNUSED_SLOTS(0)
    default: return 0;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftGameWatchArticleList, AssignmentList, KindInfo, Extra>::getGenerateMaxNum(s32 articleId) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerateMaxNum(5, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    case 3: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    case 4: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    case 5: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    case 6: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    FT_GAMEWATCH_UNUSED_SLOTS(0)
    default: return 0;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
bool soArticleMediatorImpl<ftGameWatchArticleList, AssignmentList, KindInfo, Extra>::shoot(soModuleAccesser* acc, soArticle* article) {
    switch (article->getArticleId()) {
    case 0: return shootSlot<wnGameWatchSausage>(article, WN_ARTICLE_SLOT_TAGS);
    case 1: return shootSlot<wnGameWatchRescue>(article, WN_ARTICLE_SLOT_TAGS);
    case 2: return shootSlot<wnGameWatchParachute>(article, WN_ARTICLE_SLOT_TAGS);
    case 3: return shootSlot<wnGameWatchPanel>(article, WN_ARTICLE_SLOT_TAGS);
    case 4: return shootSlot<wnGameWatchOil>(article, WN_ARTICLE_SLOT_TAGS);
    case 5: return shootSlot<wnGameWatchOctopus>(article, WN_ARTICLE_SLOT_TAGS);
    case 6: return shootSlot<wnGameWatchNormalWeapon>(article, WN_ARTICLE_SLOT_TAGS);
    FT_GAMEWATCH_UNUSED_SLOTS(true)
    default: return false;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
void soArticleMediatorImpl<ftGameWatchArticleList, AssignmentList, KindInfo, Extra>::deactivate() {
    m_pools.deactivate();
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftGameWatchArticleList, AssignmentList, KindInfo, Extra>::getMediateNum() { return 7; }

template <class AssignmentList, class KindInfo, class Extra>
void soArticleMediatorImpl<ftGameWatchArticleList, AssignmentList, KindInfo, Extra>::setAutoRecycle(bool enabled) { m_autoRecycle = enabled; }
