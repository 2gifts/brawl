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
#define FT_ARTICLE_KIND_INFO ftDiddyArticleKindInfo
#define FT_WEAK_KINETIC_ENERGY_DTOR
#define FT_FIGHTER_ANIMCMD_LONG
#define WN_WEAPON_ANIMCMD_LONG
#define SO_KINETIC_ENERGY_INLINE_CTOR
#define SO_KINETIC_ENERGY_ABSTRACT
#define FT_KINETIC_IMPL_DTOR_INLINE
#define SO_TEAM_DTOR_WEAK
#define FT_TEAM_TYPED_INTERFACE
#define FT_PARAM_ACCESSER_TYPED_DTOR
#define SO_CATCH_MODULE_CLING_SLOTS // clingCut and setSendCutEvent
#define SO_STATUS_KINETIC_SLOT // the articles: an empty slot between the status and kinetic builders (ft_module_accesser_builder.h)
#define MT_VEC3F_CTOR_NOINLINE
#define MT_VEC3F_ASSIGN_NOINLINE
#define SO_ARTICLE_CHECK_ACTIVATE
#define FT_DIDDY_ARTICLE_POOLS
#define FT_LINK_ORDER // BYTES: the shared headers in the form that gives the order of the original (ft/builder/ft_class_order.h)
#include <ft/ft_event_unit_instance.h> // before the event system headers (ft/ft_manager.h is included below)
#include <gf/gf_task.h> // BYTES: link order, before so/so_null.h (see ft/builder/ft_class_order.h)
#include <so/so_instance_manager.h>
class soAnimCmdControlUnit;
// BYTES: the manager of the animation command units calls its base destructor out of line, the kinetic energy manager keeps
// it inline (SO_INSTANCE_MANAGER_FULL_PROPERTY_DTOR_OUT_OF_LINE would change both).
template <>
class soInstanceManagerFullProperty<soAnimCmdControlUnit> : public soInstanceManager<soAnimCmdControlUnit>,
                                      public soInstanceManagerPriorityPolicy<soAnimCmdControlUnit>,
                                      public soInstanceManagerAttributePolicy<soAnimCmdControlUnit> {
public:
    // UBFIX: There should have been a virtual dtor in the base class
    ~soInstanceManagerFullProperty() __attribute__((never_inline)) { }
    virtual s32 add(soAnimCmdControlUnit& p1, s32 p2) {
        return add(p1, p2, soAttributeFlag(), -1);
    }

    virtual s32 add(soAnimCmdControlUnit&, s32, soAttributeFlag, s16) = 0;
    virtual u32 capacity() = 0;
    virtual soAnimCmdControlUnit& atIndexFast(s32 index) { return this->at(index); }
    virtual soInstanceUnitFullProperty<soAnimCmdControlUnit>& atUnitIndexFast(s32 index) = 0;
    virtual s32 getIndex(s32 index) const = 0;
};

#include <ft/builder/ft_class_order.h>
#include <ft/builder/ft_dol_array_list.h>
#include <ft/diddy/ft_diddy.h>
// BYTES: the original REL keeps the parameter accesser's weak copies (Ex setup and destructor) that nothing references.
#pragma force_active on
#include <ft/diddy/ft_diddy_extend_param_accesser.h>
#pragma force_active reset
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
#include <ft/ft_owner.h>
#include <ft/ft_resource_id_accesser_impl.h>
#include <so/catch/so_catch_module.h>
#include <so/capture/so_link_event_capture.h>
#include <math.h>
#include <ft/diddy/ft_diddy_transactor.h>

// The fighter owns the shared out-of-line kinetic teardown.
#undef WN_ARTICLE_NATIVE_BUILDERS
#define FT_BC ftDiddyBuildConfig
#include <ft/builder/ft_builder_noinline.h>
// The articles' sound builder inlines this empty destructor (same form as ft_fox.cpp).
inline soSound3dGeneratorAccesserImpl::~soSound3dGeneratorAccesserImpl() { }

inline soStatusModuleImpl::~soStatusModuleImpl() { }

