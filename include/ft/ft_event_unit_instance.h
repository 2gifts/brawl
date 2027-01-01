#pragma once

// The event unit record of the fighter manager's event manage entity (also the first include of units whose event
// system headers come before ft/ft_manager.h).

#include <so/so_instance_unit.h>

class soEventUnit;
// The event manager entity builds its record array with __construct_array, so the record constructor (which leaves the
// pointer alone) and destructor are weak functions of sora_melee.
template <>
class soInstanceUnit<soEventUnit*> {
public:
    soEventUnit* m_element;
    int m_id;

#ifdef FT_EVENT_UNIT_INSTANCE_IN_CLASS
    // Opt-in: ft_entry defines them (the linker keeps the first sora_melee copy).
    soInstanceUnit() : m_id(-1) { }
    ~soInstanceUnit() { }
#else
    // BYTES: the other units and modules call sora_melee's copies instead of emitting their own.
    soInstanceUnit();
    ~soInstanceUnit();
#endif
    s32 getId() const { return m_id; }
#ifdef FT_EVENT_UNIT_INSTANCE_ASSIGN
    // Opt-in: the Kirby copy ability module owns the out-of-line record assignment.
    soInstanceUnit& operator=(const soInstanceUnit& other) __attribute__((never_inline));
#endif
};

