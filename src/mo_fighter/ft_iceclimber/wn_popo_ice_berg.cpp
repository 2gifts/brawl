#define MT_VEC3F_SUB_NOINLINE // BYTES: the node offsets call the REL's out-of-line Vec3f::operator-
#define WN_WEAPON_NO_COMMON_ENERGIES
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
#define WN_ARTICLE_ANIMCMD_INT
#define FT_REL_LINK_EXTERN
#define WN_KINETIC_GENERIC_BUILDER
#define WN_KINETIC_NORMAL_HOLDER_DEFAULT
#define WN_KINETIC_NORMAL_EXTERN
#define MT_VEC2F_ASSIGN_NOINLINE
#define MT_VEC3F_CTOR_NOINLINE
#define WN_DAMAGE_ACTOR_INTERFACE // the null damage transactor has the article interface (no bind, bury and speed queries)
#define SO_DAMAGE_EVENT_OBSERVER_WEAK_NOTIFY // this article owns the weak empty copies
#define SO_DAMAGE_EFFECTOR_NULL_IMPLICIT_DTOR
#define SO_DAMAGE_EFFECTOR_PRIVATE_NULL_BASE // DATA: the original base lists do not name soNull
#define WN_DAMAGE_TRANSACTOR_NULL_ACCESSOR
#define SO_LINE_INVERT_HIERARCHY_FIRST_CLEAR_SPEED // BYTES: link order, the pool level forwards clearSpeed itself
#define WN_KINETIC_MEDIATOR_LATE // BYTES: link order, the mediator template is declared after the accesser and builder templates
#define WN_KINETIC_MEDIATOR_OUT_OF_CLASS // BYTES: link order, the mediator and its pools are instantiated at the end of the unit
#define WN_PARAM_CUSTOMIZE_BUILDER_PARTIAL // BYTES: link order, the two module builders below are instantiated on use
#define WN_TEAM_MODULE_BUILDER_PARTIAL
#define FT_KINETIC_NORMAL_FAMILY_DTORS_EXTERN
// BYTES: link order. The weak vtables (and with them their inline virtual functions) are emitted in reverse order of the
// class definitions; these headers come first, in the order the original defines the classes (as in wn_diddy_barrel.cpp).
#define SO_PARAM_CUSTOMIZE_IMPL_LATE
#define SO_ARTICLE_LOG_HELPER_LATE
#include <ip/ip_null.h>
#include <so/damage/so_damage_event_presenter.h>
#include <so/kinetic/so_kinetic_energy.h>
#include <ft/builder/ft_dol_array_list.h>
#include <so/team/so_team.h>
#include <so/resource/so_resource_id_accesser.h>
#include <so/team/so_team_impl.h>
#include <so/damage/so_damage_transactor_null.h>
#include <so/damage/so_damage_effector_null.h>
#include <so/kinetic/so_kinetic_energy_null.h>
#include <so/article/so_article_mediator_null.h>
#include <so/param/so_param_customize_module_impl.h>
#include <ft/ft_event_unit_instance.h> // before the event system headers (ft/ft_manager.h needs the record first)
#include <wn/wn_module_accesser_builder.h>
#include <wn/popo/wn_popo_ice_berg.h>
#include <wn/popo/wn_popo_ice_berg_wind.h>
#include <wn/wn_activate_desc.h>
#include <so/so_module_accesser.h>
#include <so/collision/so_collision_hit_module_impl.h>
#include <so/status/so_status_module_impl.h>
#include <wn/wn_kinetic_energy_normal.h>
#include <so/so_value_accesser.h>
#include <ft/ft_manager.h>
#include <st/stage.h>
#include <so/so_slow.h>
#include <so/so_module_hyp.h>

// MATCH-ONLY: the unit's rodata starts with this word (HYPOTHESIS: the remains of a constant of an unreconstructed function).
#pragma force_active on
extern const int sIceBergRodataLead = 3;
#pragma force_active reset