// ftManager::setParamPattern selects the shared parameter-table variation.
extern int g_soValueVariation;
inline int soValueAccesser::getValueVariation() { return g_soValueVariation; }

// MATCH-ONLY: never emitted. The original writes ftClassInfo's type information with the class vtables, ahead of everything
// else; some inline function of the original header uses it (a cast is the only use found that has this effect).
static inline ftClassInfo* ftDiddyNameClassInfo(soNullable* info) { return dynamic_cast<ftClassInfo*>(info); }

// MATCH-ONLY: an inline function in a header of the original casts a stage object to the article class; the cast puts the type
// names of the article among the first data of the unit (link order).
static inline Weapon& ftDiddyArticleOwner(StageObject& object) { return dynamic_cast<Weapon&>(object); }

// HYPOTHESIS: unnamed status process instances (not yet named in symbols.txt); the repeated ones are the null placeholders of the
// unused status ranges.
extern soStatusUniqProcess g_ftDiddyStatusUniqProcessSpecialSCling;
extern soStatusUniqProcess g_ftDiddyStatusUniqProcessSpecialBanana;
extern "C" {
extern soStatusUniqProcess g_ftDiddyStatusUniqProcessSpecialPopGun;
extern soStatusUniqProcess g_ftDiddyStatusUniqProcessSpecialMonkeyFlip;
extern soStatusUniqProcess g_ftDiddyStatusUniqProcessSpecialBarrelJet;
extern soStatusUniqProcess g_ftDiddyStatusUniqProcessFinal;
extern soStatusUniqProcess g_ftDiddyStatusUniqProcessSpecialMonkeyFlipStick;
extern soStatusUniqProcess g_ftDiddyStatusUniqProcessSpecialSThrow;
extern soStatusUniqProcess g_ftDiddyStatusUniqProcessSpecialBarrelJetCharge;
extern soStatusUniqProcess g_ftDiddyStatusUniqProcessSpecialBarrelJetDamage;
extern soStatusUniqProcess g_ftDiddyStatusUniqProcessSpecialBarrelJetJump;
}

ftDiddyExtendParamAccesser g_ftDiddyExtendParamAccesser;

ftClassInfoImpl<Fighter_Diddy, ftDiddy> g_ftClassInfoDiddy;

// ---- the article holders --------------------------------------------------------------------------------------------
// What the constructor of one of the articles is given: the kind record of the owner (kind 0, sub kind Diddy), the heap module
// and the data block of the fighter kind.
struct ftDiddyArticleKind : wnArticleKindInfo {
    ftDiddyArticleKind() {
        kind = 0;
        subKind = Fighter_Diddy;
    }
    s32 getSubKind() const { return subKind; } // HYPOTHESIS: accessor spelling (the lookup reads the kind through a call, as in ft_fox.cpp)
};

// The descriptor keeps the address of the kind temporary of the caller (as in ft_fox.cpp).
struct ftDiddyArticleBuildInfo : wnArticleBuildInfo {
    ftDiddyArticleBuildInfo(const wnArticleKindInfo& kindArg, soHeapModule* heap) {
        kindInfo = &kindArg;
        heapModule = heap;
    }
};

// Every article is built from the data of the fighter kind; the data lookup is called in the argument list, after the
// descriptor (as in ft_fox.cpp).
#define FT_DIDDY_ARTICLE_HOLDER(W, ID, DATA_LOOKUP) \
    template <> inline wnInstanceHolder<W, FT_ARTICLE_KIND_INFO, soIntToType<ID> >::wnInstanceHolder(soModuleAccesser* acc) : \
        m_instance(ID, ftDiddyArticleBuildInfo(ftDiddyArticleKind(), static_cast<soHeapModule*>(acc->m_enumerationStart->m_heapModule)), \
                   DATA_LOOKUP(ftDiddyArticleKind().getSubKind(), &ftArticleDataFlags().get().resourceGroup)) { }

