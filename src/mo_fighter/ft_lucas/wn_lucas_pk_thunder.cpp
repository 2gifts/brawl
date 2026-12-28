#define FT_POOL_ROOT_NONPOLYMORPHIC // BYTES: the hierarchy destructor expands the pool level (the root has no vptr of its own)
#define FT_ARTICLE_MEDIATOR_DTOR_INLINE // the base mediator destructor and vtable are weak copies here
#define WN_ARTICLE_POOL_DTOR_IN_CLASS // the manage builder and selected mediator destructors, depth first in the builder destructor tree
#define WN_ARTICLE_POOL_LAZY_DTORS_IN_CLASS // and the pool levels under them (wn/wn_article_pool.h)
#define WN_LUCAS_PK_THUNDER_LAZY_POOLS // the pool and mediator under the original template names (wn/wn_article_pool_lazy.h)
#define WN_CONTROLLER_NULL_ARRAYS_FN // BYTES: .bss order, the clatter singleton precedes the controller one (as F.L.U.D.D.)
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
#define WN_ARTICLE_ANIMCMD_INT
#define WN_STATUS_PLAIN_NULL_ARRAY
#define FT_REL_LINK_EXTERN
#define MT_VEC2F_ASSIGN_NOINLINE
#define MT_VEC3F_CTOR_NOINLINE
#define MT_VEC3F_ASSIGN_NOINLINE
#define MT_VEC2F_CTOR_NOINLINE
#include <math.h>
// HYPOTHESIS: ft_builder_transition.h declares a 3-parameter soLineHierarchy (the transition term pools); the pool
// hierarchy of the mediator needs the 5-parameter one under the same name (wn/wn_article_pool_lazy.h), so the builders
// see it renamed (as in wn_pit_parthena.cpp).
#define soLineHierarchy soLineHierarchyOfArrayPool
#include <wn/wn_module_accesser_builder.h>
#undef soLineHierarchy
#include <wn/lucas/wn_lucas_pk_thunder.h>
#include <wn/wn_activate_desc.h>
#include <wn/wn_owner_weapon.h>
#include <ft/ft_common_data_accesser.h>
#include <ft/fighter.h>
#include <so/so_module_accesser.h>
#include <so/link/so_link_event_presenter.h>

// The status unique process of the bolt (wn_lucas_pk_thunder_status_uniq_process_move.cpp).
extern soStatusUniqProcess g_wnLucasPKThunderStatusUniqProcessMove;

// The bolts are built with the kind pair of their owner, the head of the bolt (a Weapon).
static inline Weapon& ownerWeapon(soModuleAccesser* acc) { return wnGetOwnerWeapon(*acc->m_stageObject); }
// By value, so the kind is read right after the first cast.
static inline ftKind ownerFighterKind(const Weapon& weapon) { return static_cast<ftKind>(weapon.getKindInfo().subKind); }

// HYPOTHESIS: the lookup flags form this two-byte record; only the second byte's role is known.
struct wnArticleDataTag {
    bool m_unused;
    bool m_resourceGroup;
    wnArticleDataTag() : m_unused(false), m_resourceGroup(false) { }
};

// HYPOTHESIS: wnArticleBuildInfo has this two-value constructor in the original.
struct wnLucasPKThunderChildBuildInfo : wnArticleBuildInfo {
    wnLucasPKThunderChildBuildInfo(const wnSimpleKindInfo* kind, soHeapModule* heap) {
        kindInfo = reinterpret_cast<const wnArticleKindInfo*>(kind);
        heapModule = heap;
    }
};

// Every one of the six bolts is built by this constructor from the data of the owner's fighter kind.

wnLucasPKThunder::wnLucasPKThunder(s32 articleId, const wnArticleBuildInfo& info, const wnLucasPKThunderData* data) :
    wnWeaponBuilder<wnLucasPKThunderModuleAccesserBuildConfig>(
        "LucasPKThunder", articleId, info,
        wnModuleAccesserBuildData(79, data, info.getHeapModule()->getInstanceHeap(), info.getHeapModule()->getNWModelInstanceHeap(),
                                  info.getHeapModule()->getNWMotionInstanceHeap(), data->m_resGroupNo, -1, &m_paramAccesser,
                                  0, 0, 0, 0, 0, 0, 0)),
    m_param(data->m_param), m_paramAccesser(data->m_param) {
    soStatusUniqProcess* uniqProcs[1];
    uniqProcs[0] = &g_wnLucasPKThunderStatusUniqProcessMove;
    m_moduleAccesser->getStatusModule().addRangeUniqProc(uniqProcs, 1);
    Weapon::deactivate(false);
}

template <>
wnInstanceHolder<wnLucasPKThunderChild, wnLucasPKThunderLazyKindInfo, soIntToType<0> >::wnInstanceHolder(soModuleAccesser* acc) :
    m_instance(0, wnLucasPKThunderChildBuildInfo(&ownerWeapon(acc).getKindInfo(), &acc->getHeapModule()),
               static_cast<const wnLucasPKThunderChildData*>(g_ftCommonDataAccesser.getWeaponData94(
                   ownerFighterKind(ownerWeapon(acc)), &wnArticleDataTag().m_resourceGroup))) { }

