#pragma once

#include <so/so_null.h>

// Native RTTI and both concrete team vtables establish this interface.
// HYPOTHESIS: source integer types and const qualifiers; slots and 32-bit
// argument/return widths are verified.
class soTeam : public soNullable {
public:
    soTeam() { }
    soTeam(bool isNull) : soNullable(isNull) { }
#if defined(SO_TEAM_DTOR_WEAK)
    // Opt-in (Fox, Falco, Wolf): a weak out-of-line copy in the fighter unit, and no vtable there (the original's .data
    // has no soTeam RTTI; its copy sits among the weak functions). BYTES: never_inline keeps the out-of-line call.
    virtual ~soTeam() __attribute__((never_inline)) { }
#elif (defined(FT_TEAM_TYPED_INTERFACE) || defined(WN_WEAPON_BUILDER)) && !defined(FT_TEAM_INLINE_DTOR)
    virtual ~soTeam();
#elif defined(SO_TEAM_DTOR_OUT_OF_LINE)
    // Opt-in per unit (the Enemy): soTeamImpl's destructor calls this one, a 0x40-byte weak copy of the unit.
    // BYTES: never_inline reproduces the original's out-of-line call.
    virtual ~soTeam() __attribute__((never_inline)) { }
#else
    virtual ~soTeam() { }
#endif
    virtual int getNo() const = 0;
    virtual void setNo(int) = 0;
    virtual int getIndirectNo() const = 0;
    virtual void setIndirectNo(int) = 0;
    virtual int get2nd() const = 0;
    virtual void set2nd(int) = 0;
    virtual void reset() = 0;
};
static_assert(sizeof(soTeam) == 8, "Team interface extent");