#define FT_DIDDY_GUN_DATA(kind, group) static_cast<const wnDiddyGunData*>(g_ftCommonDataAccesser.getWeaponData68(static_cast<ftKind>(kind), group))
#define FT_DIDDY_BARREL_DATA(kind, group) g_ftCommonDataAccesser.getWeaponData<wnDiddyBarrelData>(kind, group)
#define FT_DIDDY_PEANUTS_DATA(kind, group) g_ftCommonDataAccesser.getWeaponData<wnDiddyPeanutsData>(kind, group)
#define FT_DIDDY_EXPLOSION_DATA(kind, group) g_ftCommonDataAccesser.getWeaponData<wnDiddyExplosionData>(kind, group)

FT_DIDDY_ARTICLE_HOLDER(wnDiddyGun, 0, FT_DIDDY_GUN_DATA)
FT_DIDDY_ARTICLE_HOLDER(wnDiddyBarrel, 1, FT_DIDDY_BARREL_DATA)
FT_DIDDY_ARTICLE_HOLDER(wnDiddyPeanuts, 2, FT_DIDDY_PEANUTS_DATA)
FT_DIDDY_ARTICLE_HOLDER(wnDiddyExplosion, 3, FT_DIDDY_EXPLOSION_DATA)

ftDiddy::ftDiddy(s32 entryId,
                 Heaps::HeapType instHeap,
                 Heaps::HeapType nwModelInstHeap,
                 Heaps::HeapType nwMotionInstHeap) :
    ftFighterBuilder<ftDiddyBuildConfig>(entryId,
                                         Fighter_Diddy,
                                         instHeap,
                                         nwModelInstHeap,
                                         nwMotionInstHeap),
    m_data(g_ftCommonDataAccesser.getData(Fighter_Diddy)) {
    // Register the status processes in action order.
    soStatusUniqProcess* processes[29] = {0};
    processes[0] = &g_ftDiddyStatusUniqProcessSpecialPopGun;
    processes[1] = &g_ftDiddyStatusUniqProcessSpecialMonkeyFlip;
    processes[2] = &g_ftDiddyStatusUniqProcessSpecialBarrelJet;
    processes[3] = &g_ftDiddyStatusUniqProcessSpecialBanana;
    processes[4] = &g_ftDiddyStatusUniqProcessFinal;
    processes[5] = &g_ftDiddyStatusUniqProcessSpecialPopGun;
    processes[6] = &g_ftDiddyStatusUniqProcessSpecialPopGun;
    processes[7] = &g_ftDiddyStatusUniqProcessSpecialPopGun;
    processes[8] = &g_ftDiddyStatusUniqProcessSpecialPopGun;
    processes[9] = &g_ftDiddyStatusUniqProcessSpecialMonkeyFlip;
    processes[10] = &g_ftDiddyStatusUniqProcessSpecialMonkeyFlipStick;
    processes[12] = &g_ftDiddyStatusUniqProcessSpecialSCling;
    processes[13] = &g_ftDiddyStatusUniqProcessSpecialSThrow;
    processes[14] = &g_ftDiddyStatusUniqProcessSpecialSThrow;
    processes[15] = &g_ftDiddyStatusUniqProcessSpecialSThrow;
    processes[16] = &g_ftDiddyStatusUniqProcessSpecialSThrow;
    processes[19] = &g_ftDiddyStatusUniqProcessSpecialBarrelJetCharge;
    processes[20] = &g_ftDiddyStatusUniqProcessSpecialBarrelJetDamage;
    processes[21] = &g_ftDiddyStatusUniqProcessSpecialBarrelJetJump;
    processes[22] = &g_ftDiddyStatusUniqProcessSpecialBarrelJetDamage;
    processes[23] = &g_ftDiddyStatusUniqProcessSpecialBarrelJet;
    processes[24] = &g_ftDiddyStatusUniqProcessSpecialBarrelJetJump;
    processes[25] = &g_ftDiddyStatusUniqProcessSpecialBanana;
    processes[26] = &g_ftDiddyStatusUniqProcessFinal;
    processes[27] = &g_ftDiddyStatusUniqProcessFinal;
    processes[28] = &g_ftDiddyStatusUniqProcessFinal;
    m_moduleAccesser->getStatusModule().addRangeUniqProc(processes, 29);
    getPhysicsModule(m_moduleAccesser).unk54(0);
}

