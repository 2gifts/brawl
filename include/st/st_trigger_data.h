#pragma once

#include <StaticAssert.h>
#include <gf/gf_area.h>
#include <gf/gf_callback.h>
#include <mt/mt_vector.h>
#include <memory.h>
#include <types.h>

namespace Gimmick {
    enum AreaKind {
        Area_None = 0x0,
        Area_RebirthPoint = 0x5,
        Area_Reactor = 0x6,
        Area_Camera = 0x7,
        Area_Sound = 0xb,
        Area_Wind = 0xc,
        Area_Wind_2nd = 0xd,
        Area_BeltConveyor = 0xe,
        Area_Yuka = 0xf,
        Area_Pow = 0x10,
        Area_Water = 0x11,
        Area_HitPoint_Effect = 0x12,
        Area_ScrollLock = 0x15,
        Area_Common = 0x1e,
        Area_Barrel_Natural = 0x1f,
        Area_Barrel_Path = 0x20,
        Area_Barrel_Natural_Auto  = 0x21,
        Area_Barrel_Path_Auto = 0x22,
        Area_Spring = 0x23,
        Area_Catapult = 0x24,
        Area_Ladder = 0x25,
        Area_Door = 0x28,
        Area_Door_Air = 0x29,
        Area_Door_Auto = 0x2a,
        Area_Block = 0x2b,
        Area_Warp = 0x2c,
        Area_SavePoint = 0x2d,
        Area_Peripheral_Lock = 0x2f,
        Area_MotionPath = 0x32,
        Area_Elevator = 0x35,
        Area_Truck = 0x3a,
        Area_Truck_Running = 0x3b,

        // alternate names
        Area_Barrel_Static = 0x1f,
        Area_Barrel_Static_Auto  = 0x21,
    };
}

struct stTriggerData {
    enum KeepKind {
        Keep_None = 0x0,
        Keep_Stage = 0x1,
        Keep_Global = 0x2
    };

    unsigned short m_triggerId;
// ST_TRIGGER_DATA_BYTE_VIEW: opt-in for other units whose code also reads the keep kind with a plain byte load.
#if defined(ST_TRIGGER_IMPL) || defined(ST_TRIGGER_DATA_BYTE_VIEW)
    // st_trigger.o reads this as byte fields (the struct is copied as halfwords).
    union {
        struct {
            u8 _padding : 7;
            u8 m_isValid : 1;
        };
        u8 m_flags; // BYTES: the same byte; grYakumonoPunchSlider sets and clears the valid bit with a byte mask
    };
    u8 m_keepKind;
#else
    int _padding : 7;
    bool m_isValid : 1;
    KeepKind m_keepKind : 8;
#endif

    inline stTriggerData() {}
    inline stTriggerData(KeepKind keepKind) : m_keepKind(keepKind) {}
    inline stTriggerData(u16 triggerId, bool isValid, KeepKind keepKind) : m_triggerId(triggerId), _padding(0), m_isValid(isValid), m_keepKind(keepKind) {}

    inline void set(u16 triggerId, bool isValid, KeepKind keepKind) {
        m_triggerId = triggerId;
        _padding = 0;
        m_isValid = isValid;
        m_keepKind = keepKind;
    }
};
static_assert(sizeof(stTriggerData) == 4, "Class is wrong size!");

struct stSimpleAreaData {
    bool m_useTwoBoundingPoints;
    char _1[3];
    Vec2f m_pos1;
    Vec2f m_pos2;
};

struct grAdventureTruckReactorData : public stSimpleAreaData {
    stTriggerData m_triggerData;
};
static_assert(sizeof(grAdventureTruckReactorData) == 24, "Class is wrong size!");

struct stGimmickAreaData {
    gfArea::ShapeType m_shapeType;
    gfArea::Group m_group;
    int m_checkTargetGroup;
    int m_checkTargetLocalGroup;
    u16 m_16;
    u16 m_18;
    int unk14;
    Vec2f m_offsetPos;
    Vec2f m_range;

#ifdef ST_GIMMICK_AREA_DATA_FLOAT_COPY
    // The original copies the two vectors as floats here, while the unit's other Vec2f copies are word-wise.
    stGimmickAreaData& operator=(const stGimmickAreaData& other) {
        m_shapeType = other.m_shapeType;
        m_group = other.m_group;
        m_checkTargetGroup = other.m_checkTargetGroup;
        m_checkTargetLocalGroup = other.m_checkTargetLocalGroup;
        m_16 = other.m_16;
        m_18 = other.m_18;
        unk14 = other.unk14;
        m_offsetPos.m_x = other.m_offsetPos.m_x;
        m_offsetPos.m_y = other.m_offsetPos.m_y;
        m_range.m_x = other.m_range.m_x;
        m_range.m_y = other.m_range.m_y;
        return *this;
    }
#endif

    inline void set(Vec2f* areaPos, Vec2f* areaRange) {
        m_offsetPos = *areaPos;
        m_range = *areaRange;
    }

