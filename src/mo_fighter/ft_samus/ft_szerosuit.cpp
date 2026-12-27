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
#define FT_SZEROSUIT_ARTICLE_POOLS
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
#define FT_ARTICLE_KIND_INFO ftSZerosuitArticleKindInfo
#define FT_WEAK_KINETIC_ENERGY_DTOR
#define MT_VEC3F_CTOR_NOINLINE
#define FT_FIGHTER_ANIMCMD_LONG
#define WN_WEAPON_ANIMCMD_LONG
#define SO_KINETIC_ENERGY_INLINE_CTOR
#define SO_KINETIC_ENERGY_ABSTRACT
#define FT_TEAM_TYPED_INTERFACE
#define FT_KINETIC_IMPL_DTOR_OUT_OF_LINE
#define SO_STATUS_KINETIC_SLOT // the articles: an empty slot between its status and kinetic builders (ft_module_accesser_builder.h)
#define FT_SZEROSUIT_ARTICLE_DTORS
#define FT_SZEROSUIT_TRANSACTOR_3ARG
#define FT_STATUS_NO_TAIL_FOR_WN
#define WN_WEAPON_BUILDER_ENERGIES_BY_CONFIG // the paralyzer and the whip have no movement energies (wn/wn_module_accesser_builder.h)
#define WN_PARAM_CUSTOMIZE_INLINE_DTOR
#define FT_LINK_ORDER // BYTES: the shared headers in the form that gives the order of the original (ft/builder/ft_class_order.h)
#include <ft/ft_event_unit_instance.h> // before the event system headers
#include <ft/builder/ft_class_order.h>
#include <ft/builder/ft_dol_array_list.h>
#include <ft/szerosuit/ft_szerosuit.h>
// BYTES: the original REL keeps the parameter accesser's weak copies (Ex setup and destructor) that nothing references.
#pragma force_active on
#include <ft/szerosuit/ft_szerosuit_extend_param_accesser.h>
#pragma force_active reset
#include <ft/ft_class_info_impl.h>
#include <ft/ft_manager.h>
#include <ft/szerosuit/ft_szerosuit_data.h>
#include <it/it_gen_archive.h>
#pragma dont_inline off
#include <so/so_value_accesser.h>
#include <it/it_manager.h>
#include <so/collision/so_collision_manager.h>
#include <so/so_external_value_accesser.h>
#include <mt/mt_prng.h>
#include <ft/ft_change_succeed_work.h>
#include <ft/samus/ft_samus_status_uniq_process.h>

#undef WN_ARTICLE_NATIVE_BUILDERS
#define FT_BC ftSZerosuitBuildConfig
#include <ft/builder/ft_builder_noinline.h>

// The articles' sound builder inlines this empty destructor (same form as ft_fox.cpp).
inline soSound3dGeneratorAccesserImpl::~soSound3dGeneratorAccesserImpl() { }

inline soStatusModuleImpl::~soStatusModuleImpl() { }

// ftManager::setParamPattern selects the shared parameter-table variation.
extern int g_soValueVariation;
inline int soValueAccesser::getValueVariation() { return g_soValueVariation; }

// HYPOTHESIS: the original writes ftClassInfo's type information with the class vtables, ahead of everything else, so an inline
// function that names the class comes before the globals. Only its effect on the order is known; it emits no code.
static inline ftClassInfo* ftSZerosuitNameClassInfo(soNullable* info) { return dynamic_cast<ftClassInfo*>(info); }

// HYPOTHESIS: likewise an inline function that casts a stage object to the article class puts the type names of the article among
// the first data of the unit.
static inline Weapon& ftSZerosuitArticleOwner(StageObject& object) { return dynamic_cast<Weapon&>(object); }

ftSZerosuitExtendParamAccesser g_ftSZerosuitExtendParamAccesser;

// HYPOTHESIS: item generation sheets of the fighter kind (level 0 and 1) that the TU keeps as records.
itGenSheetKind g_ftSZerosuitGenSheetKind0(static_cast<Stages::srStageKind>(0xff), 0);
itGenSheetKind g_ftSZerosuitGenSheetKind1(static_cast<Stages::srStageKind>(0xff), 1);

ftClassInfoImpl<Fighter_SZeroSuit, ftSZerosuit> g_ftClassInfoSZerosuit;