// ---- the fighter ---------------------------------------------------------------------------------------------------
void ftDiddy::onStart(int entryId) {
    m_moduleAccesser->getWorkManageModule().offFlag(0x1200003d);
    m_moduleAccesser->getWorkManageModule().setInt(0, 0x10000040);
    m_moduleAccesser->getWorkManageModule().offFlag(0x1200003e);
    m_moduleAccesser->getWorkManageModule().offFlag(0x1200003f);
    m_moduleAccesser->getWorkManageModule().setInt(0, 0x20000002);
    Fighter::onStart(entryId);
}

void ftDiddy::processUpdate() {
    if (soSlow::getInstance()->isEstimate() == true &&
        m_moduleAccesser->getStopModule().isStop() == 0 &&
        m_moduleAccesser->getWorkManageModule().isFlag(0x1200003d)) {
        m_moduleAccesser->getWorkManageModule().addInt(1, 0x10000040);
        if (m_moduleAccesser->getWorkManageModule().getInt(0x10000040) >=
            soValueAccesser::getConstantInt(m_moduleAccesser, 0x5dc1, 0)) {
            m_moduleAccesser->getWorkManageModule().offFlag(0x1200003d);
            m_moduleAccesser->getWorkManageModule().setInt(0, 0x10000040);
        }
    }
    Fighter::processUpdate();
}

void ftDiddy::processFixPosition() {
    Fighter::processFixPosition();
    if (m_moduleAccesser->getSituationModule().getKind() != 2 &&
        m_moduleAccesser->getSituationModule().getKind() != 5) {
        m_moduleAccesser->getWorkManageModule().offFlag(0x1200003e);
        m_moduleAccesser->getWorkManageModule().offFlag(0x1200003f);
    }
}

// The popgun starts through the transactor of the fighter with the effect resource of the fighter.
bool ftDiddy::activeArticle(wnDiddyGun* weapon, soModuleAccesser* acc) {
    return soSingletonHolder<ftDiddyTransactor>::getInstance()->activeArticle(
        weapon, acc, acc->getResourceModule().getResourceIdAccesser()->getEtcResId());
}

// HYPOTHESIS: the work variable 0x20000002 says how the barrel is thrown: 0 along the angle 0x21000005 of the work, 1 with the
// speed of Diddy's kinetic energy (scaled by parameter 0xfb4); any other value drops it (flag). It starts at the "JikuN" node.
bool ftDiddy::activeArticle(wnDiddyBarrel* weapon, soModuleAccesser* acc) {
    float rot = 0.0f;
    Vec2f speed;
    speed.m_x = 0.0f;
    speed.m_y = 0.0f;
    Vec3f pos(0.0f, 0.0f, 0.0f);
    float lr = acc->getPostureModule().getLr();
    const char* nodeName = "JikuN";
    soModelModule* model = &acc->getModelModule();
    pos = model->getNodeGlobalPosition(model->getNodeId(nodeName), false);
    pos.m_z = acc->getGroundModule().getZ();
    int founderTaskId;
    bool unk5;
    int mode = acc->getWorkManageModule().getInt(0x20000002);
    if (mode == 0) {
        unk5 = false;
        float cosine;
        float sine;
        float angle = 0.017453292f * acc->getWorkManageModule().getFloat(0x21000005);
        cosine = cos(angle);
        speed.m_x = lr * (cosine * soValueAccesser::getConstantFloat(acc, 0xfaf, 0));
        sine = sin(angle);
        speed.m_y = sine * soValueAccesser::getConstantFloat(acc, 0xfaf, 0);
        rot = acc->getWorkManageModule().getInt(0x20000000);
    } else if (mode == 1) {
        Vec2f kinetic = acc->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(1));
        speed.m_x = kinetic.m_x * soValueAccesser::getConstantFloat(acc, 0xfb4, 0);
        speed.m_y = kinetic.m_y * soValueAccesser::getConstantFloat(acc, 0xfb4, 0);
        rot = acc->getWorkManageModule().getInt(0x20000000);
        unk5 = false;
    } else {
        unk5 = true;
    }
    soResourceModule& resources = acc->getResourceModule();
    founderTaskId = acc->getStageObject().m_taskId;
    weapon->activate(founderTaskId, resources.getResourceIdAccesser()->getEtcResId(),
                     acc->getTeamModule().getTeam()->getNo(), lr, &pos, &speed, rot, unk5);
    return false;
}

