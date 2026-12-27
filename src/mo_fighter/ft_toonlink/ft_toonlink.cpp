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
#define FT_TOONLINK_ARTICLE_POOLS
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
#define FT_ARTICLE_KIND_INFO ftToonLinkArticleKindInfo
#define WN_KINETIC_MEDIATOR_INLINE_DTOR
#define FT_WEAK_KINETIC_ENERGY_DTOR
#define MT_VEC3F_CTOR_NOINLINE
#define FT_FIGHTER_ANIMCMD_LONG
#define WN_WEAPON_ANIMCMD_LONG
#define SO_KINETIC_ENERGY_INLINE_CTOR
#define SO_KINETIC_ENERGY_ABSTRACT
#define FT_TEAM_TYPED_INTERFACE
#define FT_KINETIC_IMPL_DTOR_OUT_OF_LINE
#define SO_STATUS_KINETIC_SLOT // the grapple beam article: an empty slot between its status and kinetic builders (ft_module_accesser_builder.h)
#define WN_PARAM_ACCESSER_INLINE_DTOR // BYTES: no copy of the base destructor in the original REL
#define FT_NOINLINE_SEARCH_BUILDER
#define FT_LINK_ORDER_CTOR_FIRST // BYTES: the constructor comes before the destructors of its builders (ft/builder/ft_builder_animcmd.h)
#define FT_CLASS_ORDER_GRAVITY
#define FT_LINK_ORDER // BYTES: the shared headers in the form that gives the order of the original (ft/builder/ft_class_order.h)
#include <ft/ft_event_unit_instance.h>
#include <ft/builder/ft_class_order.h>
#include <ft/builder/ft_dol_array_list.h>
#include <ft/toonlink/ft_toonlink.h>
// BYTES: the original REL keeps the parameter accesser's weak copies (Ex setup and destructor) that nothing references.
#pragma force_active on
#include <ft/toonlink/ft_toonlink_extend_param_accesser.h>
#pragma force_active reset
#include <ft/ft_class_info_impl.h>
#include <ft/toonlink/ft_toonlink_status_final.h>
#include <ft/ft_kinetic_energy.h>
#include <wn/wn_simple.h>
#include <ft/ft_owner.h>
#include <ft/ft_util.h>
#include <ft/ft_resource_id_accesser_impl.h>
#include <so/article/so_generate_article_manage_module.h>
#include <so/link/so_link_event_throw.h>
#include <so/so_value_accesser.h>

// The fighter owns the shared out-of-line kinetic teardown.
#undef WN_ARTICLE_NATIVE_BUILDERS
#define FT_BC ftToonLinkBuildConfig
#include <ft/builder/ft_builder_noinline.h>
// The articles' sound builder inlines this empty destructor (same form as ft_fox.cpp).
inline soSound3dGeneratorAccesserImpl::~soSound3dGeneratorAccesserImpl() { }

inline soStatusModuleImpl::~soStatusModuleImpl() { }
inline wnSimple::~wnSimple() { }
inline wnToonLinkHookShot::~wnToonLinkHookShot() { }

// ftManager::setParamPattern selects the shared parameter-table variation.
extern int g_soValueVariation;
inline int soValueAccesser::getValueVariation() { return g_soValueVariation; }

// HYPOTHESIS: the original writes ftClassInfo's type information with the class vtables, ahead of everything else, so an inline
// function that names the class comes before the globals. Only its effect on the order is known; it emits no code.
static inline ftClassInfo* ftToonLinkNameClassInfo(soNullable* info) { return dynamic_cast<ftClassInfo*>(info); }

// HYPOTHESIS: likewise an inline function that casts a stage object to the article class puts the type names of the article among
// the first data of the unit.
static inline Weapon& ftToonLinkArticleOwner(StageObject& object) { return dynamic_cast<Weapon&>(object); }

ftToonLinkExtendParamAccesser g_ftToonLinkExtendParamAccesser;

ftClassInfoImpl<Fighter_ToonLink, ftToonLink> g_ftClassInfoToonLink;

// BYTES: this command-pointer vector uses the shared sora_melee destructor.
template <> soArrayVector<ftAnimCmdConvPtr, 284>::~soArrayVector();

// HYPOTHESIS: unnamed status process instances (not yet named in symbols.txt).
extern "C" {
extern soStatusUniqProcess g_ftToonLinkStatusUniqProcessSpecialBow;
extern soStatusUniqProcess g_ftToonLinkStatusUniqProcessSpecialBoomerang;
extern soStatusUniqProcess g_ftToonLinkStatusUniqProcessSpecialRSlash;
extern soStatusUniqProcess g_ftToonLinkStatusUniqProcessSpecialBomb;
extern soStatusUniqProcess g_ftToonLinkStatusUniqProcessFinal;
extern soStatusUniqProcess g_ftToonLinkStatusUniqProcessSpecialRSlashEnd;
extern soStatusUniqProcess g_ftToonLinkStatusUniqProcessFinalDash;
extern soStatusUniqProcess g_ftToonLinkStatusUniqProcessFinalCombo;
extern soStatusUniqProcess g_ftToonLinkStatusUniqProcessWait;
}

