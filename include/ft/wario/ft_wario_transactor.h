#pragma once
#include <StaticAssert.h>
#include <ft/kirby/ft_kirby_copy_ability_process.h>

// Chomp search handling also used when Kirby copies Wario's neutral special.
// The native RTTI base list and complete vtable establish this interface.
class ftWarioTransactor : public ftKirbyCopyAbilityProcess {
public:
    ftWarioTransactor();
    virtual ~ftWarioTransactor();
    virtual void notifyEventCollisionSearch(soCollisionLog*, soModuleAccesser*);
    // HYPOTHESIS (name): ftWario's and ftWarioMan's collision searches share one transactor, a weak local static
    // (Wario-Man's code addresses ft_wario.cpp's guard and object; each unit keeps its copy at the end of its .bss).
    // Defined inline where the unit first uses it (ft_wario_man.cpp).
    static ftWarioTransactor& getInstance();
};
static_assert(sizeof(ftWarioTransactor) == 4, "Wario transactor extent");
