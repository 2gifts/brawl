#define FT_MODULE_BUILDER
#define SO_NULLABLE_INLINE_CTOR
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
#define WN_ARTICLE_ANIMCMD_INT
#define FT_REL_LINK_EXTERN
#include <ft/ft_event_unit_instance.h>
#include <new>
#include <wn/wn_module_accesser_builder.h>
#include <so/so_module_accesser.h>
#include <ft/poke/ft_pokemon.h>
#include <ft/ft_manager.h>
#include <ft/ft_owner.h>
#include <gm/gm_global.h>
#include <so/so_value_accesser.h>

// The Pokemon Trainer's Squirtle water article (sora_melee wn_poke_zenigame_water): only its vtable shape is described here,
// the thunks of its virtual table are weak code of this range. The bodies stay in the article unit; the builder's module
// storage is not reconstructed.
class wnPokeZenigameWaterModuleAccesserBuildConfig { };
template <>
class wnWeaponBuilder<wnPokeZenigameWaterModuleAccesserBuildConfig> : public Weapon {
public:
    wnWeaponBuilder() : Weapon(0, 0, 0, 0, 0, 0, 0) { }
    virtual ~wnWeaponBuilder() { }
    virtual void deactivateDescendantForce() { }
};

class wnPokeZenigameWater : public wnWeaponBuilder<wnPokeZenigameWaterModuleAccesserBuildConfig> {
public:
    wnPokeZenigameWater() { }
    virtual ~wnPokeZenigameWater() { }
    virtual bool notifyEventCollisionAttackCheck(u32 flags) { return Weapon::notifyEventCollisionAttackCheck(flags); }
};

// MATCH-ONLY: instantiates the article vtable and its thunks.
wnPokeZenigameWater* so_template_weak_376808_matchWater(wnPokeZenigameWater* water) {
    return new (water) wnPokeZenigameWater;
}

void ftPokemonEventManageModule::activate() {
    setManageId(g_ftManager->getEntryEventManageId(m_entryId));
}

void ftPokemonEventManageModule::deactivate() {
    if (m_manageID != -1) { m_manageID = -1; if (m_manageID > -1) m_obsrvrList = nullptr; }
}

void ftPokemonEventManageModule::notifyEventPokemonTrainerUpdate() {
    m_stamina->decStaminaUpdate();
}

void fn_27_37794C(soModuleAccesser* moduleAccesser, int kind, int statusKind) {
    int nextStatus;
    if (kind == 7) {
        ftManager* manager = g_ftManager;
        if (manager->m_mode == 1 && !g_GameGlobal->m_advData->m_flags.m_unk1) {
            if (manager->getOwner(moduleAccesser->getWorkManageModule().getInt(0x10000000))->getRebirthXlu() == true) {
                int frame = soValueAccesser::getConstantInt(moduleAccesser, 0x5A3E, 0);
                moduleAccesser->getCollisionHitModule().setInvincibleFrameGlobal(frame, true, 0);
            }
            nextStatus = 0xE;
        } else {
            moduleAccesser->getWorkManageModule().onFlag(0x1200003E);
            moduleAccesser->getWorkManageModule().onFlag(0x1200001D);
            nextStatus = 0xBE;
        }
    } else {
        if (moduleAccesser->getGroundModule().attachGround(0) == true) {
            moduleAccesser->getSituationModule().setKind(SituationKind(0), false);
        } else {
            moduleAccesser->getSituationModule().setKind(SituationKind(2), false);
        }
        if (kind == 0) {
            nextStatus = 0x10E;
        } else if (moduleAccesser->getSituationModule().getKind() != 0) {
            nextStatus = 0xE;
        } else {
            nextStatus = statusKind;
        }
    }
    moduleAccesser->getStatusModule().changeStatusForce(nextStatus, moduleAccesser);
}

void fn_27_377B30(soModuleAccesser* moduleAccesser, void* eventArg) {
    if (moduleAccesser->getStatusModule().getStatusKind() == 0x116) {
        moduleAccesser->getPostureModule().initPos(static_cast<Vec3f*>(eventArg));
        if (moduleAccesser->getGroundModule().attachGround(0) == true) {
            moduleAccesser->getSituationModule().setKind(SituationKind(0), false);
            moduleAccesser->getStatusModule().changeStatusRequest(0, moduleAccesser);
        } else {
            moduleAccesser->getSituationModule().setKind(SituationKind(2), false);
            moduleAccesser->getStatusModule().changeStatusRequest(0xE, moduleAccesser);
        }
    }
}
