#pragma once
// Local BrawlHeaders shadow: stObsTriggerCB storage and the observe callbacks recovered from st_trigger_observe.o.

#include <st/st_trigger_data.h>

class stObsTriggerCB : public gfCallBack {
public:
    bool* unk8;
    bool unkC;
    char _spacerD[3];

    stObsTriggerCB(bool* flag, bool unkC);
    virtual ~stObsTriggerCB() {
        if (m_next != nullptr) {
            delete m_next;
        }
    }
#ifdef ST_OBS_TRIGGER_INLINE
    // sora_adv_stage st_trigger_observe_adv.o sees these as inline (weak copies).
    virtual void userProc() = 0;
    virtual gfArea* getAreaPointer() { return NULL; }
    virtual bool getAreaID(int* areaID) { return false; }
    virtual void setAreaSleep(bool isSleep) { }
#else
    virtual gfArea* getAreaPointer();
    virtual bool getAreaID(int* areaID);
    virtual void setAreaSleep(bool isSleep);
#endif

    void resetTrigger();
};
static_assert(sizeof(stObsTriggerCB) == 0x10, "Class is wrong size!");

class stObsNumTriggerCB2 : public stObsTriggerCB {
public:
    bool* m_referenceFlags[5];
    u32 m_referenceNum;
    bool unk28;
    bool unk29;
    char _spacer2A[2];

    virtual void userProc();
};

class stObsTriggerArea : public stObsTriggerCB {
public:
    gfArea* m_area;
    stGimmickAreaData m_gimmickAreaData;

    stObsTriggerArea(bool* flag, bool unkC);
    virtual void userProc();
    virtual ~stObsTriggerArea();
#ifdef ST_OBS_TRIGGER_INLINE
    virtual gfArea* getAreaPointer() { return m_area; }
    virtual bool getAreaID(int* areaID);
    virtual void setAreaSleep(bool isSleep);
    virtual stGimmickAreaData* getAreaDataPointer() { return &m_gimmickAreaData; }
    virtual void setArea(gfArea* area) { m_area = area; }
#else
    virtual gfArea* getAreaPointer();
    virtual bool getAreaID(int* areaID);
    virtual void setAreaSleep(bool isSleep);
    virtual stGimmickAreaData* getAreaDataPointer();
    virtual void setArea(gfArea* area);
#endif

#ifdef ST_TRIGGER_OBSERVE_IMPL
    // BYTES: the area constructors call the position overload out of line.
    void createArea(stGimmickAreaData* areaData, Vec2f pos) __attribute__((never_inline));
#else
    void createArea(stGimmickAreaData* areaData, Vec2f pos);
#endif
    // HYPOTHESIS: the triangle overload (unnamed in the map) used by stObsTriggerTriBeltConveyorCB; the triangle
    // arrives by value.
    void createArea(stGimmickAreaData* areaData, clTriangle2D triangle);
    void setDefaultGimmickAreaData(const stSimpleAreaData* simpleAreaData, stGimmickAreaData* gimmickAreaData);
};
static_assert(sizeof(stObsTriggerArea) == 0x3C, "Class is wrong size!");

class stObsTriggerSquareWindCB : public stObsTriggerArea {
    int m_windIndex;

public:
    stObsTriggerSquareWindCB(bool* flag, grGimmickWindData* windData);
    stObsTriggerSquareWindCB(bool* flag, grGimmickWindData2nd* windData);
    virtual ~stObsTriggerSquareWindCB();
    void setParam(grGimmickWindData2nd* windData, u32 flag);
};
static_assert(sizeof(stObsTriggerSquareWindCB) == 0x40, "Class is wrong size!");

class stObsTriggerSquareBeltConveyorCB : public stObsTriggerArea {
    int m_beltConveyorIndex;

public:
    stObsTriggerSquareBeltConveyorCB(bool* flag, grGimmickBeltConveyorData* beltData);
    stObsTriggerSquareBeltConveyorCB(bool* flag, grGimmickPressureAreaData* beltData);
    virtual ~stObsTriggerSquareBeltConveyorCB();
    void setParam(grGimmickBeltConveyorData* beltData);
    void setParam(grGimmickPressureAreaData* beltData);
};
static_assert(sizeof(stObsTriggerSquareBeltConveyorCB) == 0x40, "Class is wrong size!");

