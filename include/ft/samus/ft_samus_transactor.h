#pragma once

#include <ft/kirby/ft_kirby_copy_ability_process.h>
#include <types.h>

class soArticle;
class wnSamusCShot;
class soModuleAccesser;

// Samus's per-fighter helper (the code is in sora_melee): the Charge Shot and its articles (map names; bodies not
// reconstructed yet).
class ftSamusTransactor : public ftKirbyCopyAbilityProcess {
public:
    ftSamusTransactor();
    virtual ~ftSamusTransactor();
    virtual void init(soModuleAccesser* moduleAccesser);
    virtual void exit(soModuleAccesser* moduleAccesser);
    virtual bool activeArticle(soArticle* article, soModuleAccesser* acc);
    // Inlined into activeArticle (no standalone copy).
    bool activeArticle1(wnSamusCShot* shot, soModuleAccesser* acc, u32 etcResId);
    virtual bool shootArticle(soArticle* article, soModuleAccesser* acc);
    virtual void processUpdate(soModuleAccesser* moduleAccesser);
    void processUpdateSpecialNTransact(soModuleAccesser* moduleAccesser);
};