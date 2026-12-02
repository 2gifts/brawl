#define FT_MODULE_BUILDER
#define SO_NULLABLE_INLINE_CTOR
#define MT_VEC3F_IMPLICIT_ASSIGN
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
#define WN_ARTICLE_ANIMCMD_INT
#define FT_REL_LINK_EXTERN
#include <new>
#include <wn/diddy/wn_diddy_peanuts.h>
#include <wn/wn_activate_desc.h>
#include <wn/wn_kinetic_energy_normal.h>
#include <so/so_module_accesser.h>
#include <so/status/so_status_module_impl.h>

// The popgun article (sora_melee wn_diddy_gun): only its vtable shape is needed here, the thunks of its virtual table are weak
// code of this range. The bodies stay in the popgun unit; the builder's module storage is not reconstructed.
class wnDiddyGunModuleAccesserBuildConfig { };
template <>
class wnWeaponBuilder<wnDiddyGunModuleAccesserBuildConfig> : public Weapon {
public:
    wnWeaponBuilder() : Weapon(0, 0, 0, 0, 0, 0, 0) { }
    virtual ~wnWeaponBuilder() { }
    virtual void deactivateDescendantForce() { }
};

class wnDiddyGun : public wnWeaponBuilder<wnDiddyGunModuleAccesserBuildConfig> {
public:
    wnDiddyGun() { }
    virtual ~wnDiddyGun() { }
    virtual void notifyEventLink(soLinkEventArgs* event, soModuleAccesser* moduleAccesser, StageObject* sender, int selector) {
        Weapon::notifyEventLink(event, moduleAccesser, sender, selector);
    }
};

// MATCH-ONLY: instantiates the popgun vtable and its thunks.
wnDiddyGun* so_template_weak_36677C_matchGun(wnDiddyGun* gun) {
    return new (gun) wnDiddyGun;
}

// The peanut's status process (sora_melee wn_diddy_peanuts_status_uniq_process).
class wnDiddyPeanutsStatusUniqProcess : public soStatusUniqProcess {
public:
    virtual ~wnDiddyPeanutsStatusUniqProcess();
    virtual void initStatus(soModuleAccesser* moduleAccesser);
    virtual void execStatus(soModuleAccesser* moduleAccesser);
    virtual void execStop(soModuleAccesser* moduleAccesser);
    virtual void exitStatus(soModuleAccesser* moduleAccesser, int nextStatus);
};
extern wnDiddyPeanutsStatusUniqProcess g_wnDiddyPeanutsStatusUniqProcess;

wnDiddyPeanuts::wnDiddyPeanuts(s32 articleId, const wnArticleBuildInfo& info, const wnDiddyPeanutsData* data) :
    wnWeaponBuilder<wnDiddyPeanutsModuleAccesserBuildConfig>(
        "DiddyPeanuts", articleId, info,
        wnModuleAccesserBuildData(0x38, data, info.getHeapModule()->getInstanceHeap(), Heaps::FighterTechqniq,
                                  info.getHeapModule()->getNWMotionInstanceHeap(), data->m_resGroupNo, -1,
                                  &g_soParamAccesserNull, 0, 0, 0, 0, 0, 0, 0)),
    m_payload(data->unk34) {
    soStatusUniqProcess* uniqProcs[2];
    uniqProcs[0] = &g_wnDiddyPeanutsStatusUniqProcess;
    uniqProcs[1] = &g_wnDiddyPeanutsStatusUniqProcess;
    m_moduleAccesser->getStatusModule().addRangeUniqProc(uniqProcs, 2);
    Weapon::deactivate(false);
}

wnDiddyPeanuts::~wnDiddyPeanuts() { }

void wnDiddyPeanuts::onDeactivate() { }

bool wnDiddyPeanuts::notifyEventCollisionAttackCheck(u32 flags) {
    if (m_moduleAccesser->getStatusModule().getStatusKind() == 0) {
        if (flags & 3) {
            m_moduleAccesser->getStatusModule().changeStatusRequest(1, m_moduleAccesser);
            return true;
        }
        if (!(flags & 0x10)) {
            if (flags & 4) {
                if (unkA4Bit7 == 1) {
                    return hop();
                }
                m_moduleAccesser->getStatusModule().changeStatusRequest(1, m_moduleAccesser);
                return true;
            }
            if (flags & 8) {
                if (m_moduleAccesser->getReflectModule().isReflect() == true) {
                    m_moduleAccesser->getPostureModule().reverseLr();
                    m_moduleAccesser->getPostureModule().updateRotYLr();
                    int team = m_moduleAccesser->getReflectModule().getTeam();
                    m_moduleAccesser->getTeamModule().setTeam(team, true);
                    m_moduleAccesser->getTeamModule().setHitTeam(team);
                    soTeamModule& teamModule = m_moduleAccesser->getTeamModule();
                    teamModule.setTeamOwnerId(m_moduleAccesser->getReflectModule().getTaskId());
                    return reflect();
                }
            }
        }
    } else {
        return false;
    }
    return false;
}

const wnDiddyPeanutsData* wnDiddyPeanuts::getData() {
    return static_cast<const wnDiddyPeanutsData*>(m_data);
}

template <>
void wnWeaponBuilder<wnDiddyPeanutsModuleAccesserBuildConfig>::deactivateDescendantForce() {
    soSingletonHolder<soArticleMediatorNull>::getInstance()->deactivate();
}