extern soStatusUniqProcess g_ftSZerosuitStatusUniqProcessSpecialLw;
extern soStatusUniqProcess g_ftSZerosuitStatusUniqProcessSpecialLwKick;
extern soStatusUniqProcess g_ftSZerosuitStatusUniqProcessSpecialLwStep;
extern soStatusUniqProcess g_ftSZerosuitStatusUniqProcessSpecialLwFlip;
extern soStatusUniqProcess g_ftSZerosuitStatusUniqProcessFinalSamus;

// ---- the article holders --------------------------------------------------------------------------------------------
#include <ft/builder/ft_builder_article.h>
struct ftSZerosuitArticleKind : wnArticleKindInfo {
    ftKind getSubKind() const { return static_cast<ftKind>(subKind); }
    ftSZerosuitArticleKind() {
        kind = 0;
        subKind = Fighter_SZeroSuit;
    }
};

// The data blocks of the articles come from the common data accessor of sora_melee (only declared here).

FT_DEFINE_ARTICLE_HOLDER_MEMBER(inline, wnSZerosuitParalyzer, const wnSZerosuitParalyzerData, 0, ftSZerosuitArticleKind, getWeaponData<wnSZerosuitParalyzerData>)
FT_DEFINE_ARTICLE_HOLDER(inline, wnSZerosuitParalyzerBullet, wnSZerosuitParalyzerBulletData, 1, ftSZerosuitArticleKind, getWeaponData82)
FT_DEFINE_ARTICLE_HOLDER_MEMBER(inline, wnSZerosuitWhip, const wnSZerosuitWhipData, 2, ftSZerosuitArticleKind, getWeaponData<wnSZerosuitWhipData>)
FT_DEFINE_ARTICLE_HOLDER_MEMBER(inline, wnSZerosuitArmor, const wnSZerosuitArmorData, 3, ftSZerosuitArticleKind, getWeaponData<wnSZerosuitArmorData>)

ftSZerosuit::ftSZerosuit(s32 entryId,
                         Heaps::HeapType instHeap,
                         Heaps::HeapType nwModelInstHeap,
                         Heaps::HeapType nwMotionInstHeap) :
    ftFighterBuilder<ftSZerosuitBuildConfig>(entryId,
                                             Fighter_SZeroSuit,
                                             instHeap,
                                             nwModelInstHeap,
                                             nwMotionInstHeap),
    m_data(g_ftCommonDataAccesser.getData(Fighter_SZeroSuit)) {
    // Register the status processes in action order.
    soStatusUniqProcess* processes[15] = {0};
    processes[3] = &g_ftSZerosuitStatusUniqProcessSpecialLw;
    processes[8] = &g_ftSZerosuitStatusUniqProcessSpecialLw;
    processes[9] = &g_ftSZerosuitStatusUniqProcessSpecialLwKick;
    processes[10] = &g_ftSZerosuitStatusUniqProcessSpecialLwStep;
    processes[11] = &g_ftSZerosuitStatusUniqProcessSpecialLwFlip;
    processes[12] = &g_ftSZerosuitStatusUniqProcessSpecialLw;
    processes[13] = &g_ftSZerosuitStatusUniqProcessSpecialLw;
    processes[14] = &g_ftSZerosuitStatusUniqProcessFinalSamus;
    m_moduleAccesser->getStatusModule().addRangeUniqProc(processes, 15);
    // HYPOTHESIS: the area data of the kind sits at +0x9C of the fighter data.
    m_moduleAccesser->getAreaModule().addArea(&static_cast<ftSZerosuitData*>(m_data)->additionalAreas);
}

// ---- the fighter -----------------------------------------------------------------------------------------------------
// HYPOTHESIS: work variable 0x10000041 holds the task id of the paralyzer article.
void ftSZerosuit::onActivate() {
    m_moduleAccesser->getWorkManageModule().setInt(-1, 0x10000041);
}

void ftSZerosuit::onDeactivate() {
    itManager::getInstance()->removeItem1(m_taskId);
}

// The paralyzer is generated once and entered; its task id is forgotten again.
void ftSZerosuit::onStart(int startKind) {
    Fighter::onStart(startKind);
    soGenerateArticleManageModule& articles = m_moduleAccesser->getGenerateArticleManageModule();
    if (!articles.isExist(0)) {
        soArticle* article = articles.generate(0, 0, false);
        if (!article->isNull()) {
            articles.entry(article);
        }
    }
    m_moduleAccesser->getWorkManageModule().setInt(-1, 0x10000041);
}

