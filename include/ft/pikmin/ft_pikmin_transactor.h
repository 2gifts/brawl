#pragma once

#include <StaticAssert.h>
#include <ft/kirby/ft_kirby_copy_ability_process.h>
#include <types.h>

class soModuleAccesser;

// Olimar's per-fighter helper (the code is in sora_melee): the start glow and the pull-out parameters.
class ftPikminTransactor : public ftKirbyCopyAbilityProcess {
public:
    // HYPOTHESIS: one row of the pull-out table, chosen by the floor material (0 is the default row).
    struct PullOutParam {
        int m_materialType;
        float m_motRate;
        float m_weights[5]; // HYPOTHESIS: chance weights of the five Pikmin colours
    };

    ftPikminTransactor();
    virtual ~ftPikminTransactor();
    virtual void init(soModuleAccesser* acc);
    virtual void exit(soModuleAccesser* acc);
    virtual bool activeArticle(class soArticle* article, soModuleAccesser* acc);
    virtual bool shootArticle(class soArticle* article, soModuleAccesser* acc);
    // Local declaration of the REL singleton-holder entry point.
    static ftPikminTransactor* getInstance();

    static float getPullOutMotRate(soModuleAccesser* acc);
    static int getPikminVariation(soModuleAccesser* acc);
    static PullOutParam* getPullOutParam(soModuleAccesser* acc) __attribute__((never_inline)); // BYTES: called, not inlined
    static PullOutParam* getPullOutParam(int materialType, PullOutParam* table, int count) __attribute__((never_inline));
};
static_assert(sizeof(ftPikminTransactor) == 4, "Transactor singleton layout is wrong!");
