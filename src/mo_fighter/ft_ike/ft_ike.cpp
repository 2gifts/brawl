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
#define FT_IKE_ARTICLE_POOLS
#define FT_IKE_LINK_FORM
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
#define FT_ARTICLE_KIND_INFO ftIkeArticleKindInfo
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
#include <ft/ike/ft_ike_builder.h>
// BYTES: the original REL keeps the parameter accesser's weak copies (Ex setup and destructor) that nothing references.
#pragma force_active on
#include <ft/ike/ft_ike_extend_param_accesser.h>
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
#include <so/so_value_accesser.h>
#include <so/catch/so_catch_module.h>
#include <st/stage.h>
#include <mt/mt_prng.h>
#include <gf/gf_task_scheduler.h>
#include <it/item.h>
#include <it/it_gen_archive.h>
#include <so/so_external_value_accesser.h>
#include <ft/ft_external_value_accesser.h>

#undef WN_ARTICLE_NATIVE_BUILDERS
#define FT_BC ftIkeBuildConfig
#include <ft/builder/ft_builder_noinline.h>

// The articles' sound builder teardown inlines this empty destructor (same form as ft_pit.cpp and ft_snake.cpp).
inline soSound3dGeneratorAccesserImpl::~soSound3dGeneratorAccesserImpl() { }

inline soStatusModuleImpl::~soStatusModuleImpl() { }

// ftManager::setParamPattern selects the shared parameter-table variation.
extern int g_soValueVariation;
inline int soValueAccesser::getValueVariation() { return g_soValueVariation; }

// MATCH-ONLY: never emitted. The original writes ftClassInfo's type information with the class vtables, ahead of everything
// else; some inline function of the original header uses it (a cast is the only use found that has this effect).
static inline ftClassInfo* ftIkeNameClassInfo(soNullable* info) { return dynamic_cast<ftClassInfo*>(info); }

// MATCH-ONLY: an inline function in a header of the original casts a stage object to the article class; the cast puts the type
// names of the article among the first data of the unit (link order).
static inline Weapon& ftIkeArticleOwner(StageObject& object) { return dynamic_cast<Weapon&>(object); }

// The damage motions of the targets of the final smash loop.
static const int s_loopDamageMotions[4] = { 0xa4, 0xa5, 0xa6, 0xa7 };

// HYPOTHESIS: unnamed status process instances (not yet named in symbols.txt).
extern "C" {
extern soStatusUniqProcess g_ftIkeStatusUniqProcessSpecialNStart;
extern soStatusUniqProcess g_ftIkeStatusUniqProcessSpecialS;
extern soStatusUniqProcess g_ftIkeStatusUniqProcessSpecialHi;
extern soStatusUniqProcess g_ftIkeStatusUniqProcessSpecialLw;
extern soStatusUniqProcess g_ftIkeStatusUniqProcessFinal;
extern soStatusUniqProcess g_ftIkeStatusUniqProcessSpecialNLoop;
extern soStatusUniqProcess g_ftIkeStatusUniqProcessSpecialNEnd;
extern soStatusUniqProcess g_ftIkeStatusUniqProcessSpecialNEndMax;
}

ftIkeExtendParamAccesser g_ftIkeExtendParamAccesser;

// HYPOTHESIS: the item generation sheets of no stage (0xff) at levels 0 and 1, as in the Enemy unit; nothing here reads them.
static itGenSheetKind s_genSheetKindLevel0(Stages::srStageKind(0xff), 0);
static itGenSheetKind s_genSheetKindLevel1(Stages::srStageKind(0xff), 1);

ftClassInfoImpl<Fighter_Ike, ftIke> g_ftClassInfoIke;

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
struct ftIkeArticleKind : wnArticleKindInfo {
    ftKind getSubKind() const { return static_cast<ftKind>(subKind); }
    ftIkeArticleKind() {
        kind = 0;
        subKind = Fighter_Ike;
    }
};

FT_DEFINE_ARTICLE_HOLDER_IMPL(inline, wnIkeSword, 0, ftIkeArticleKind,
    g_ftCommonDataAccesser.getWeaponData<wnIkeSwordData>(ftIkeArticleKind().getSubKind(), &ftArticleDataFlags().get().resourceGroup))