// ---- the article holders --------------------------------------------------------------------------------------------
FT_DEFINE_ARTICLE_HOLDER_MEMBER(inline, wnToonLinkBow, const wnToonLinkBowData, 0, ftToonLinkArticleKind, getWeaponData<wnToonLinkBowData>)
FT_DEFINE_ARTICLE_HOLDER_MEMBER(inline, wnToonLinkBoomerang, const wnToonLinkBoomerangData, 2, ftToonLinkArticleKind, getWeaponData<wnToonLinkBoomerangData>)
FT_DEFINE_ARTICLE_HOLDER_MEMBER(inline, wnToonLinkHookShot, const wnToonLinkHookShotData, 4, ftToonLinkArticleKind, getWeaponData<wnToonLinkHookShotData>)
// The simple articles (bombs) are built from the simple data of the fighter kind.
struct ftToonLinkSimpleKind : wnSimpleKindInfo {
    ftToonLinkSimpleKind() : wnSimpleKindInfo(Fighter_ToonLink) { }
    s32 getSubKind() const { return subKind; } // HYPOTHESIS: accessor spelling, as in ft_snake
};
#define FT_TOONLINK_SIMPLE_HOLDER(ID)                                                                                       \
    template <>                                                                                                         \
    inline wnInstanceHolder<wnSimple, ftToonLinkArticleKindInfo, soIntToType<ID> >::wnInstanceHolder(soModuleAccesser* acc) : \
        m_instance(ID, wnSimpleConstructionInfo(wnSimpleKindInfo(Fighter_ToonLink), acc->m_enumerationStart->m_heapModule), \
                   g_ftCommonDataAccesser.getSimpleData(static_cast<ftKind>(ftToonLinkSimpleKind().getSubKind()), \
                                                        &ftArticleDataFlags().get().resourceGroup), false) { }
FT_TOONLINK_SIMPLE_HOLDER(3)
FT_TOONLINK_SIMPLE_HOLDER(5)

ftToonLink::ftToonLink(s32 entryId,
                 Heaps::HeapType instHeap,
                 Heaps::HeapType nwModelInstHeap,
                 Heaps::HeapType nwMotionInstHeap) :
    ftFighterBuilder<ftToonLinkBuildConfig>(entryId,
                                         Fighter_ToonLink,
                                         instHeap,
                                         nwModelInstHeap,
                                         nwMotionInstHeap),
    m_shieldRaised(0),
    m_data(g_ftCommonDataAccesser.getData(Fighter_ToonLink)) {
    // Register the status processes in action order; entries without a process stay empty.
    soStatusUniqProcess* processes[10] = {0};
    processes[0] = &g_ftToonLinkStatusUniqProcessSpecialBow;
    processes[1] = &g_ftToonLinkStatusUniqProcessSpecialBoomerang;
    processes[2] = &g_ftToonLinkStatusUniqProcessSpecialRSlash;
    processes[3] = &g_ftToonLinkStatusUniqProcessSpecialBomb;
    processes[4] = &g_ftToonLinkStatusUniqProcessFinal;
    processes[6] = &g_ftToonLinkStatusUniqProcessSpecialRSlashEnd;
    processes[8] = &g_ftToonLinkStatusUniqProcessFinalDash;
    processes[9] = &g_ftToonLinkStatusUniqProcessFinalCombo;
    m_moduleAccesser->getStatusModule().addRangeUniqProc(processes, 10);
    m_moduleAccesser->getStatusModule().setUniqProc(0, &g_ftToonLinkStatusUniqProcessWait);
    m_moduleAccesser->getStatusModule().setUniqProc(0x12, &g_ftToonLinkStatusUniqProcessWait);
    m_moduleAccesser->getCollisionShieldModule().add(&static_cast<ftToonLinkData*>(m_data)->shieldGroup, 1);
    m_moduleAccesser->getCollisionShieldModule().setTargetProperty(1, 1);
}

ftToonLink::~ftToonLink() { }

// The node whose position is stored when Toon Link enters the stage (the work floats 0x11000013/0x11000014 hold it).
// HYPOTHESIS: 300 is the abstract id of that node, 0x1E3 the motion value the node is read for.
void ftToonLink::onActivate() {
    soWorkManageModule* work = &m_moduleAccesser->getWorkManageModule();
    soModelModule* model = &m_moduleAccesser->getModelModule();
    soMotionModule* motion = &m_moduleAccesser->getMotionModule();
    int node = model->getCorrectNodeId(300);
    Vec3f stored;
    stored = motion->calcNode(0x1E3, node);
    work->setFloat(stored.m_x, 0x11000013);
    work->setFloat(stored.m_y, 0x11000014);
    m_moduleAccesser->getWorkManageModule().offFlag(0x1200003D);
}

