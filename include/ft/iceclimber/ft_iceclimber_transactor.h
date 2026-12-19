#pragma once

#include <ft/kirby/ft_kirby_copy_ability_process.h>
#include <types.h>

class soArticle;
class soModuleAccesser;
class wnPopoIceShot;

// Popo's per-fighter helper (the code is in sora_melee): starts the ice shot.
class ftPopoTransactor : public ftKirbyCopyAbilityProcess {
public:
    ftPopoTransactor();
    virtual ~ftPopoTransactor();
    virtual void notifyEventChangeSituation(int situationKind, int prevSituationKind, soModuleAccesser* moduleAccesser);
    virtual bool activeArticle(soArticle* article, soModuleAccesser* acc);
    virtual bool shootArticle(soArticle* article, soModuleAccesser* acc);
    // Local declaration of the REL singleton-holder entry point.
    static ftPopoTransactor* getInstance();
    // HYPOTHESIS: the id is the effect resource of the fighter.
    bool activeArticle1(wnPopoIceShot* weapon, soModuleAccesser* acc, u32 etcResId);
};
static_assert(sizeof(ftPopoTransactor) == 4, "Transactor singleton layout is wrong!");
