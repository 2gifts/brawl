#pragma once

#include <ft/kirby/ft_kirby_copy_ability_process.h>
#include <types.h>

class soArticle;
class soModuleAccesser;
class wnSimple;
struct wnSimpleData;

// Snake's per-fighter helper as sora_melee defines it (the fighter unit keeps a local view; its vtable and RTTI name
// ftKirbyCopyAbilityProcess as the base): Kirby's copy box simple article, the grenade throw and the eject hook.
class ftSnakeTransactor : public ftKirbyCopyAbilityProcess {
public:
    ftSnakeTransactor();
    virtual ~ftSnakeTransactor();
    virtual bool activeArticle(soArticle* article, soModuleAccesser* acc);
    // HYPOTHESIS: the parameter order of the simple-article start.
    bool activeArticle1(wnSimple* article, soModuleAccesser* acc, u32 resId, const wnSimpleData* data);
    virtual bool shootArticle(soArticle* article, soModuleAccesser* acc);
    // HYPOTHESIS: name and role. The vtable slot after shootArticle: when the box (Kirby's copy: article 0xd) or the
    // article 0xb ejects next to the fighter, the fighter takes status 0x12e.
    virtual void notifyArticleEventEject(int articleId, int event, soModuleAccesser* articleAcc, soModuleAccesser* acc);
};
static_assert(sizeof(ftSnakeTransactor) == 4, "Transactor singleton layout is wrong!");
