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
wnPokeZenigameWater* so_template_weak_376808_thunks_matchWater(wnPokeZenigameWater* water) {
    return new (water) wnPokeZenigameWater;
}
