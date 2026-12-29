// BYTES: the out-of-line constructors emit the four pairs of adjustor thunks in this order.
#define GR_YAKUMONO_THUNKS
#include "../src/mo_melee/sora_melee/gr/gr_yakumono.cpp"

typedef soCollisionAttackModuleBuildConfig<soCollision::Category_Gimmick, 1, 0, soCollisionAttackModuleImpl, 1, false, true>
    AttackConfig;
typedef soCollisionHitModuleBuildConfig<soCollision::Category_Gimmick, 1, 1, soCollisionHitModuleImpl, 0x3FF, true>
    HitConfig;
typedef soAreaModuleBuildConfig<1, 8, soAreaEnviromentElementCheckerImpl, soAreaModuleImpl> AreaConfig;

template ykAreaNormal<soCollisionAttackModuleBuildConfigNull, soCollisionHitModuleBuildConfigNull, AreaConfig>::ykAreaNormal(ykInitInfo*);
template ykAreaNormal<soCollisionAttackModuleBuildConfigNull, HitConfig, AreaConfig>::ykAreaNormal(ykInitInfo*);
template ykAreaNormal<AttackConfig, soCollisionHitModuleBuildConfigNull, AreaConfig>::ykAreaNormal(ykInitInfo*);
template ykAreaNormal<AttackConfig, HitConfig, AreaConfig>::ykAreaNormal(ykInitInfo*);