ftIke::ftIke(s32 entryId,
                 Heaps::HeapType instHeap,
                 Heaps::HeapType nwModelInstHeap,
                 Heaps::HeapType nwMotionInstHeap) :
    ftFighterBuilder<ftIkeBuildConfig>(entryId,
                                         Fighter_Ike,
                                         instHeap,
                                         nwModelInstHeap,
                                         nwMotionInstHeap),
    m_data(g_ftCommonDataAccesser.getData(Fighter_Ike)) {
    // Register the status processes in action order.
    soStatusUniqProcess* processes[21];
    processes[0] = &g_ftIkeStatusUniqProcessSpecialNStart;
    processes[1] = &g_ftIkeStatusUniqProcessSpecialS;
    processes[2] = &g_ftIkeStatusUniqProcessSpecialHi;
    processes[3] = &g_ftIkeStatusUniqProcessSpecialLw;
    processes[4] = &g_ftIkeStatusUniqProcessFinal;
    processes[5] = &g_ftIkeStatusUniqProcessSpecialNLoop;
    processes[6] = &g_ftIkeStatusUniqProcessSpecialNEnd;
    processes[7] = &g_ftIkeStatusUniqProcessSpecialNEndMax;
    processes[8] = &g_ftIkeStatusUniqProcessSpecialS;
    processes[9] = &g_ftIkeStatusUniqProcessSpecialS;
    processes[10] = &g_ftIkeStatusUniqProcessSpecialS;
    processes[11] = &g_ftIkeStatusUniqProcessSpecialS;
    processes[12] = &g_ftIkeStatusUniqProcessSpecialHi;
    processes[13] = &g_ftIkeStatusUniqProcessSpecialHi;
    processes[14] = &g_ftIkeStatusUniqProcessSpecialHi;
    processes[15] = &g_ftIkeStatusUniqProcessSpecialLw;
    processes[16] = &g_ftIkeStatusUniqProcessFinal;
    processes[17] = &g_ftIkeStatusUniqProcessFinal;
    processes[18] = &g_ftIkeStatusUniqProcessFinal;
    processes[19] = &g_ftIkeStatusUniqProcessFinal;
    processes[20] = &g_ftIkeStatusUniqProcessFinal;
    m_moduleAccesser->getStatusModule().addRangeUniqProc(processes, 21);
    // HYPOTHESIS: the common data record points at a sphere (node index, centre, radius) that is installed as the
    // fighter's shield shape group 1 (Ike's Aether/Counter shield bubble).
    const float* sphere = *reinterpret_cast<const float**>(reinterpret_cast<u8*>(m_data) + 0x8c);
    soCollisionShieldData shape;
    shape.setOffset(0, sphere[1]);
    shape.setOffset(1, sphere[2]);
    shape.setOffset(2, sphere[3]);
    shape.setOffset(3, sphere[1]);
    shape.setOffset(4, sphere[2]);
    shape.setOffset(5, sphere[3]);
    shape.m_size = sphere[4];
    shape.m_nodeIndex = *reinterpret_cast<const u32*>(sphere);
    shape.m_shapeType = 1;
    soCollisionShieldGroupData group;
    group.m_flags = 0;
    group.m_shieldDataSet = soSet<soCollisionShieldData>(&shape, 1);
    m_moduleAccesser->getCollisionShieldModule().add(&group, 1);
}

// ---- the fighter overrides ------------------------------------------------------------------------------------------
// Work 0x10000040 is cleared on every start (HYPOTHESIS: the state of the sword throw).
void ftIke::onStart(int startKind) {
    Fighter::onStart(startKind);
    m_moduleAccesser->getWorkManageModule().setInt(0, 0x10000040);
}

void ftIke::processFixPosition() {
    soModuleAccesser* moduleAccesser = m_moduleAccesser;
    if (soSlow::getInstance()->isEstimate() == true &&
        !moduleAccesser->getStopModule().isStop() &&
        moduleAccesser->getSituationModule().getKind() == 0) {
        moduleAccesser->getWorkManageModule().setInt(0, 0x10000040);
    }
    Fighter::processFixPosition();
}

