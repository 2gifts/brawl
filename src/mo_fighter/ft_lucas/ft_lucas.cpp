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
#define WN_KINETIC_GRAVITY_DTOR_NEVER_INLINE_DIDDY_BARREL_HOLDER // BYTES: the unit owns the weak gravity destructor, which the PK Flash and PK Fire teardown call out of line (wn/wn_kinetic_energy_gravity.h)
#define FT_BUILDER_HELPERS_WEAK // BYTES: the builder helpers are weak copies inside the destructor tree (ft/builder/ft_builder_noinline.h)
#define FT_LUCAS_ARTICLE_POOLS
#define FT_LUCAS_ARTICLES_FULL
#define WN_STATUS_PLAIN_NULL_ARRAY
#define FT_PARAM_ACCESSER_TYPED_DTOR
#define FT_NO_REFLECTOR_INSTANTIATION
#define FT_DISGUISE_NULL_ENTRIES_INLINE // BYTES, link order: ft/builder/ft_builder_animcmd.h
#define MT_VEC3F_FROM_ARRAY_CTOR_NOINLINE // BYTES: the absorber handler copies the position of the collision log through this constructor
#define MT_VEC3F_FROM_VEC2_CTOR_NOINLINE // BYTES: soKineticEnergy::getSpeed3f and the articles call this constructor
// PK Thunder's pool of bolts under the original template names (wn/wn_article_pool_lazy.h): this unit owns its holder teardown.
#define WN_LUCAS_PK_THUNDER_LAZY_POOLS
#define WN_ARTICLE_POOL_LAZY_SUB_DTORS_INLINE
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
#define FT_ARTICLE_KIND_INFO ftLucasArticleKindInfo
#define SO_KINETIC_ROTATION_FIELDWISE_ZERO // BYTES: so/so_kinetic_energy_normal.h
#define FT_WEAK_KINETIC_ENERGY_DTOR
#define FT_FIGHTER_ANIMCMD_LONG
#define WN_WEAPON_ANIMCMD_LONG
#define SO_KINETIC_ENERGY_INLINE_CTOR
#define SO_KINETIC_ENERGY_ABSTRACT
#define FT_TEAM_TYPED_INTERFACE
#define FT_KINETIC_GENERIC_DTOR_INLINE
#define FT_LINK_ORDER // BYTES: the shared headers in the form that gives the order of the original (ft/builder/ft_class_order.h)
#include <math.h>
#include <so/so_null.h>
#include <ft/builder/ft_class_order.h>
#include <ft/builder/ft_dol_array_list.h>
#include <ft/lucas/ft_lucas_builder.h>
// BYTES: the original REL keeps the parameter accesser's weak copies (Ex setup and destructor) that nothing references.
#pragma force_active on
#include <ft/lucas/ft_lucas_extend_param_accesser.h>
#pragma force_active reset
#include <ft/ft_class_info_impl.h>
#include <ft/lucas/ft_lucas_transactor.h>
#include <ft/lucas/ft_lucas_status_uniq_process.h>
#include <ft/ft_kinetic_energy.h>
#include <ft/builder/ft_builder_animcmd.h>
#include <ft/ft_reflector_group.h>
#include <ft/ft_owner.h>
#include <ft/ft_util.h>
#include <ft/ft_resource_id_accesser_impl.h>
#include <ft/builder/ft_builder_article.h>
#include <so/article/so_generate_article_manage_module.h>
#include <wn/wn_article_pool.h>
#include <wn/wn_lasso_status_view.h>
#include <mt/mt_prng.h>
#include <so/so_slow.h>
#include <so/so_external_value_accesser.h>
#include <cm/cm_camera_controller.h>

#undef WN_ARTICLE_NATIVE_BUILDERS
#define FT_BC ftLucasBuildConfig
#include <ft/builder/ft_builder_noinline.h>

// The articles' sound builder teardown inlines this empty destructor (same form as ft_pit.cpp and ft_snake.cpp).
inline soSound3dGeneratorAccesserImpl::~soSound3dGeneratorAccesserImpl() { }

inline soStatusModuleImpl::~soStatusModuleImpl() { }

// PK Thunder's controller teardown inlines this destructor.
inline soControllerModuleLinkRef::~soControllerModuleLinkRef() { }

// ftManager::setParamPattern selects the shared parameter-table variation.
extern int g_soValueVariation;
inline int soValueAccesser::getValueVariation() { return g_soValueVariation; }

// MATCH-ONLY: never emitted. The original writes ftClassInfo's type information with the class vtables, ahead of everything
// else; some inline function of the original header uses it (a cast is the only use found that has this effect).
static inline ftClassInfo* ftLucasNameClassInfo(soNullable* info) { return dynamic_cast<ftClassInfo*>(info); }