// Shooting a held barrel uses the same throw, started from the weapon itself.
bool ftDiddy::shootArticle(wnDiddyBarrel* weapon, soModuleAccesser* acc) {
    Vec2f speed;
    speed.m_x = 0.0f;
    speed.m_y = 0.0f;
    float rot = 0.0f;
    float angle = 0.0f;
    Vec3f pos(0.0f, 0.0f, 0.0f);
    const char* nodeName = "JikuN";
    soModelModule* model = &acc->getModelModule();
    pos = model->getNodeGlobalPosition(model->getNodeId(nodeName), false);
    pos.m_z = acc->getGroundModule().getZ();
    bool unk5;
    int mode = acc->getWorkManageModule().getInt(0x20000002);
    if (mode == 0) {
        unk5 = false;
        speed.m_x = 0.0f;
        speed.m_y = soValueAccesser::getConstantFloat(acc, 0xfaf, 0);
        rot = acc->getWorkManageModule().getInt(0x20000000);
        angle = 90.0f;
    } else if (mode == 1) {
        acc->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(1));
        speed.m_x *= soValueAccesser::getConstantFloat(acc, 0xfb4, 0);
        speed.m_y *= soValueAccesser::getConstantFloat(acc, 0xfb4, 0);
        rot = acc->getWorkManageModule().getInt(0x20000000);
        unk5 = false;
    } else {
        unk5 = true;
    }
    weapon->shoot(&pos, &speed, acc->getPostureModule().getLr(), rot, angle, unk5);
    return false;
}

// The peanuts fly out of Diddy's hand (link 4 of the model) with a speed rotated by the work angle.
bool ftDiddy::activeArticle(wnDiddyPeanuts* weapon, soModuleAccesser* acc) {
    float lr = acc->getPostureModule().getLr();
    Vec2f speed(0.0f, soValueAccesser::getConstantFloat(acc, 0xfcd, 0));
    Vec2f offset;
    if (acc->getWorkManageModule().isFlag(0x22000010)) {
        offset.m_x = lr * soValueAccesser::getConstantFloat(acc, 0xfcf, 0);
        offset.m_y = soValueAccesser::getConstantFloat(acc, 0xfd0, 0);
        acc->getWorkManageModule().offFlag(0x22000010);
    } else if (acc->getWorkManageModule().isFlag(0x22000011)) {
        offset.m_x = lr * soValueAccesser::getConstantFloat(acc, 0xfd1, 0);
        offset.m_y = soValueAccesser::getConstantFloat(acc, 0xfd2, 0);
        acc->getWorkManageModule().offFlag(0x22000011);
    }
    Vec3f direction(0.0f, offset.m_y, offset.m_x);
    Vec3f pos = acc->getModelModule().getNodeGlobalPosition(4, &direction, true, false);
    pos.m_z = acc->getGroundModule().getZ();
    float angle = acc->getWorkManageModule().getFloat(0x21000007);
    speed.rot(0.017453292f * (360.0f - angle), &speed);
    soResourceModule& resources = acc->getResourceModule();
    int founderTaskId = acc->getStageObject().m_taskId;
    weapon->activate(founderTaskId, resources.getResourceIdAccesser()->getEtcResId(), acc->getTeamModule().getTeam()->getNo(), lr, &pos, &speed);
    return false;
}