void ftToonLink::onStart(int startKind) {
    Fighter::onStart(startKind);
    m_moduleAccesser->getWorkManageModule().setFloat(0.0f, 0x11000016);
    m_shieldRaised = 0;
}

void ftToonLink::processUpdate() {
    Fighter::processUpdate();
    m_moduleAccesser->getWorkManageModule().setFloat(0.0f, 0x11000016);
}

// The Hylian Shield (shield group 1) is raised while the work flag 0x12000041 is set and no item is held, and lowered again
// when the flag goes away or an item is picked up.
void ftToonLink::processFixPosition() {
    soModuleAccesser* acc = m_moduleAccesser;
    Fighter::processFixPosition();
    if (m_shieldRaised == 0) {
        if (acc->getWorkManageModule().isFlag(0x12000041) == true) {
            if (acc->getItemManageModule().isHaveItem(0) == false) {
                if (acc->getWorkManageModule().isFlag(0x12000035) == false) {
                    acc->getCollisionShieldModule().setStatus(0, 1, 1);
                }
                m_shieldRaised = 1;
            }
        }
    } else if (acc->getWorkManageModule().isFlag(0x12000041) == false || acc->getItemManageModule().isHaveItem(0) == true) {
        acc->getCollisionShieldModule().setStatus(0, 0, 1);
        m_shieldRaised = 0;
    }
}

// HYPOTHESIS: while flag 0x12000035 is set the shield follows the hit collision: it is switched off when no hit group is
// active and on again otherwise.
void ftToonLink::notifyEventChangeCollisionHit(int index, soModuleAccesser* moduleAccesser) {
    int total = moduleAccesser->getCollisionHitModule().getTotalStatus(0);
    Fighter::notifyEventChangeCollisionHit(index, moduleAccesser);
    if (m_shieldRaised == 1) {
        if (moduleAccesser->getWorkManageModule().isFlag(0x12000035) == true) {
            if (total == 0) {
                moduleAccesser->getCollisionShieldModule().setStatus(0, 0, 1);
            } else {
                moduleAccesser->getCollisionShieldModule().setStatus(0, 1, 1);
            }
        }
    }
}

// A reflector (the shield group of the hit fighter) was hit: the shield is switched on or off with it.
void ftToonLink::onHitReflector(soModuleAccesser* moduleAccesser, bool hit) {
    Fighter::onHitReflector(moduleAccesser, hit);
    if (m_shieldRaised == 1) {
        if (hit == true) {
            moduleAccesser->getCollisionShieldModule().setStatus(0, 0, 1);
        } else {
            moduleAccesser->getCollisionShieldModule().setStatus(0, 1, 1);
        }
    }
}

// HYPOTHESIS: the event the hookshot sends when its claw catches a ledge (kind 0x83B): the node the fighter hangs from.
struct ftToonLinkHookShotCatchEvent : soLinkEventArgs {
    int m_node;
};

// HYPOTHESIS: a free inline accessor of the original source; the event kind read through it gives notifyEventLink its
// native register order (a direct member read does not).
static inline int eventKindOf(const soLinkEventArgs& event) {
    return event.m_eventKind;
}