// The sword starts at the node "SwordN" of the fighter with the facing, the situation and the pending-change flag.
bool ftIke::activeArticle(wnIkeSword* weapon, soModuleAccesser* acc) {
    soWorkManageModule& work = acc->getWorkManageModule();
    soSituationModule& situation = acc->getSituationModule();
    soPostureModule& posture = acc->getPostureModule();
    const char* nodeName = "SwordN";
    soModelModule& model = acc->getModelModule();
    Vec3f pos = model.getNodeGlobalPosition(model.getNodeId(nodeName), false);
    soTeamModule& teamModule = acc->getTeamModule();
    soResourceModule& resources = acc->getResourceModule();
    int founderTaskId = acc->getStageObject().m_taskId;
    weapon->activate(founderTaskId, resources.getResourceIdAccesser()->getMdlResId(), teamModule.getTeam()->getNo(), &pos, posture.getLr(), situation.getKind(), work.isFlag(0x1200003d), false);
    acc->getWorkManageModule().offFlag(0x1200003d);
    return true;
}

#include <so/so_module_accesser.h>
#include <cmath>
#include <mt/mt_vector.h>
// TODO: clean up, give variables real names
namespace jj_7980 {

extern "C" {
Vec3f getFinalTargetPosBaseWork__5ftIkeFP16soModuleAccesser(soModuleAccesser*);
float fn_119_7C5C(float);
// wnIkeSword::toShoot(start, middle, end, frames, lr, angle).
// MATCH-ONLY: declared with the argument order of the call (self, start, lr, middle, end, angle, frames) instead of the
// member's; the register assignment is the same, and only this order gives the original scheduling of the float moves.
void toShoot__10wnIkeSwordFP5Vec3fP5Vec3fP5Vec3fiff(void*, Vec3f*, float, Vec3f*, Vec3f*, float, int);
}

extern "C" int shootArticle__5ftIkeFP10wnIkeSwordP16soModuleAccesser(void* self, soModuleAccesser* accesser) {
    float scale = accesser->getPostureModule().getLr();
    Vec3f start;
    Vec3f offset;
    offset.m_x = 0.0f;
    offset.m_y = soValueAccesser::getConstantFloat(accesser, 0xfcd, 0);
    offset.m_z = soValueAccesser::getConstantFloat(accesser, 0xfcc, 0);
    start = accesser->getModelModule().getNodeGlobalPosition(0, &offset, false, false);
    Vec3f end = getFinalTargetPosBaseWork__5ftIkeFP16soModuleAccesser(accesser);
    float lr = accesser->getPostureModule().getScale();
    float work = accesser->getWorkManageModule().getFloat(0x2100000b);
    float x = lr * soValueAccesser::getConstantFloat(accesser, 0xfc3, 0);
    end.m_x += x * work;
    end.m_y += lr * soValueAccesser::getConstantFloat(accesser, 0xfc4, 0);
    Vec3f middle;
    middle.m_x = start.m_x + 0.5f * (end.m_x - start.m_x);
    float high;
    float low = start.m_y;
    if (low > end.m_y) {
        high = low;
        low = end.m_y;
    } else {
        high = end.m_y;
    }
    float limit = soValueAccesser::getConstantFloat(accesser, 0xfca, 0);
    if (fn_119_7C5C(end.m_y - start.m_y) >= limit) {
        middle.m_y = high + soValueAccesser::getConstantFloat(accesser, 0xfcb, 0);
    } else {
        middle.m_y = low + soValueAccesser::getConstantFloat(accesser, 0xfca, 0);
        float other = soValueAccesser::getConstantFloat(accesser, 0xfcb, 0);
        if (fn_119_7C5C(high - middle.m_y) < other)
            middle.m_y = high + soValueAccesser::getConstantFloat(accesser, 0xfcb, 0);
    }
    middle.m_z = start.m_z;
    float value = soValueAccesser::getConstantFloat(accesser, 0xfce, 0);
    int id = soValueAccesser::getConstantInt(accesser, 0x5dc9, 0);
    toShoot__10wnIkeSwordFP5Vec3fP5Vec3fP5Vec3fiff(self, &start, scale, &middle, &end, value, id);
    return 1;
}
}

// TODO: clean up, give variables real names
namespace jj_7C5C {

extern "C" float fn_119_7C5C(float value) {
    return __fabsf(value);
}
}

