#pragma once

#include <ft/kirby/ft_kirby_copy_ability_process.h>
#include <types.h>

class soArticle;
class soModuleAccesser;
class wnLucasPKFlash;

// Lucas's per-fighter helper: starts the PK Flash article (the code is in sora_melee).
class ftLucasTransactor : public ftKirbyCopyAbilityProcess {
public:
    ftLucasTransactor();
    virtual ~ftLucasTransactor();
    virtual bool activeArticle(soArticle* article, soModuleAccesser* acc);
    virtual bool shootArticle(soArticle* article, soModuleAccesser* acc);
    // Local declaration of the REL singleton-holder entry point.
    static ftLucasTransactor* getInstance();
    bool activeArticle1(wnLucasPKFlash* weapon, soModuleAccesser* acc);
    bool shootArticle1(wnLucasPKFlash* weapon, soModuleAccesser* acc);
};
static_assert(sizeof(ftLucasTransactor) == 4, "Transactor singleton layout is wrong!");
