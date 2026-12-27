#define SO_CONTROLLER_LINK_REF_INLINE_DTOR // BYTES: the controller builder destructor leaves a weak copy of the module destructor here; its vtable stays with the first out-of-line virtual
#define FT_POOL_ROOT_NONPOLYMORPHIC
#define WN_MARIO_PUMP_LAZY_POOLS // the pool and mediator under the original template names (wn/wn_article_pool_lazy.h)
#define WN_CONTROLLER_NULL_ARRAYS_FN // BYTES: .bss order, the clatter singleton precedes the controller one (as Super Sonic)
#define WN_WEAPON_BUILDER
#define WN_WEAPON_NO_COMMON_ENERGIES // F.L.U.D.D. has no movement energies (its water articles keep theirs, wn_mario_pump_water.h)
#define WN_ARTICLE_NATIVE_BUILDERS
// The contained water articles inline their empty kinetic-base teardown in this unit.
#define WN_KINETIC_MEDIATOR_INLINE_DTOR
#define WN_SHARED_ARRAYS_1
#define WN_ARTICLE_ANIMCMD_INT
#define FT_REL_LINK_EXTERN
#define SO_ARTICLE_CHECK_ACTIVATE
#define WN_ARTICLE_COUNT_CHECK_ACTIVATE
// HYPOTHESIS: ft_builder_transition.h declares a 3-parameter soLineHierarchy (the transition term pools); the pool
// hierarchy of the mediator needs the 5-parameter one under the same name (wn/wn_article_pool_lazy.h), so the builders
// see it renamed (as in src/mo_melee/sora_melee/wn/wn_peach_kinopio.cpp).
#define soLineHierarchy soLineHierarchyOfArrayPool
#include <wn/wn_module_accesser_builder.h>
#undef soLineHierarchy
FT_DOL_ARRAY_VECTOR(soModelNodeSetUp, 1);
#include <wn/mario/wn_mario_pump.h>
#include <wn/wn_activate_desc.h>
#include <ft/ft_common_data_accesser.h>
#include <mt/mt_prng.h>
#include <mt/mt_matrix.h>
#include <so/so_value_accesser.h>

inline soKineticEnergy::~soKineticEnergy() { }

extern soStatusUniqProcess g_wnMarioPumpStatusUniqProcessShoot;

#pragma dont_inline on
// The holder teardown (its weak copy follows the twelfth sub pool's and calls the article destructor out of line).
template <> inline wnInstanceHolder<wnMarioPumpWater, wnMarioPumpKindInfo, soIntToType<0> >::~wnInstanceHolder() { }
inline soInstancePoolSub<soInstancePoolInfo<wnMarioPumpWater, 1, wnInstanceHolder, soIntToType<0> >, wnMarioPumpKindInfo>::~soInstancePoolSub() { }
template <> inline soInstancePoolSub<soInstancePoolInfo<wnMarioPumpWater, 2, wnInstanceHolder, soIntToType<0> >, wnMarioPumpKindInfo>::~soInstancePoolSub() { }
template <> inline soInstancePoolSub<soInstancePoolInfo<wnMarioPumpWater, 3, wnInstanceHolder, soIntToType<0> >, wnMarioPumpKindInfo>::~soInstancePoolSub() { }
template <> inline soInstancePoolSub<soInstancePoolInfo<wnMarioPumpWater, 4, wnInstanceHolder, soIntToType<0> >, wnMarioPumpKindInfo>::~soInstancePoolSub() { }
template <> inline soInstancePoolSub<soInstancePoolInfo<wnMarioPumpWater, 5, wnInstanceHolder, soIntToType<0> >, wnMarioPumpKindInfo>::~soInstancePoolSub() { }
template <> inline soInstancePoolSub<soInstancePoolInfo<wnMarioPumpWater, 6, wnInstanceHolder, soIntToType<0> >, wnMarioPumpKindInfo>::~soInstancePoolSub() { }
template <> inline soInstancePoolSub<soInstancePoolInfo<wnMarioPumpWater, 7, wnInstanceHolder, soIntToType<0> >, wnMarioPumpKindInfo>::~soInstancePoolSub() { }
template <> inline soInstancePoolSub<soInstancePoolInfo<wnMarioPumpWater, 8, wnInstanceHolder, soIntToType<0> >, wnMarioPumpKindInfo>::~soInstancePoolSub() { }
template <> inline soInstancePoolSub<soInstancePoolInfo<wnMarioPumpWater, 9, wnInstanceHolder, soIntToType<0> >, wnMarioPumpKindInfo>::~soInstancePoolSub() { }
template <> inline soInstancePoolSub<soInstancePoolInfo<wnMarioPumpWater, 10, wnInstanceHolder, soIntToType<0> >, wnMarioPumpKindInfo>::~soInstancePoolSub() { }
template <> inline soInstancePoolSub<soInstancePoolInfo<wnMarioPumpWater, 11, wnInstanceHolder, soIntToType<0> >, wnMarioPumpKindInfo>::~soInstancePoolSub() { }
template <> inline soInstancePoolSub<soInstancePoolInfo<wnMarioPumpWater, 12, wnInstanceHolder, soIntToType<0> >, wnMarioPumpKindInfo>::~soInstancePoolSub() { }
#pragma dont_inline off

