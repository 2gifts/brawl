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
#define FT_NESS_ARTICLE_POOLS
#define FT_PARAM_ACCESSER_TYPED_DTOR
#define FT_NO_REFLECTOR_INSTANTIATION
#define FT_DISGUISE_NULL_ENTRIES_INLINE // BYTES, link order: ft/builder/ft_builder_animcmd.h
#define MT_VEC3F_FROM_ARRAY_CTOR_NOINLINE // BYTES: the absorber handler copies the position of the collision log through this constructor
#define MT_VEC3F_FROM_VEC2_CTOR_NOINLINE // BYTES: soKineticEnergy::getSpeed3f and the articles call this constructor
// PK Thunder's pool of bolts under the original template names (wn/wn_article_pool_lazy.h): this unit owns its holder teardown.
#define WN_NESS_PK_THUNDER_LAZY_POOLS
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
#define FT_ARTICLE_KIND_INFO ftNessArticleKindInfo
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
#include <ft/ness/ft_ness_builder.h>
// BYTES: the original REL keeps the parameter accesser's weak copies (Ex setup and destructor) that nothing references.
#pragma force_active on
#include <ft/ness/ft_ness_extend_param_accesser.h>
#pragma force_active reset
#include <ft/ft_class_info_impl.h>
#include <ft/ness/ft_ness_transactor.h>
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
#include <cm/cm_camera_controller.h>

#undef WN_ARTICLE_NATIVE_BUILDERS
#define FT_BC ftNessBuildConfig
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
static inline ftClassInfo* ftNessNameClassInfo(soNullable* info) { return dynamic_cast<ftClassInfo*>(info); }

// MATCH-ONLY: an inline function in a header of the original casts a stage object to the article class; the cast puts the type
// names of the article among the first data of the unit (link order).
static inline Weapon& ftNessArticleOwner(StageObject& object) { return dynamic_cast<Weapon&>(object); }

ftNessExtendParamAccesser g_ftNessExtendParamAccesser;

ftClassInfoImpl<Fighter_Ness, ftNess> g_ftClassInfoNess;

// HYPOTHESIS: unnamed status process instances (not yet named in symbols.txt).
extern "C" {
extern soStatusUniqProcess g_ftNessStatusUniqProcessSpecialN;
extern soStatusUniqProcess g_ftNessStatusUniqProcessAttackHi4Start;
extern soStatusUniqProcess g_ftNessStatusUniqProcessAttackHi4;
extern soStatusUniqProcess g_ftNessStatusUniqProcessAttackS4;
extern soStatusUniqProcess g_ftNessStatusUniqProcessSpecialS;
extern soStatusUniqProcess g_ftNessStatusUniqProcessSpecialHi;
extern soStatusUniqProcess g_ftNessStatusUniqProcessSpecialHiAttack;
extern soStatusUniqProcess g_ftNessStatusUniqProcessSpecialHiReflect;
extern soStatusUniqProcess g_ftNessStatusUniqProcessSpecialLwHold;
}
extern soStatusUniqProcess g_ftStatusUniqProcessAttackAirInheritJumpAerialMotion;
extern soStatusUniqProcess g_ftStatusUniqProcessEscapeAirInheritJumpAerialMotion;
extern soStatusUniqProcess g_ftNessStatusUniqProcessSpecialLw;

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
struct ftNessArticleKind : wnArticleKindInfo {
    ftKind getSubKind() const { return static_cast<ftKind>(subKind); }
    ftNessArticleKind() {
        kind = 0;
        subKind = Fighter_Ness;
    }
};

// Keep explicit holder bodies where the pool calls them out of line.
FT_DEFINE_ARTICLE_HOLDER_MEMBER(inline, wnNessPKFlash, const wnNessPKFlashData, 0, ftNessArticleKind, getWeaponData121)
FT_DEFINE_ARTICLE_HOLDER_MEMBER(inline, wnNessPKFire, const wnNessPKFireData, 1, ftNessArticleKind, getWeaponData122)
FT_DEFINE_ARTICLE_HOLDER_MEMBER(inline, wnNessPKThunder, const wnNessPKThunderData, 2, ftNessArticleKind, getWeaponData123)
FT_DEFINE_ARTICLE_HOLDER_MEMBER(inline, wnNessPKStarStorm, const wnNessPKStarStormData, 3, ftNessArticleKind, getWeaponData125)
FT_DEFINE_ARTICLE_HOLDER_MEMBER(inline, wnNessYoyo, const wnNessYoyoData, 4, ftNessArticleKind, getWeaponData126)
FT_DEFINE_ARTICLE_HOLDER_MEMBER(inline, wnNessYoyoHead, const wnNessYoyoHeadData, 5, ftNessArticleKind, getWeaponData127)