void ftIke::notifyEventCollisionShield(soCollisionAttackModule* attackModule, float power, soCollisionLog* collisionLog, int groupIndex, float posX, float posY, soModuleAccesser* moduleAccesser) {
    if (m_moduleAccesser->getStatusModule().getStatusKind() == 0x115 && groupIndex == 1) {
        if (!m_moduleAccesser->getWorkManageModule().isFlag(0x22000013)) {
            m_moduleAccesser->getWorkManageModule().onFlag(0x22000013);
            m_moduleAccesser->getWorkManageModule().setFloat(power, 0x21000004);
            soCollisionAttackData* attackData = attackModule->getData(collisionLog->m_collsionIndex, collisionLog->m_isAbsolute);
            float lr = m_moduleAccesser->getDamageModule().getDamageLr(posX, posY, attackModule, attackData, collisionLog->m_collsionIndex, collisionLog->m_isAbsolute);
            m_moduleAccesser->getWorkManageModule().setFloat(lr, 0x21000005);
        }
        StageObject& attacker = dynamic_cast<StageObject&>(*gfTaskScheduler::getInstance()->getTask(collisionLog->m_taskId));
        soStopModule* stop = soExternalValueAccesser::getStopModule(&attacker);
        stop->setHitStopFrameFix(soValueAccesser::getConstantInt(m_moduleAccesser, 0x5dc7, 0));
    }
    Fighter::notifyEventCollisionShield(attackModule, power, collisionLog, groupIndex, posX, posY, moduleAccesser);
}

bool ftIke::notifyEventCollisionShieldCheck() {
    if (m_moduleAccesser->getStatusModule().getStatusKind() == 0x115 &&
        m_moduleAccesser->getWorkManageModule().isFlag(0x22000013)) {
        m_moduleAccesser->getWorkManageModule().offFlag(0x22000013);
        m_moduleAccesser->getStatusModule().changeStatusRequest(0x121, m_moduleAccesser);
        m_moduleAccesser->getPostureModule().setLr(m_moduleAccesser->getWorkManageModule().getFloat(0x21000005));
        m_moduleAccesser->getPostureModule().updateRotYLr();
        int stopFrames = soValueAccesser::getConstantInt(m_moduleAccesser, 0x5dc7, 0);
        m_moduleAccesser->getStopModule().setHitStopFrame(stopFrames, 0);
        return true;
    }
    return Fighter::notifyEventCollisionShieldCheck();
}

void ftIke::notifyEventCollisionSearch(soCollisionLog* collisionLog, soModuleAccesser* moduleAccesser) {
    if (m_moduleAccesser->getStatusModule().getStatusKind() == 0x11b && collisionLog->m_kind == 1) {
        gfTask* task = gfTaskScheduler::getInstance()->getTask(collisionLog->m_taskId);
        if (task->m_taskCategory == gfTask::Category_Item) {
            BaseItem* item = dynamic_cast<BaseItem*>(task);
            if (item->m_kind == 0x31 || item->m_kind == 0x4f) {
                m_moduleAccesser->getWorkManageModule().onFlag(0x22000013);
            }
        } else {
            m_moduleAccesser->getWorkManageModule().onFlag(0x22000013);
        }
    }
    Fighter::notifyEventCollisionSearch(collisionLog, moduleAccesser);
}

bool ftIke::notifyEventCollisionSearchCheck() {
    if (m_moduleAccesser->getStatusModule().getStatusKind() == 0x11b &&
        m_moduleAccesser->getWorkManageModule().isFlag(0x22000013)) {
        m_moduleAccesser->getStatusModule().changeStatusRequest(0x11c, m_moduleAccesser);
        m_moduleAccesser->getWorkManageModule().onFlag(0x22000013);
        return true;
    }
    return Fighter::notifyEventCollisionSearchCheck();
}