// MATCH-ONLY: an inline function in a header of the original casts a stage object to the article class; the cast puts the type
// names of the article among the first data of the unit (link order).
static inline Weapon& ftLucasArticleOwner(StageObject& object) { return dynamic_cast<Weapon&>(object); }

ftLucasExtendParamAccesser g_ftLucasExtendParamAccesser;

ftClassInfoImpl<Fighter_Lucas, ftLucas> g_ftClassInfoLucas;

// Lucas's PK Freeze process, in sora_melee (ft_lucas_status_uniq_process_special_n).
extern soStatusUniqProcess g_ftLucasStatusUniqProcessSpecialN;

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
struct ftLucasArticleKind : wnArticleKindInfo {
    ftKind getSubKind() const { return static_cast<ftKind>(subKind); }
    ftLucasArticleKind() {
        kind = 0;
        subKind = Fighter_Lucas;
    }
};

// Keep explicit holder bodies where the pool calls them out of line.
FT_DEFINE_ARTICLE_HOLDER_MEMBER(inline, wnLucasPKFlash, const wnLucasPKFlashData, 0, ftLucasArticleKind, getWeaponData91)
FT_DEFINE_ARTICLE_HOLDER_MEMBER(inline, wnLucasPKFire, const wnLucasPKFireData, 1, ftLucasArticleKind, getWeaponData92)
FT_DEFINE_ARTICLE_HOLDER_MEMBER(inline, wnLucasPKThunder, const wnLucasPKThunderData, 2, ftLucasArticleKind, getWeaponData93)
FT_DEFINE_ARTICLE_HOLDER_MEMBER(inline, wnLucasPKStarStorm, const wnLucasPKStarStormData, 3, ftLucasArticleKind, getWeaponData95)
FT_DEFINE_ARTICLE_HOLDER_MEMBER(inline, wnLucasHimohebi, const wnLucasHimohebiData, 4, ftLucasArticleKind, getWeaponData96)

ftLucas::ftLucas(s32 entryId,
                 Heaps::HeapType instHeap,
                 Heaps::HeapType nwModelInstHeap,
                 Heaps::HeapType nwMotionInstHeap) :
    ftFighterBuilder<ftLucasBuildConfig>(entryId,
                                         Fighter_Lucas,
                                         instHeap,
                                         nwModelInstHeap,
                                         nwMotionInstHeap),
    m_commonData(g_ftCommonDataAccesser.getData(Fighter_Lucas)) {
    unk48CC4[0] = 0;
    unk48CC4[1] = 0;

    // Lucas owns 16 character action slots. A null entry differs from the
    // shared no-op process used by the other four otherwise unused slots.
    soStatusUniqProcess* processes[16] = {0};
    processes[0] = &g_ftLucasStatusUniqProcessSpecialN;
    processes[1] = &g_ftLucasStatusUniqProcessSpecialS;
    processes[3] = &g_ftLucasStatusUniqProcessSpecialLw;
    processes[5] = &g_ftLucasStatusUniqProcessSpecialN;
    processes[6] = &g_ftLucasStatusUniqProcessSpecialN;
    processes[7] = &g_ftLucasStatusUniqProcessSpecialN;
    processes[8] = &g_ftLucasStatusUniqProcessSpecialHi;
    processes[9] = &g_ftLucasStatusUniqProcessSpecialHiAttackEnd;
    processes[10] = &g_ftLucasStatusUniqProcessSpecialHiAttack;
    processes[11] = &g_ftLucasStatusUniqProcessSpecialHiReflect;
    processes[12] = &g_ftLucasStatusUniqProcessSpecialHiAttackEnd;
    processes[13] = &g_ftLucasStatusUniqProcessSpecialLwHold;
    processes[14] = &g_ftLucasStatusUniqProcessSpecialLwHold;
    m_moduleAccesser->getStatusModule().addRangeUniqProc(processes, 16);

    // Generic aerial transitions and Lucas's forward smash/rope-snake
    // actions override entries outside the consecutive character range.
    m_moduleAccesser->getStatusModule().setUniqProc(0x33, &g_ftStatusUniqProcessAttackAirInheritJumpAerialMotion);
    m_moduleAccesser->getStatusModule().setUniqProc(0x21, &g_ftStatusUniqProcessEscapeAirInheritJumpAerialMotion);
    m_moduleAccesser->getStatusModule().setUniqProc(0x2C, &g_ftLucasStatusUniqProcessAttackS4);
    m_moduleAccesser->getStatusModule().setUniqProc(0x7F, &g_ftLucasStatusUniqProcessAirLasso);

    // HYPOTHESIS: the common data record (+0x8c) holds a sphere (node index as a float, centre, radius) that is installed
    // as the shape of the absorber (PSI Magnet), group 0.
    soCollisionShieldData absorberShape;
    u8 reflectorShape[0x20];
    ftReflectorGroupDraft reflectorGroup;
    soCollisionShieldGroupData absorberGroup;
    const float* sphere = *reinterpret_cast<const float**>(reinterpret_cast<u8*>(m_commonData) + 0x8c);
    absorberShape.setOffset(0, sphere[1]);
    absorberShape.setOffset(1, sphere[2]);
    absorberShape.setOffset(2, sphere[3]);
    absorberShape.setOffset(3, sphere[1]);
    absorberShape.setOffset(4, sphere[2]);
    absorberShape.setOffset(5, sphere[3]);
    absorberShape.m_size = sphere[4];
    absorberShape.m_nodeIndex = (u32)sphere[0];
    absorberShape.m_shapeType = 1;
    absorberGroup.m_flags = 0;
    absorberGroup.m_shieldDataSet = soSet<soCollisionShieldData>(&absorberShape, 1);
    soCollisionShieldModule& absorber = m_moduleAccesser->getCollisionAbsorberModule();
    absorber.add(&absorberGroup, 0);
    absorber.setStatus(0, 0, 0);

    // The reflector (the rebound of the Up Special) is built from the record at +0x94.
    void* reflectorRecord = *reinterpret_cast<void**>(reinterpret_cast<u8*>(m_commonData) + 0x94);
    FT_REFLECTOR_GROUP_CLEAR(reflectorGroup);
    ftUtil::convertReflectorData(reflectorRecord, reflectorShape, &reflectorGroup);
    m_moduleAccesser->getCollisionReflectorModule().add(reinterpret_cast<soCollisionReflectorGroupData*>(&reflectorGroup), 2);
    m_moduleAccesser->getCollisionReflectorModule().setStatus(0, 0, 2);
}