void ftToonLink::notifyEventLink(soLinkEventArgs* eventInfo, soModuleAccesser* moduleAccesser, StageObject* stageObj, int unk4) {
    int eventKind = eventKindOf(*eventInfo);
    if (eventKind >= 0x65) {
        switch (stageObj->soGetSubKind()) {
        case 0x8D:
            if (eventKind == 0x838) {
                switch (m_moduleAccesser->getStatusModule().getStatusKind()) {
                case 0:
                case 1:
                case 3:
                case 4:
                case 5:
                case 6:
                case 7:
                case 8:
                case 10:
                case 0xB:
                case 0xC:
                case 0xD:
                case 0xE:
                case 0xF:
                case 0x11:
                case 0x12:
                case 0x15:
                case 0x16:
                case 0x17:
                case 0x18:
                    m_moduleAccesser->getStatusModule().changeStatusRequest(0x119, m_moduleAccesser);
                    eventInfo->_0x4 = true;
                    break;
                }
            }
            return;
        case 0x94:
            switch (eventKind) {
            case 0x839:
                m_moduleAccesser->getStatusModule().changeStatusRequest(0x39, m_moduleAccesser);
                return;
            case 0x83A:
                break;
            case 0x83B: {
                int* value = static_cast<int*>(soValueAccesser::getConstantIndefinite(moduleAccesser, 0xA80E, 0));
                moduleAccesser->getWorkManageModule().setInt(*value, 0x20000001);
                m_moduleAccesser->getStatusModule().changeStatusRequest(0x81, m_moduleAccesser);
                if (moduleAccesser->getGenerateArticleManageModule().isExist(4) == true) {
                    moduleAccesser->getLinkModule().removeModelConstraint(false);
                    soLinkModule* link = &moduleAccesser->getLinkModule();
                    int node = moduleAccesser->getModelModule().getCorrectNodeId(0x12E);
                    link->setModelConstraintPosOrt(3, node, static_cast<ftToonLinkHookShotCatchEvent*>(eventInfo)->m_node, 5, false);
                }
                return;
            }
            case 0x83C:
                if (moduleAccesser->getGroundModule().isStCliff(0)) {
                    moduleAccesser->getStatusModule().changeStatusRequest(0x75, moduleAccesser);
                } else {
                    moduleAccesser->getStatusModule().changeStatusRequest(0x7B, moduleAccesser);
                }
                return;
            case 0x83E:
                moduleAccesser->getStatusModule().changeStatusRequest(0x83, moduleAccesser);
                return;
            }
            break;
        }
    } else {
        switch (eventKind) {
        case 0x3C:
            if (stageObj->soGetKind() == 2) {
                switch (stageObj->soGetSubKind()) {
                case 0x8D:
                    m_moduleAccesser->getWorkManageModule().offFlag(0x1200003D);
                    break;
                case 0x94:
                    m_moduleAccesser->getModelModule().setVirtualNodeUpdate(2, true);
                    break;
                }
            }
            break;
        case 8: {
            int status = moduleAccesser->getStatusModule().getStatusKind();
            soLinkEventThrow* throwEvent = static_cast<soLinkEventThrow*>(eventInfo);
            if (throwEvent->unkC == 0xED && status == 0x116) {
                moduleAccesser->getStatusModule().changeStatusRequest(0x11A, moduleAccesser);
                throwEvent->_0x4 = true;
                throwEvent->unk1C = false;
                return;
            }
            break;
        }
        }
    }
    Fighter::notifyEventLink(eventInfo, moduleAccesser, stageObj, unk4);
}

// HYPOTHESIS: visibility groups 1 and 2 are the sword and the shield on Toon Link's back (the two models are shown while an item is held
// by the other hand); the shield group goes back to the default state when the status changes.
void ftToonLink::notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser) {
    Fighter::notifyEventChangeStatus(statusKind, prevStatusKind, statusData, moduleAccesser);
    switch (statusKind) {
    case 0:
    case 0x12:
        break;
    case 0x33: {
        soWorkManageModule* work = &moduleAccesser->getWorkManageModule();
        work->offFlag(0x1200003E);
        work->offFlag(0x12000040);
        work->setInt(0, 0x10000040);
        break;
    }
    }
    soItemManageModule* items = &moduleAccesser->getItemManageModule();
    soVisibilityModule* visibility = &moduleAccesser->getVisibilityModule();
    if (items->isHaveItem(0) == true) {
        if (items->getHaveItemSize(0) == 1) {
            visibility->setStatusDefault(1, 1, true);
        }
        visibility->setStatusDefault(2, 1, true);
    } else {
        visibility->setStatusDefault(1, 0, true);
        visibility->setStatusDefault(2, 0, true);
    }
    moduleAccesser->getWorkManageModule().offFlag(0x12000041);
}

// HYPOTHESIS: while the final smash combo runs (status 0x11B) a hit on a fighter checks whether it is over; in the status
// 0x33 (the shield stance) a counter with the work value 0x66 makes the stance end early: the animation is cut to the
// frame the parameter allows and the work variables are reset.
void ftToonLink::notifyEventCollisionAttackFighter(soCollisionLog* collisionLog, soModuleAccesser* moduleAccesser) {
    switch (moduleAccesser->getStatusModule().getStatusKind()) {
    case 0x33:
        switch (moduleAccesser->getWorkManageModule().getInt(0x20000000)) {
        case 0x66: {
            soWorkManageModule* work = &moduleAccesser->getWorkManageModule();
            soMotionModule* motion = &moduleAccesser->getMotionModule();
            work->onFlag(0x1200003E);
            work->offFlag(0x1200003F);
            work->incInt(0x10000040);
            dynamic_cast<ftKineticEnergyGravity&>(*moduleAccesser->getKineticModule().getEnergy(1)).clearSpeed();
            float limit = motion->getEndFrame(0x66);
            float cut = soValueAccesser::getConstantFloat(moduleAccesser, 0xFB0, 0);
            limit -= cut;
            if (motion->getFrame() > limit) {
                motion->setFrame(limit);
            }
            work->setFloat(cut, 0x11000015);
            break;
        }
        }
        break;
    case 0x11B:
        ftToonLinkStatusUniqProcessFinalCombo::checkFinish(moduleAccesser);
        break;
    }
}

