#pragma once

#include <ft/kirby/ft_kirby_copy_ability_process.h>
#include <types.h>

class soArticle;
class soModuleAccesser;
class wnPitBow;
class wnPitBowArrow;

// Pit's per-fighter helper (the code is in sora_melee): starts and shoots the arrows of the bow.
class ftPitTransactor : public ftKirbyCopyAbilityProcess {
public:
    ftPitTransactor();
    virtual ~ftPitTransactor();
    virtual bool activeArticle(soArticle* article, soModuleAccesser* acc);
    virtual bool shootArticle(soArticle* article, soModuleAccesser* acc);
    // Local declaration of the REL singleton-holder entry point.
    static ftPitTransactor* getInstance();
    // HYPOTHESIS: the ids are the model and the texture resource of the bow; the flags are unknown.
    bool activeArticle(wnPitBow* weapon, soModuleAccesser* acc, u32 mdlResId, u32 texResId, bool unk1, bool unk2);
    bool activeArticle1(wnPitBowArrow* weapon, soModuleAccesser* acc, u32 etcResId);
    bool shootArticle(wnPitBowArrow* weapon, soModuleAccesser* acc);
};
static_assert(sizeof(ftPitTransactor) == 4, "Transactor singleton layout is wrong!");
