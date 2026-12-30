#pragma once

#define YK_DATA_INLINE_CTOR
#include <StaticAssert.h>
#include <gr/gr_yakumono.h>
#include <mt/mt_vector.h>
#include <so/area/so_area_module_impl.h>
#include <types.h>
#include <yk/yakumono.h>

class grAdventure2;

// HYPOTHESIS: The type name is from the sora_adv_stage map (createGimmickFunc<23grAdventureElevatorData, ...>); its layout is not
// described yet.
struct grAdventureElevatorData;

struct grAdventureElevatorData {
    u8 unk0[0x18];
    Vec2f m_areaOffset; // 0x18
    Vec2f m_areaRange;  // 0x20
    float unk28;
    float unk2C;
    u8 m_mdlIndex;
    u8 m_collIndex;
    u8 unk32;           // 0x32, model index of the grAdventure2 whose nodes mark the floors
    u8 unk33;
    int unk34[4];         // 0x34, sound ids
};

class grAdventureElevator : public grYakumono {
protected:
    grAdventureElevatorData* m_data;  // 0x150
    grAdventure2* unk154;             // 0x154, HYPOTHESIS: the model whose "Floor" nodes give the floor positions
    u8 m_state;                       // 0x158, HYPOTHESIS: 0 stopped, 1 moving, 2 arrived
    float m_timer;                    // 0x15C
    Vec3f* m_floors;                  // 0x160
    u32 m_floorCount;                 // 0x164
    u32 m_floorIndex;                 // 0x168
    u32 m_targetFloorIndex;           // 0x16C
    union {
        u8 unk170[0x14];
        struct {
            float unk170Value;
            float unk174;
            float unk178;
            float unk17C;
            float unk180;
        };
    };
    float unk184;                     // 0x184
    float unk188Value;                // 0x188
    float unk18C;                     // 0x18C
    soAreaData m_areaData;            // 0x190
    soSet<soAreaData> m_areaDataSet;  // 0x1B0
    ykAreaData m_ykData;              // 0x1B8

public:
    grAdventureElevator(const char* taskName)
        : grYakumono(taskName), m_state(0), m_floors(NULL), m_floorCount(0), m_floorIndex(0), unk184(0.0f) { }
    virtual void processFixPosition();
    virtual ~grAdventureElevator();
    virtual void update(float deltaFrame);
    virtual void startup(gfArchive* data, u32 unk1, gfSceneRoot::LayerType layerType);
    virtual void onGimmickEvent(soGimmickEventArgs* eventInfo, int* taskId);

    static grAdventureElevator* create(s16 mdlIndex, const char* taskName);
    void moveFloor();
    void setMoveParameter(Vec3f* position);
    void getFloorData();
    void setSoundEffect(int index, int soundId, Vec2f offset = Vec2f(0.0f, 0.0f));
    void getNextFloorTime();
    u32 getNearestFloor(const Vec3f& position);
};
static_assert(sizeof(grAdventureElevator) == 0x1C4, "Class is wrong size!");