wnMarioPump::wnMarioPump(s32 articleId, const wnArticleBuildInfo& info, const wnMarioPumpData* data) :
    wnWeaponBuilder<wnMarioPumpModuleAccesserBuildConfig>(
        "MarioPump", articleId, info,
        wnModuleAccesserBuildData(2, data, info.getHeapModule()->getInstanceHeap(), info.getHeapModule()->getNWModelInstanceHeap(),
                                  info.getHeapModule()->getNWMotionInstanceHeap(), 3, -1, &m_paramAccesser,
                                  0, 0, 0, 0, 0, 0, 0)), m_param(data->m_param), m_paramAccesser(data->m_param) {
    soStatusUniqProcess* processes[3];
    processes[0] = 0;
    processes[2] = 0;
    processes[1] = &g_wnMarioPumpStatusUniqProcessShoot;
    m_moduleAccesser->getStatusModule().addRangeUniqProc(processes, 3);
    Weapon::deactivate(false);
}

// Owner-kind words copied from wnArticleBuildInfo by Weapon construction.
// HYPOTHESIS: original view spelling; the two words at C4/C8 are verified by construction and this holder.
struct wnMarioPumpOwnerKindView { u8 unk0[0xC4]; wnArticleKindInfo kindInfo; };
// HYPOTHESIS: original helper spelling for the owner-kind snapshot.
static inline ftKind waterOwnerKind(soModuleAccesser* acc) {
    return static_cast<ftKind>(reinterpret_cast<wnMarioPumpOwnerKindView*>(
        &dynamic_cast<Weapon&>(acc->getStageObject()))->kindInfo.subKind);
}
struct wnMarioPumpWaterArgs {
    wnArticleBuildInfo info;
    wnMarioPumpWaterArgs(const wnArticleKindInfo& kind, soHeapModule* heap) {
        info.kindInfo = &kind;
        info.heapModule = heap;
    }
};
// HYPOTHESIS: the lookup flags form this two-byte record; only the second byte's role is known.
struct wnMarioPumpWaterDataArgs {
    bool unk0;
    bool resourceGroup;
    // MATCH-ONLY: keep the full-expression temporary addressable without saving its member pointer.
    wnMarioPumpWaterDataArgs& get() { return *this; }
    wnMarioPumpWaterDataArgs() : unk0(false), resourceGroup(false) { }
};

template <>
inline wnInstanceHolder<wnMarioPumpWater, wnMarioPumpKindInfo, soIntToType<0> >::wnInstanceHolder(soModuleAccesser* acc) :
    m_instance(0,
        wnMarioPumpWaterArgs(
            reinterpret_cast<wnMarioPumpOwnerKindView*>(&dynamic_cast<Weapon&>(acc->getStageObject()))->kindInfo,
            &acc->getHeapModule()).info,
        g_ftCommonDataAccesser.getWeaponData<wnMarioPumpWaterData>(waterOwnerKind(acc),
                    &wnMarioPumpWaterDataArgs().get().resourceGroup)) { }


void wnMarioPump::activate(int founderTaskId, int modelResourceId, int team, int etcResourceId) {
    Vec3f origin;
    origin.m_x = 0.0f;
    origin.m_y = 0.0f;
    origin.m_z = 0.0f;
    wnActivateDesc desc(founderTaskId, modelResourceId, modelResourceId, modelResourceId, -1, -1, 0, 0, origin,
                        0.0f, team, 0, 2, 0x80, 0, 0x35F, 0);
    desc.flagsHighPair = 3;
    desc.flagsMidPair = 0;
    desc.flagsBit3 = 1;
    desc.flagsLow = 0;
    desc.unk4DHigh = 0;
    Weapon::activate(&desc);
    m_moduleAccesser->getLinkModule().setAttribute(3, (soLinkConnection::Attribute)4, true);
    m_moduleAccesser->getLinkModule().setModelConstraintFlag(8);
    m_moduleAccesser->getWorkManageModule().setInt(etcResourceId, 0x10000005);
}

void wnMarioPump::setCharge(float charge) {
    m_moduleAccesser->getWorkManageModule().setFloat(charge, 0x11000001);
}

// Spray leaves node 7 along its Z axis, with randomized vertical muzzle spread.
// HYPOTHESIS: original helper boundary/name for the pump's shot-input snapshot.
static inline void activateWaterShot(wnMarioPumpWater* water, soModuleAccesser* acc, Vec3f& position, Vec3f& launchDirection) {
    int ownerTaskId;
    // MATCH-ONLY: materialize both pointer snapshots, loading link before team.
    // The cast gives link its own pointer temporary instead of borrowing linkStorage.
    soLinkModule* linkStorage;
    soTeamModule* const& teams =
        (linkStorage = &acc->getLinkModule(), &acc->getTeamModule());
    soLinkModule* const& link = static_cast<soLinkModule*>(linkStorage);
    soWorkManageModule& work = acc->getWorkManageModule();
    ownerTaskId = acc->getStageObject().m_taskId;
    water->activate(ownerTaskId, work.getInt(0x10000005), teams->getTeam()->getNo(),
                    &position, link->getParentLr(3), work.getFloat(0x11000001), &launchDirection);
}

bool wnMarioPump::activeArticle(wnMarioPumpWater* water, soModuleAccesser* acc) {
    Vec3f offset;
    offset.m_z = 0.0f;
    offset.m_x = 0.0f;
    offset.m_y = 2.0f * (soValueAccesser::getConstantFloat(acc, 4004, 0) * (randf() - 0.5f));
    Vec3f position = acc->getModelModule().getNodeGlobalPosition(7, &offset, false, false);
    position.m_z = acc->getGroundModule().getZ();
    Matrix matrix(true);
    acc->getModelModule().getNodeGlobalMtx(7, &matrix, false);
    Vec3f direction;
    float y = matrix(1, 2);
    float x = matrix(0, 2);
    direction.m_x = x;
    direction.m_y = y;
    direction.m_z = 0.0f;
    direction.normalize();
    Vec3f launchDirection = direction;
    activateWaterShot(water, acc, position, launchDirection);
    return false;
}

