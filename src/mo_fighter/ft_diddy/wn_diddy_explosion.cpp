#define WN_KINETIC_MANAGER_INSTANTIATED_AFTER_MEDIATOR_DTOR_ORDER_POKE_TRAINER_ICE_DODGE_PAD_LENGTH_SCANNED_ON_WINDOWS_CI_AND_LINUX_SERVER_CI_WITH_WN_ICE_PAD_INCLUDE_2026_12_23_AFTER_PR_1258_M // BYTES: the kinetic manager destructor comes out after the mediator's (landing W2 kinetic-manager)
#define WN_STATUS_HOLDER_INSTANTIATED // BYTES: the status holder destructor comes out after the general work builder's (landing W2 kinetic-manager)
#define SO_KINETIC_MEDIATOR_NULL_UPDATE_REVERSED
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
#define WN_ARTICLE_ANIMCMD_INT
#define FT_REL_LINK_EXTERN
#define MT_VEC3F_CTOR_NOINLINE
#include <wn/diddy/wn_diddy_explosion.h>
#include <wn/wn_activate_desc.h>
#include <so/so_module_accesser.h>
#include <so/status/so_status_module_impl.h>

wnDiddyExplosion::wnDiddyExplosion(s32 articleId, const wnArticleBuildInfo& info, const wnDiddyExplosionData* data) :
    wnWeaponBuilder<wnDiddyExplosionModuleAccesserBuildConfig>(
        "DiddyExplosion", articleId, info,
        wnModuleAccesserBuildData(0x39, data, info.getHeapModule()->getInstanceHeap(), Heaps::FighterTechqniq,
                                  info.getHeapModule()->getNWMotionInstanceHeap(), data->m_resGroupNo, -1,
                                  &g_soParamAccesserNull, 0, 0, 0, 0, 0, 0, 0)),
    unk1F94(data->unk34) {
    soStatusUniqProcess* uniqProc = 0;
    m_moduleAccesser->getStatusModule().addRangeUniqProc(&uniqProc, 1);
    Weapon::deactivate(false);
}

// BYTES: the original emits the destructor right after the constructor's weak callees, before activate (an in-class inline body is
// emitted after the key function instead).
wnDiddyExplosion::~wnDiddyExplosion() { }

void wnDiddyExplosion::activate(int founderTaskId, int team, float lr, Vec3f* position) {
    wnActivateDesc desc(founderTaskId, 0xFFFF, 0xFFFF, 0xFFFF, -1, -1, 0, 0, *position, lr, team, 0, 2, 0x80, 0, 0x35F,
                        0);
    desc.flagsHigh = 1;
    desc.flagsMidHigh = 0;
    desc.flagsMidLow = 1;
    desc.flagsLow = 0;
    desc.unk4DHigh = 0;
    Weapon::activate(&desc);
    m_moduleAccesser->getWorkManageModule().setInt(unk1F94[0], 0x10000005);
    m_moduleAccesser->getStatusModule().changeStatusForce(0, m_moduleAccesser);
}

void wnDiddyExplosion::onDeactivate() { }