// The explosion starts at the origin of the fighter moved by the offsets of the parameters (the second one follows the facing).
bool ftDiddy::activeArticle(wnDiddyExplosion* weapon, soModuleAccesser* acc) {
    Vec3f offset;
    offset.m_x = 0.0f;
    offset.m_y = soValueAccesser::getConstantFloat(acc, 0xfd4, 0);
    offset.m_z = soValueAccesser::getConstantFloat(acc, 0xfd3, 0) * acc->getPostureModule().getLr();
    Vec3f pos = acc->getModelModule().getNodeGlobalPosition(0, &offset, true, false);
    int founderTaskId = acc->getStageObject().m_taskId;
    weapon->activate(founderTaskId, acc->getTeamModule().getTeam()->getNo(), 0.0f, &pos);
    return false;
}

// Events from the fighter Diddy clings to with the Monkey Flip.
// HYPOTHESIS: capture status 0xd6 is the clung state; statuses 0x11b/0x124 are the flip (0x11e starts the cling) and
// 0x11f/0x121 the cling itself. Events 0x24 and 0xe both let go of the victim; 0xe also drops Diddy into status 0xe.
void ftDiddy::notifyEventLink(soLinkEventArgs* eventInfo, soModuleAccesser* moduleAccesser, StageObject* stageObject, int unk4) {
    switch (eventInfo->m_eventKind) {
    case 8:
        if (static_cast<soLinkEventCapture*>(eventInfo)->m_status == 0xd6) {
            if (m_moduleAccesser->getStatusModule().getStatusKind() == 0x11b ||
                m_moduleAccesser->getStatusModule().getStatusKind() == 0x124) {
                m_moduleAccesser->getStatusModule().changeStatusRequest(0x11e, m_moduleAccesser);
                eventInfo->_0x4 = true;
                static_cast<soLinkEventCapture*>(eventInfo)->m_constraint = false;
                static_cast<soCatchModule*>(m_moduleAccesser->m_enumerationStart->m_catchModule)->setCatch(stageObject->m_taskId);
                return;
            }
        }
        break;
    case 0x24:
        if (m_moduleAccesser->getStatusModule().getStatusKind() == 0x11f ||
            m_moduleAccesser->getStatusModule().getStatusKind() == 0x121) {
            Vec3f rot = m_moduleAccesser->getPostureModule().getRot(0);
            m_moduleAccesser->getLinkModule().adjustModelConstraintPosture(&Vec3f(0.0f, 0.0f, 0.0f), &Vec3f(0.0f, 0.0f, 0.0f));
            m_moduleAccesser->getPostureModule().setRot(&rot, 0);
            m_moduleAccesser->getPostureModule().initRotYLr();
            m_moduleAccesser->getStageObject().updateNodeSRT();
            static_cast<soCatchModule*>(m_moduleAccesser->m_enumerationStart->m_catchModule)->setSendCutEvent(false);
            static_cast<soCatchModule*>(m_moduleAccesser->m_enumerationStart->m_catchModule)->clingCut(false);
            return;
        }
        break;
    case 0xe:
        if (m_moduleAccesser->getStatusModule().getStatusKind() == 0x11f ||
            m_moduleAccesser->getStatusModule().getStatusKind() == 0x121) {
            Vec3f rot = m_moduleAccesser->getPostureModule().getRot(0);
            m_moduleAccesser->getLinkModule().adjustModelConstraintPosture(&Vec3f(0.0f, 0.0f, 0.0f), &Vec3f(0.0f, 0.0f, 0.0f));
            m_moduleAccesser->getPostureModule().setRot(&rot, 0);
            m_moduleAccesser->getPostureModule().initRotYLr();
            m_moduleAccesser->getStageObject().updateNodeSRT();
            static_cast<soCatchModule*>(m_moduleAccesser->m_enumerationStart->m_catchModule)->setSendCutEvent(false);
            static_cast<soCatchModule*>(m_moduleAccesser->m_enumerationStart->m_catchModule)->clingCut(false);
            m_moduleAccesser->getStatusModule().changeStatusRequest(0xe, m_moduleAccesser);
        }
        break;
    }
    Fighter::notifyEventLink(eventInfo, moduleAccesser, stageObject, unk4);
}

