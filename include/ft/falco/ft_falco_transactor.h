#pragma once

#include <ft/kirby/ft_kirby_copy_ability_process.h>
#include <types.h>

class soArticle;
class soModuleAccesser;
class wnFalcoBlaster;
class wnFalcoBlasterBullet;

// Falco's per-fighter helper (the code is in sora_melee; its vtable and RTTI name ftKirbyCopyAbilityProcess as the base):
// starts the blaster article. Fox and Wolf have their own copies.
class ftFalcoTransactor : public ftKirbyCopyAbilityProcess {
public:
    ftFalcoTransactor();
    virtual ~ftFalcoTransactor();
    virtual bool activeArticle(soArticle* article, soModuleAccesser* acc);
    // Local declaration of the REL singleton-holder entry point.
    static ftFalcoTransactor* getInstance();
    // HYPOTHESIS: the two ids are the model and the texture resource of the blaster; the flags are unknown.
    bool activeArticle1(wnFalcoBlaster* weapon, soModuleAccesser* acc, u32 mdlResId, u32 texResId, bool unk1, bool unk2);
    // HYPOTHESIS: starts a bullet; the kind (0x41) and the effect id (0x14000a) are the constants the mediator passes.
    bool activeArticle2(wnFalcoBlasterBullet* weapon, soModuleAccesser* acc, int kind, u32 etcResId, u32 effectId);
};
static_assert(sizeof(ftFalcoTransactor) == 4, "Transactor singleton layout is wrong!");