ftNess::ftNess(s32 entryId,
                 Heaps::HeapType instHeap,
                 Heaps::HeapType nwModelInstHeap,
                 Heaps::HeapType nwMotionInstHeap) :
    ftFighterBuilder<ftNessBuildConfig>(entryId,
                                         Fighter_Ness,
                                         instHeap,
                                         nwModelInstHeap,
                                         nwMotionInstHeap),
    m_data(g_ftCommonDataAccesser.getData(Fighter_Ness)) {
    unk4AE24 = 0;
    unk4AE25 = 0;

    // Ness owns 15 character action slots; the unused ones keep the shared null process.
    soStatusUniqProcess* processes[15] = {0};
    processes[0] = &g_ftNessStatusUniqProcessSpecialN;
    processes[1] = &g_ftNessStatusUniqProcessSpecialS;
    processes[3] = &g_ftNessStatusUniqProcessSpecialLw;
    processes[5] = &g_ftNessStatusUniqProcessSpecialN;
    processes[6] = &g_ftNessStatusUniqProcessSpecialN;
    processes[7] = &g_ftNessStatusUniqProcessSpecialN;
    processes[8] = &g_ftNessStatusUniqProcessSpecialHi;
    processes[10] = &g_ftNessStatusUniqProcessSpecialHiAttack;
    processes[11] = &g_ftNessStatusUniqProcessSpecialHiReflect;
    processes[12] = &g_ftNessStatusUniqProcessSpecialLwHold;
    processes[13] = &g_ftNessStatusUniqProcessSpecialLwHold;
    m_moduleAccesser->getStatusModule().addRangeUniqProc(processes, 15);

    // Generic aerial transitions and the smash attack actions override entries outside the consecutive character range.
    m_moduleAccesser->getStatusModule().setUniqProc(0x33, &g_ftStatusUniqProcessAttackAirInheritJumpAerialMotion);
    m_moduleAccesser->getStatusModule().setUniqProc(0x21, &g_ftStatusUniqProcessEscapeAirInheritJumpAerialMotion);
    m_moduleAccesser->getStatusModule().setUniqProc(0x2C, &g_ftNessStatusUniqProcessAttackS4);
    m_moduleAccesser->getStatusModule().setUniqProc(0x30, &g_ftNessStatusUniqProcessAttackHi4Start);
    m_moduleAccesser->getStatusModule().setUniqProc(0x31, &g_ftNessStatusUniqProcessAttackHi4Start);
    m_moduleAccesser->getStatusModule().setUniqProc(0x32, &g_ftNessStatusUniqProcessAttackHi4);
    m_moduleAccesser->getStatusModule().setUniqProc(0x2D, &g_ftNessStatusUniqProcessAttackHi4Start);
    m_moduleAccesser->getStatusModule().setUniqProc(0x2E, &g_ftNessStatusUniqProcessAttackHi4Start);
    m_moduleAccesser->getStatusModule().setUniqProc(0x2F, &g_ftNessStatusUniqProcessAttackHi4);

    // HYPOTHESIS: as in Lucas, the common data record (+0x8c) holds a sphere that is installed as the absorber shape (PSI Magnet)
    // and the reflector comes from the record at +0x94.
    soCollisionShieldData absorberShape;
    u8 reflectorShape[0x20];
    ftReflectorGroupDraft reflectorGroup;
    soCollisionShieldGroupData absorberGroup;
    const float* sphere = *reinterpret_cast<const float**>(reinterpret_cast<u8*>(m_data) + 0x8c);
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

    void* reflectorRecord = *reinterpret_cast<void**>(reinterpret_cast<u8*>(m_data) + 0x94);
    FT_REFLECTOR_GROUP_CLEAR(reflectorGroup);
    ftUtil::convertReflectorData(reflectorRecord, reflectorShape, &reflectorGroup);
    m_moduleAccesser->getCollisionReflectorModule().add(reinterpret_cast<soCollisionReflectorGroupData*>(&reflectorGroup), 2);
    m_moduleAccesser->getCollisionReflectorModule().setStatus(0, 0, 2);
}