void ftDiddy::notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser) {
    // Entering the two Peanut/Barrel-held states tells the linked articles about the change.
    switch (statusKind) {
    case 0x119: {
        ftDiddyLinkEvent event(0x838);
        moduleAccesser->getLinkModule().sendEventNodes(1, event, 0);
        break;
    }
    case 0x11a: {
        ftDiddyLinkEvent event(0x839);
        moduleAccesser->getLinkModule().sendEventNodes(1, event, 0);
        break;
    }
    }
    Fighter::notifyEventChangeStatus(statusKind, prevStatusKind, statusData, moduleAccesser);
}

// HYPOTHESIS: a motion whose data has flag 8 set makes the physics module run its slot 0x4c with 1 (as R.O.B.).
void ftDiddy::notifyEventChangeMotion(int motionKind, int prevMotionKind, void* motionData, soModuleAccesser* moduleAccesser) {
    soMotionEventObserver::notifyEventChangeMotion(motionKind, prevMotionKind, motionData, moduleAccesser);
    if (static_cast<u8*>(motionData)[1] & 0x8) {
        getPhysicsModule(m_moduleAccesser).unk4C(1);
    }
}

void ftDiddy::notifyEventOnDamage(soDamage* damage, bool isDamage, soModuleAccesser* moduleAccesser) {
    if (isDamage) {
        // Taking a hit outside the two Diddy-specific statuses clears the work flags of the gun and barrel states.
        if (moduleAccesser->getStatusModule().getStatusKind() != 0x125 &&
            moduleAccesser->getStatusModule().getStatusKind() != 0x127) {
            m_moduleAccesser->getWorkManageModule().offFlag(0x1200003d);
            m_moduleAccesser->getWorkManageModule().setInt(0, 0x10000040);
        }
        m_moduleAccesser->getWorkManageModule().offFlag(0x1200003e);
        m_moduleAccesser->getWorkManageModule().offFlag(0x1200003f);
    }
    Fighter::notifyEventOnDamage(damage, isDamage, moduleAccesser);
}

// ---- the article mediator -------------------------------------------------------------------------------------------
// Slots: 0 Gun, 1 Barrel, 2 Peanuts, 3 Explosion (the rest are unused).

#define FT_DIDDY_UNUSED_SLOTS(value) \
    WN_ARTICLE_UNUSED_SLOT(4, value) WN_ARTICLE_UNUSED_SLOT(5, value) WN_ARTICLE_UNUSED_SLOT(6, value) \
    WN_ARTICLE_UNUSED_SLOT(7, value) WN_ARTICLE_UNUSED_SLOT(8, value) WN_ARTICLE_UNUSED_SLOT(9, value) \
    WN_ARTICLE_UNUSED_SLOT(10, value) WN_ARTICLE_UNUSED_SLOT(11, value) WN_ARTICLE_UNUSED_SLOT(12, value) \
    WN_ARTICLE_UNUSED_SLOT(13, value) WN_ARTICLE_UNUSED_SLOT(14, value) WN_ARTICLE_UNUSED_SLOT(15, value) \
    WN_ARTICLE_UNUSED_SLOT(16, value)

template <class W> struct ftDiddyArticleActivator {
    static bool activate(W* weapon, soModuleAccesser* acc) { return ftDiddy::activeArticle(weapon, acc); }
};