void** ftLucas::getExtendParam() {
    return m_commonData->extendParam;
}

// The absolute-value helper the other Lucas units also call (placeholder name: they declare it extern "C").
extern "C" inline float fn_114_C4CC(float x) __attribute__((never_inline)) {
    return __fabsf(x);
}

// ---- fighter events ---------------------------------------------------------------------------------------------------
// HYPOTHESIS: work variables (names from how the statuses use them): flag 0x1200003d, floats 0x11000015 and 0x11000016, int
// 0x10000040 belong to the PK Starstorm bookkeeping; they are reset when the fighter starts and when it dies.

void ftLucas::processUpdate() {
    Fighter::processUpdate();
    unk48CC4[1] = 0;
    unk48CC4[0] = 0;
}

// HYPOTHESIS: a timed effect that spawns article 3 repeatedly: the work floats 0x11000015/0x11000016 are its interval and
// timer, the work int 0x10000040 counts the spawns, and the flag 0x1200003d keeps it running until the data table (+0x90)
// limit is reached.
void ftLucas::processFixPosition() {
    if (soSlow::getInstance()->isAdjust() == true) {
        soWorkManageModule& work = m_moduleAccesser->getWorkManageModule();
        if (work.isFlag(0x1200003d)) {
            soGenerateArticleManageModule& articles = m_moduleAccesser->getGenerateArticleManageModule();
            float* table = *reinterpret_cast<float**>(reinterpret_cast<u8*>(m_commonData) + 0x90);
            float interval = work.getFloat(0x11000015);
            float timer = work.getFloat(0x11000016);
            int count = work.getInt(0x10000040);
            if ((float)count < table[5]) {
                timer += 1.0f;
                if (timer >= interval) {
                    articles.generate(3, false, false);
                    timer = 0.0f;
                    interval -= table[4];
                    if (interval < 1.0f) {
                        interval = 1.0f;
                    }
                    count++;
                }
                work.setFloat(interval, 0x11000015);
                work.setFloat(timer, 0x11000016);
                work.setInt(count, 0x10000040);
            } else {
                work.offFlag(0x1200003d);
                work.setFloat(0.0f, 0x11000015);
                work.setFloat(0.0f, 0x11000016);
                work.setInt(0, 0x10000040);
            }
        }
    }
    Fighter::processFixPosition();
}

void ftLucas::onStart(int param) {
    Fighter::onStart(param);
    soWorkManageModule& work = m_moduleAccesser->getWorkManageModule();
    work.offFlag(0x1200003d);
    work.setFloat(0.0f, 0x11000015);
    work.setFloat(0.0f, 0x11000016);
    work.setInt(0, 0x10000040);
}

void ftLucas::toDead(Dead::Reason deadReason) {
    Fighter::toDead(deadReason);
    soWorkManageModule& work = m_moduleAccesser->getWorkManageModule();
    work.offFlag(0x1200003d);
    work.setFloat(0.0f, 0x11000015);
    work.setFloat(0.0f, 0x11000016);
    work.setInt(0, 0x10000040);
}

