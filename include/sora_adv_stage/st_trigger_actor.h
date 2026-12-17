#pragma once

// The adventure trigger callbacks of sora_adv_stage (st_trigger_actor.o): created by stAdventure2's gimmick builders
// and registered on a stTrigger. HYPOTHESIS: the member names; the offsets come from the constructors and callbacks.

#include <GX.h>
#include <StaticAssert.h>
#include <ef/ef_screen_handle.h>
#include <gr/gr_gimmick.h>
#include <it/it_gen_archive.h>
#include <sora_adv_stage/st_adventure2_gimmick_data.h>
#include <st/st_trigger.h>
#include <types.h>

class stAdventure2;
class grGimmickMotionPath;
class grAdventureMove4Ground;

// HYPOTHESIS: the word at 0x8 of the adventure trigger callbacks. It is stored before the derived vtable, so it comes
// from a non-virtual base and not from a member of the derived class.
struct stActTriggerKind {
    u32 unk8;

    stActTriggerKind(u32 value) : unk8(value) { }
};

// HYPOTHESIS: the camera/scroll lock zone record (createGimmickCameraLock / createGimmickScrollLock).
struct grGimmickLockZone {
    float m_unlockFrame;            // 0x0 frame trigger of the unlock (m_unlockKind 0)
    u8 m_cameraIndex;               // 0x4
    bool m_playSE;                  // 0x5
    bool m_resetParamPattern;       // 0x6
    u8 m_unlockKind;                // 0x7 0: frame, 1: trigger area, else: m_unlockTrigger
    stTriggerData m_observeTrigger; // 0x8
    stTriggerData m_endTrigger;     // 0xC
    stTriggerData m_trigger;        // 0x10
    stTriggerData m_unlockTrigger;  // 0x14
};
static_assert(sizeof(grGimmickLockZone) == 0x18, "Class is wrong size!");

// HYPOTHESIS: the camera demo record: the camera and target paths, then the triggers.
struct grGimmickCameraDemo {
    grGimmickMotionPathData m_cameraPath; // 0x0
    grGimmickMotionPathData m_targetPath; // 0x8
    stTriggerData m_endTrigger;           // 0x10
    stTriggerData m_trigger;              // 0x14
};
static_assert(sizeof(grGimmickCameraDemo) == 0x18, "Class is wrong size!");

// HYPOTHESIS: the item creator record.
struct grGimmickItem {
    float m_x;                   // 0x0
    float m_y;                   // 0x4
    int m_genId;                 // 0x8
    stTriggerData m_getTrigger;  // 0xC
    stTriggerData m_trigger;     // 0x10
    u8 m_isRepeat;               // 0x14
};
static_assert(sizeof(grGimmickItem) == 0x18, "Class is wrong size!");

// HYPOTHESIS: the fixed item record.
struct grGimmickFixedItem {
    Vec3f m_pos;           // 0x0
    itGenId m_genId;       // 0xC
    stTriggerData m_trigger; // 0x10
    u8 m_renderPriority;   // 0x14
};

// HYPOTHESIS: the change scene record.
struct grGimmickChangeSceneData {
    u8 m_onAnmIndex;   // 0x0
    u8 m_offAnmIndex;  // 0x1
    u8 _2[2];
    float m_frame;     // 0x4
    SndID m_onSE;      // 0x8
    SndID m_offSE;     // 0xC
    u8 _10[8];
    stTriggerData m_trigger; // 0x18
};

// HYPOTHESIS: the diffuse and specular light parameter sets the change scene trigger allocates per light (the sizes
// come from its array allocations).
class stDifLightParamSet {
public:
    u8 _0[0x2C];

    stDifLightParamSet();
};

class stSpecLightParamSet {
public:
    u8 _0[0x20];

    stSpecLightParamSet();
};

class stActTriggerStepJump : public stTriggerCB, public stActTriggerKind {
public:
    stAdventure2* unkC;
    grAdventureSimpleStepJump* unk10;
    bool unk14;
    float unk18;
    u32 unk1C;

    stActTriggerStepJump(stAdventure2* stage, grAdventureSimpleStepJump* data) :
        stActTriggerKind(0x18), unkC(stage), unk10(data), unk14(false), unk18(0.0f) { }
    virtual ~stActTriggerStepJump();
    virtual void userProc();
    virtual void updateBegin();
};

class stActTriggerScrollLockOff;

class stActTriggerScrollLockOn : public stTriggerCB, public stActTriggerKind {
public:
    stAdventure2* m_stage;                   // 0xC
    grGimmickLockZone* m_data;               // 0x10
    s8 m_isLocked;                           // 0x14
    bool m_isCameraLock;                     // 0x15 the camera lock zone uses the adventure camera's melee mode
    stTrigger* m_unlockTrigger;              // 0x18
    stActTriggerScrollLockOff* m_unlockCB;   // 0x1C

    stActTriggerScrollLockOn(stAdventure2* stage, grGimmickLockZone* data, bool isCameraLock);
    virtual ~stActTriggerScrollLockOn();
    virtual void userProc();
};
static_assert(sizeof(stActTriggerScrollLockOn) == 0x20, "Class is wrong size!");

