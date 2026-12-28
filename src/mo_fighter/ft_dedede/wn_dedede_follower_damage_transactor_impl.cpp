#define WN_DAMAGE_ACTOR_INTERFACE
#define WN_DAMAGE_ACTOR_TAIL_IN_IMPL // the follower declares onHealDamage ahead of its damage-stop callback
#include <so/damage/so_damage_value_accesser.h>
#include <so/so_module_accesser.h>
#include <types.h>
#include <wn/dedede/wn_dedede_follower_damage_transactor.h>

// The damage value parameters of the follower (the same table as the Diddy Kong barrel's).
// HYPOTHESIS: a table of 22 words; most entries look like status kinds, the meaning of each slot is unknown.
static s32 s_damageValueParam[22] = {
    -1, 0x4A, 0x4D, 0x54, 0x45, 0x46, 0xC7, 0x44, 0x43, 0x89, 0x8A,
    0x5C, 0x5D, 0x5E, 0x5F, 0xCA, 0x0E, 0, 1, 4, 0xF0, 0x50,
};

int wnDededeFollowerDamageTransactorImpl::getDamageValueParam(soModuleAccesser*) {
    // HYPOTHESIS: the formal return type is pointer-sized; the pointed-to type is unresolved.
    return (int)s_damageValueParam;
}

bool wnDededeFollowerDamageTransactorImpl::onDamageChangeStatusRequest(int, soModuleAccesser* moduleAccesser, soDamageLog* damageLog) {
    moduleAccesser->getWorkManageModule().setFloat(damageLog->m_speed.m_x, 0x21000002);
    moduleAccesser->getWorkManageModule().setFloat(damageLog->m_speed.m_y, 0x21000003);
    moduleAccesser->getWorkManageModule().setFloat(damageLog->m_damageAdd, 0x21000000);
    moduleAccesser->getWorkManageModule().setFloat(damageLog->m_frame, 0x21000001);
    if (damageLog->m_unk26) {
        return moduleAccesser->getStatusModule().changeStatusRequest(8, moduleAccesser);
    }
    if (damageLog->m_damageAdd > 0.0f) {
        if (moduleAccesser->getWorkManageModule().isFlag(0x22000005)) {
            return moduleAccesser->getStatusModule().changeStatusRequest(0x17, moduleAccesser);
        }
        return moduleAccesser->getStatusModule().changeStatusRequest(7, moduleAccesser);
    }
    return false;
}

int wnDededeFollowerDamageTransactorImpl::getDamageStatusKind(soModuleAccesser* moduleAccesser) {
    return soDamageValueAccesser::getConstantDamageStatusKind(moduleAccesser, moduleAccesser->getStatusModule().getStatusKind());
}

bool wnDededeFollowerDamageTransactorImpl::isUseTurnDamage(soModuleAccesser*) { return false; }

bool wnDededeFollowerDamageTransactorImpl::isUseTurn(soModuleAccesser*) { return true; }

bool wnDededeFollowerDamageTransactorImpl::isApplyTurnDamage(soModuleAccesser*) { return true; }

int wnDededeFollowerDamageTransactorImpl::getDamageHeight(soModuleAccesser*, u8) { return 0; }

float wnDededeFollowerDamageTransactorImpl::getHitStopMul(soModuleAccesser*) { return 1.0f; }

bool wnDededeFollowerDamageTransactorImpl::isSlip(soModuleAccesser*, float) { return false; }

bool wnDededeFollowerDamageTransactorImpl::isSleepStatus(soModuleAccesser*) { return false; }

bool wnDededeFollowerDamageTransactorImpl::isParalyzeDamage(soModuleAccesser*) { return false; }

void wnDededeFollowerDamageTransactorImpl::addSleepTime(soModuleAccesser*, const soDamage*, soDamageLog*) { }

void wnDededeFollowerDamageTransactorImpl::onFlowerDamage(soModuleAccesser*, const soDamage*) { }

void wnDededeFollowerDamageTransactorImpl::onParalyzeDamage(soModuleAccesser*, const soDamage*, soDamageLog*) { }

void wnDededeFollowerDamageTransactorImpl::setFlagDownDamage3(soModuleAccesser*, bool) { }

bool wnDededeFollowerDamageTransactorImpl::isCheckGroundDamage(soModuleAccesser*) { return false; }

void wnDededeFollowerDamageTransactorImpl::onLeaveDamageStop(soModuleAccesser*) { }

void wnDededeFollowerDamageTransactorImpl::onGroundDamageAfter(soModuleAccesser*) { }

bool wnDededeFollowerDamageTransactorImpl::onCompositionDamageSpeed(soModuleAccesser*, const soDamage*, Vec2f*, int) { return false; }

wnDededeFollowerDamageTransactorImpl g_wnDededeFollowerDamageTransactorImpl;
