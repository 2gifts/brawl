#define WN_DAMAGE_ACTOR_INTERFACE
#include <types.h>
#include <wn/diddy/wn_diddy_barrel_damage_transactor.h>
#include <so/so_module_accesser.h>
#include <so/status/so_status_module_impl.h>
#include <so/damage/so_damage_value_accesser.h>

extern "C" {
extern const float lbl_115_rodata_138;
extern const float lbl_115_rodata_13C;
}

// The damage value parameters of the barrel (the unit's only initialized data, ahead of its vtable).
// HYPOTHESIS: a table of 22 words; most entries look like status kinds, the meaning of each slot is unknown.
static s32 s_damageValueParam[22] = {
    -1, 0x4A, 0x4D, 0x54, 0x45, 0x46, 0xC7, 0x44, 0x43, 0x89, 0x8A,
    0x5C, 0x5D, 0x5E, 0x5F, 0xCA, 0x0E, 0, 1, 4, 0xF0, 0x50,
};

int wnDiddyBarrelDamageTransactorImpl::getDamageValueParam(soModuleAccesser*) {
    // HYPOTHESIS: the formal return type is pointer-sized; the pointed-to type is unresolved.
    return (int)s_damageValueParam;
}

bool wnDiddyBarrelDamageTransactorImpl::onDamageChangeStatusRequest(
    int, soModuleAccesser* moduleAccesser, soDamageLog* damageLog
) {
    float damage = moduleAccesser->getWorkManageModule().getFloat(0x21000003) - damageLog->m_damageAdd;
    moduleAccesser->getWorkManageModule().setFloat(damage, 0x21000003);
    if (damage <= lbl_115_rodata_138) {
        return moduleAccesser->getStatusModule().changeStatusRequest(2, moduleAccesser);
    }
    return false;
}

int wnDiddyBarrelDamageTransactorImpl::getDamageStatusKind(soModuleAccesser* moduleAccesser) {
    return soDamageValueAccesser::getConstantDamageStatusKind(moduleAccesser, moduleAccesser->getStatusModule().getStatusKind());
}

bool wnDiddyBarrelDamageTransactorImpl::isUseTurnDamage(soModuleAccesser*) { return false; }

bool wnDiddyBarrelDamageTransactorImpl::isUseTurn(soModuleAccesser*) { return true; }

bool wnDiddyBarrelDamageTransactorImpl::isApplyTurnDamage(soModuleAccesser*) { return true; }

int wnDiddyBarrelDamageTransactorImpl::getDamageHeight(soModuleAccesser*, u8) { return 0; }

float wnDiddyBarrelDamageTransactorImpl::getHitStopMul(soModuleAccesser*) { return lbl_115_rodata_13C; }

bool wnDiddyBarrelDamageTransactorImpl::isSlip(soModuleAccesser*, float) { return false; }

bool wnDiddyBarrelDamageTransactorImpl::isSleepStatus(soModuleAccesser*) { return false; }

bool wnDiddyBarrelDamageTransactorImpl::isParalyzeDamage(soModuleAccesser*) { return false; }

void wnDiddyBarrelDamageTransactorImpl::addSleepTime(soModuleAccesser*, const soDamage*, soDamageLog*) { }

void wnDiddyBarrelDamageTransactorImpl::onFlowerDamage(soModuleAccesser*, const soDamage*) { }

void wnDiddyBarrelDamageTransactorImpl::onParalyzeDamage(soModuleAccesser*, const soDamage*, soDamageLog*) { }

void wnDiddyBarrelDamageTransactorImpl::setFlagDownDamage3(soModuleAccesser*, bool) { }

bool wnDiddyBarrelDamageTransactorImpl::isCheckGroundDamage(soModuleAccesser*) { return false; }

void wnDiddyBarrelDamageTransactorImpl::onLeaveDamageStop(soModuleAccesser*) { }

void wnDiddyBarrelDamageTransactorImpl::onGroundDamageAfter(soModuleAccesser*) { }

bool wnDiddyBarrelDamageTransactorImpl::onCompositionDamageSpeed(soModuleAccesser*, const soDamage*, Vec2f*, int) { return false; }

wnDiddyBarrelDamageTransactorImpl g_wnDiddyBarrelDamageTransactorImpl;