void ftIke::notifyEventCollisionAttackFighter(soCollisionLog* collisionLog, soModuleAccesser* moduleAccesser) {
    if (moduleAccesser->getStatusModule().getStatusKind() == 0x116 ||
        moduleAccesser->getStatusModule().getStatusKind() == 0x124 ||
        moduleAccesser->getStatusModule().getStatusKind() == 0x126) {
        gfTask* task = gfTaskScheduler::getInstance()->getTask(collisionLog->m_taskId);
        if (task->m_taskCategory == gfTask::Category_Fighter && collisionLog->m_kind == 1) {
            Fighter& target = dynamic_cast<Fighter&>(*task);
            if (ftExternalValueAccesser::getsoCollisionHitModule(&target)->getTotalStatus(0) == 0) {
                moduleAccesser->getWorkManageModule().onFlag(0x22000011);
                moduleAccesser->getWorkManageModule().onFlag(0x22000014);
                if (moduleAccesser->getWorkManageModule().getInt(0x20000001) == 0) {
                    Vec3f position = getFinalTargetPosBase(moduleAccesser);
                    setFinalTargetPosBaseWork(moduleAccesser, position);
                }
                if (moduleAccesser->getWorkManageModule().getInt(0x20000001) < 6) {
                    moduleAccesser->getWorkManageModule().setInt(collisionLog->m_taskId, 0x20000002 + moduleAccesser->getWorkManageModule().getInt(0x20000001));
                    moduleAccesser->getWorkManageModule().addInt(1, 0x20000001);
                }
            }
        }
    }
}

// TODO: clean up, give variables real names
namespace jj_8398 {

struct IkeEvent {
    int kind;
    char flag;
    char pad[3];
    int target;
    int action;
    int owner;
    float value;
    char extra[8];
};

extern "C" {
extern char __RTTI__11StageObject[], __RTTI__6gfTask[];

void* __dynamic_cast(void*, long, const void*, const void*, short);
void sub__5Vec3fFPC5Vec3fP5Vec3f(const Vec3f*, const Vec3f*, Vec3f*);
float length__5Vec3fFv(Vec3f*);
void __ct__19soLinkEventIkeFinalFii(IkeEvent*, int, int);

Vec3f getFinalTargetPosBaseWork__5ftIkeFP16soModuleAccesser(soModuleAccesser*);
float getTargetLr__27ftIkeStatusUniqProcessFinalFP5Vec3fP5Vec3fP16soModuleAccesser(Vec3f*, Vec3f*, soModuleAccesser*);
}
}