// The Rope Snake is removed when the grab statuses (0x34-0x38, 0x10c) end.
void ftLucas::notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser) {
    Fighter::notifyEventChangeStatus(statusKind, prevStatusKind, statusData, moduleAccesser);
    if (prevStatusKind == 0x34 || prevStatusKind == 0x36 || prevStatusKind == 0x38) {
        if (statusKind != 0x35 && statusKind != 0x37) {
            m_moduleAccesser->getGenerateArticleManageModule().removeExist(4, 0);
        }
    } else if (prevStatusKind == 0x35 || prevStatusKind == 0x37 || prevStatusKind == 0x10c) {
        m_moduleAccesser->getGenerateArticleManageModule().removeExist(4, 0);
    }
    if (statusKind == 0x116) {
        int value = getOwner()->getLog().m_logDataAccesser.getInt(0xc, 0);
        moduleAccesser->getWorkManageModule().setInt(value, 0x10000041);
    }
}

// PSI Magnet: a hit that lands in the absorber is turned into healing (stored in the work module for the absorber check) and
// the effect of the hit flows towards the fighter. HYPOTHESIS: the log position is the hit position; the table behind
// the common data +0x88 holds the heal scale (+0x14) and its cap (+0x18).
void ftLucas::notifyEventCollisionAbsorber(soCollisionAttackModule* attackModule, float power, soCollisionLog* collisionLog, int groupIndex, float posX, float posY, soModuleAccesser* moduleAccesser) {
    if (groupIndex == 0) {
        soWorkManageModule& work = m_moduleAccesser->getWorkManageModule();
        soPostureModule& posture = m_moduleAccesser->getPostureModule();
        float* table = *reinterpret_cast<float**>(reinterpret_cast<u8*>(m_commonData) + 0x88);
        float amount = power * table[5];
        if (amount > table[6]) {
            amount = table[6];
        }
        work.addFloat(amount, 0x11000013);
        Vec3f pos = posture.getPos();
        // HYPOTHESIS: the original reuses the last float parameter for the side (the base call below receives it).
        if (pos.m_x > collisionLog->m_pos.m_x) {
            posY = -1.0f;
        } else {
            posY = 1.0f;
        }
        work.setFloat(posY, 0x11000014);
        Vec3f node = moduleAccesser->getModelModule().getNodeGlobalOffsetFromTop(0x22);
        if (posY != posture.getLr()) {
            node.m_x *= -1.0f;
        }
        Vec3fAdd(&pos, &pos, &node);
        Vec3f delta;
        Vec3f rot;
        Vec3fSub(&delta, &pos, &Vec3f(&collisionLog->m_pos.m_x));
        float angle = atan2f(delta.m_y, delta.m_x);
        rot.m_x = 0.0f;
        rot.m_y = 0.0f;
        rot.m_z = angle;
        float lengthSq = delta.m_z * delta.m_z + (delta.m_x * delta.m_x + delta.m_y * delta.m_y);
        float length;
        if ((float)fabs(lengthSq) <= 1.17549435e-38f) {
            length = 0.0f;
        } else {
            length = lengthSq * rsqrtf(lengthSq);
        }
        float scale = length / 10.0f;
        soEffectModule& effect = moduleAccesser->getEffectModule();
        effect.req((EfID)0x7a, &Vec3f(&collisionLog->m_pos.m_x), &rot, scale, 0, -1);
    }
    Fighter::notifyEventCollisionAbsorber(attackModule, power, collisionLog, groupIndex, posX, posY, moduleAccesser);
}

// The absorbed hit heals: the amount and the side were stored by the absorber handler.
bool ftLucas::notifyEventCollisionAbsorberCheck() {
    soWorkManageModule& work = m_moduleAccesser->getWorkManageModule();
    float side;
    float amount = work.getFloat(0x11000013);
    side = work.getFloat(0x11000014);
    work.setFloat(0.0f, 0x11000013);
    work.setFloat(0.0f, 0x11000014);
    if (amount > 0.0f) {
        soPostureModule& posture = m_moduleAccesser->getPostureModule();
        soStatusModule& status = m_moduleAccesser->getStatusModule();
        soMotionModule& motion = m_moduleAccesser->getMotionModule();
        soDamageModule& damage = m_moduleAccesser->getDamageModule();
        float current = damage.getDamage(0);
        if (current - amount < 0.0f) {
            amount = amount + (current - amount);
        }
        damage.addDamage(-amount, 0);
        posture.setLr(side);
        float* table = *reinterpret_cast<float**>(reinterpret_cast<u8*>(m_commonData) + 0x88);
        if (!(status.getStatusKind() == 0x120 && motion.getFrame() <= table[2])) {
            status.changeStatusRequest(0x120, m_moduleAccesser);
        }
    }
    return false;
}

