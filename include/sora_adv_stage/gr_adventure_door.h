#pragma once

#include <StaticAssert.h>
#include <gr/gr_yakumono.h>
#include <mt/mt_vector.h>
#ifdef GR_ADVENTURE_DOOR_AREA
#include <so/area/so_area_module_impl.h>
#include <yk/yakumono.h>
#endif
#include <st/st_trigger.h>
#include <types.h>

// HYPOTHESIS: the type name is from the sora_adv_stage map (createGimmickFunc<17grGimmickDoorData, ...>); only the
// trigger that setInitializeFlag reads is named.
struct grGimmickDoorData {
    union {
        u8 unk0[0x50];
        struct {
            grGimmickMotionPathData m_motionPathData; // 0x0
            u8 unk8[0x18];
            Vec2f m_areaOffset; // 0x20
            Vec2f m_areaRange;  // 0x28
            u8 unk30[4];
            u8 m_variant; // 0x34, HYPOTHESIS: 1 raises the entry position, 3 jumps straight to the step
            u8 unk35[2];
            u8 unk37;
            Vec2f m_pos;                 // 0x38
            stTriggerData m_openTrigger; // 0x40, HYPOTHESIS: the trigger that is set when a fighter enters the door
            u8 unk44;
            u8 unk45[3];
            int unk48;
            stTriggerData m_motionPathTrigger; // 0x4C
        };
#ifdef ST_ADVENTURE2_IMPL
        struct {
            u8 _pad30[0x30];
            u32 m_jumpData;
            u8 _pad34[2];
            u8 m_mdlIndex;
        };
#endif
    };
    stTriggerData m_validTrigger; // 0x50
    float m_motionRatios[15];     // 0x54, one for every difficulty level (see advGetDifficultyLevel)
};
static_assert(sizeof(grGimmickDoorData) == 0x90, "Class is wrong size!");

// HYPOTHESIS: the adventure door (sora_adv_stage gr_adventure_door.o); most of its members are not described yet.
class grAdventureDoor : public grYakumono {
protected:
    u8 unk150State;
    float unk154;
    float unk158;
    float unk15C;
    grGimmickDoorData* m_data; // 0x160
#ifdef GR_ADVENTURE_DOOR_AREA // opt-in (gr_adventure_door.cpp): the area members with their real types
    u32 unk164Data;                  // 0x164
    int unk168;                      // 0x168
    soAreaData m_areaData;           // 0x16C
    soSet<soAreaData> m_areaDataSet; // 0x18C
    ykAreaData m_ykData;             // 0x194
#else
    union {
        u8 unk164[0x3C];           // 0x164
        struct {
            u32 unk164Data;
            int unk168;
            u8 unk16C[0x28];
            int unk194;
            int unk198;
            u8 unk19C[4];
        };
    };
#endif

public:
    grAdventureDoor(const char* taskName);
    static grAdventureDoor* create(s16 mdlIndex, u32 jumpData, const char* taskName);
    virtual ~grAdventureDoor();
    virtual void startup(gfArchive* data, u32 unk1, gfSceneRoot::LayerType layerType);
    virtual void onGimmickEvent(soGimmickEventArgs* eventInfo, int* taskId);
    virtual void setInitializeFlag();
    virtual void update(float deltaFrame);
    // HYPOTHESIS: jump data is the unsigned key searched by stAdventure2.
    virtual void setJumpData(u32 jumpData);
    virtual void openTheDoor();
    virtual void EachDoorTypeEffect();
};
static_assert(sizeof(grAdventureDoor) == 0x1A0, "Class is wrong size!");