// HYPOTHESIS: hits on the shield group 1 (the Hylian Shield) remember the strongest power and the direction of the hit
// in the work floats 0x11000016/0x11000017, the shield check below applies them.
void ftToonLink::notifyEventCollisionShield(soCollisionAttackModule* attackModule, float power, soCollisionLog* collisionLog, int groupIndex, float posX, float posY, soModuleAccesser* moduleAccesser) {
    if (groupIndex == 1) {
        moduleAccesser->getEffectModule().setShieldEffect(0x20);
        u32 collisionIndex = collisionLog->m_collsionIndex;
        if (power > m_moduleAccesser->getWorkManageModule().getFloat(0x11000016)) {
            soCollisionAttackData* attackData = attackModule->getData(collisionIndex, collisionLog->m_isAbsolute);
            m_moduleAccesser->getWorkManageModule().setFloat(power, 0x11000016);
            soDamageModule* damage = &m_moduleAccesser->getDamageModule();
            soWorkManageModule* work = &m_moduleAccesser->getWorkManageModule();
            float lr = damage->getDamageLr(posX, posY, attackModule, attackData, collisionIndex, collisionLog->m_isAbsolute);
            work->setFloat(lr, 0x11000017);
        }
        if (power > 0.0f) {
            moduleAccesser->getSoundModule().playSE(static_cast<SndID>(0x1828), false, false, 0);
        }
    }
    Fighter::notifyEventCollisionShield(attackModule, power, collisionLog, groupIndex, posX, posY, moduleAccesser);
}

bool ftToonLink::notifyEventCollisionShieldCheck() {
    float power = m_moduleAccesser->getWorkManageModule().getFloat(0x11000016);
    if (power > 0.0f) {
        m_moduleAccesser->getStopModule().setHitStop(static_cast<int>(power), 0);
        soModuleAccesser* acc = m_moduleAccesser;
        ftUtil::setShieldSetoffSpeed(acc, power, acc->getWorkManageModule().getFloat(0x11000017));
        return false;
    }
    return Fighter::notifyEventCollisionShieldCheck();
}

// The search of the final smash (status 0x116) is the only one Toon Link registers.
void ftToonLink::notifyEventCollisionSearch(soCollisionLog* collisionLog, soModuleAccesser* moduleAccesser) {
    if (moduleAccesser->getStatusModule().getStatusKind() == 0x116) {
        ftToonLinkStatusUniqProcessFinal::notifyEventCollisionSearch(collisionLog, moduleAccesser);
    }
}

bool ftToonLink::notifyEventCollisionSearchCheck() {
    soModuleAccesser* moduleAccesser = m_moduleAccesser;
    bool result = false;
    if (moduleAccesser->getStatusModule().getStatusKind() == 0x116) {
        result = ftToonLinkStatusUniqProcessFinal::notifyEventCollisionSearchCheck(moduleAccesser);
    }
    return result;
}

// The boomerang starts with the team of the fighter and the model resource.
bool ftToonLink::activeArticle(wnToonLinkBoomerang* weapon, soModuleAccesser* acc) {
    dynamic_cast<soResourceModuleImpl&>(acc->getResourceModule());
    Fighter& fighter = dynamic_cast<Fighter&>(acc->getStageObject());
    soResourceModule& resources = acc->getResourceModule();
    int founderTaskId = fighter.m_taskId;
    weapon->activate(founderTaskId, resources.getResourceIdAccesser()->getEtcResId(), fighter.getOwner()->getTeam());
    return true;
}

// The boomerang flies off in the direction of the stick (kind 1 = the held throw).
bool ftToonLink::shootArticle(wnToonLinkBoomerang* weapon, soModuleAccesser* acc) {
    weapon->shoot(acc->getPostureModule().getLr(), getBoomerangAngle(acc), acc->getWorkManageModule().isFlag(0x22000011));
    acc->getWorkManageModule().onFlag(0x1200003D);
    return true;
}

// The throw angle: the stick direction held inside the allowed arc when the stick is pushed up or down far enough, mirrored for
// the facing and wrapped to the positive range.
float ftToonLink::getBoomerangAngle(soModuleAccesser* acc) {
    soControllerModule* controller = acc->m_enumerationStart->m_controllerModule;
    float stickYAbs;
    float angle = 0.0f;
    double stickY = __fabs(controller->getStickY());
    stickYAbs = stickY;
    if (stickYAbs > soValueAccesser::getConstantFloat(acc, 0xFAA, 0)) {
        float limit = soValueAccesser::getConstantFloat(acc, 0xFAB, 0);
        float dir = controller->getStickDir();
        angle = dir;
        if (dir > limit) {
            angle = limit;
        } else if (dir < -limit) {
            angle = -limit;
        }
    }
    if (-1.0f == acc->getPostureModule().getLr()) {
        if (angle < 0.0f) {
            angle = -3.14159274f - angle;
        } else {
            angle = 3.14159274f - angle;
        }
    }
    if (angle < 0.0f) {
        angle += 6.28318548f;
    }
    return angle;
}

