#pragma once

#include <StaticAssert.h>
#include <types.h>

class Vec2f;

// HYPOTHESIS: grHitCircleSubject (sora_melee gr_hit_circle_subject.o). notifyHitCircle is the pure slot
// (the subject's vtable stores 0 there); the two bytes are the circle kind and the enabled flag.
// HYPOTHESIS: the abstract base of grHitCircleSubject (its RTTI node sits in the base list of every class that has a
// grHitCircleSubject base); it holds the vtable pointer and the pure slot (no destructor: its vtable has a single slot).
class grHitCircleSubjectAbstract {
public:
    virtual void notifyHitCircle(void* circle) = 0;
};

class grHitCircleSubject : public grHitCircleSubjectAbstract {
public:
    virtual ~grHitCircleSubject();

    grHitCircleSubject() : unk4(0), unk5(0) {}

    // HYPOTHESIS: signatures from grAdventureBlockSympatheticManager (pos, group index, team, radius).
    void* addHitCircle(const Vec2f* pos, u8 groupIndex, int team, float radius);
    void enableHitCircle(bool isEnable, int team, void* circle);
    void setHitCirclePos(Vec2f* pos, int team, void* circle);

    u8 unk4;
    u8 unk5;
};
static_assert(sizeof(grHitCircleSubject) == 8, "Class is wrong size!");