class stActTriggerScrollLockOff : public stTriggerCB, public stActTriggerKind {
public:
    stAdventure2* m_stage;     // 0xC
    grGimmickLockZone* m_data; // 0x10
    float m_frame;             // 0x14
    u8 m_state;                // 0x18
    u8 m_step;                 // 0x19
    u8 m_isStarted;            // 0x1A
    u8 m_isEnd;                // 0x1B
    union {
        s8 m_fillHandle;
        efScreenHandle m_fillScreenHandle;
    }; // 0x1C efScreenHandle
    GXColor m_colors[5];       // 0x1D
    float m_frames[5];         // 0x34

    stActTriggerScrollLockOff(stAdventure2* stage, grGimmickLockZone* data);
    virtual ~stActTriggerScrollLockOff();
    virtual void userProc();
    virtual void updateEnd();
};
static_assert(sizeof(stActTriggerScrollLockOff) == 0x48, "Class is wrong size!");

class stActTriggerForceScrollOn : public stTriggerCB, public stActTriggerKind {
public:
    stAdventure2* m_stage;               // 0xC
    grGimmickMotionPath* m_path;         // 0x10
    grGimmickMotionPath* m_rebirthPath;  // 0x14
    grGimmickCameraScroll* m_data;       // 0x18
    u8 m_state;                          // 0x1C
    float m_frame;                       // 0x20

    // The constructor is inline: createGimmickCameraScroll stores the fields.
    stActTriggerForceScrollOn(stAdventure2* stage, grGimmickMotionPath* path, grGimmickMotionPath* rebirthPath,
                              grGimmickCameraScroll* data) :
        stActTriggerKind(0x15), m_stage(stage), m_path(path), m_rebirthPath(rebirthPath), m_data(data), m_state(0) { }
    virtual ~stActTriggerForceScrollOn();
    virtual void userProc();
    virtual void updateBegin();
    virtual void updateEnd();
};

class stActTriggerCameraDemo : public stTriggerCB, public stActTriggerKind {
public:
    stAdventure2* m_stage;              // 0xC
    grGimmickMotionPath* m_cameraPath;  // 0x10
    grGimmickMotionPath* m_targetPath;  // 0x14
    grGimmickCameraDemo* m_data;        // 0x18
    u8 m_state;                         // 0x1C
    float m_frame;                      // 0x20

    stActTriggerCameraDemo(stAdventure2* stage, grGimmickMotionPath* cameraPath, grGimmickMotionPath* targetPath,
                           grGimmickCameraDemo* data) :
        stActTriggerKind(0x15), m_stage(stage), m_cameraPath(cameraPath), m_targetPath(targetPath), m_data(data),
        m_state(0) { }
    virtual ~stActTriggerCameraDemo();
    virtual void userProc();
    virtual void updateBegin();
    virtual void updateEnd();
};
static_assert(sizeof(stActTriggerCameraDemo) == 0x24, "Class is wrong size!");

class stActTriggerMotionPathMove4Start : public stTriggerCB {
public:
    u32 unk8;
    grAdventureMove4Ground* unkC;
    u8 unk10;

    virtual ~stActTriggerMotionPathMove4Start();
    virtual void userProc();
};

class stActTriggerMotionPathMove4Stop : public stTriggerCB {
public:
    u32 unk8;
    grAdventureMove4Ground* unkC;
    u8 unk10;

    virtual ~stActTriggerMotionPathMove4Stop();
    virtual void userProc();
};

class stActTriggerCreateItem : public stTriggerCB, public stActTriggerKind {
public:
    int m_state;           // 0xC 0: wait, 1: create, 2: created, 3: got
    grGimmickItem* m_data; // 0x10
    int m_isRepeat;        // 0x14

    stActTriggerCreateItem(grGimmickItem* data);
    virtual ~stActTriggerCreateItem();
    virtual void userProc();
    virtual void updateBegin();
    bool eventGetItem(u32 genId, void* result);
};
static_assert(sizeof(stActTriggerCreateItem) == 0x18, "Class is wrong size!");

class stActTriggerCreateFixedItem : public stTriggerCB, public stActTriggerKind {
public:
    grGimmickFixedItem* m_data;   // 0xC
    itGenSheetKind m_sheetKind;   // 0x10

    stActTriggerCreateFixedItem(itGenSheetKind sheetKind, grGimmickFixedItem* data);
    virtual ~stActTriggerCreateFixedItem();
    virtual void userProc();
};
static_assert(sizeof(stActTriggerCreateFixedItem) == 0x18, "Class is wrong size!");

class stActTriggerQuake : public stTriggerCB, public stActTriggerFrameCBZero {
public:
    grGimmickQuakeData* unkC;

    stActTriggerQuake(grGimmickQuakeData* data) : unkC(data) { }
    virtual ~stActTriggerQuake();
    virtual void userProc();
};

class stActTriggerEffect : public stTriggerCB, public stActTriggerFrameCBZero {
public:
    grGimmickEffectData* unkC;
    bool unk10;
    float unk14;
    u32 unk18;

    stActTriggerEffect(grGimmickEffectData* data) : unkC(data), unk10(false), unk14(0.0f), unk18(0) { }
    virtual ~stActTriggerEffect();
    virtual void userProc();
    virtual void updateEnd();
};

class stActTriggerStockReset : public stTriggerCB {
public:
    virtual ~stActTriggerStockReset();
};