// HYPOTHESIS: nothing calls this function and the linker dropped it from the original REL. What is known is that a function at
// this place uses the transactor: the weak copy of its getInstance comes out here.
bool ftToonLink::activeArticle(wnToonLinkBow* weapon, soModuleAccesser* acc) {
    u32 etcResId = acc->getResourceModule().getResourceIdAccesser()->getEtcResId();
    return soSingletonHolder<ftToonLinkTransactor>::getInstance()->activeArticle1(weapon, acc, etcResId);
}

// The arrow starts through the transactor with the effect resource of the fighter and its facing.
bool ftToonLink::activeArticle1(wnToonLinkBowArrow* weapon, soModuleAccesser* acc) {
    soResourceModule& resources = acc->getResourceModule();
    float lr = acc->getPostureModule().getLr();
    u32 etcResId = resources.getResourceIdAccesser()->getEtcResId();
    return soSingletonHolder<ftToonLinkTransactor>::getInstance()->activeArticle2(weapon, acc, etcResId, lr);
}

// HYPOTHESIS: a free inline accessor of the original source; the task id read through it (not through the member or
// gfTask::getTaskId) gives the native register order in activeArticle2.
static inline int taskIdOf(const StageObject& object) {
    return object.m_taskId;
}

// The hookshot starts at the hand node of the fighter with its team and facing; a link is made to the fighter so that the
// hook follows the hand.
bool ftToonLink::activeArticle2(wnToonLinkHookShot* weapon, soModuleAccesser* acc) {
    int founderTaskId;
    Fighter& fighter = dynamic_cast<Fighter&>(acc->getStageObject());
    Vec3f position = acc->getModelModule().getNodeGlobalPosition(0x46, false);
    float lr = acc->getPostureModule().getLr();
    bool unk = false;
    switch (acc->getStatusModule().getStatusKind()) {
    case 0x34:
    case 0x36:
    case 0x38:
        unk = true;
        break;
    }
    soResourceModule& resources = acc->getResourceModule();
    founderTaskId = taskIdOf(fighter);
    weapon->activate(founderTaskId, resources.getResourceIdAccesser()->getEtcResId(), fighter.getOwner()->getTeam(), lr, position, unk);
    if (acc->getLinkModule().link(3, weapon->getTaskId()) == true) {
        soLinkModule* link = &acc->getLinkModule();
        int node = acc->getModelModule().getCorrectNodeId(300);
        link->setModelConstraintPosOrt(3, node, 0x17, 0x11, false);
    }
    return true;
}

// The two simple articles of the fighter (article ids 3 and 5) start with their data from Toon Link's common data.
// HYPOTHESIS: the start of the simple article with id 5 is a small inline helper of the original source; the article-3
// branch is written out in activeArticle3 itself. The register pairs of the two branches differ in the native code exactly
// as one inlined and one written-out copy do.
static inline void activateSimpleArticle5(wnSimple* weapon, soModuleAccesser* acc) {
    int founderTaskId;
    soResourceModule& resources = acc->getResourceModule();
    founderTaskId = acc->getStageObject().m_taskId;
    weapon->activate(founderTaskId, resources.getResourceIdAccesser()->getEtcResId(), static_cast<ftToonLinkData*>(g_ftCommonDataAccesser.getData(Fighter_ToonLink))->m_simpleArticle5Data, true, false, Vec3f(0.0f, 0.0f, 0.0f),
                     0xFFFF, 0xFFFF, 0, true, false, -1, 0, false, 2, 0, false);
}

bool ftToonLink::activeArticle3(wnSimple* weapon, soModuleAccesser* acc) {
    if (weapon->getArticleId() == 3) {
        int founderTaskId;
        soResourceModule& resources = acc->getResourceModule();
        founderTaskId = acc->getStageObject().m_taskId;
        weapon->activate(founderTaskId, resources.getResourceIdAccesser()->getEtcResId(), static_cast<ftToonLinkData*>(g_ftCommonDataAccesser.getData(Fighter_ToonLink))->m_simpleArticle3Data, true, false, Vec3f(0.0f, 0.0f, 0.0f),
                         0xFFFF, 0xFFFF, 0, true, false, -1, 0, false, 2, 0, false);
    } else {
        activateSimpleArticle5(weapon, acc);
    }
    return true;
}

// ---- the article mediator -------------------------------------------------------------------------------------------
// Slots: 0 bow, 1 arrows, 2 boomerang, 3 simple article, 4 hookshot, 5 simple article, 6 the bomb item (the rest are unused).
#define FT_TOONLINK_UNUSED_SLOTS(value) \
    WN_ARTICLE_UNUSED_SLOT(7, value) WN_ARTICLE_UNUSED_SLOT(8, value) WN_ARTICLE_UNUSED_SLOT(9, value) \
    WN_ARTICLE_UNUSED_SLOT(10, value) WN_ARTICLE_UNUSED_SLOT(11, value) WN_ARTICLE_UNUSED_SLOT(12, value) \
    WN_ARTICLE_UNUSED_SLOT(13, value) WN_ARTICLE_UNUSED_SLOT(14, value) WN_ARTICLE_UNUSED_SLOT(15, value) \
    WN_ARTICLE_UNUSED_SLOT(16, value)