// HYPOTHESIS: the status kinds name the moves that keep or lose the whip (article 2) and the paralyzer (article 0).
void ftSZerosuit::notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser) {
    Fighter::notifyEventChangeStatus(statusKind, prevStatusKind, statusData, moduleAccesser);
    soGenerateArticleManageModule& articles = m_moduleAccesser->getGenerateArticleManageModule();
    if (prevStatusKind == 0x2c || prevStatusKind == 0x32 || prevStatusKind == 0x33 || prevStatusKind == 0x35 || prevStatusKind == 0x37 ||
        prevStatusKind == 0x3c || prevStatusKind == 0x10c || prevStatusKind == 0x10f) {
        articles.removeExist(2, 0);
    } else if (static_cast<u32>(prevStatusKind - 0x113) <= 1) {
        if (statusKind != 0x81 && statusKind != 0x80) {
            articles.removeExist(2, 0);
        }
    } else if (prevStatusKind == 0x34 || prevStatusKind == 0x36 || prevStatusKind == 0x38) {
        if (statusKind != 0x35 && statusKind != 0x37) {
            articles.removeExist(2, 0);
        }
    }
    if (articles.isExist(0)) {
        if (statusKind == 0xbd) {
            articles.remove(0, 0);
        } else {
            if (statusKind != 0x81 && statusKind != 0x80 && statusKind != 0x82 && statusKind != 0x83 &&
                statusKind != 0x35 && statusKind != 0x37) {
                articles.changeMotion(0, -1, false);
            }
            articles.changeStatus(0, 0, 0);
        }
    }
}

bool ftSZerosuit::notifyEventAnimCmd(acAnimCmd* acmd, soModuleAccesser* moduleAccesser, s32 unk3) {
    s8 group = acmd->getGroup();
    if (!isObserv(group)) {
        return false;
    }
    switch (acmd->getType()) {
    case 5:
        // HYPOTHESIS: command 5 switches to the other fighter of a Samus pair (the transformation).
        if (static_cast<u8>(g_ftManager->getFighterCount(m_entryId)) > 1) {
            int fighterNo = g_ftManager->getFighterNo(m_entryId, m_taskId);
            u8 other = (u8)fighterNo == 0 ? 1 : 0;
            g_ftManager->toChange(m_entryId, other, 1, 0);
        }
        return true;
    }
    return Fighter::notifyEventAnimCmd(acmd, moduleAccesser, unk3);
}

// The events of the link with the paralyzer (a stage object of subkind 0x41) tell the fighter what the article needs.
// HYPOTHESIS: the event payload sits behind the two header words: a flag word at +4, the value or position at +8.
struct ftSZerosuitLinkEventView {
    int kind;
    bool done;
    int value;
};