struct stEarthBeltData;

class stObsTriggerTriBeltConveyorCB : public stObsTriggerArea {
    int m_beltConveyorIndex;

public:
    stObsTriggerTriBeltConveyorCB(bool* flag, stEarthBeltData* beltData);
    void setParam(stEarthBeltData* beltData);
    virtual ~stObsTriggerTriBeltConveyorCB();
};
static_assert(sizeof(stObsTriggerTriBeltConveyorCB) == 0x40, "Class is wrong size!");

class stObsTriggerSquareWaterCB : public stObsTriggerArea {
    int m_waterIndex;

public:
    stObsTriggerSquareWaterCB(bool* flag, grGimmickWaterData* waterData);
    virtual ~stObsTriggerSquareWaterCB();
    void setParam(grGimmickWaterData* waterData);
};
static_assert(sizeof(stObsTriggerSquareWaterCB) == 0x40, "Class is wrong size!");

class stObsTriggerSquareHitPointEffectCB : public stObsTriggerArea {
    int m_hitPointEffectIndex;

public:
    stObsTriggerSquareHitPointEffectCB(bool* flag, grGimmickHitPointEffectData* effectData);
    virtual ~stObsTriggerSquareHitPointEffectCB();

};
static_assert(sizeof(stObsTriggerSquareHitPointEffectCB) == 0x40, "Class is wrong size!");

class stObsTriggerFrameCB : public stObsTriggerCB {
public:
    float unk10;
    float unk14;

    stObsTriggerFrameCB(bool* flag, float frame);
    virtual void userProc();
};
static_assert(sizeof(stObsTriggerFrameCB) == 0x18, "Class is wrong size!");

class stObsTriggerCameraReactionCB : public stObsTriggerCB {
public:
    // HYPOTHESIS: a 16-byte rectangle copied from the constructor argument and passed to CameraController::isIntersect.
    Rect2D unk10;

    stObsTriggerCameraReactionCB(bool* flag, Rect2D* area, bool keep);
    virtual void userProc();
    virtual ~stObsTriggerCameraReactionCB();
};

class stObsTriggerPlayerIncludeAreaCB : public stObsTriggerCB {
public:
    // HYPOTHESIS: the rectangle that ftManager::enumIncludeEntryId searches.
    Rect2D unk10;
    int unk20;
    bool unk24;
    char _spacer25[3];

    stObsTriggerPlayerIncludeAreaCB(bool* flag, Rect2D* area, bool keep);
    virtual void userProc();
    virtual ~stObsTriggerPlayerIncludeAreaCB();
};

#ifndef ST_OBS_TRIGGER_ADV_CLASSES_LOCAL // sora_adv_stage st_trigger_observe_adv.cpp defines these itself, in the original's order
// The area event receivers of the key and truck area triggers (sora_adv_stage st_trigger_observe_adv.o): they set the
// trigger flag when an area of the right group enters.
class stAreaEventReciverKeyTrigger : public gfAreaEventReciver {
public:
    bool* m_flag;                // 0x4
    stObsTriggerCB* m_owner;     // 0x8
    virtual void reciveEvent(const gfArea* area, const gfArea* other);
};

class stAreaEventReciverTruckTrigger : public gfAreaEventReciver {
public:
    bool* m_flag;                // 0x4
    stObsTriggerCB* m_owner;     // 0x8
    virtual void reciveEvent(const gfArea* area, const gfArea* other);
};

class stObsTriggerKeyArea : public stObsTriggerArea {
public:
    stAreaEventReciverKeyTrigger m_reciver; // 0x3C

    stObsTriggerKeyArea(bool* flag, bool unkC);
    void createArea(stGimmickAreaData* areaData, Vec2f pos);
};
static_assert(sizeof(stObsTriggerKeyArea) == 0x48, "Class is wrong size!");

class stObsTriggerTruckArea : public stObsTriggerArea {
public:
    stAreaEventReciverTruckTrigger m_reciver; // 0x3C

    stObsTriggerTruckArea(bool* flag, bool unkC);
    void createArea(stGimmickAreaData* areaData, Vec2f pos);
};
#endif