// The reflector (PK Flash counter?) keeps two flags for the frame: the hit was too weak for it (unk48CC4[0]) or it stopped it
// (unk48CC4[1]). HYPOTHESIS: names of both flags.
void ftLucas::notifyEventCollisionReflector(soCollisionAttackModule* attackModule, float power, soCollisionLog* collisionLog, int groupIndex, float posX, float posY, soModuleAccesser* moduleAccesser) {
    if ((s32)groupIndex == 2) {
        if (power >= m_moduleAccesser->getCollisionReflectorModule().getAttackLimit(groupIndex)) {
            unk48CC4[1] = 1;
            return;
        }
        unk48CC4[0] = 1;
    }
    Fighter::notifyEventCollisionReflector(attackModule, power, collisionLog, groupIndex, posX, posY, moduleAccesser);
}

bool ftLucas::notifyEventCollisionReflectorCheck() {
    if (unk48CC4[0] == 1) {
        return true;
    }
    if (unk48CC4[1] == 1) {
        m_moduleAccesser->getCollisionReflectorModule().setStatus(0, 0, 2);
    }
    return Fighter::notifyEventCollisionReflectorCheck();
}

// The link events of the Rope Snake and its neighbours. HYPOTHESIS: the event layout (kind, handled flag, a vector or words at
// +8) follows how the handlers read it.
struct ftLucasLinkEventView {
    int kind;
    u8 handled;
    u8 pad[3];
    Vec3f value;
};

void ftLucas::notifyEventLink(soLinkEventArgs* eventInfo, soModuleAccesser* moduleAccesser, StageObject* stageObj, int unk4) {
    ftLucasLinkEventView* event = reinterpret_cast<ftLucasLinkEventView*>(eventInfo);
    if (stageObj->soGetKind() == 2) {
        switch (stageObj->soGetSubKind()) {
        case 0x52:
            switch (event->kind) {
            case 0x838:
                if (m_moduleAccesser->getLinkModule().isLinked(0)) {
                    StageObject* node = m_moduleAccesser->getLinkModule().getNode(0);
                    if (node != NULL) {
                        event->value = soExternalValueAccesser::getPos(node);
                        event->handled = 1;
                    }
                }
                break;
            case 0x839:
                moduleAccesser->getStatusModule().changeStatusRequest(0x39, moduleAccesser);
                break;
            case 0x83b: {
                int* constant = static_cast<int*>(soValueAccesser::getConstantIndefinite(moduleAccesser, 0xa80e, 0));
                moduleAccesser->getWorkManageModule().setInt(*constant, 0x20000001);
                moduleAccesser->getStatusModule().changeStatusRequest(0x81, moduleAccesser);
                if (moduleAccesser->getGenerateArticleManageModule().isExist(4) == 1) {
                    soLinkModule& link = moduleAccesser->getLinkModule();
                    if (link.link(3, moduleAccesser->getGenerateArticleManageModule().getArticle(4)->getTaskId()) == 1) {
                        moduleAccesser->getLinkModule().setModelConstraintPosOrt(3, moduleAccesser->getModelModule().getCorrectNodeId(0x12e), *reinterpret_cast<int*>(&event->value.m_x), 5, false);
                    }
                }
                break;
            }
            case 0x83c:
                if (moduleAccesser->getGroundModule().isStCliff(0) != 0) {
                    moduleAccesser->getStatusModule().changeStatusRequest(0x75, moduleAccesser);
                } else {
                    moduleAccesser->getStatusModule().changeStatusRequest(0x7b, moduleAccesser);
                }
                break;
            case 0x83e:
                moduleAccesser->getStatusModule().changeStatusRequest(0x83, moduleAccesser);
                break;
            case 0x83a:
                *reinterpret_cast<int*>(&event->value.m_x) = moduleAccesser->getModelModule().getCorrectNodeId(0x12e);
                event->handled = 1;
                break;
            }
            break;
        case 0x4d:
            switch (event->kind) {
            case 0x838:
                if (moduleAccesser->getStatusModule().getStatusKind() == 0x117) {
                    moduleAccesser->getStatusModule().changeStatusRequest(0x119, moduleAccesser);
                }
                break;
            }
            return;
        case 0x4f:
            switch (event->kind) {
            case 0x838:
                if (moduleAccesser->getLinkModule().isLink(6)) {
                    moduleAccesser->getLinkModule().unlink(6);
                }
                break;
            }
            return;
        default:
            break;
        }
    }
    Fighter::notifyEventLink(eventInfo, moduleAccesser, stageObj, unk4);
}

// ---- the activators of the articles ---------------------------------------------------------------------------------