// HYPOTHESIS: 0x838 tells the articles linked to the head that it was reflected.
struct wnLucasPKThunderLinkEvent : soLinkEventArgs {
    wnLucasPKThunderLinkEvent(int kind) : soLinkEventArgs(kind) { }
};

// Launches the head of the bolt: it flies off along the angle given by its parameters at the speed of the parameter block.
void wnLucasPKThunder::activate(int founderTaskId, int team, Vec3f* pos, float lr) {
    wnActivateDesc desc(founderTaskId, 0xFFFF, 0xFFFF, 0xFFFF, -1, -1, 0, 0, *pos, lr, team, 0, 2, 0x80, 0, 0x35f, 0);
    desc.flagsHigh = 1;
    desc.flagsMidHigh = 0;
    desc.flagsMidLow = 1;
    desc.flagsLow = 0;
    desc.unk4DHigh = 0;
    Weapon::activate(&desc);
    m_moduleAccesser->getStatusModule().changeStatusForce(0, m_moduleAccesser);
    m_moduleAccesser->getLinkModule().setAttribute(3, static_cast<soLinkConnection::Attribute>(4), true);
    m_moduleAccesser->getWorkManageModule().setFloat(m_param->m_startAngleMul * 0.017453292f, 0x21000000);
    wnKineticEnergyNormal& normal = dynamic_cast<wnKineticEnergyNormal&>(*m_moduleAccesser->getKineticModule().getEnergy(0));
    float paramSpeed = m_param->m_speed;
    Vec2f speed;
    speed.m_x = 0.0f;
    speed.m_y = paramSpeed;
    normal.m_speed = speed;
    Vec2f accel;
    accel.m_x = 0.0f;
    accel.m_y = 0.0f;
    normal.m_accel = accel;
    Vec2f brake;
    brake.m_x = 0.0f;
    brake.m_y = 0.0f;
    normal.m_brake = brake;
    Vec2f limit(m_param->m_speed, m_param->m_speed);
    normal.m_speedLimit = limit;
    Vec2f target(m_param->m_speed, m_param->m_speed);
    normal.m_speedTarget = target;
    normal.enable();
}

// Sets one trailing bolt up: it follows the previous bolt of the chain (the first one follows the head).
bool wnLucasPKThunder::activeArticle(wnLucasPKThunderChild* weapon, soModuleAccesser* acc) {
    soGenerateArticleManageModule& articles = acc->getGenerateArticleManageModule();
    s32 count = articles.getActiveNum(0);
    s32 ownerTaskId;
    s32 linkTaskId;
    if (count >= 1) {
        soArticle* prevArticle = articles.getArticleFromNo(0, count - 1);
        linkTaskId = prevArticle->getTaskId();
    } else {
        linkTaskId = acc->m_stageObject->m_taskId;
    }
    ownerTaskId = acc->m_stageObject->m_taskId;
    weapon->activate(ownerTaskId, linkTaskId, acc->getTeamModule().getTeam()->getNo(), count);
    return true;
}

// Attacks whose check mask has bit 1 set never hit anything from this bolt (HYPOTHESIS meaning of the bit).
bool wnLucasPKThunder::notifyEventCollisionAttackCheck(u32 flags) {
    if (flags & 2) {
        return false;
    }
    return Weapon::notifyEventCollisionAttackCheck(flags);
}

// Bounced back (reflected): the head turns around, lets go of the bolts that follow it and flies off in the opposite direction.
bool wnLucasPKThunder::reflect() {
    Vec2f speed;
    wnLucasPKThunderLinkEvent event(0x838);
    m_moduleAccesser->getLinkModule().sendEventParents(3, event);
    m_moduleAccesser->getGenerateArticleManageModule().removeExist(0, 0);
    m_moduleAccesser->getWorkManageModule().setInt(0, 0x20000000);
    m_moduleAccesser->getLinkModule().setAttribute(3, static_cast<soLinkConnection::Attribute>(4), false);
    float angle = m_moduleAccesser->getWorkManageModule().getFloat(0x21000000);
    angle += 3.1415927f;
    while (angle < 0.0f) {
        angle += 6.2831855f;
    }
    while (angle > 6.2831855f) {
        angle -= 6.2831855f;
    }
    m_moduleAccesser->getWorkManageModule().setFloat(angle, 0x21000000);
    const wnLucasPKThunderParam* param = dynamic_cast<wnLucasPKThunder&>(*m_moduleAccesser->m_stageObject).m_param;
    speed.m_x = param->m_speed * (float)cos(angle);
    speed.m_y = param->m_speed * (float)sin(angle);
    dynamic_cast<wnKineticEnergyNormal&>(*m_moduleAccesser->getKineticModule().getEnergy(0)).m_speed = speed;
    setNotifyArticleEventEject(-1, m_moduleAccesser);
    return false;
}
