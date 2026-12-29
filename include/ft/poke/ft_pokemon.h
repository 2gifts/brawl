#pragma once

// The parts the Pokemon Trainer's three Pokemon (PokeZenigame, PokeFushigisou, PokeLizardon) share: the party stamina and
// the entry event presenter every one of them owns, and the sora_melee helpers their fighter classes call.

#include <ft/ft_fighter_builder.h>
#include <so/event/so_event_presenter.h>
#include <types.h>

class ftOwner;

#include <ft/poke/ft_pokemon_stamina_module.h>

// Tells the observers of the entry about the Pokemon's events.
// HYPOTHESIS: the RTTI puts ftEntryEventPresenter between this class and soEventPresenter; it adds nothing and is left out.
class ftPokeEventPresenter : public soEventPresenter<ftEntryEventObserver> {
public:
    ftPokeEventPresenter(s16 manageId, s16 unitId) : soEventPresenter<ftEntryEventObserver>(manageId, unitId, soEventPresenterLocalStore) { }
    virtual ~ftPokeEventPresenter() { }
    // HYPOTHESIS: inline presenter helpers in the style of the trainer's ftEntryEventPresenter: each tells every observer.
    void notifyEventPokemonStart(int taskId) {
        soInstanceManagerFullProperty<ftEntryEventObserver*>* list = getObserverList();
        for (int i = 0; i < (s32)list->size(); i++) {
            list->atIndex(i)->notifyEventPokemonStart(taskId);
        }
    }
    void notifyEventPokemonCollect() {
        soInstanceManagerFullProperty<ftEntryEventObserver*>* list = getObserverList();
        for (int i = 0; i < (s32)list->size(); i++) {
            list->atIndex(i)->notifyEventPokemonCollect();
        }
    }
    void notifyEventPokemonChangeCancel() {
        soInstanceManagerFullProperty<ftEntryEventObserver*>* list = getObserverList();
        for (int i = 0; i < (s32)list->size(); i++) {
            list->atIndex(i)->notifyEventPokemonChangeCancel();
        }
    }
};

// The soNull base is read off the vtable, which has the same two-header shape as wnClassInfo's.
class ftPokemonEventManageModule : private soNull, public ftPokeEventPresenter {
public:
    // HYPOTHESIS: the constructor stores its arguments here.
    soModuleAccesser* m_moduleAccesser;   // 0x0C
    s32 m_entryId;                        // 0x10
    ftPokemonStaminaModule* m_stamina;    // 0x14
    ftPokemonEventManageModule(s32 entryId, soModuleAccesser* moduleAccesser, ftPokemonStaminaModule* stamina);
#ifdef FT_POKEMON_EVENT_DTOR_OUTLINE // the destructor sits mid-file in so_template_weak_376808.cpp
    virtual ~ftPokemonEventManageModule();
#else
    virtual ~ftPokemonEventManageModule() { }
#endif
    // HYPOTHESIS: names from the module map comments of the old helper declarations.
    void activate();
    void deactivate();
    void notifyEventPokemonTrainerUpdate();
};
static_assert(sizeof(ftPokemonEventManageModule) == 0x1C, "Pokemon event manage module size");

// HYPOTHESIS: parameter types of the sora_melee Pokemon helpers (unnamed there; the trailing names are the module map's).
extern "C" {
float fn_27_112BEC(ftOwner* owner);                                                                   // ftOwner::getStaminaMaxAdd
void fn_27_368988(ftPokemonStaminaModule* stamina, float staminaMaxAdd);                              // ftPokemonStaminaModule::activate
void fn_27_3689A4(ftPokemonStaminaModule* stamina);                                                   // ftPokemonStaminaModule::initStamina
void fn_27_368AAC(ftPokemonStaminaModule* stamina);                                                   // ftPokemonStaminaModule::decStaminaAttack
void fn_27_368AE8(ftPokemonStaminaModule* stamina);                                                   // ftPokemonStaminaModule::incStaminaDead
void fn_27_368B30(ftPokemonStaminaModule* stamina);                                                   // ftPokemonStaminaModule::update
void fn_27_376A80(ftPokemonEventManageModule* eventManage, int statusKind, int prevStatusKind, const soStatusData* statusData); // ::onChangeStatus
#ifdef FT_POKEMON_EVENT_ARGS
void fn_27_377094(ftPokemonEventManageModule* eventManage, float power); // ftPokemonEventManageModule::onAttack
#else
void fn_27_377094(ftPokemonEventManageModule* eventManage);                                           // ftPokemonEventManageModule::onAttack
#endif
void fn_27_3772A8(ftPokemonEventManageModule* eventManage);                                           // ftPokemonEventManageModule::onInflict
#ifdef FT_POKEMON_EVENT_ARGS
void fn_27_3774AC(ftPokemonEventManageModule* eventManage, soDamage* damage); // ftPokemonEventManageModule::onDamage
#else
void fn_27_3774AC(ftPokemonEventManageModule* eventManage);                                           // ftPokemonEventManageModule::onDamage
#endif
bool fn_27_3776C8(ftPokemonEventManageModule* eventManage, Vec3f* pos, float* lr);                    // ::notifyEventPokemonRequestChange
void fn_27_37794C(soModuleAccesser* moduleAccesser, int kind, int statusKind);                        // ftPokemonUtil::changeCommon
void fn_27_377B30(soModuleAccesser* moduleAccesser, void* eventArg);                                  // ftPokemonUtil::finalEndCommon
}

// HYPOTHESIS: the block the change hands over from the previous Pokemon (position, facing and damage).
struct ftPokemonChangeWork {
    Vec3f m_pos;
    float m_lr;
    u8 unk10[0x5C - 0x10];
    float m_damage;
};
