#pragma once

#include <StaticAssert.h>
#include <gf/gf_area.h>
#include <gr/gr_gimmick.h>
#include <gr/gr_gimmick_motion_path.h>
#include <gr/ground.h>
#include <st/st_trigger.h>
#include <types.h>

// The classes are in the order of the original: the vtables of st_trigger_actor_common.o are in the reverse order.

// HYPOTHESIS: the second trigger is read back as two halfwords.
struct stActTriggerFrameHalves {
    u16 id;
    u8 mid;
    u8 keep;
};

// HYPOTHESIS: the record stActTriggerFrameCB is constructed with: a frame, then two triggers.
struct stActTriggerFrameCBData {
    float unk0;
    u16 unk4;
    u8 unk6;
    u8 unk7;
    union {
        stTriggerData unk8;
        stActTriggerFrameHalves parts;
    };
};

class stActTriggerFrameCB : public stTriggerCB ST_TRIGGER_CB_ZERO_BASE {
public:
    float unkC;
    stActTriggerFrameCBData* unk10;

    stActTriggerFrameCB(stActTriggerFrameCBData* data);
    virtual ~stActTriggerFrameCB();
    virtual void userProc();
};
static_assert(sizeof(stActTriggerFrameCB) == 0x14, "Class is wrong size!");

// HYPOTHESIS: unk8 comes from the stActTriggerFrameCBZero base: grGimmick stores it before the vtable of these callbacks.
class stActTriggerMotionPathMoveStart : public stTriggerCB ST_TRIGGER_CB_ZERO_BASE {
public:
    grGimmickMotionPath* unkC;
    float unk10;

    stActTriggerMotionPathMoveStart(grGimmickMotionPath* motionPath, float motionRatio) : unkC(motionPath), unk10(motionRatio) { }
    virtual ~stActTriggerMotionPathMoveStart();
    virtual void userProc();
};

class stActTriggerMotionPathMoveStop : public stTriggerCB ST_TRIGGER_CB_ZERO_BASE {
public:
    grGimmickMotionPath* unkC;

    stActTriggerMotionPathMoveStop(grGimmickMotionPath* motionPath) : unkC(motionPath) { }
    virtual ~stActTriggerMotionPathMoveStop();
    virtual void userProc();
};

// HYPOTHESIS: the layout that the inline constructors of these st_trigger_actor_common.o callbacks fill (class names
// from the sora_melee map and the RTTI of their vtables). unk8 comes from the stActTriggerFrameCBZero base: the original
// stores it before the vtable, as in the other callbacks here.
class stActTriggerMotionBind : public stTriggerCB ST_TRIGGER_CB_ZERO_BASE {
    grGimmick* m_gimmick;  // 0xC
    u32 unk10;
    u8 unk14;
    float m_motionRatio;   // 0x18
    float unk1C;
    u32 unk20;

public:
    stActTriggerMotionBind(grGimmick* gimmick, float motionRatio) {
        m_gimmick = gimmick;
        unk10 = 0;
        unk14 = 1;
        m_motionRatio = motionRatio;
        unk1C = 0.0f;
    }
    virtual ~stActTriggerMotionBind();
    virtual void userProc();
};
static_assert(sizeof(stActTriggerMotionBind) == 0x24, "Class is wrong size!");

class stActTriggerMotionStop : public stTriggerCB ST_TRIGGER_CB_ZERO_BASE {
    grGimmick* m_gimmick;  // 0xC
    u32 unk10;
    u8 unk14;
    float m_motionRatio;   // 0x18
    u32 unk1C;

public:
    stActTriggerMotionStop(grGimmick* gimmick, float motionRatio) {
        m_gimmick = gimmick;
        unk10 = 0;
        unk14 = 1;
        m_motionRatio = motionRatio;
    }
    virtual ~stActTriggerMotionStop();
    virtual void userProc();
};
static_assert(sizeof(stActTriggerMotionStop) == 0x20, "Class is wrong size!");

class stActTriggerGroundValid : public stTriggerCB ST_TRIGGER_CB_ZERO_BASE {
public:
    bool unkC;
    char _spacerD[3];
    Ground* unk10;

    stActTriggerGroundValid(bool isValid, Ground* ground) : unkC(isValid), unk10(ground) { }
    virtual ~stActTriggerGroundValid();
    virtual void userProc();
};

// HYPOTHESIS: unk8 comes from the stActTriggerFrameCBZero base (stObsTriggerTriBeltConveyorCB's constructor
// stores it before the vtable).
class stActTriggerGfAreaValid : public stTriggerCB ST_TRIGGER_CB_ZERO_BASE {
public:
    bool unkC;
    char _spacerD[3];
    gfArea* unk10;

    stActTriggerGfAreaValid(bool isValid, gfArea* area) : unkC(isValid), unk10(area) { }
    virtual ~stActTriggerGfAreaValid();
    virtual void userProc();
};
static_assert(sizeof(stActTriggerGfAreaValid) == 0x14, "Class is wrong size!");
