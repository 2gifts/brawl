#define FT_MODULE_BUILDER
#define SO_NULLABLE_INLINE_CTOR
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
#define WN_ARTICLE_ANIMCMD_INT
#define FT_REL_LINK_EXTERN
#include <new>
#include <wn/wn_module_accesser_builder.h>
#include <so/so_module_accesser.h>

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
