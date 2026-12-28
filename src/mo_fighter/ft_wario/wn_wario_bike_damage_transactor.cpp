#define WN_WARIO_BIKE_DAMAGE_INLINE_TAIL
#include <wn/wario/wn_wario_bike_damage_transactor.h>
#include <wn/wario/wn_wario_bike_link_event.h>
#include <so/so_module_accesser.h>
#include <so/kinetic/so_kinetic_module_impl.h>
#include <so/stop/so_stop_module_impl.h>

// HYPOTHESIS: event 0x843 is the bike's no-reaction notification; its numeric
// kind and payload layout are observed, but the gameplay label is not.
struct WarioBikeNoReactionDamageEvent : soLinkEventArgs {
    int hitStopFrame;
    bool unk0C;

    WarioBikeNoReactionDamageEvent(int frame)
        : soLinkEventArgs(0x843), hitStopFrame(frame), unk0C(true) {
    }
};
static_assert(sizeof(WarioBikeNoReactionDamageEvent) == 0x10, "Event payload layout changed");


void wnWarioBikeDamageTransactorImpl::setupDamageStatusTurn(
    soModuleAccesser* moduleAccesser, const soDamage* damage, soDamageLog* damageLog) {
    soDamageTransactorActor::setupDamageStatusTurn(moduleAccesser, damage, damageLog);
    // HYPOTHESIS: 0x842 notifies the rider that the bike received turn damage.
    ftWarioBikeLinkEvent event(0x842);
    moduleAccesser->getLinkModule().sendEventParents(3, event);

    Vec3f reflection(-1.0f, 0.0f, 0.0f);
    moduleAccesser->getKineticModule().reflectSpeed(&reflection, soKineticEnergy::AttributeFlag(1));
}
void wnWarioBikeDamageTransactorImpl::setupDamageStatusNoReaction(
    soModuleAccesser* moduleAccesser, const soDamage* damage, soDamageLog* damageLog) {
    soDamageTransactorActor::setupDamageStatusNoReaction(moduleAccesser, damage, damageLog);
    WarioBikeNoReactionDamageEvent event(moduleAccesser->getStopModule().getHitStopRealFrame());
    moduleAccesser->getLinkModule().sendEventParents(3, event);
}


// BYTES: the linked image names this object (map name s_warioBikeDamageTransactor) like the other status/transactor globals; a
// file-static copy shows up as a section-relative relocation target instead.
wnWarioBikeDamageTransactorImpl s_warioBikeDamageTransactor;
