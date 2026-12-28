#define SO_EVENT_PRESENTER_UNIT_ID_ACCESSOR
#define FT_MODULE_BUILDER
#define SO_NULLABLE_INLINE_CTOR
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
#define WN_ARTICLE_ANIMCMD_INT
#define FT_REL_LINK_EXTERN
#define FT_POKEMON_EVENT_ARGS // the attack, damage and appeal events carry an argument here (ft/ft_entry.h)
#define SO_PRESENTER_CTOR_CHECKED_LOOKUP // BYTES: the presenter constructor spells the list lookup out (so_event_presenter.h)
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

ftPokemonEventManageModule::ftPokemonEventManageModule(s32 entryId, soModuleAccesser* moduleAccesser, ftPokemonStaminaModule* stamina)
    : ftPokeEventPresenter(-1, 2), m_moduleAccesser(moduleAccesser), m_entryId(entryId), m_stamina(stamina) { }

void ftPokemonEventManageModule::activate() {
    setManageId(g_ftManager->getEntryEventManageId(m_entryId));
}

void ftPokemonEventManageModule::deactivate() {
    if (m_manageID != -1) { m_manageID = -1; if (m_manageID > -1) m_obsrvrList = nullptr; }
}

// TODO: register colouring only (6 instructions): the unit ID of the second and third inlined list lookup.
void fn_27_376A80(ftPokemonEventManageModule* eventManage, int statusKind, int prevStatusKind, const soStatusData* statusData) {
    soInstanceManagerFullProperty<ftEntryEventObserver*>* list;
    switch (statusKind) {
    case 0x112:
    case 0x113:
    case 0x114: {
        list = eventManage->getObserverList();
        for (int i = 0; i < (s32)list->size(); i++) {
            StageObject& stageObject = eventManage->m_moduleAccesser->getStageObject();
            ftEntryEventObserver*& observer = list->atIndex(i);
            observer->notifyEventPokemonSpecial(stageObject.soGetSubKind(), statusKind);
        }
        break;
    }
    case 0x10C: {
        list = eventManage->getObserverList();
        for (int i = 0; i < (s32)list->size(); i++) {
            StageObject& stageObject = eventManage->m_moduleAccesser->getStageObject();
            ftEntryEventObserver*& observer = list->atIndex(i);
            observer->notifyEventPokemonAppeal(stageObject.soGetSubKind());
        }
        break;
    }
    }
    switch (prevStatusKind) {
    case 0xBE: {
        list = eventManage->getObserverList();
        for (int i = 0; i < (s32)list->size(); i++) {
            list->atIndex(i)->notifyEventPokemonRebirthEnd();
        }
        break;
    }
    }
}

void fn_27_377094(ftPokemonEventManageModule* eventManage, float power) {
    soInstanceManagerFullProperty<ftEntryEventObserver*>* list = eventManage->getObserverList();
    for (int i = 0; i < (s32)list->size(); i++) {
        list->atIndex(i)->notifyEventPokemonAttack(power);
    }
}

void fn_27_3772A8(ftPokemonEventManageModule* eventManage) {
    soInstanceManagerFullProperty<ftEntryEventObserver*>* list = eventManage->getObserverList();
    for (int i = 0; i < (s32)list->size(); i++) {
        list->atIndex(i)->notifyEventPokemonInflict();
    }
}

void fn_27_3774AC(ftPokemonEventManageModule* eventManage, soDamage* damage) {
    soInstanceManagerFullProperty<ftEntryEventObserver*>* list = eventManage->getObserverList();
    for (int i = 0; i < (s32)list->size(); i++) {
        list->atIndex(i)->notifyEventPokemonDamage(damage);
    }
}

void ftPokemonEventManageModule::notifyEventPokemonTrainerUpdate() {
    m_stamina->decStaminaUpdate();
}

bool fn_27_3776C8(ftPokemonEventManageModule* eventManage, Vec3f* pos, float* lr) {
    if (eventManage->m_moduleAccesser->getStageObject().isActive()) {
        eventManage->m_moduleAccesser->getControllerModule().resetTrigger();
        if (eventManage->m_moduleAccesser->getSituationModule().getKind() == 0) {
            switch (eventManage->m_moduleAccesser->getStatusModule().getStatusKind()) {
            case 0x0: case 0x1: case 0x2: case 0x3: case 0x4: case 0x5: case 0x6: case 0x7: case 0x8: case 0x9:
            case 0x11: case 0x12: case 0x13: case 0x14: case 0x15: case 0x16: case 0x17: {
                *pos = eventManage->m_moduleAccesser->getPostureModule().getPos();
                *lr = eventManage->m_moduleAccesser->getPostureModule().getLr();
                eventManage->m_moduleAccesser->getItemManageModule().dropItem(90.0f, 0.0f, 0);
                ftOwner* owner = g_ftManager->getOwner(eventManage->m_entryId);
                if (owner->getReflector() == true) {
                    eventManage->m_moduleAccesser->getItemManageModule().ejectAttach((itKind)1, true, true);
                }
                if (owner->getRabbitCap() == true) {
                    eventManage->m_moduleAccesser->getItemManageModule().ejectAttach((itKind)0x44, true, true);
                }
                eventManage->m_moduleAccesser->getItemManageModule().dropAttachGroup((itParam::AttachGroup)0xFF, 90.0f, 0.0f);
                eventManage->m_moduleAccesser->getStatusModule().changeStatusRequest(0x115, eventManage->m_moduleAccesser);
                return true;
            }
            }
        }
    }
    return false;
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