void ftSZerosuit::notifyEventLink(soLinkEventArgs* eventInfo, soModuleAccesser* moduleAccesser, StageObject* stageObj, int unk4) {
    ftSZerosuitLinkEventView* event = reinterpret_cast<ftSZerosuitLinkEventView*>(eventInfo);
    switch (stageObj->soGetSubKind()) {
    case 0x41:
        switch (event->kind) {
        case 0x838:
            if (m_moduleAccesser->getLinkModule().isLinked(0)) {
                StageObject* node = m_moduleAccesser->getLinkModule().getNode(0);
                if (node != NULL) {
                    Vec3f pos = soExternalValueAccesser::getPos(node);
                    *reinterpret_cast<Vec3f*>(&event->value) = pos;
                    event->done = true;
                }
            }
            break;
        case 0x839:
            moduleAccesser->getStatusModule().changeStatusRequest(0x39, moduleAccesser);
            break;
        case 0x83a:
            event->value = moduleAccesser->getModelModule().getCorrectNodeId(0x12e);
            event->done = true;
            break;
        case 0x83b:
            int* constant = static_cast<int*>(soValueAccesser::getConstantIndefinite(moduleAccesser, 0xA80E, 0));
            moduleAccesser->getWorkManageModule().setInt(*constant, 0x20000001);
            moduleAccesser->getStatusModule().changeStatusRequest(0x81, moduleAccesser);
            moduleAccesser->getGenerateArticleManageModule().changeMotion(0, 0xf, false);
            if (moduleAccesser->getGenerateArticleManageModule().isExist(2) == true) {
                soLinkModule& link = moduleAccesser->getLinkModule();
                if (link.link(3, moduleAccesser->getGenerateArticleManageModule().getArticle(2)->getTaskId()) == true) {
                    soLinkModule& linkAgain = moduleAccesser->getLinkModule();
                    linkAgain.setModelConstraintPosOrt(3, moduleAccesser->getModelModule().getCorrectNodeId(0x12e), event->value, 5, false);
                }
            }
            break;
        case 0x83c:
            if (moduleAccesser->getGroundModule().isStCliff(0)) {
                moduleAccesser->getStatusModule().changeStatusRequest(0x75, moduleAccesser);
            } else {
                moduleAccesser->getStatusModule().changeStatusRequest(0x7b, moduleAccesser);
            }
            break;
        case 0x83e:
            moduleAccesser->getStatusModule().changeStatusRequest(0x83, moduleAccesser);
            break;
        case 0:
        case 2:
        case 4: {
            int logGroup = moduleAccesser->getWorkManageModule().getInt(0x10000041);
            if (logGroup != -1) {
                moduleAccesser->getCollisionAttackModule().unRefLogGroup(0);
                soCollisionManager::getInstance()->leaveFreeRefLogGroup(logGroup);
                soCollisionManager::getInstance()->freeLogGroup(logGroup);
                moduleAccesser->getWorkManageModule().setInt(-1, 0x10000041);
            }
            break;
        }
        }
        break;
    }
    Fighter::notifyEventLink(eventInfo, moduleAccesser, stageObj, unk4);
}
// The fighter uses the global collision manager shared with the main module.
soCollisionManager* soCollisionManager::getInstance() {
    if (::g_soCollisionManager == NULL) {
        ::g_soCollisionManager = new (Heaps::System) soCollisionManager;
    }
    return ::g_soCollisionManager;
}

void ftSZerosuit::notifyEventChangeSituation(SituationKind kind, SituationKind prevKind, soModuleAccesser* moduleAccesser) {
    Fighter::notifyEventChangeSituation(kind, prevKind, moduleAccesser);
    if (kind != 2) {
        m_moduleAccesser->getWorkManageModule().offFlag(0x1200003d);
    }
}

// The fighter that takes over (the transformation partner) is started with the work of this one.
void ftSZerosuit::change(void* work, int mode) {
    onStart(mode);
    Fighter::changeSucceedCore(work, 0x120);
}

// ---- the articles ----------------------------------------------------------------------------------------------------
// The paralyzer starts through the transactor with the model resource of the fighter.
// HYPOTHESIS: nothing calls this function and the linker dropped it from the original REL. What is known is that a function at
// this place uses the transactor: the weak getInstance() copy comes out here, ahead of the whip's activation.
bool ftSZerosuit::activeArticle(wnSZerosuitParalyzer* weapon, soModuleAccesser* acc) {
    return soSingletonHolder<ftSZerosuitTransactor>::getInstance()->activeArticle1(
        weapon, acc, acc->getResourceModule().getResourceIdAccesser()->getMdlResId());
}