// PK Flash starts through the transactor.
// BYTES: a plain static function ahead of the transactor's accessor: it is inlined into the article mediator and dropped,
// and its use is what makes the compiler write the inline accessor here instead of after the mediator.
static bool ftLucasActivatePKFlash(wnLucasPKFlash* weapon, soModuleAccesser* acc) {
    return ftLucasTransactor::getInstance()->activeArticle1(weapon, acc);
}

// BYTES: inline, so the static is a weak object at the end of .bss, after the null array's (link order); the function
// addresses the guard, the object and the destructor registration separately instead of from one pooled BSS base.
#pragma pool_data off
inline ftLucasTransactor* ftLucasTransactor::getInstance() {
    static ftLucasTransactor instance;
    return &instance;
}
#pragma pool_data reset

// PK Fire: leaves from the hand with the speed and the angle of the fighter data (one pair in the air, one on the ground).
// HYPOTHESIS: the floats behind data+0x80 are, in order, air angle / air speed / ground angle / ground speed / hand offset.
bool ftLucas::activeArticle(wnLucasPKFire* weapon, soModuleAccesser* acc) {
    const float* params = *reinterpret_cast<float**>(reinterpret_cast<u8*>(g_ftCommonDataAccesser.getData(Fighter_Lucas)) + 0x80);
    Fighter& founder = dynamic_cast<Fighter&>(*acc->m_stageObject);
    Vec3f pos = acc->getModelModule().getNodeGlobalPosition(0x39, false);
    float lr = acc->getPostureModule().getLr();
    float scale = acc->getPostureModule().getScale();
    pos.m_x += lr * (params[4] * scale);
    pos.m_y += params[5] * scale;
    pos.m_z = 0.0f;
    float angle;
    float speed;
    if (acc->getSituationModule().getKind() == 0) {
        angle = params[2];
        speed = params[3];
    } else {
        angle = params[0];
        speed = params[1];
    }
    float c = cos(angle);
    Vec2f vel;
    vel.m_x = lr * (speed * c);
    float s = sin(angle);
    vel.m_y = speed * s;
    angle = 57.29578f * -angle;
    s32 taskId = founder.m_taskId;
    weapon->activate(taskId, founder.getOwner()->getTeam(), &pos, &vel, lr, angle);
    return false;
}

// PK Thunder: the head leaves from the hand and is linked to the fighter.
bool ftLucas::activeArticle(wnLucasPKThunder* weapon, soModuleAccesser* acc) {
    s32 taskId;
    Fighter* founder = &dynamic_cast<Fighter&>(*acc->m_stageObject);
    Vec3f pos = acc->getModelModule().getNodeGlobalPosition(0x27, false);
    float lr = acc->getPostureModule().getLr();
    taskId = founder->m_taskId;
    weapon->activate(taskId, founder->getOwner()->getTeam(), &pos, lr);
    acc->getLinkModule().link(6, weapon->m_taskId);
    return true;
}

// PK Starstorm: the stars rain from the top of the camera area; the first one decides the side, the following ones alternate.
// HYPOTHESIS: the camera view and the parameter block below only name the fields this function reads.
struct ftLucasCameraView {
    u8 unk0[0x148];
    float left;
    float right;
    float top;
    float bottom;
    float left2;
    float right2;
};

struct ftLucasStarStormParam {
    float unk0;
    float spreadTop;
    float spreadBottom;
    float unkC;
    float unk10;
    float unk14;
    s32 centerChance;
};

bool ftLucas::activeArticle(wnLucasPKStarStorm* weapon, soModuleAccesser* acc) {
    s32 taskId;
    soWorkManageModule& work = acc->getWorkManageModule();
    Fighter& founder = dynamic_cast<Fighter&>(*acc->m_stageObject);
    const ftLucasStarStormParam* param = *reinterpret_cast<ftLucasStarStormParam**>(reinterpret_cast<u8*>(g_ftCommonDataAccesser.getData(Fighter_Lucas)) + 0x90);
    if (work.getInt(0x10000040) == 0) {
        if (randi(2) == 0) {
            work.setFloat(1.0f, 0x11000017);
        } else {
            work.setFloat(-1.0f, 0x11000017);
        }
    }
    ftLucasCameraView* camera = reinterpret_cast<ftLucasCameraView*>(CameraController::getInstance());
    float side;
    float center;
    float spread;
    if (randi(param->centerChance) == 0) {
        ftLucasCameraView* camera2 = reinterpret_cast<ftLucasCameraView*>(CameraController::getInstance());
        float last = work.getFloat(0x11000018);
        side = 1.0f;
        if (side == last) {
            side = -1.0f;
        }
        work.setFloat(side, 0x11000018);
        if (1.0f == side) {
            spread = 0.5f * fn_114_C4CC(camera->right - camera2->right2);
            center = camera->right + spread;
            spread = 1.0f;
        } else {
            spread = 0.5f * fn_114_C4CC(camera->left - camera2->left2);
            center = camera->left - spread;
            spread = -1.0f;
        }
    } else {
        side = work.getFloat(0x11000017);
        spread = 0.5f * fn_114_C4CC(camera->right - camera->left);
        center = spread + camera->left;
        spread = side * (spread * randf());
        float next = 1.0f;
        if (next == side) {
            next = -1.0f;
        }
        work.setFloat(next, 0x11000017);
    }
    float fromX = center + param->spreadTop * spread;
    float toX = center + param->spreadBottom * spread;
    float fromY = camera->top;
    Vec2f from;
    from.m_x = fromX;
    from.m_y = fromY;
    float toY = camera->bottom;
    Vec2f to;
    to.m_x = toX;
    to.m_y = toY;
    Vec2f dir = from - to;
    float angle = atan2f(-dir.m_x, dir.m_y);
    taskId = founder.m_taskId;
    weapon->activate(taskId, founder.getOwner()->getTeam(), &Vec3f(from, 0.0f), angle);
    soLogAttackInfo logAttackInfo(work.getInt(0x10000041), 0x3d);
    weapon->setLogAttackInfo(&logAttackInfo);
    return false;
}