template <class W> struct ftToonLinkArticleActivator;
template <> struct ftToonLinkArticleActivator<wnToonLinkBow> {
    static bool activate(wnToonLinkBow* weapon, soModuleAccesser* acc) {
        u32 etcResId = acc->getResourceModule().getResourceIdAccesser()->getEtcResId();
        return soSingletonHolder<ftToonLinkTransactor>::getInstance()->activeArticle1(weapon, acc, etcResId);
    }
};
template <> struct ftToonLinkArticleActivator<wnToonLinkBowArrow> {
    static bool activate(wnToonLinkBowArrow* weapon, soModuleAccesser* acc) { return ftToonLink::activeArticle1(weapon, acc); }
};
template <> struct ftToonLinkArticleActivator<wnToonLinkBoomerang> {
    static bool activate(wnToonLinkBoomerang* weapon, soModuleAccesser* acc) { return ftToonLink::activeArticle(weapon, acc); }
};
template <> struct ftToonLinkArticleActivator<wnToonLinkHookShot> {
    static bool activate(wnToonLinkHookShot* weapon, soModuleAccesser* acc) { return ftToonLink::activeArticle2(weapon, acc); }
};
template <> struct ftToonLinkArticleActivator<wnSimple> {
    static bool activate(wnSimple* weapon, soModuleAccesser* acc) { return ftToonLink::activeArticle3(weapon, acc); }
};

// Slot 6 is the bomb item; at most two exist.
template <int S, int L>
inline soArticle* ftToonLinkGenerateSlot6(soModuleAccesser* acc, const soIntToType<S>&, const soIntToType<L>&) {
    if (acc->getGenerateArticleManageModule().getNum(6) >= 2) {
        return wnGetNullArticle();
    }
    // BYTES: the original .rodata ends with this record and nothing refers to it. HYPOTHESIS: the item's kind and variation.
    const s32 itemInfo[2] = {0x5B, 0};
    BaseItem* item = soArticleMediatorHelper::createItem(0x5B, 6, acc->getStageObject().getTaskId());
    if (item == NULL) {
        return wnGetNullArticle();
    }
    return soArticleMediatorHelper::castArticle(item);
}

