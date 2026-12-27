#pragma once

#include <StaticAssert.h>
#include <types.h>

class utUnCopyable {
    utUnCopyable(const utUnCopyable&);
    utUnCopyable& operator=(const utUnCopyable&);
protected:
    utUnCopyable() { }
#ifdef FT_POKETRAINER_DISGUISE_PUSH_RANGE
    // HYPOTHESIS: the module accesser builder's destructor ends with a call of its base's empty destructor.
    ~utUnCopyable() __attribute__((never_inline)) { }
#elif defined(UT_UNCOPYABLE_DTOR)
    // BYTES: opt-in (newCollision): the original keeps a copy of the empty destructor behind the derived class's constructor.
    ~utUnCopyable() { }
#endif
};