// Rope Snake: started with the resource id of the fighter; in three of the grab-hold statuses it is also linked to the fighter.
// HYPOTHESIS: names of the two flags; the statuses 0x34, 0x36 and 0x38 are the ones that carry the link.
bool ftLucas::activeArticle(wnLucasHimohebi* weapon, soModuleAccesser* acc) {
    s32 taskId;
    Fighter& founder = dynamic_cast<Fighter&>(*acc->m_stageObject);
    s32 status = acc->getStatusModule().getStatusKind();
    bool attach = status == 0x7f;
    bool linked = status == 0x34 || status == 0x36 || status == 0x38;
    soResourceModule& resources = acc->getResourceModule();
    taskId = founder.getTaskId();
    float lr = acc->getPostureModule().getLr();
    weapon->activate(taskId, resources.getResourceIdAccesser()->getEtcResId(), founder.getOwner()->getTeam(), lr, attach, linked);
    if (linked) {
        soLinkModule& link = acc->getLinkModule();
        if (link.link(3, weapon->getTaskId())) {
            link.setModelConstraintPosOrt(3, acc->getModelModule().getCorrectNodeId(0x12c), 0xb, 1, false);
        }
    }
    return true;
}

// ---- the article mediator -------------------------------------------------------------------------------------------
// Slots: 0 PK Flash, 1 PK Fire, 2 PK Thunder, 3 PK Starstorm, 4 Rope Snake (the rest are unused).

#define FT_LUCAS_UNUSED_SLOTS(value) \
    WN_ARTICLE_UNUSED_SLOT(5, value) WN_ARTICLE_UNUSED_SLOT(6, value) \
    WN_ARTICLE_UNUSED_SLOT(7, value) WN_ARTICLE_UNUSED_SLOT(8, value) WN_ARTICLE_UNUSED_SLOT(9, value) \
    WN_ARTICLE_UNUSED_SLOT(10, value) WN_ARTICLE_UNUSED_SLOT(11, value) WN_ARTICLE_UNUSED_SLOT(12, value) \
    WN_ARTICLE_UNUSED_SLOT(13, value) WN_ARTICLE_UNUSED_SLOT(14, value) WN_ARTICLE_UNUSED_SLOT(15, value) \
    WN_ARTICLE_UNUSED_SLOT(16, value)

template <class W> struct ftLucasArticleActivator;
template <> struct ftLucasArticleActivator<wnLucasPKFlash> {
    static bool activate(wnLucasPKFlash* weapon, soModuleAccesser* acc) {
        return ftLucasActivatePKFlash(weapon, acc);
    }
};
template <> struct ftLucasArticleActivator<wnLucasPKFire> {
    static bool activate(wnLucasPKFire* weapon, soModuleAccesser* acc) { return ftLucas::activeArticle(weapon, acc); }
};
template <> struct ftLucasArticleActivator<wnLucasPKThunder> {
    static bool activate(wnLucasPKThunder* weapon, soModuleAccesser* acc) { return ftLucas::activeArticle(weapon, acc); }
};
template <> struct ftLucasArticleActivator<wnLucasPKStarStorm> {
    static bool activate(wnLucasPKStarStorm* weapon, soModuleAccesser* acc) { return ftLucas::activeArticle(weapon, acc); }
};
template <> struct ftLucasArticleActivator<wnLucasHimohebi> {
    static bool activate(wnLucasHimohebi* weapon, soModuleAccesser* acc) { return ftLucas::activeArticle(weapon, acc); }
};