// Defined in the order of the original code.
template <class AssignmentList, class KindInfo, class Extra>
soArticle* soArticleMediatorImpl<ftDiddyArticleList, AssignmentList, KindInfo, Extra>::generate(s32 articleId, soModuleAccesser* acc) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerate<ftDiddyArticleActivator<wnDiddyGun> >(static_cast<ftDiddyGunLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerate<ftDiddyArticleActivator<wnDiddyBarrel> >(static_cast<ftDiddyBarrelLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotGenerate<ftDiddyArticleActivator<wnDiddyPeanuts> >(static_cast<ftDiddyPeanutsLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 3: return wnArticleSlotGenerate<ftDiddyArticleActivator<wnDiddyExplosion> >(static_cast<ftDiddyExplosionLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    FT_DIDDY_UNUSED_SLOTS(wnGetNullArticle())
    default: return wnGetNullArticle();
    }
}

template <class AssignmentList, class KindInfo, class Extra>
bool soArticleMediatorImpl<ftDiddyArticleList, AssignmentList, KindInfo, Extra>::isGeneratable(soModuleAccesser* acc, s32 articleId) {
    switch (articleId) {
    case 0: return isGeneratableSlot<ftDiddyGunLevel>(WN_ARTICLE_SLOT_TAGS);
    case 1: return isGeneratableSlot<ftDiddyBarrelLevel>(WN_ARTICLE_SLOT_TAGS);
    case 2: return isGeneratableSlot<ftDiddyPeanutsLevel>(WN_ARTICLE_SLOT_TAGS);
    case 3: return isGeneratableSlot<ftDiddyExplosionLevel>(WN_ARTICLE_SLOT_TAGS);
    FT_DIDDY_UNUSED_SLOTS(false)
    default: return false;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftDiddyArticleList, AssignmentList, KindInfo, Extra>::getActiveNum(soModuleAccesser* acc, s32 articleId) {
    switch (articleId) {
    case 0: return getActiveNumSlot<ftDiddyGunLevel>(WN_ARTICLE_SLOT_TAGS);
    case 1: return getActiveNumSlot<ftDiddyBarrelLevel>(WN_ARTICLE_SLOT_TAGS);
    case 2: return getActiveNumSlot<ftDiddyPeanutsLevel>(WN_ARTICLE_SLOT_TAGS);
    case 3: return getActiveNumSlot<ftDiddyExplosionLevel>(WN_ARTICLE_SLOT_TAGS);
    FT_DIDDY_UNUSED_SLOTS(0)
    default: return 0;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftDiddyArticleList, AssignmentList, KindInfo, Extra>::getGenerateMaxNum(s32 articleId) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerateMaxNum(2, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerateMaxNum(2, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotGenerateMaxNum(10, WN_ARTICLE_SLOT_TAGS);
    case 3: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    FT_DIDDY_UNUSED_SLOTS(0)
    default: return 0;
    }
}

template <int S, int L>
inline bool ftDiddyShootBarrel(soArticle* article, soModuleAccesser* acc, const soIntToType<S>&, const soIntToType<L>&) {
    return ftDiddy::shootArticle(&dynamic_cast<wnDiddyBarrel&>(*article), acc);
}

template <class AssignmentList, class KindInfo, class Extra>
bool soArticleMediatorImpl<ftDiddyArticleList, AssignmentList, KindInfo, Extra>::shoot(soModuleAccesser* acc, soArticle* article) {
    switch (article->getArticleId()) {
    case 0: return shootSlot<wnDiddyGun>(article, WN_ARTICLE_SLOT_TAGS);
    case 1: return ftDiddyShootBarrel(article, acc, WN_ARTICLE_SLOT_TAGS);
    case 2: return shootSlot<wnDiddyPeanuts>(article, WN_ARTICLE_SLOT_TAGS);
    case 3: return shootSlot<wnDiddyExplosion>(article, WN_ARTICLE_SLOT_TAGS);
    FT_DIDDY_UNUSED_SLOTS(true)
    default: return false;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
void soArticleMediatorImpl<ftDiddyArticleList, AssignmentList, KindInfo, Extra>::deactivate() {
    m_pools.deactivate();
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftDiddyArticleList, AssignmentList, KindInfo, Extra>::getMediateNum() { return 4; }

template <class AssignmentList, class KindInfo, class Extra>
void soArticleMediatorImpl<ftDiddyArticleList, AssignmentList, KindInfo, Extra>::setAutoRecycle(bool enabled) { m_autoRecycle = enabled; }