bool ftIke::notifyEventCollisionAttackCheck(u32 flags) {
    using namespace jj_8398;
    soModuleAccesser* accesser = m_moduleAccesser;

    if (accesser->getWorkManageModule().isFlag(0x22000014)) {
        if (accesser->getStatusModule().getStatusKind() == 0x116 ||
            accesser->getStatusModule().getStatusKind() == 0x124) {
            Vec3f position = accesser->getPostureModule().getPos();
            int count = accesser->getWorkManageModule().getInt(0x20000001);
            IkeEvent event;
            unsigned int ids[6];
            float distances[6];

            long i = 0;
            while (i < count) {
                (ids + i)[0] =
                    accesser->getWorkManageModule().getInt(0x20000002 + i);
                gfTask* task = gfTaskScheduler::getInstance()->getTaskById(
                    (gfTask::Category)10, i[ids]);
                StageObject* object = (StageObject*)__dynamic_cast(
                    task, 0x3c, jj_8398::__RTTI__11StageObject, jj_8398::__RTTI__6gfTask, 1);
                Vec3f target = soExternalValueAccesser::getPos(object);
                Vec3f delta;
                sub__5Vec3fFPC5Vec3fP5Vec3f(&target, &position, &delta);
                delta.m_z = 0.0f;
                delta.m_y = 0.0f;
                i[distances] = length__5Vec3fFv(&delta);
                i++;
            }

            __ct__19soLinkEventIkeFinalFii(&event, 0x28, -1);
            if (accesser->getWorkManageModule().isFlag(0x22000015)) {
                event.action = 0xf9;
                accesser->getWorkManageModule().offFlag(0x22000015);
            } else if (accesser->getStatusModule().getStatusKind() == 0x116) {
                event.action = 0xf7;
                if (count > 1) {
                    unsigned int id;
                    for (long i = 0; i < count - 1; i++) {
                        int j = i + 1;
                        float distance;
                        while (j < count) {
                            if (distances[j] < distances[i]) {
                                id = i[ids];
                                distance = distances[i];
                                i[ids] = ids[j];
                                distances[i] = distances[j];
                                ids[j] = id;
                                distances[j] = distance;
                            }
                            j++;
                        }
                    }
                }

                Vec3f point = getFinalTargetPosBaseWork__5ftIkeFP16soModuleAccesser(accesser);
                soWorkManageModule& work = accesser->getWorkManageModule();
                work.setFloat(
                    getTargetLr__27ftIkeStatusUniqProcessFinalFP5Vec3fP5Vec3fP16soModuleAccesser(&point, &position, accesser), 0x21000011);
            } else if (accesser->getStatusModule().getStatusKind() == 0x124) {
                event.action = 0xf8;
            }

            if (accesser->getWorkManageModule().isFlag(0x22000017))
                event.target = accesser->getWorkManageModule().getInt(0x20000008);

            event.owner = *(int*)((char*)accesser->m_stageObject + 0x28);
            float multiplier =
                accesser->getWorkManageModule().getFloat(0x21000011);
            float previous = 1.0f;

            for (int i = 0;
                 i < accesser->getWorkManageModule().getInt(0x20000001);
                 i++) {
                accesser->getLinkModule().link(6, i[ids]);

                if (accesser->getWorkManageModule().isFlag(0x22000018))
                    event.target = getLoopDamageMotionVariation();

                if (i == 0) {
                    accesser->getWorkManageModule().setFloat(
                        0.0f, 0x21000010);
                } else {
                    float offset =
                        accesser->getWorkManageModule().getFloat(0x21000010);
                    previous = 0.5f *
                        (previous + accesser->getLinkModule().getParentScale(6));
                    float result = offset + multiplier *
                        (previous * soValueAccesser::getConstantFloat(
                            accesser, 0xfc2, 0));
                    accesser->getWorkManageModule().setFloat(result, 0x21000010);
                }

                previous = accesser->getLinkModule().getParentScale(6);
                accesser->getLinkModule().sendEventParents(
                    6, *(soLinkEventArgs*)&event);
                accesser->getLinkModule().unlink(6);
            }
        } else {
            accesser->getStatusModule().getStatusKind();
        }

        accesser->getWorkManageModule().setInt(0, 0x20000001);
        accesser->getWorkManageModule().offFlag(0x22000014);
    }

    return Fighter::notifyEventCollisionAttackCheck(flags);
}

// TODO: clean up, give variables real names
namespace jj_8958 {

extern "C" void sub__5Vec3fFPC5Vec3fP5Vec3f(const Vec3f* lhs, const Vec3f* rhs, Vec3f* pOut)
{
    Vec3fSub(pOut, lhs, rhs);
}
}


float Vec3f::length() {
    float lengthSquared = m_z * m_z + (m_x * m_x + m_y * m_y);
    if (static_cast<float>(__fabs(lengthSquared)) <= 1.17549435e-38f) {
        return 0.0f;
    }
    return lengthSquared * rsqrtf(lengthSquared);
}

soLinkEventIkeFinal::soLinkEventIkeFinal(int eventKind, int unk8)
    : soLinkEventArgs(eventKind), unk8(unk8), unkC(-1), unk10(0), unk14(0.0f) {
}

void ftIke::notifyEventLink(soLinkEventArgs* eventInfo, soModuleAccesser* moduleAccesser, StageObject* stageObj, int unk4) {
    soStatusModule& status = moduleAccesser->getStatusModule();
    switch (eventInfo->m_eventKind) {
    case 0x27:
        if (status.getStatusKind() == 0x116 || status.getStatusKind() == 0x122 ||
            status.getStatusKind() == 0x123 || status.getStatusKind() == 0x124) {
            soLinkEventIkeFinal* message = static_cast<soLinkEventIkeFinal*>(eventInfo);
            message->unk1C = moduleAccesser->getWorkManageModule().getFloat(0x2100000c);
            message->unk20 = moduleAccesser->getWorkManageModule().getFloat(0x2100000d);
            message->unk24 = moduleAccesser->getWorkManageModule().getFloat(0x2100000e);
            message->unk18 = soValueAccesser::getConstantInt(moduleAccesser, 0x5dc9, 0);
            message->unk14 = moduleAccesser->getWorkManageModule().getFloat(0x21000010);
        }
        break;
    case 0x28:
        break;
    case 0x29:
        if (status.getStatusKind() == 0x125) {
            status.changeStatusRequest(0x126, m_moduleAccesser);
        }
        break;
    }
    Fighter::notifyEventLink(eventInfo, moduleAccesser, stageObj, unk4);
}

