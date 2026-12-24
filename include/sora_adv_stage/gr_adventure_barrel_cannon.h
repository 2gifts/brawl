#pragma once

#include <StaticAssert.h>
#include <gr/gr_gimmick_motion_path.h>
#include <gr/gr_yakumono.h>
#include <so/area/so_area_data.h>
#include <so/event/so_gimmick_event_presenter.h>
#include <types.h>
#include <yk/yk_data.h>

// HYPOTHESIS: one rider slot of the barrel cannon (four of them from 0x174, indexed by onGimmickEvent).
struct grAdventureBarrelCannonRider {
    u8 m_isActive; // 0x0
    u8 m_state;    // 0x1
    s8 m_player;   // 0x2
    int m_sendID;  // 0x4
    float m_frame; // 0x8
};

// HYPOTHESIS: the records behind the pointers at 0x154 and 0x158, only the fields processFixPosition uses.
struct grAdventureBarrelCannonShootParam {
    u8 _0[0x140];
    float m_shootSpeed;       // 0x140
    float m_shootTimerSpeed;  // 0x144
    float m_shootAngleOffset; // 0x148
    float m_shootFallSpeed;   // 0x14C
};

struct grAdventureBarrelCannonPathParam {
    u8 _0[0x140];
    union {
        grGimmickMotionPathData m_motionPathData; // 0x140
        float m_pathSpeed;                        // 0x140, the motion ratio of the path
    };
};

// HYPOTHESIS: the record of the barrel cannon (0x150), only the fields that the unit uses.
struct grAdventureBarrelCannonData {
    grGimmickMotionPathData m_motionPathData; // 0x0
    u8 unk8[0x18];
    Vec2f m_areaOffsetPos;      // 0x20
    Vec2f m_areaRange;          // 0x28
    Vec2f m_pos;                // 0x30
    float unk38;                // the first rotation, and one end of the swing
    float unk3C;                // the other end of the swing
    float unk40[15];            // per difficulty level: the rotation speed
    float unk7C[15];            // per difficulty level: the ratio of the motion path
    u32 unkB8;                  // frames before the shot
    float unkBC;                // the rotation the cannon shoots at
    Vec2f m_cameraOffset;       // 0xC0
    u8 unkC8;
    u8 _C9;
    u8 unkCA;
    u8 unkCB;
    u8 _CC[2];
    u16 unkCE;
    u8 _D0[8];
    stTriggerData unkD8;
    stTriggerData unkDC;
    stTriggerData unkE0;
    grGimmick::AttackData m_attackData; // 0xE4
};

// HYPOTHESIS: the adventure barrel cannon (sora_adv_stage gr_adventure_barrel_cannon.o).
class grAdventureBarrelCannon : public grYakumono {
protected:
    grAdventureBarrelCannonData* unk150Data;         // 0x150
    grAdventureBarrelCannonShootParam* m_shootParam; // 0x154
    grAdventureBarrelCannonPathParam* m_pathParam;   // 0x158
    grGimmickMotionPath* m_barrelMotionPath;         // 0x15C
    u32 unk160;      // 0x160
    u8 unk164;       // 0x164, HYPOTHESIS: the cannon kind that create stores
    float unk168;    // 0x168
    u8 unk16C;       // 0x16C
    u8 unk16D;       // 0x16D
    u8 unk16E;       // 0x16E
    float unk170;    // 0x170
    grAdventureBarrelCannonRider m_riders[4]; // 0x174
    u8 unk1A4;       // 0x1A4
    float unk1A8;    // 0x1A8
    int unk1AC;      // 0x1AC
    int unk1B0;      // 0x1B0
    float unk1B4;    // 0x1B4
    soAreaData m_areaData;            // 0x1B8
    soSet<soAreaData> m_areaDataSet;  // 0x1D8
    ykAreaData m_ykData;              // 0x1E0

public:
    grAdventureBarrelCannon(const char* taskName);
    virtual ~grAdventureBarrelCannon();
    virtual void processFixPosition();
    virtual void startup(gfArchive* data, u32 unk1, gfSceneRoot::LayerType layerType);
    virtual void setInitializeFlag();
    virtual void update(float deltaFrame);
    virtual void onGimmickEvent(soGimmickEventArgs* eventInfo, int* taskId);
    virtual void updateMove(float deltaFrame);
    virtual void createMotionPath();
    void eraseSendID(int sendID, int player);
    // HYPOTHESIS: the parameter is the rider slot (the map has no parameter types).
    void presentShootEvent(int index);
    void presentPosEvent(grAdventureBarrelCannonRider& rider);
    void presentSetSpeedEvent(grAdventureBarrelCannonRider& rider);
    void updatePath(grAdventureBarrelCannonRider& rider);
    static grAdventureBarrelCannon* create(s16 mdlIndex, u8 kind, const char* taskName);
};
static_assert(sizeof(grAdventureBarrelCannon) == 0x1EC, "Class is wrong size!");