wnPopoIceBerg::wnPopoIceBerg(s32 articleId, const wnArticleBuildInfo& info, const wnPopoIceBergData* data) :
    wnWeaponBuilder<wnPopoIceBergModuleAccesserBuildConfig>(
        "PopoIceBerg", articleId, info,
        wnModuleAccesserBuildData(0x82, data, info.getHeapModule()->getInstanceHeap(), Heaps::FighterTechqniq,
                                  info.getHeapModule()->getNWMotionInstanceHeap(), data->m_resGroupNo, -1, &m_paramAccesser,
                                  0, 0, data->unk40, 0, 0, 0, 0)),
    soDamageEventObserver(ftGetManageId(m_moduleAccesser), -1), m_param(data->m_param), m_paramAccesser(data->m_param) {
    m_moduleAccesser->getCollisionHitModule().add(reinterpret_cast<soSet<soCollisionHitData>*>(const_cast<u8*>(data->unk38)), 0);
    Weapon::deactivate(false);
}

void wnPopoIceBerg::activate(int founderTaskId, int resourceId, int team, const Vec3f* position, float lr, int heap) {
    wnActivateDesc desc(founderTaskId, resourceId, resourceId, resourceId, -1, -1, 0, 0,
                        Vec3f(0.0f, 0.0f, 0.0f), lr, team, 0, 2, 0x80, 0, 0x35f, 0);
    desc.flagsHigh = 1;
    desc.flagsMidHigh = 0;
    desc.flagsMidLow = 1;
    desc.unk4DHigh = 0;
    desc.flagsLowNibble = 0;
    Weapon::activate(&desc);
    m_moduleAccesser->getModelModule().setScaleZ(1.0f);
    m_moduleAccesser->getEffectModule().ignoreScaleZ(true);
    m_moduleAccesser->getWorkManageModule().onFlag(0x12000000);
    float offset = soValueAccesser::getConstantFloat(m_moduleAccesser, 0xfa2, 0);
    Stage* stage = g_Stage;
    float scaleX = 1.0f;
    float scaleY = 1.0f;
    if (stage && stage->m_stageParam) {
        scaleX = stage->m_stageParam->m_iceClimbersFinalScale.m_x;
        scaleY = stage->m_stageParam->m_iceClimbersFinalScale.m_y;
    }
    offset *= scaleY;
    Vec3f pos(*position);
    pos.m_y -= offset;
    m_moduleAccesser->getPostureModule().setPos(&pos);
    m_moduleAccesser->getWorkManageModule().setFloat(scaleX, 0x11000001);
    m_moduleAccesser->getWorkManageModule().setFloat(scaleY, 0x11000002);
    m_moduleAccesser->getPostureModule().setScale(scaleX);
    m_moduleAccesser->getWorkManageModule().setFloat(position->m_x, 0x11000003);
    m_moduleAccesser->getWorkManageModule().setFloat(position->m_y, 0x11000004);
    m_moduleAccesser->getGroundModule().constructGrCollision(resourceId, 0, static_cast<Heaps::HeapType>(heap), 0, 0, 0);
    m_moduleAccesser->getGroundModule().setGrCollisionFlagAll(1, 2);
    // HYPOTHESIS: default compact stage attack parameters.
    int attackData[6] = { 0, 0, 0, 0, 3, 0 };
    attackData[0] = soValueAccesser::getConstantInt(m_moduleAccesser, 0x5dc4, 0);
    attackData[1] = soValueAccesser::getConstantInt(m_moduleAccesser, 0x5dc5, 0);
    attackData[2] = soValueAccesser::getConstantInt(m_moduleAccesser, 0x5dc6, 0);
    attackData[3] = soValueAccesser::getConstantInt(m_moduleAccesser, 0x5dc7, 0);
    attackData[5] = team;
    g_Stage->setStageAttackData(attackData);
    m_moduleAccesser->getGroundModule().setGrCollisionMode(true);
    m_moduleAccesser->getStatusModule().changeStatusForce(0, m_moduleAccesser);
    updateNodeSRT();
    Vec3f top = m_moduleAccesser->getModelModule().getNodeGlobalPosition(9, false);
    Vec3f bottom = m_moduleAccesser->getModelModule().getNodeGlobalPosition(7, false);
    m_moduleAccesser->getGenerateArticleManageModule().removeExist(4, 0);
    soArticle* article = m_moduleAccesser->getLinkModule().generateArticleLinkParents(3, 4, m_moduleAccesser);
    m_moduleAccesser->getGenerateArticleManageModule().entry(article);
}

