#pragma once

#include <ft/kirby/ft_kirby_copy_ability_process.h>
#include <types.h>

class soArticle;
class soModuleAccesser;

// Meta Knight's per-fighter helper (the code is in sora_melee; its vtable and RTTI name ftKirbyCopyAbilityProcess as the
// base): starts the sword simple article of Kirby's copy.
class ftMetaknightTransactor : public ftKirbyCopyAbilityProcess {
public:
    ftMetaknightTransactor();
    virtual ~ftMetaknightTransactor();
    virtual bool activeArticle(soArticle* article, soModuleAccesser* acc);
};
static_assert(sizeof(ftMetaknightTransactor) == 4, "Transactor singleton layout is wrong!");