// The whip starts at the hip node with the facing direction, the attack state and a fresh collision log group.
// HYPOTHESIS: status kinds 0x113 and 0x114 are the first whip attacks, and 0x34/0x36/0x38 the tilts that link the whip to the model.
// BYTES: the status checks and the activate call are inline helpers: written in place, the same instructions come out with
// the saved registers in another order (values read inside an inline helper are allocated before the caller's locals).
static inline int checkWhipSpecial(int statusKind) {
    int isSpecial = 1;
    if (statusKind != 0x113 && statusKind != 0x114) {
        isSpecial = 0;
    }
    return isSpecial;
}
static inline int checkWhipTilt(int statusKind) {
    int isTilt = 0;
    if (static_cast<u32>(statusKind - 0x34) <= 4 && ((1 << (statusKind - 0x34)) & 0x15)) {
        isTilt = 1;
    }
    return isTilt;
}
static inline int getFighterTaskId(Fighter& fighter) {
    return fighter.m_taskId;
}
static inline void activateWhipCall(wnSZerosuitWhip* weapon, soModuleAccesser* acc, Fighter& fighter, Vec3f& pos, float lr, int isSpecial, int isTilt, int logGroup) {
    soResourceModule& resources = acc->getResourceModule();
    int founderTaskId = getFighterTaskId(fighter);
    weapon->activate(founderTaskId, resources.getResourceIdAccesser()->getEtcResId(), fighter.getOwner()->getTeam(), lr, &pos, isSpecial, isTilt, logGroup);
}
bool ftSZerosuit::activeArticle(wnSZerosuitWhip* weapon, soModuleAccesser* acc) {
    Fighter& fighter = dynamic_cast<Fighter&>(acc->getStageObject());
    Vec3f pos = acc->getModelModule().getNodeGlobalPosition(0x36, false);
    float lr = acc->getPostureModule().getLr();
    int statusKind = acc->getStatusModule().getStatusKind();
    int isSpecial = checkWhipSpecial(statusKind);
    int isTilt = checkWhipTilt(statusKind);
    int logGroup = soCollisionManager::getInstance()->allocateLogGroup();
    acc->getWorkManageModule().setInt(logGroup, 0x10000041);
    if (logGroup != -1) {
        acc->getCollisionAttackModule().refLogGroup(0, logGroup);
    }
    activateWhipCall(weapon, acc, fighter, pos, lr, isSpecial, isTilt, logGroup);
    soLinkModule& link = acc->getLinkModule();
    if (isTilt) {
        if (link.link(3, weapon->getTaskId())) {
            link.setModelConstraintPosOrt(3, acc->getModelModule().getCorrectNodeId(0x12c), 0xa, 0x11, false);
        }
    } else {
        if (link.link(6, weapon->getTaskId())) {
            link.setAttribute(6, static_cast<soLinkConnection::Attribute>(0), true);
        }
    }
    return true;
}

// One of the armor pieces flies off: the work counter picks the piece and its parameters.
// BYTES: the activate call is an inline helper, as for the whip (in place: same instructions, other saved registers, 99.10%).
static inline void activateArmorCall(wnSZerosuitArmor* weapon, soModuleAccesser* acc, Fighter& fighter, int index, const ftSZerosuitArmorPiece* piece) {
    soResourceModule& resources = acc->getResourceModule();
    int founderTaskId = fighter.m_taskId;
    weapon->activate(founderTaskId, resources.getResourceIdAccesser()->getEtcResId(), index, resources.getResourceIdAccesser()->getTexResId(), piece->node, piece->targetNode, fighter.getOwner()->getTeam());
}
bool ftSZerosuit::activeArticle1(wnSZerosuitArmor* weapon, soModuleAccesser* acc) {
    int index;
    const ftSZerosuitArmorPiece* piece;
    ftSZerosuitData* data;
    Fighter& fighter = dynamic_cast<Fighter&>(acc->getStageObject());
    data = static_cast<ftSZerosuitData*>(g_ftCommonDataAccesser.getData(Fighter_SZeroSuit));
    Vec3f pos = acc->getModelModule().getNodeGlobalPosition(0x36, false);
    acc->getPostureModule().getLr();
    index = acc->getWorkManageModule().getInt(0x10000040);
    piece = &data->armorPieces[index];
    activateArmorCall(weapon, acc, fighter, index, piece);
    return true;
}

// The piece is thrown with a speed between the two limits of the kind and the next piece is selected.
bool ftSZerosuit::shootArticle(wnSZerosuitArmor* weapon, soModuleAccesser* acc) {
    int index = acc->getWorkManageModule().getInt(0x10000040);
    ftSZerosuitData* data = static_cast<ftSZerosuitData*>(g_ftCommonDataAccesser.getData(Fighter_SZeroSuit));
    const ftSZerosuitArmorPiece* piece = &data->armorPieces[index];
    const float* range = static_cast<const float*>(data->extendParam[3]);
    float lr = acc->getPostureModule().getLr();
    weapon->shoot(range[0] + (range[1] - range[0]) * randf(), piece->angle, lr, piece->targetNode);
    acc->getWorkManageModule().setInt(index + 1, 0x10000040);
    return false;
}

