#pragma once

#include <so/stageobject.h>
#include <wn/weapon.h>

// An article that holds articles of its own (PK Thunder's bolts, Peach's Toad, the claw of the hookshot) is their owner:
// the module accesser's stage object, as a Weapon.
// HYPOTHESIS: the name and the header. The cast is shared code: the type information of Weapon has the same place in the
// data of the fighter main units, also where no article of the fighter uses it.
inline Weapon& wnGetOwnerWeapon(StageObject& object) { return dynamic_cast<Weapon&>(object); }
