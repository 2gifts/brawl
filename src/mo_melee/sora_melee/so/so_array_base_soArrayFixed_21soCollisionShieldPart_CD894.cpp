#pragma force_active off
#define SO_ARRAY_ELEMENT_CTOR
#define YK_STAGE_INLINE
#include <so/so_array.h>
#include <revolution/gx.h>
#include <so/collision/so_collision_shield_part.h>
#include <new>

typedef soCollisionShieldPart VelaElm;

// TODO: clean up -- MATCH-ONLY helpers that force the vector members out of line into this unit (the element constructor is
// defined by the unit before it); they should disappear once the owner of the vector is decompiled.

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