// The dummy fighter that takes over the move gets its collision shapes from the constant table of the kind.
void ftSZerosuit::setupChangeSucceedWork(void* work) {
    Fighter::setupChangeSucceedWork(work);
    soModuleAccesser* acc = m_moduleAccesser;
    wnDummyFighterKineticSettingData hurt;
    hurt.point[0][0] = 0.0f;
    hurt.point[1][0] = soValueAccesser::getConstantFloat(acc, 0xbd6, 0);
    hurt.point[2][0] = 0.0f;
    hurt.point[3][0] = soValueAccesser::getConstantFloat(acc, 0xbd8, 0);
    hurt.point[0][1] = 0.0f;
    hurt.point[1][1] = soValueAccesser::getConstantFloat(acc, 0xbd1, 0);
    hurt.point[2][1] = 0.0f;
    hurt.point[3][1] = 0.0f;
    wnDummyFighterKineticSettingData hit;
    hit.point[0][0] = 0.0f;
    hit.point[1][0] = soValueAccesser::getConstantFloat(acc, 0xbbc, 0);
    hit.point[2][0] = 0.0f;
    hit.point[3][0] = -1.0f;
    hit.point[0][1] = 0.0f;
    hit.point[1][1] = 0.0f;
    hit.point[2][1] = 0.0f;
    hit.point[3][1] = 0.0f;
    Vec2f* speed = &acc->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(0xFFFF));
    soPostureModule* const posture = &acc->getPostureModule();
    static_cast<ftChangeSucceedWork*>(work)->activateDummyFighter(&posture->getPos(), posture->getScale(), posture->getLr(), speed, &hit.point[0][0], &hurt.point[0][0], 0xf60003);
}

// ---- the article mediator -------------------------------------------------------------------------------------------
// Slots: 0 Paralyzer, 1 ParalyzerBullet, 2 Whip, 3 Armor (the rest are unused).
#define FT_SZEROSUIT_UNUSED_SLOTS(value) \
    WN_ARTICLE_UNUSED_SLOT(4, value) WN_ARTICLE_UNUSED_SLOT(5, value) WN_ARTICLE_UNUSED_SLOT(6, value) \
    WN_ARTICLE_UNUSED_SLOT(7, value) WN_ARTICLE_UNUSED_SLOT(8, value) WN_ARTICLE_UNUSED_SLOT(9, value) \
    WN_ARTICLE_UNUSED_SLOT(10, value) WN_ARTICLE_UNUSED_SLOT(11, value) WN_ARTICLE_UNUSED_SLOT(12, value) \
    WN_ARTICLE_UNUSED_SLOT(13, value) WN_ARTICLE_UNUSED_SLOT(14, value) WN_ARTICLE_UNUSED_SLOT(15, value) \
    WN_ARTICLE_UNUSED_SLOT(16, value)

template <class W> struct ftSZerosuitArticleActivator;
template <> struct ftSZerosuitArticleActivator<wnSZerosuitParalyzer> {
    static bool activate(wnSZerosuitParalyzer* weapon, soModuleAccesser* acc) {
        return soSingletonHolder<ftSZerosuitTransactor>::getInstance()->activeArticle1(
            weapon, acc, acc->getResourceModule().getResourceIdAccesser()->getMdlResId());
    }
};
template <> struct ftSZerosuitArticleActivator<wnSZerosuitParalyzerBullet> {
    static bool activate(wnSZerosuitParalyzerBullet* weapon, soModuleAccesser* acc) { return soSingletonHolder<ftSZerosuitTransactor>::getInstance()->activeArticle2(weapon, acc); }
};
template <> struct ftSZerosuitArticleActivator<wnSZerosuitWhip> {
    static bool activate(wnSZerosuitWhip* weapon, soModuleAccesser* acc) { return ftSZerosuit::activeArticle(weapon, acc); }
};
template <> struct ftSZerosuitArticleActivator<wnSZerosuitArmor> {
    static bool activate(wnSZerosuitArmor* weapon, soModuleAccesser* acc) { return ftSZerosuit::activeArticle1(weapon, acc); }
};

template <int S, int L>
inline bool ftSZerosuitShootSlot3(soModuleAccesser* acc, soArticle* article, const soIntToType<S>&, const soIntToType<L>&) {
    return ftSZerosuit::shootArticle(&dynamic_cast<wnSZerosuitArmor&>(*article), acc);
}