void** ftNess::getExtendParam() {
    return m_data->extendParam;
}

void ftNess::processUpdate() {
    Fighter::processUpdate();
    unk4AE25 = 0;
    unk4AE24 = 0;
}

// The absolute-value helper the other Ness units also call (placeholder name: they declare it extern "C").
extern "C" float fn_101_CA34(float x) __attribute__((never_inline));

// ---- fighter events ---------------------------------------------------------------------------------------------------
// HYPOTHESIS: work variables (names from how the statuses use them): flag 0x1200003d, floats 0x11000015 and 0x11000016, int
// 0x10000040 belong to the PK Starstorm bookkeeping; they are reset when the fighter starts and when it dies.

// HYPOTHESIS: a timed effect that spawns article 3 repeatedly: the work floats 0x11000015/0x11000016 are its interval and
// timer, the work int 0x10000040 counts the spawns, and the flag 0x1200003d keeps it running until the data table (+0x90)
// limit is reached.
void ftNess::processFixPosition() {
    if (soSlow::getInstance()->isAdjust() == true) {
        soWorkManageModule& work = m_moduleAccesser->getWorkManageModule();
        if (work.isFlag(0x1200003d)) {
            soGenerateArticleManageModule& articles = m_moduleAccesser->getGenerateArticleManageModule();
            float* table = *reinterpret_cast<float**>(reinterpret_cast<u8*>(m_data) + 0x90);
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

void ftNess::onStart(int param) {
    Fighter::onStart(param);
    soWorkManageModule& work = m_moduleAccesser->getWorkManageModule();
    work.offFlag(0x1200003d);
    work.setFloat(0.0f, 0x11000015);
    work.setFloat(0.0f, 0x11000016);
    work.setInt(0, 0x10000040);
    wnLassoGetAltStatus(m_moduleAccesser)->slot94();
}

void ftNess::toDead(Dead::Reason deadReason) {
    Fighter::toDead(deadReason);
    soWorkManageModule& work = m_moduleAccesser->getWorkManageModule();
    work.offFlag(0x1200003d);
    work.setFloat(0.0f, 0x11000015);
    work.setFloat(0.0f, 0x11000016);
    work.setInt(0, 0x10000040);
}

// PSI Magnet (shared with Lucas): a hit that lands in the absorber is turned into healing (stored in the work module for the absorber check) and
// the effect of the hit flows towards the fighter. HYPOTHESIS: the log position is the hit position; the table behind
// the the instance data +0x88 holds the heal scale (+0x14) and its cap (+0x18).
void ftNess::notifyEventCollisionAbsorber(soCollisionAttackModule* attackModule, float power, soCollisionLog* collisionLog, int groupIndex, float posX, float posY, soModuleAccesser* moduleAccesser) {
    if (groupIndex == 0) {
        soWorkManageModule& work = m_moduleAccesser->getWorkManageModule();
        soPostureModule& posture = m_moduleAccesser->getPostureModule();
        float* table = *reinterpret_cast<float**>(reinterpret_cast<u8*>(m_data) + 0x88);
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
        Vec3f node = moduleAccesser->getModelModule().getNodeGlobalOffsetFromTop(0x25);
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
bool ftNess::notifyEventCollisionAbsorberCheck() {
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
        float* table = *reinterpret_cast<float**>(reinterpret_cast<u8*>(m_data) + 0x88);
        if (!(status.getStatusKind() == 0x11f && motion.getFrame() <= table[2])) {
            status.changeStatusRequest(0x11f, m_moduleAccesser);
        }
    }
    return false;
}

// The reflector keeps two flags for the frame: the hit was too weak for it (unk4AE24) or it stopped it (unk4AE25).
// HYPOTHESIS: names of both flags.
void ftNess::notifyEventCollisionReflector(soCollisionAttackModule* attackModule, float power, soCollisionLog* collisionLog, int groupIndex, float posX, float posY, soModuleAccesser* moduleAccesser) {
    if ((s32)groupIndex == 2) {
        if (power >= m_moduleAccesser->getCollisionReflectorModule().getAttackLimit(groupIndex)) {
            unk4AE25 = 1;
            return;
        }
        unk4AE24 = 1;
    }
    Fighter::notifyEventCollisionReflector(attackModule, power, collisionLog, groupIndex, posX, posY, moduleAccesser);
}

bool ftNess::notifyEventCollisionReflectorCheck() {
    if (unk4AE24 == 1) {
        return true;
    }
    if (unk4AE25 == 1) {
        m_moduleAccesser->getCollisionReflectorModule().setStatus(0, 0, 2);
    }
    return Fighter::notifyEventCollisionReflectorCheck();
}

// The link events of the Yo-Yo head and its neighbours. HYPOTHESIS: the event layout (kind, handled flag, a vector or two words
// at +8) follows how the handlers read it.
struct ftNessLinkEventView {
    int kind;
    u8 handled;
    u8 pad[3];
    Vec3f value;
};

void ftNess::notifyEventLink(soLinkEventArgs* eventInfo, soModuleAccesser* moduleAccesser, StageObject* stageObj, int unk4) {
    ftNessLinkEventView* event = reinterpret_cast<ftNessLinkEventView*>(eventInfo);
    if (stageObj->soGetKind() == 2) {
        switch (stageObj->soGetSubKind()) {
        case 0x6c:
            switch (event->kind) {
            case 0x83f:
                moduleAccesser->getStopModule().setHitStopFrame(*reinterpret_cast<u32*>(&event->value.m_x), *reinterpret_cast<bool*>(&event->value.m_y));
                break;
            case 0x840:
                if (moduleAccesser->getGroundModule().isTouch((grCollStatus::TouchMask)8, 0)) {
                    event->value = Vec3f(moduleAccesser->getGroundModule().getTouchNormal(8, 0), 0.0f);
                    event->handled = 1;
                }
                break;
            }
            return;
        case 0x66:
            switch (event->kind) {
            case 0x838:
                if (moduleAccesser->getStatusModule().getStatusKind() == 0x117) {
                    moduleAccesser->getStatusModule().changeStatusRequest(0x119, moduleAccesser);
                }
                break;
            }
            return;
        case 0x68:
            switch (event->kind) {
            case 0x838:
                if (moduleAccesser->getLinkModule().isLink(6)) {
                    moduleAccesser->getLinkModule().unlink(6);
                }
                break;
            }
            return;
        }
    }
    Fighter::notifyEventLink(eventInfo, moduleAccesser, stageObj, unk4);
}

void ftNess::notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser) {
    Fighter::notifyEventChangeStatus(statusKind, prevStatusKind, statusData, moduleAccesser);
    if (statusKind == 0x116) {
        int value = getOwner()->getLog().m_logDataAccesser.getInt(0xc, 0);
        moduleAccesser->getWorkManageModule().setInt(value, 0x10000041);
    }
}

// ---- the activators of the articles ---------------------------------------------------------------------------------

// PK Flash starts through the transactor.
// BYTES: a plain static function ahead of the transactor's accessor: it is inlined into the article mediator and dropped,
// and its use is what makes the compiler write the inline accessor here instead of after the mediator.
static bool ftNessActivatePKFlash(wnNessPKFlash* weapon, soModuleAccesser* acc) {
    return ftNessTransactor::getInstance()->activeArticle1(weapon, acc);
}

// BYTES: inline, so the static is a weak object at the end of .bss, after the null array's (link order); the function
// addresses the guard, the object and the destructor registration separately instead of from one pooled BSS base.
#pragma pool_data off
inline ftNessTransactor* ftNessTransactor::getInstance() {
    static ftNessTransactor instance;
    return &instance;
}
#pragma pool_data reset

// PK Fire: leaves from the hand with the speed and the angle of the fighter data (one pair in the air, one on the ground).
// HYPOTHESIS: the floats behind data+0x80 are, in order, air angle / air speed / ground angle / ground speed / hand offset.
bool ftNess::activeArticle(wnNessPKFire* weapon, soModuleAccesser* acc) {
    const float* params = *reinterpret_cast<float**>(reinterpret_cast<u8*>(g_ftCommonDataAccesser.getData(Fighter_Ness)) + 0x80);
    Fighter& founder = dynamic_cast<Fighter&>(*acc->m_stageObject);
    Vec3f pos = acc->getModelModule().getNodeGlobalPosition(0x3b, false);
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
bool ftNess::activeArticle(wnNessPKThunder* weapon, soModuleAccesser* acc) {
    s32 taskId;
    Fighter* founder = &dynamic_cast<Fighter&>(*acc->m_stageObject);
    Vec3f pos = acc->getModelModule().getNodeGlobalPosition(0x2a, false);
    float lr = acc->getPostureModule().getLr();
    taskId = founder->m_taskId;
    weapon->activate(taskId, founder->getOwner()->getTeam(), &pos, lr);
    acc->getLinkModule().link(6, weapon->m_taskId);
    return true;
}

// PK Starstorm: the stars rain from the top of the camera area; the first one decides the side, the following ones alternate.
// HYPOTHESIS: the camera view and the parameter block below only name the fields this function reads.
struct ftNessCameraView {
    u8 unk0[0x148];
    float left;
    float right;
    float top;
    float bottom;
    float left2;
    float right2;
};

struct ftNessStarStormParam {
    float unk0;
    float spreadTop;
    float spreadBottom;
    float unkC;
    float unk10;
    float unk14;
    s32 centerChance;
};

bool ftNess::activeArticle(wnNessPKStarStorm* weapon, soModuleAccesser* acc) {
    s32 taskId;
    soWorkManageModule& work = acc->getWorkManageModule();
    Fighter& founder = dynamic_cast<Fighter&>(*acc->m_stageObject);
    const ftNessStarStormParam* param = *reinterpret_cast<ftNessStarStormParam**>(reinterpret_cast<u8*>(g_ftCommonDataAccesser.getData(Fighter_Ness)) + 0x90);
    if (work.getInt(0x10000040) == 0) {
        if (randi(2) == 0) {
            work.setFloat(1.0f, 0x11000017);
        } else {
            work.setFloat(-1.0f, 0x11000017);
        }
    }
    ftNessCameraView* camera = reinterpret_cast<ftNessCameraView*>(CameraController::getInstance());
    float side;
    float center;
    float spread;
    if (randi(param->centerChance) == 0) {
        ftNessCameraView* camera2 = reinterpret_cast<ftNessCameraView*>(CameraController::getInstance());
        float last = work.getFloat(0x11000018);
        side = 1.0f;
        if (side == last) {
            side = -1.0f;
        }
        work.setFloat(side, 0x11000018);
        if (1.0f == side) {
            spread = 0.5f * fn_101_CA34(camera->right - camera2->right2);
            center = camera->right + spread;
            spread = 1.0f;
        } else {
            spread = 0.5f * fn_101_CA34(camera->left - camera2->left2);
            center = camera->left - spread;
            spread = -1.0f;
        }
    } else {
        side = work.getFloat(0x11000017);
        spread = 0.5f * fn_101_CA34(camera->right - camera->left);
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

// Yo-Yo: the string is started with the resource id of the fighter; it is not shown while the fighter is in status 0x2d.
extern "C" float fn_101_CA34(float x) {
    return __fabsf(x);
}

bool ftNess::activeArticle(wnNessYoyo* weapon, soModuleAccesser* acc) {
    Fighter& founder = dynamic_cast<Fighter&>(*acc->m_stageObject);
    s32 taskId;
    bool flag = true;
    if (acc->getStatusModule().getStatusKind() == 0x2d) {
        flag = false;
    }
    soResourceModule& resources = acc->getResourceModule();
    taskId = founder.m_taskId;
    weapon->activate(taskId, resources.getResourceIdAccesser()->getEtcResId(), founder.getOwner()->getTeam(), flag);
    return true;
}

// Yo-Yo head: leaves from the hand node, facing the way of the fighter (mirrored in status 0x2d).
bool ftNess::activeArticle(wnNessYoyoHead* weapon, soModuleAccesser* acc) {
    Fighter& founder = dynamic_cast<Fighter&>(*acc->m_stageObject);
    s32 taskId;
    bool flag = true;
    Vec3f pos = acc->getModelModule().getNodeGlobalPosition(0x42, false);
    float lr = acc->getPostureModule().getLr();
    if (acc->getStatusModule().getStatusKind() == 0x2d) {
        lr *= -1.0f;
        flag = false;
    }
    soResourceModule& resources = acc->getResourceModule();
    taskId = founder.m_taskId;
    weapon->activate(taskId, resources.getResourceIdAccesser()->getEtcResId(), founder.getOwner()->getTeam(), lr, &pos, flag);
    return true;
}

// ---- the article mediator -------------------------------------------------------------------------------------------
// Slots: 0 PK Flash, 1 PK Fire, 2 PK Thunder, 3 PK Starstorm, 4 Yo-Yo, 5 Yo-Yo head (the rest are unused).

#define FT_NESS_UNUSED_SLOTS(value) \
    WN_ARTICLE_UNUSED_SLOT(6, value) \
    WN_ARTICLE_UNUSED_SLOT(7, value) WN_ARTICLE_UNUSED_SLOT(8, value) WN_ARTICLE_UNUSED_SLOT(9, value) \
    WN_ARTICLE_UNUSED_SLOT(10, value) WN_ARTICLE_UNUSED_SLOT(11, value) WN_ARTICLE_UNUSED_SLOT(12, value) \
    WN_ARTICLE_UNUSED_SLOT(13, value) WN_ARTICLE_UNUSED_SLOT(14, value) WN_ARTICLE_UNUSED_SLOT(15, value) \
    WN_ARTICLE_UNUSED_SLOT(16, value)

template <class W> struct ftNessArticleActivator;
template <> struct ftNessArticleActivator<wnNessPKFlash> {
    static bool activate(wnNessPKFlash* weapon, soModuleAccesser* acc) {
        return ftNessActivatePKFlash(weapon, acc);
    }
};
template <> struct ftNessArticleActivator<wnNessPKFire> {
    static bool activate(wnNessPKFire* weapon, soModuleAccesser* acc) { return ftNess::activeArticle(weapon, acc); }
};
template <> struct ftNessArticleActivator<wnNessPKThunder> {
    static bool activate(wnNessPKThunder* weapon, soModuleAccesser* acc) { return ftNess::activeArticle(weapon, acc); }
};
template <> struct ftNessArticleActivator<wnNessPKStarStorm> {
    static bool activate(wnNessPKStarStorm* weapon, soModuleAccesser* acc) { return ftNess::activeArticle(weapon, acc); }
};
template <> struct ftNessArticleActivator<wnNessYoyo> {
    static bool activate(wnNessYoyo* weapon, soModuleAccesser* acc) { return ftNess::activeArticle(weapon, acc); }
};
template <> struct ftNessArticleActivator<wnNessYoyoHead> {
    static bool activate(wnNessYoyoHead* weapon, soModuleAccesser* acc) { return ftNess::activeArticle(weapon, acc); }
};

// Defined in the order of the original code.
template <class AssignmentList, class KindInfo, class Extra>
soArticle* soArticleMediatorImpl<ftNessArticleList, AssignmentList, KindInfo, Extra>::generate(s32 articleId, soModuleAccesser* acc) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerate<ftNessArticleActivator<wnNessPKFlash> >(static_cast<ftNessFlashLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerate<ftNessArticleActivator<wnNessPKFire> >(static_cast<ftNessFireLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotGenerate<ftNessArticleActivator<wnNessPKThunder> >(static_cast<ftNessThunderLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 3: return wnArticleSlotGenerate<ftNessArticleActivator<wnNessPKStarStorm> >(static_cast<ftNessStarStormLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 4: return wnArticleSlotGenerate<ftNessArticleActivator<wnNessYoyo> >(static_cast<ftNessYoyoLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 5: return wnArticleSlotGenerate<ftNessArticleActivator<wnNessYoyoHead> >(static_cast<ftNessYoyoHeadLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    FT_NESS_UNUSED_SLOTS(wnGetNullArticle())
    default: return wnGetNullArticle();
    }
}

template <class AssignmentList, class KindInfo, class Extra>
bool soArticleMediatorImpl<ftNessArticleList, AssignmentList, KindInfo, Extra>::isGeneratable(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return isGeneratableSlot<ftNessFlashLevel>(WN_ARTICLE_SLOT_TAGS);
    case 1: return isGeneratableSlot<ftNessFireLevel>(WN_ARTICLE_SLOT_TAGS);
    case 2: return isGeneratableSlot<ftNessThunderLevel>(WN_ARTICLE_SLOT_TAGS);
    case 3: return isGeneratableSlot<ftNessStarStormLevel>(WN_ARTICLE_SLOT_TAGS);
    case 4: return isGeneratableSlot<ftNessYoyoLevel>(WN_ARTICLE_SLOT_TAGS);
    case 5: return isGeneratableSlot<ftNessYoyoHeadLevel>(WN_ARTICLE_SLOT_TAGS);
    FT_NESS_UNUSED_SLOTS(false)
    default: return false;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftNessArticleList, AssignmentList, KindInfo, Extra>::getActiveNum(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return getActiveNumSlot<ftNessFlashLevel>(WN_ARTICLE_SLOT_TAGS);
    case 1: return getActiveNumSlot<ftNessFireLevel>(WN_ARTICLE_SLOT_TAGS);
    case 2: return getActiveNumSlot<ftNessThunderLevel>(WN_ARTICLE_SLOT_TAGS);
    case 3: return getActiveNumSlot<ftNessStarStormLevel>(WN_ARTICLE_SLOT_TAGS);
    case 4: return getActiveNumSlot<ftNessYoyoLevel>(WN_ARTICLE_SLOT_TAGS);
    case 5: return getActiveNumSlot<ftNessYoyoHeadLevel>(WN_ARTICLE_SLOT_TAGS);
    FT_NESS_UNUSED_SLOTS(0)
    default: return 0;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftNessArticleList, AssignmentList, KindInfo, Extra>::getGenerateMaxNum(s32 articleId) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerateMaxNum(2, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotGenerateMaxNum(2, WN_ARTICLE_SLOT_TAGS);
    case 3: return wnArticleSlotGenerateMaxNum(16, WN_ARTICLE_SLOT_TAGS);
    case 4: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    case 5: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    FT_NESS_UNUSED_SLOTS(0)
    default: return 0;
    }
}

// Shooting only type-checks the articles, except PK Flash, which the transactor shoots.
template <int S, int L>
inline bool ftNessShootSlot0(soModuleAccesser* acc, soArticle* article, const soIntToType<S>&, const soIntToType<L>&) {
    return ftNessTransactor::getInstance()->shootArticle1(&dynamic_cast<wnNessPKFlash&>(*article), acc);
}

template <class AssignmentList, class KindInfo, class Extra>
bool soArticleMediatorImpl<ftNessArticleList, AssignmentList, KindInfo, Extra>::shoot(soModuleAccesser* acc, soArticle* article) {
    switch (article->getArticleId()) {
    case 0: return ftNessShootSlot0(acc, article, WN_ARTICLE_SLOT_TAGS);
    case 1: return shootSlot<wnNessPKFire>(article, WN_ARTICLE_SLOT_TAGS);
    case 2: return shootSlot<wnNessPKThunder>(article, WN_ARTICLE_SLOT_TAGS);
    case 3: return shootSlot<wnNessPKStarStorm>(article, WN_ARTICLE_SLOT_TAGS);
    case 4: return shootSlot<wnNessYoyo>(article, WN_ARTICLE_SLOT_TAGS);
    case 5: return shootSlot<wnNessYoyoHead>(article, WN_ARTICLE_SLOT_TAGS);
    FT_NESS_UNUSED_SLOTS(true)
    default: return false;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
void soArticleMediatorImpl<ftNessArticleList, AssignmentList, KindInfo, Extra>::deactivate() {
    m_pools.deactivate();
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftNessArticleList, AssignmentList, KindInfo, Extra>::getMediateNum() { return 6; }

template <class AssignmentList, class KindInfo, class Extra>
void soArticleMediatorImpl<ftNessArticleList, AssignmentList, KindInfo, Extra>::setAutoRecycle(bool enabled) { m_autoRecycle = enabled; }