    inline void set(Vec2f* areaPos, Vec2f* areaRange, gfArea::ShapeType shapeType) {
        m_offsetPos = *areaPos;
        m_range = *areaRange;
        m_shapeType = shapeType;
    }
};

struct grGimmickBeltConveyorData {
    stGimmickAreaData m_areaData;
    Vec3f m_pos;
    float m_speed;
    bool m_isRight;
    char _spacer[3];
    stTriggerData m_isValidTriggerData;

    inline grGimmickBeltConveyorData() {

    };

    inline grGimmickBeltConveyorData(Vec3f* pos, float speed, bool isRight, Vec2f* areaPos, Vec2f* areaRange, gfArea::ShapeType shapeType) {
        initialize(pos, speed, isRight, areaPos, areaRange, shapeType);
    };

    inline void initialize(Vec3f* pos, float speed, bool isRight, Vec2f* areaPos, Vec2f* areaRange, gfArea::ShapeType shapeType) {
        MEMINIT(this);
        m_pos = *pos;
        m_speed = speed;
        m_isRight = isRight;
        m_areaData.set(areaPos, areaRange, shapeType);
    };
};
static_assert(sizeof(grGimmickBeltConveyorData) == 64, "Class is wrong size!");

struct grGimmickWaterData {
    stGimmickAreaData m_areaData;
    float m_swimHeight;
    bool m_canDrown;
    char _45[3];
    float m_speed;
    char m_52[4];

    inline grGimmickWaterData() {

    };

    inline grGimmickWaterData(float swimHeight, bool canDrown, float currentSpeed, Vec2f* areaPos, Vec2f* areaRange) {
        initialize(swimHeight, canDrown, currentSpeed, areaPos, areaRange);
    };

    inline void initialize(float swimHeight, bool canDrown, float currentSpeed, Vec2f* areaPos, Vec2f* areaRange) {
        MEMINIT(this);
        m_swimHeight = swimHeight;
        m_canDrown = canDrown;
        m_speed = currentSpeed;
        m_areaData.set(areaPos, areaRange);
    };

};
static_assert(sizeof(grGimmickWaterData) == 56, "Class is wrong size!");

struct grGimmickWindData {
    stGimmickAreaData m_areaData;
    Vec3f m_pos;
    float m_speed;
    float m_vector;
    stTriggerData m_isValidTriggerData;

    inline grGimmickWindData() {

    };

    inline grGimmickWindData(Vec3f* pos, float speed, float vector, Vec2f* areaPos, Vec2f* areaRange) {
        initialize(pos, speed, vector, areaPos, areaRange);
    };

    inline void initialize(Vec3f* pos, float speed, float vector, Vec2f* areaPos, Vec2f* areaRange) {
        MEMINIT(this);
        m_pos = *pos;
        m_speed = speed;
        m_vector = vector;
        m_areaData.set(areaPos, areaRange);
    };
};
static_assert(sizeof(grGimmickWindData) == 64, "Class is wrong size!");

struct grGimmickWindData2nd {
    stGimmickAreaData m_areaData;
    Vec3f m_pos;
    float m_speed;
    float m_vector;
    float m_60;
    float m_64;
    float m_68;
    u32 m_72;
};
static_assert(sizeof(grGimmickWindData2nd) == 76, "Class is wrong size!");

struct grGimmickHitPointEffectData {
    stGimmickAreaData m_areaData;
    u8 m_damage;
    bool m_isHeal;
    short m_serialHitFrame;
    stTriggerData m_isValidTriggerData;

    inline grGimmickHitPointEffectData() {

    };

    inline grGimmickHitPointEffectData(float damage, bool isHeal, short serialHitFrame, Vec2f *areaPos, Vec2f *areaRange) {
        initialize(damage, isHeal, serialHitFrame, areaPos, areaRange);
    };

    inline void initialize(float damage, bool isHeal, short serialHitFrame, Vec2f *areaPos, Vec2f *areaRange) {
        MEMINIT(this);
        m_damage = damage;
        m_isHeal = isHeal;
        m_serialHitFrame = serialHitFrame;
        m_areaData.set(areaPos, areaRange);
    };
};
static_assert(sizeof(grGimmickHitPointEffectData) == 48, "Class is wrong size!");

struct grGimmickFrameTriggerData {
    Vec3f unk0;
    stTriggerData unkC;
    stTriggerData unk10;
    u8 unk14[0x8];
};
static_assert(sizeof(grGimmickFrameTriggerData) == 0x1C, "Class is the wrong size!");

// HYPOTHESIS: pressure area data passed to stTrigger::setPressureAreaTrigger and stObsTriggerSquareBeltConveyorCB.
struct grGimmickPressureAreaData {
    stGimmickAreaData m_areaData;
    Vec3f m_pos;
    float m_speed;
    float m_vector;
    int m_taskId;
    bool m_isPow;
    char _spacer[3];
};
static_assert(sizeof(grGimmickPressureAreaData) == 0x44, "Class is wrong size!");
