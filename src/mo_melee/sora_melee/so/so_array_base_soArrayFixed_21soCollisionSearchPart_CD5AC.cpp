#pragma force_active off
#define YK_STAGE_INLINE
#include <revolution/gx.h>
#include <so/so_array.h>
#include <so/collision/templates/so_collision_search_part.h>
#include <new>

typedef soCollisionSearchPart VelaElm;

// TODO: clean up -- MATCH-ONLY helpers that force the vector constructor and destructor out of line into this unit; they
// should disappear once the owner of the vector (the search module) is decompiled.

// This unit holds only the members defined below. The stand-in classes give the compiler the class shape
// it needs for them, so nothing else is emitted here.
template <>
class soArrayFixed<VelaElm> {
public:
    virtual void unitKey();
    virtual void entry1();
    virtual void entry2();
    virtual s32 size() const;
    bool isEmpty() const;
};

bool soArrayFixed<VelaElm>::isEmpty() const { return this->size() == 0; }