// Defined in the order of the original code.
template <class AssignmentList, class KindInfo, class Extra>
soArticle* soArticleMediatorImpl<ftSZerosuitArticleList, AssignmentList, KindInfo, Extra>::generate(s32 articleId, soModuleAccesser* acc) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerate<ftSZerosuitArticleActivator<wnSZerosuitParalyzer> >(static_cast<ftSZerosuitParalyzerLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerate<ftSZerosuitArticleActivator<wnSZerosuitParalyzerBullet> >(static_cast<ftSZerosuitBulletLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotGenerate<ftSZerosuitArticleActivator<wnSZerosuitWhip> >(static_cast<ftSZerosuitWhipLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    case 3: return wnArticleSlotGenerate<ftSZerosuitArticleActivator<wnSZerosuitArmor> >(static_cast<ftSZerosuitArmorLevel&>(m_pools), acc, WN_ARTICLE_SLOT_TAGS);
    FT_SZEROSUIT_UNUSED_SLOTS(wnGetNullArticle())
    default: return wnGetNullArticle();
    }
}

template <class AssignmentList, class KindInfo, class Extra>
bool soArticleMediatorImpl<ftSZerosuitArticleList, AssignmentList, KindInfo, Extra>::isGeneratable(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return isGeneratableSlot<ftSZerosuitParalyzerLevel>(WN_ARTICLE_SLOT_TAGS);
    case 1: return isGeneratableSlot<ftSZerosuitBulletLevel>(WN_ARTICLE_SLOT_TAGS);
    case 2: return isGeneratableSlot<ftSZerosuitWhipLevel>(WN_ARTICLE_SLOT_TAGS);
    case 3: return isGeneratableSlot<ftSZerosuitArmorLevel>(WN_ARTICLE_SLOT_TAGS);
    FT_SZEROSUIT_UNUSED_SLOTS(false)
    default: return false;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftSZerosuitArticleList, AssignmentList, KindInfo, Extra>::getActiveNum(soModuleAccesser*, s32 articleId) {
    switch (articleId) {
    case 0: return getActiveNumSlot<ftSZerosuitParalyzerLevel>(WN_ARTICLE_SLOT_TAGS);
    case 1: return getActiveNumSlot<ftSZerosuitBulletLevel>(WN_ARTICLE_SLOT_TAGS);
    case 2: return getActiveNumSlot<ftSZerosuitWhipLevel>(WN_ARTICLE_SLOT_TAGS);
    case 3: return getActiveNumSlot<ftSZerosuitArmorLevel>(WN_ARTICLE_SLOT_TAGS);
    FT_SZEROSUIT_UNUSED_SLOTS(0)
    default: return 0;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftSZerosuitArticleList, AssignmentList, KindInfo, Extra>::getGenerateMaxNum(s32 articleId) {
    switch (articleId) {
    case 0: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    case 1: return wnArticleSlotGenerateMaxNum(2, WN_ARTICLE_SLOT_TAGS);
    case 2: return wnArticleSlotGenerateMaxNum(1, WN_ARTICLE_SLOT_TAGS);
    case 3: return wnArticleSlotGenerateMaxNum(8, WN_ARTICLE_SLOT_TAGS);
    FT_SZEROSUIT_UNUSED_SLOTS(0)
    default: return 0;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
bool soArticleMediatorImpl<ftSZerosuitArticleList, AssignmentList, KindInfo, Extra>::shoot(soModuleAccesser* acc, soArticle* article) {
    switch (article->getArticleId()) {
    case 0: return shootSlot<wnSZerosuitParalyzer>(article, WN_ARTICLE_SLOT_TAGS);
    case 1: return shootSlot<wnSZerosuitParalyzerBullet>(article, WN_ARTICLE_SLOT_TAGS);
    case 2: return shootSlot<wnSZerosuitWhip>(article, WN_ARTICLE_SLOT_TAGS);
    case 3: return ftSZerosuitShootSlot3(acc, article, WN_ARTICLE_SLOT_TAGS);
    FT_SZEROSUIT_UNUSED_SLOTS(true)
    default: return false;
    }
}

template <class AssignmentList, class KindInfo, class Extra>
void soArticleMediatorImpl<ftSZerosuitArticleList, AssignmentList, KindInfo, Extra>::deactivate() {
    m_pools.deactivate();
}

template <class AssignmentList, class KindInfo, class Extra>
s32 soArticleMediatorImpl<ftSZerosuitArticleList, AssignmentList, KindInfo, Extra>::getMediateNum() { return 4; }

template <class AssignmentList, class KindInfo, class Extra>
void soArticleMediatorImpl<ftSZerosuitArticleList, AssignmentList, KindInfo, Extra>::setAutoRecycle(bool enabled) { m_autoRecycle = enabled; }