// Defined in the order of the original code.
template <class AssignmentList, class KindInfo, class Extra>
soArticle* soArticleMediatorImpl<ftLucasArticleList, AssignmentList, KindInfo, Extra>::generate(s32 articleId, soModuleAccesser* acc) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerate<ftLucasArticleActivator<wnLucasPKFlash> >(static_cast<ftLucasFlashLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerate<ftLucasArticleActivator<wnLucasPKFire> >(static_cast<ftLucasFireLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotGenerate<ftLucasArticleActivator<wnLucasPKThunder> >(static_cast<ftLucasThunderLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 3: return wnArticleSlotGenerate<ftLucasArticleActivator<wnLucasPKStarStorm> >(static_cast<ftLucasStarStormLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 4: return wnArticleSlotGenerate<ftLucasArticleActivator<wnLucasHimohebi> >(static_cast<ftLucasHimohebiLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    FT_LUCAS_UNUSED_SLOTS(wnGetNullArticle())
    default: return wnGetNullArticle();
    }
}

template <class AssignmentList, class KindInfo, class Extra>
bool soArticleMediatorImpl<ftLucasArticleList, AssignmentList, KindInfo, Extra>::isGeneratable(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return isGeneratableSlot<ftLucasFlashLevel>(WN_ARTICLE_SLOT_TAGS);
    case 1: return isGeneratableSlot<ftLucasFireLevel>(WN_ARTICLE_SLOT_TAGS);
    case 2: return isGeneratableSlot<ftLucasThunderLevel>(WN_ARTICLE_SLOT_TAGS);
    case 3: return isGeneratableSlot<ftLucasStarStormLevel>(WN_ARTICLE_SLOT_TAGS);
    case 4: return isGeneratableSlot<ftLucasHimohebiLevel>(WN_ARTICLE_SLOT_TAGS);
    FT_LUCAS_UNUSED_SLOTS(false)
    default: return false;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftLucasArticleList, AssignmentList, KindInfo, Extra>::getActiveNum(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return getActiveNumSlot<ftLucasFlashLevel>(WN_ARTICLE_SLOT_TAGS);
    case 1: return getActiveNumSlot<ftLucasFireLevel>(WN_ARTICLE_SLOT_TAGS);
    case 2: return getActiveNumSlot<ftLucasThunderLevel>(WN_ARTICLE_SLOT_TAGS);
    case 3: return getActiveNumSlot<ftLucasStarStormLevel>(WN_ARTICLE_SLOT_TAGS);
    case 4: return getActiveNumSlot<ftLucasHimohebiLevel>(WN_ARTICLE_SLOT_TAGS);
    FT_LUCAS_UNUSED_SLOTS(0)
    default: return 0;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftLucasArticleList, AssignmentList, KindInfo, Extra>::getGenerateMaxNum(s32 articleId) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerateMaxNum(2, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotGenerateMaxNum(2, WN_ARTICLE_SLOT_TAGS);
    case 3: return wnArticleSlotGenerateMaxNum(16, WN_ARTICLE_SLOT_TAGS);
    case 4: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    FT_LUCAS_UNUSED_SLOTS(0)
    default: return 0;
    }
}

// Shooting only type-checks the articles, except PK Flash, which the transactor shoots.
template <int S, int L>
inline bool ftLucasShootSlot0(soModuleAccesser* acc, soArticle* article, const soIntToType<S>&, const soIntToType<L>&) {
    return ftLucasTransactor::getInstance()->shootArticle1(&dynamic_cast<wnLucasPKFlash&>(*article), acc);
}

template <class AssignmentList, class KindInfo, class Extra>
bool soArticleMediatorImpl<ftLucasArticleList, AssignmentList, KindInfo, Extra>::shoot(soModuleAccesser* acc, soArticle* article) {
    switch (article->getArticleId()) {
    case 0: return ftLucasShootSlot0(acc, article, WN_ARTICLE_SLOT_TAGS);
    case 1: return shootSlot<wnLucasPKFire>(article, WN_ARTICLE_SLOT_TAGS);
    case 2: return shootSlot<wnLucasPKThunder>(article, WN_ARTICLE_SLOT_TAGS);
    case 3: return shootSlot<wnLucasPKStarStorm>(article, WN_ARTICLE_SLOT_TAGS);
    case 4: return shootSlot<wnLucasHimohebi>(article, WN_ARTICLE_SLOT_TAGS);
    FT_LUCAS_UNUSED_SLOTS(true)
    default: return false;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
void soArticleMediatorImpl<ftLucasArticleList, AssignmentList, KindInfo, Extra>::deactivate() {
    m_pools.deactivate();
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftLucasArticleList, AssignmentList, KindInfo, Extra>::getMediateNum() { return 5; }

template <class AssignmentList, class KindInfo, class Extra>
void soArticleMediatorImpl<ftLucasArticleList, AssignmentList, KindInfo, Extra>::setAutoRecycle(bool enabled) { m_autoRecycle = enabled; }