// The berg's root takes the scale kept in work floats 0x11000001 (x and z) and 0x11000002 (y) with the posture's
// position and rotation (the same shape as wnPopoIceBergWind::updateNodeSRT).
void wnPopoIceBerg::updateNodeSRT() {
    // MATCH-ONLY: the three scale reads spell the same accesser three ways (member, local, StageObject member) to
    // reproduce the original's reloads of the accesser between the calls; one spelling loads it once.
    soModuleAccesser* acc = m_moduleAccesser;
    Vec3f scale(m_moduleAccesser->getWorkManageModule().getFloat(0x11000001), acc->getWorkManageModule().getFloat(0x11000002),
                static_cast<StageObject*>(this)->m_moduleAccesser->getWorkManageModule().getFloat(0x11000001));
    // MATCH-ONLY: passes the addresses of the getters' returned temporaries (not valid C++, MWCC accepts it). Evaluated
    // right to left, the position takes the lower stack slot and the accesser's register is reused; named locals for
    // the rotation and position reach 99.36% (wave 9).
    acc->getModelModule().setNodeSRT(0, &scale, &acc->getPostureModule().getRot(0), &acc->getPostureModule().getPos());
}

void wnPopoIceBerg::processFixPosition() {
    Weapon::processFixPosition();
    if (soSlow::getInstance()->isAdjust() == true && !m_moduleAccesser->getStopModule().isStop()) {
        if (m_moduleAccesser->getWorkManageModule().isFlag(0x12000003) ||
            m_moduleAccesser->getWorkManageModule().isFlag(0x12000004)) {
            // HYPOTHESIS: default compact stage attack parameters.
            int attackData[6] = { 0, 0, 0, 0, 3, 0 };
            attackData[5] = m_moduleAccesser->getTeamModule().getTeam()->getNo();
            if (m_moduleAccesser->getWorkManageModule().isFlag(0x12000004)) {
                m_moduleAccesser->getWorkManageModule().offFlag(0x12000004);
                attackData[0] = soValueAccesser::getConstantInt(m_moduleAccesser, 0x5dc8, 0);
                attackData[1] = soValueAccesser::getConstantInt(m_moduleAccesser, 0x5dc9, 0);
                attackData[2] = soValueAccesser::getConstantInt(m_moduleAccesser, 0x5dca, 0);
                attackData[3] = soValueAccesser::getConstantInt(m_moduleAccesser, 0x5dcb, 0);
            } else {
                m_moduleAccesser->getWorkManageModule().offFlag(0x12000003);
                attackData[0] = soValueAccesser::getConstantInt(m_moduleAccesser, 0x5dc4, 0);
                attackData[1] = soValueAccesser::getConstantInt(m_moduleAccesser, 0x5dc5, 0);
                attackData[2] = soValueAccesser::getConstantInt(m_moduleAccesser, 0x5dc6, 0);
                attackData[3] = soValueAccesser::getConstantInt(m_moduleAccesser, 0x5dc7, 0);
            }
            g_Stage->setStageAttackData(attackData);
        } else if (m_moduleAccesser->getWorkManageModule().isFlag(0x12000006) == true) {
            m_moduleAccesser->getWorkManageModule().offFlag(0x12000006);
            float scale = m_moduleAccesser->getWorkManageModule().getFloat(0x11000001);
            m_moduleAccesser->getWorkManageModule().getFloat(0x11000002);
            Vec3f origin = m_moduleAccesser->getModelModule().getNodeGlobalPosition(9, false);
            Vec3f upper = m_moduleAccesser->getModelModule().getNodeGlobalPosition(8, false) - origin;
            Vec3f lower = m_moduleAccesser->getModelModule().getNodeGlobalPosition(5, false) - origin;
            if (scale > 0.0f && scale != 1.0f) {
                upper.m_x /= scale;
                upper.m_y /= scale;
                lower.m_x /= scale;
                lower.m_y /= scale;
            }
            m_moduleAccesser->getCollisionAttackModule().setOffset(1, &upper);
            m_moduleAccesser->getCollisionAttackModule().setOffset(3, &upper);
            m_moduleAccesser->getCollisionAttackModule().setOffset(0, &lower);
            m_moduleAccesser->getCollisionAttackModule().setOffset(2, &lower);
        }
        if (m_moduleAccesser->getWorkManageModule().isFlag(0x12000005) == true) {
            m_moduleAccesser->getWorkManageModule().offFlag(0x12000005);
            syncCapsuleSRT(4);
            syncCapsuleSRT(5);
            syncCapsuleSRT(6);
        }
    }
}

