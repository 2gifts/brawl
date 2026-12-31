#pragma once

#include <wn/wn_weapon_builder.h>

// Interface-only declaration for the native RGB6 sight article. Its complete
// module builder and object layout remain to be reconstructed in the natural TU.
class wnSnakeRgb6SightModuleAccesserBuildConfig;
class wnSnakeRgb6Sight : public wnWeaponBuilder<wnSnakeRgb6SightModuleAccesserBuildConfig> {
public:
    void enableOperate();
    void unableOperate();
    virtual void renderDebug();
    virtual ~wnSnakeRgb6Sight();
};