// Defined in the order of the original code.
template <class AssignmentList, class KindInfo, class Extra>
soArticle* soArticleMediatorImpl<ftToonLinkArticleList, AssignmentList, KindInfo, Extra>::generate(s32 articleId, soModuleAccesser* acc) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerate<ftToonLinkArticleActivator<wnToonLinkBow> >(static_cast<ftToonLinkBowLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerate<ftToonLinkArticleActivator<wnToonLinkBowArrow> >(static_cast<ftToonLinkBowArrowLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotGenerate<ftToonLinkArticleActivator<wnToonLinkBoomerang> >(static_cast<ftToonLinkBoomerangLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 3: return wnArticleSlotGenerate<ftToonLinkArticleActivator<wnSimple> >(static_cast<ftToonLinkSimple3Level&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 4: return wnArticleSlotGenerate<ftToonLinkArticleActivator<wnToonLinkHookShot> >(static_cast<ftToonLinkHookShotLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 5: return wnArticleSlotGenerate<ftToonLinkArticleActivator<wnSimple> >(static_cast<ftToonLinkSimple5Level&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 6: return ftToonLinkGenerateSlot6(acc, WN_ARTICLE_SLOT_TAGS);
    FT_TOONLINK_UNUSED_SLOTS(wnGetNullArticle())
    default: return wnGetNullArticle();
    }
}

// Slot 6 is the bomb item: generatable while fewer than two exist.
template <int S, int L>
inline bool ftToonLinkSlotItemIsGeneratable(soModuleAccesser* acc, const soIntToType<S>&, const soIntToType<L>&) {
    return acc->getGenerateArticleManageModule().getNum(6) < 2;
}

template <class AssignmentList, class KindInfo, class Extra>
bool soArticleMediatorImpl<ftToonLinkArticleList, AssignmentList, KindInfo, Extra>::isGeneratable(soModuleAccesser* acc, s32 articleId) {
    switch (articleId) {
    case 0: return isGeneratableSlot<ftToonLinkBowLevel>(WN_ARTICLE_SLOT_TAGS);
    case 1: return isGeneratableSlot<ftToonLinkBowArrowLevel>(WN_ARTICLE_SLOT_TAGS);
    case 2: return isGeneratableSlot<ftToonLinkBoomerangLevel>(WN_ARTICLE_SLOT_TAGS);
    case 3: return isGeneratableSlot<ftToonLinkSimple3Level>(WN_ARTICLE_SLOT_TAGS);
    case 4: return isGeneratableSlot<ftToonLinkHookShotLevel>(WN_ARTICLE_SLOT_TAGS);
    case 5: return isGeneratableSlot<ftToonLinkSimple5Level>(WN_ARTICLE_SLOT_TAGS);
    case 6: return ftToonLinkSlotItemIsGeneratable(acc, WN_ARTICLE_SLOT_TAGS);
    FT_TOONLINK_UNUSED_SLOTS(false)
    default: return false;
    }
}

// Slot 6 is the bomb item (up to two), counted by the article manage module.
template <int S, int L>
inline s32 ftToonLinkSlotItemActiveNum(soModuleAccesser* acc, const soIntToType<S>&, const soIntToType<L>&) {
    return 2 - acc->getGenerateArticleManageModule().getNum(6);
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftToonLinkArticleList, AssignmentList, KindInfo, Extra>::getActiveNum(soModuleAccesser* acc, s32 articleId) {
    switch (articleId) {
    case 0: return getActiveNumSlot<ftToonLinkBowLevel>(WN_ARTICLE_SLOT_TAGS);
    case 1: return getActiveNumSlot<ftToonLinkBowArrowLevel>(WN_ARTICLE_SLOT_TAGS);
    case 2: return getActiveNumSlot<ftToonLinkBoomerangLevel>(WN_ARTICLE_SLOT_TAGS);
    case 3: return getActiveNumSlot<ftToonLinkSimple3Level>(WN_ARTICLE_SLOT_TAGS);
    case 4: return getActiveNumSlot<ftToonLinkHookShotLevel>(WN_ARTICLE_SLOT_TAGS);
    case 5: return getActiveNumSlot<ftToonLinkSimple5Level>(WN_ARTICLE_SLOT_TAGS);
    case 6: return ftToonLinkSlotItemActiveNum(acc, WN_ARTICLE_SLOT_TAGS);
    FT_TOONLINK_UNUSED_SLOTS(0)
    default: return 0;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftToonLinkArticleList, AssignmentList, KindInfo, Extra>::getGenerateMaxNum(s32 articleId) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerateMaxNum(4, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    case 3: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    case 4: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    case 5: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    WN_ARTICLE_UNUSED_SLOT(6, 0)
    FT_TOONLINK_UNUSED_SLOTS(0)
    default: return 0;
    }
}

template <int S, int L>
inline bool ftToonLinkShootSlot1(soArticle* article, soModuleAccesser* acc, const soIntToType<S>&, const soIntToType<L>&) {
    wnToonLinkBowArrow& weapon = dynamic_cast<wnToonLinkBowArrow&>(*article);
    return soSingletonHolder<ftToonLinkTransactor>::getInstance()->shootArticle1(&weapon, acc);
}

template <int S, int L>
inline bool ftToonLinkShootSlot2(soArticle* article, soModuleAccesser* acc, const soIntToType<S>&, const soIntToType<L>&) {
    return ftToonLink::shootArticle(&dynamic_cast<wnToonLinkBoomerang&>(*article), acc);
}

template <class AssignmentList, class KindInfo, class Extra>
bool soArticleMediatorImpl<ftToonLinkArticleList, AssignmentList, KindInfo, Extra>::shoot(soModuleAccesser* acc, soArticle* article) {
    switch (article->getArticleId()) {
    case 0: return shootSlot<wnToonLinkBow>(article, WN_ARTICLE_SLOT_TAGS);
    case 1: return ftToonLinkShootSlot1(article, acc, WN_ARTICLE_SLOT_TAGS);
    case 2: return ftToonLinkShootSlot2(article, acc, WN_ARTICLE_SLOT_TAGS);
    case 3: return shootSlot<wnSimple>(article, WN_ARTICLE_SLOT_TAGS);
    case 4: return shootSlot<wnToonLinkHookShot>(article, WN_ARTICLE_SLOT_TAGS);
    case 5: return shootSlot<wnSimple>(article, WN_ARTICLE_SLOT_TAGS);
    WN_ARTICLE_UNUSED_SLOT(6, true)
    FT_TOONLINK_UNUSED_SLOTS(true)
    default: return false;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
void soArticleMediatorImpl<ftToonLinkArticleList, AssignmentList, KindInfo, Extra>::deactivate() {
    m_pools.deactivate();
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftToonLinkArticleList, AssignmentList, KindInfo, Extra>::getMediateNum() { return 7; }

template <class AssignmentList, class KindInfo, class Extra>
void soArticleMediatorImpl<ftToonLinkArticleList, AssignmentList, KindInfo, Extra>::setAutoRecycle(bool enabled) { m_autoRecycle = enabled; }