// Status 0 starts the final smash (its rumble runs until the berg stops rising in status 1); status 2 is the sinking berg, and
// leaving it ends the final smash.
void wnPopoIceBerg::notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData,
                                            soModuleAccesser* moduleAccesser) {
    Weapon::notifyEventChangeStatus(statusKind, prevStatusKind, statusData, moduleAccesser);
    if (statusKind == 0) {
        g_ftManager->setFinalStatus(1);
        g_ftManager->setControllerRumbleAll(2, 0, false, 5);
    } else if (statusKind == 1) {
        int life = soValueAccesser::getConstantInt(m_moduleAccesser, 0x5dc2, 0);
        float reduction = soValueAccesser::getConstantFloat(m_moduleAccesser, 0xfa1, 0);
        int frames = (int)((float)life - reduction);
        if (frames < 0) {
            frames = 0;
        }
        m_moduleAccesser->getWorkManageModule().setInt(frames, 0x20000000);
        m_moduleAccesser->getGroundModule().setGrCollisionFlagDefaultAll();
        g_ftManager->stopControllerRumbleAll(2, 5);
    } else if (statusKind == 2) {
        g_ftManager->setControllerRumbleAll(2, 0, false, 5);
    } else {
        g_ftManager->stopControllerRumbleAll(2, 5);
    }
    if (prevStatusKind == 2) {
        g_ftManager->cancelFinalStatus();
    }
}

void wnPopoIceBerg::notifyEventOnDamage(soDamage* damage, bool, soModuleAccesser*) {
    if (damage->m_powerMax <= 0.0f) {
        return;
    }
    float sink = damage->m_powerMax * soValueAccesser::getConstantFloat(m_moduleAccesser, 0xfa0, 0);
    Vec3f pos = m_moduleAccesser->getPostureModule().getPos();
    pos.m_y -= sink;
    m_moduleAccesser->getPostureModule().setPos(&pos);
    if (damage->m_reaction > 0.0f) {
        Vec2f offset(0.0f, 1.0f);
        getShakeModule(m_moduleAccesser).req(0, soValueAccesser::getConstantInt(m_moduleAccesser, 0x5dc3, 0), 0, &offset);
    }
}

void wnPopoIceBerg::onDeactivate() {
    wnPopoIceBergLinkEvent event(0x45c);
    m_moduleAccesser->getLinkModule().sendEventParents(3, event);
}

bool wnPopoIceBerg::notifyEventCollisionAttackCheck(u32 flags) {
    if (flags & 6) {
        return false;
    }
    return Weapon::notifyEventCollisionAttackCheck(flags);
}

void wnPopoIceBerg::syncCapsuleSRT(u32 index) {
    if (m_moduleAccesser->getCollisionAttackModule().isAttack(index, false) &&
        m_moduleAccesser->getCollisionAttackModule().getData(index, false) != 0) {
        m_moduleAccesser->getWorkManageModule().getFloat(0x11000001);
        m_moduleAccesser->getWorkManageModule().getFloat(0x11000002);
    }
}

// Starts the berg's wind article at the berg's scale, with its capsule and attack offsets taken from the berg's nodes
// 7, 8 and 5 relative to its top (node 9).
bool wnPopoIceBerg::activeArticle(wnPopoIceBergWind* wind, soModuleAccesser* acc) {
    float scaleX = acc->getWorkManageModule().getFloat(0x11000001);
    float scaleY = acc->getWorkManageModule().getFloat(0x11000002);
    Vec3f top = acc->getModelModule().getNodeGlobalPosition(9, false);
    Vec3f bottom = acc->getModelModule().getNodeGlobalPosition(7, false);
    Vec3f capsuleOffset = bottom - top;
    Vec3f attackOffset2 = acc->getModelModule().getNodeGlobalPosition(8, false) - top;
    Vec3f attackOffset1 = acc->getModelModule().getNodeGlobalPosition(5, false) - top;
    wind->activate(acc->getStageObject().getTaskId(), acc->getTeamModule().getTeam()->getNo(), acc->getPostureModule().getLr(),
                   &capsuleOffset, &attackOffset2, &attackOffset1, scaleX, scaleY);
    return true;
}