int ftIke::getLoopDamageMotionVariation() {
    int variation = randi(4);
    if (variation < 0 || variation >= 4) {
        variation = 0;
    }
    return s_loopDamageMotions[variation];
}

#pragma push
#pragma opt_common_subs off
Vec3f ftIke::getFinalTargetPosBase(soModuleAccesser* moduleAccesser) {
    Vec3f fighterPos = moduleAccesser->getModelModule().getNodeGlobalPosition(0, false);
    Vec3f result;
    if (g_Stage->m_stageKind == 0x33 || g_Stage->m_stageKind == 0x23 || g_Stage->m_stageKind == 0x2a) {
        Vec3f posA;
        Vec3f posB;
        g_Stage->getKirifudaPos(&posA, 3);
        g_Stage->getKirifudaPos(&posB, 4);
        Vec3f diffA;
        posA.sub(&fighterPos, &diffA);
        float distA = diffA.length();
        Vec3f diffB;
        posB.sub(&fighterPos, &diffB);
        float distB = diffB.length();
        if (distA < distB) {
            result = posA;
        } else {
            result = posB;
        }
        g_Stage->getKirifudaPos(&posA, 1);
        result.m_y = posA.m_y;
    } else {
        g_Stage->getKirifudaPos(&result, 1);
    }
    return result;
}
#pragma pop

void ftIke::setFinalTargetPosBaseWork(soModuleAccesser* moduleAccesser, const Vec3f& position) {
    moduleAccesser->getWorkManageModule().setFloat(position.m_x, 0x2100000c);
    moduleAccesser->getWorkManageModule().setFloat(position.m_y, 0x2100000d);
    moduleAccesser->getWorkManageModule().setFloat(position.m_z, 0x2100000e);
}

Vec3f ftIke::getFinalTargetPosBaseWork(soModuleAccesser* moduleAccesser) {
    soWorkManageModule& work = moduleAccesser->getWorkManageModule();
    return Vec3f(work.getFloat(0x2100000c), work.getFloat(0x2100000d), work.getFloat(0x2100000e));
}

void ftIke::notifyEventOnDamage(soDamage* damage, bool reset, soModuleAccesser* moduleAccesser) {
    if (reset) {
        m_moduleAccesser->getWorkManageModule().setInt(0, 0x10000040);
    }
    Fighter::notifyEventOnDamage(damage, reset, moduleAccesser);
}

// Status-change override: entering status 0x126 first sends the final-finish event, then forwards to Fighter.
void ftIke::notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser) {
    switch (statusKind) {
    case 0x126:
        sendFinalFinishEvent(moduleAccesser);
        break;
    }
    Fighter::notifyEventChangeStatus(statusKind, prevStatusKind, statusData, moduleAccesser);
}

void ftIke::sendFinalFinishEvent(soModuleAccesser* moduleAccesser) {
    int i = 0;
    gfTask* task = gfTaskScheduler::getInstance()->getTask(gfTask::Category_Fighter, 0);
    soLinkEventIkeFinal message(0x2a, -1);
    while (task != NULL) {
        StageObject* object = dynamic_cast<StageObject*>(task);
        if (object != NULL && object->isActive() == true && task->m_taskId != -1 && task->m_taskId != m_taskId) {
            if (moduleAccesser->getLinkModule().link(6, task->m_taskId)) {
                moduleAccesser->getLinkModule().sendEventParents(6, message);
                moduleAccesser->getLinkModule().unlink(6);
            }
        }
        i++;
        task = gfTaskScheduler::getInstance()->getTask(gfTask::Category_Fighter, i);
    }
}

// MATCH-ONLY: never emitted. The original refers to the kinetic energy's speed getter and destructor here, ahead of the
// class vtables.
static Vec3f ftIkeKineticSpeed(const soKineticEnergy* energy) {
    return energy->soKineticEnergy::getSpeed3f();
}
static void ftIkeKineticEnd(soKineticEnergy* energy) {
    energy->soKineticEnergy::~soKineticEnergy();
}

