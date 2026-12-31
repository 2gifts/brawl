#pragma once

// The event unit record of the fighter manager's event manage entity (also the first include of units whose event
// system headers come before ft/ft_manager.h).

#include <so/so_instance_unit.h>

class soEventUnit;
// MATCH-ONLY: the array of event unit records (the event manager entity) is built with out-of-line record
// constructors/destructors in the original (a call to __construct_array), and the pointer is left untouched.
template <>
class soInstanceUnit<soEventUnit*> {
public:
    soEventUnit* m_element;
    int m_id;

    soInstanceUnit();
    ~soInstanceUnit();
    s32 getId() const { return m_id; }
#ifdef FT_EVENT_UNIT_INSTANCE_ASSIGN
    // Opt-in: the Kirby copy ability module owns the out-of-line record assignment.
    soInstanceUnit& operator=(const soInstanceUnit& other) __attribute__((never_inline));
#endif
};