// ---- the article mediator -------------------------------------------------------------------------------------------
// Slots: 0 Sword (the rest are unused).
#define FT_IKE_UNUSED_SLOTS(value) \
    WN_ARTICLE_UNUSED_SLOT(1, value) WN_ARTICLE_UNUSED_SLOT(2, value) WN_ARTICLE_UNUSED_SLOT(3, value) \
    WN_ARTICLE_UNUSED_SLOT(4, value) WN_ARTICLE_UNUSED_SLOT(5, value) WN_ARTICLE_UNUSED_SLOT(6, value) \
    WN_ARTICLE_UNUSED_SLOT(7, value) WN_ARTICLE_UNUSED_SLOT(8, value) WN_ARTICLE_UNUSED_SLOT(9, value) \
    WN_ARTICLE_UNUSED_SLOT(10, value) WN_ARTICLE_UNUSED_SLOT(11, value) WN_ARTICLE_UNUSED_SLOT(12, value) \
    WN_ARTICLE_UNUSED_SLOT(13, value) WN_ARTICLE_UNUSED_SLOT(14, value) WN_ARTICLE_UNUSED_SLOT(15, value) \
    WN_ARTICLE_UNUSED_SLOT(16, value)

template <class W> struct ftIkeArticleActivator;
template <> struct ftIkeArticleActivator<wnIkeSword> {
    static bool activate(wnIkeSword* weapon, soModuleAccesser* acc) { return ftIke::activeArticle(weapon, acc); }
};

template <int S, int L>
inline bool ftIkeShootSlot0(soModuleAccesser* acc, soArticle* article, const soIntToType<S>&, const soIntToType<L>&) {
    return ftIke::shootArticle(&dynamic_cast<wnIkeSword&>(*article), acc);
}

// Defined in the order of the original code.
template <class AssignmentList, class KindInfo, class Extra>
soArticle* soArticleMediatorImpl<ftIkeArticleList, AssignmentList, KindInfo, Extra>::generate(s32 articleId, soModuleAccesser* acc) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerate<ftIkeArticleActivator<wnIkeSword> >(static_cast<ftIkeSwordLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    FT_IKE_UNUSED_SLOTS(wnGetNullArticle())
    default: return wnGetNullArticle();
    }
}

template <class AssignmentList, class KindInfo, class Extra>
bool soArticleMediatorImpl<ftIkeArticleList, AssignmentList, KindInfo, Extra>::isGeneratable(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return isGeneratableSlot<ftIkeSwordLevel>(WN_ARTICLE_SLOT_TAGS);
    FT_IKE_UNUSED_SLOTS(false)
    default: return false;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftIkeArticleList, AssignmentList, KindInfo, Extra>::getActiveNum(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return getActiveNumSlot<ftIkeSwordLevel>(WN_ARTICLE_SLOT_TAGS);
    FT_IKE_UNUSED_SLOTS(0)
    default: return 0;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftIkeArticleList, AssignmentList, KindInfo, Extra>::getGenerateMaxNum(s32 articleId) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    FT_IKE_UNUSED_SLOTS(0)
    default: return 0;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
bool soArticleMediatorImpl<ftIkeArticleList, AssignmentList, KindInfo, Extra>::shoot(soModuleAccesser* acc, soArticle* article) {
    switch (article->getArticleId()) {
    case 0: return ftIkeShootSlot0(acc, article, WN_ARTICLE_SLOT_TAGS);
    FT_IKE_UNUSED_SLOTS(true)
    default: return false;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
void soArticleMediatorImpl<ftIkeArticleList, AssignmentList, KindInfo, Extra>::deactivate() {
    m_pools.deactivate();
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftIkeArticleList, AssignmentList, KindInfo, Extra>::getMediateNum() { return 1; }

template <class AssignmentList, class KindInfo, class Extra>
void soArticleMediatorImpl<ftIkeArticleList, AssignmentList, KindInfo, Extra>::setAutoRecycle(bool enabled) { m_autoRecycle = enabled; }
