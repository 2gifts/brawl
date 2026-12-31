#define ST_TRIGGER_OBSERVE_IMPL
#define ST_TRIGGER_DATA_BYTE_VIEW
#define SO_AREA_INSTANCE_UNIT
#define ST_GIMMICK_AREA_DATA_FLOAT_COPY
#define MT_VEC2F_IMPLICIT_ASSIGN
#define CL_TRIANGLE2D_CTORS
#include <gf/gf_callback.h> // BYTES: emit the callback vtable after the triangle type information.
#include <st/st_trigger_observe.h>
#include <gf/gf_area.h>
#include <math.h>
#include <st/st_area_manager.h>
#include <st/stage.h>
#include <types.h>
#include <cm/cm_camera_controller.h>
#include <st/st_trigger.h>
#include <st/st_trigger_actor_common.h>
#include <st_earth/st_earth.h>
#include <gm/gm_global.h>
#include <mt/mt_vector.h>
#include <ft/ft_manager.h>

stObsTriggerCB::stObsTriggerCB(bool* flag, bool unkC) : unk8(flag), unkC(unkC) { }

void stObsTriggerCB::resetTrigger() {
    if (!unkC) {
        *unk8 = false;
    }
}

extern "C" bool fn_27_234B2C(stObsNumTriggerCB2* observer, stTriggerData* data) {
    if (g_stTriggerMng != nullptr) {
        stTrigger* trigger = g_stTriggerMng->getAdvTriggerFromID(data->m_triggerId, data->m_keepKind);
        if (trigger == nullptr) {
            trigger = g_stTriggerMng->createTrigger(Gimmick::Area_None, data);
        }
        if (trigger != nullptr) {
            observer->m_referenceFlags[observer->m_referenceNum] = trigger->getIsValidPtr();
            observer->m_referenceNum++;
            return true;
        }
    }
    return false;
}

void stObsNumTriggerCB2::userProc() {
    bool allOn = true;
    bool anyOn = false;
    bool allOff = true;
    bool anyOff = false;
    for (u32 i = 0; i < m_referenceNum; i++) {
        if (*m_referenceFlags[i] == true) {
            anyOn = true;
            allOff = false;
        } else {
            allOn = false;
            anyOff = true;
        }
    }
    bool result;
    if (unk28) {
        result = !unk29 ? allOn : allOff;
    } else {
        result = !unk29 ? anyOn : anyOff;
    }
    if (result) {
        *unk8 = true;
    }
}

stObsTriggerArea::stObsTriggerArea(bool* flag, bool unkC) : stObsTriggerCB(flag, unkC) { }

stObsTriggerArea::~stObsTriggerArea() {
    if (m_area != nullptr) {
        stAreaManager::getInstance()->erase(m_area->m_id);
        delete m_area;
    }
    m_area = nullptr;
}

void stObsTriggerArea::userProc() { }

bool stObsTriggerArea::getAreaID(int* areaID) {
    if (m_area != nullptr) {
        *areaID = m_area->m_id;
        return true;
    }
    return false;
}

void stObsTriggerArea::setAreaSleep(bool isSleep) {
    if (isSleep) {
        m_area->m_isDrawFill = false;
    } else {
        m_area->m_isDrawFill = true;
    }
}

void stObsTriggerArea::createArea(stGimmickAreaData* __restrict areaData, Vec2f pos) {
    m_gimmickAreaData = *areaData;
    m_gimmickAreaData.m_offsetPos += pos;

    if (m_gimmickAreaData.m_shapeType == gfArea::Shape_Rectangle) {
        gfAreaRectangle* area = new (Heaps::StageInstance) gfAreaRectangle(Vec2f(0.0f, 0.0f), true, 1.0f, 1.0f);
        area->setShape(Vec2f(m_gimmickAreaData.m_offsetPos.m_x, m_gimmickAreaData.m_offsetPos.m_y),
                       Vec2f(m_gimmickAreaData.m_range.m_x, m_gimmickAreaData.m_range.m_y));
        m_area = area;
    } else {
        gfAreaCircle* area = new (Heaps::StageInstance) gfAreaCircle(Vec2f(0.0f, 0.0f), true, 1.0f);
        // BYTES: the circle uses the input offset, before adding pos.
        area->setShape(Vec2f(areaData->m_offsetPos.m_x, areaData->m_offsetPos.m_y), m_gimmickAreaData.m_range.m_x);
        m_area = area;
    }
    m_area->m_category = 2;
    m_area->m_group = m_gimmickAreaData.m_group;
    m_area->m_checkTargetGroup = m_gimmickAreaData.m_checkTargetGroup;
    m_area->m_checkTargetLocalGroup = m_gimmickAreaData.m_checkTargetLocalGroup;
}

void stObsTriggerArea::setDefaultGimmickAreaData(const stSimpleAreaData* simpleAreaData, stGimmickAreaData* gimmickAreaData) {
    bool useTwoBoundingPoints = simpleAreaData->m_useTwoBoundingPoints;
    // HYPOTHESIS: the default shape value is the gimmick group, overwritten by both shape branches.
    gimmickAreaData->m_shapeType = (gfArea::ShapeType)gfArea::Stage_Group_Gimmick_Normal;
    gimmickAreaData->m_group = gfArea::Stage_Group_Space_Normal;
    gimmickAreaData->m_checkTargetGroup = 0;
    gimmickAreaData->m_checkTargetLocalGroup = 0;
    gimmickAreaData->m_16 = 0;
    gimmickAreaData->m_18 = 0;
    gimmickAreaData->unk14 = 0;
    if (useTwoBoundingPoints == true) {
        // MATCH-ONLY: the named factor and the declaration order of the float and double locals pick the registers.
        float half = 0.5f;
        float sumX = simpleAreaData->m_pos1.m_x + simpleAreaData->m_pos2.m_x;
        float width = simpleAreaData->m_pos2.m_x - simpleAreaData->m_pos1.m_x;
        float sumY = simpleAreaData->m_pos1.m_y + simpleAreaData->m_pos2.m_y;
        float height = simpleAreaData->m_pos2.m_y - simpleAreaData->m_pos1.m_y;
        float centerX = sumX * half;
        float centerY = sumY * half;
        float rangeX, rangeY;
        double absWidth = fabs(width);
        double absHeight = fabs(height);
        gimmickAreaData->m_shapeType = gfArea::Shape_Rectangle;
        gimmickAreaData->m_offsetPos.m_x = centerX;
        gimmickAreaData->m_offsetPos.m_y = centerY;
        rangeY = absHeight;
        rangeX = absWidth;
        gimmickAreaData->m_range.m_y = rangeY;
        gimmickAreaData->m_range.m_x = rangeX;
    } else if (useTwoBoundingPoints == false) {
        gimmickAreaData->m_shapeType = gfArea::Shape_Circle;
        gimmickAreaData->m_offsetPos.m_x = simpleAreaData->m_pos1.m_x;
        gimmickAreaData->m_offsetPos.m_y = simpleAreaData->m_pos1.m_y;
        gimmickAreaData->m_range.m_x = simpleAreaData->m_pos2.m_y;
        gimmickAreaData->m_range.m_y = simpleAreaData->m_pos2.m_y;
    }
}

gfArea* stObsTriggerArea::getAreaPointer() {
    return m_area;
}

stObsTriggerSquareWindCB::stObsTriggerSquareWindCB(bool* flag, grGimmickWindData* windData)
    : stObsTriggerArea(flag, false) {
    windData->m_areaData.m_group = gfArea::Stage_Group_Space_Wind;
    createArea(&windData->m_areaData, Vec2f(windData->m_pos.m_x, windData->m_pos.m_y));
    if (windData->m_isValidTriggerData.m_triggerId != 0) {
        bool isValid;
        stTrigger* trigger = g_stTriggerMng->createTrigger(Gimmick::Area_None, &windData->m_isValidTriggerData);
        if (windData->m_isValidTriggerData.m_isValid) {
            isValid = true;
            gfArea* area = getAreaPointer();
            area->m_isDrawFill = false;
        } else {
            isValid = false;
        }
        trigger->setValidEdgeCallback(new (Heaps::StageInstance) stActTriggerGfAreaValid(isValid, getAreaPointer()));
        trigger->setUnValidEdgeCallback(new (Heaps::StageInstance) stActTriggerGfAreaValid(!isValid, getAreaPointer()));
    }
    stMovementAreaInfoData info;
    info.m_data.m_gimmickKind = Gimmick::Area_Wind;
    info.m_data.m_speed = windData->m_speed;
    info.m_data.m_vector = windData->m_vector;
    if (info.m_data.m_vector == 90.0f) {
        info.m_data._0xC = 120.01f;
    } else {
        info.m_data._0xC = 30.0f;
    }
    info.m_data._0x10 = 0.6f;
    info.m_data._0x14 = 0.0f;
    info.m_data._0x1c = 60;
    getAreaID(&info.m_areaId);
    m_windIndex = stAreaManager::getInstance()->setWind(&info);
}

stObsTriggerSquareWindCB::stObsTriggerSquareWindCB(bool* flag, grGimmickWindData2nd* windData)
    : stObsTriggerArea(flag, false) {
    windData->m_areaData.m_group = gfArea::Stage_Group_Space_Wind;
    createArea(&windData->m_areaData, Vec2f(windData->m_pos.m_x, windData->m_pos.m_y));
    stMovementAreaInfoData info;
    info.m_data.m_gimmickKind = Gimmick::Area_Wind_2nd;
    info.m_data.m_speed = windData->m_speed;
    info.m_data.m_vector = windData->m_vector;
    info.m_data._0xC = windData->m_60;
    info.m_data._0x10 = windData->m_64;
    info.m_data._0x14 = windData->m_68;
    info.m_data._0x1c = windData->m_72;
    getAreaID(&info.m_areaId);
    m_windIndex = stAreaManager::getInstance()->setWind(&info);
}

stObsTriggerSquareWindCB::~stObsTriggerSquareWindCB() { }

void stObsTriggerSquareWindCB::setParam(grGimmickWindData2nd* windData, u32 flag) {
    if (getAreaPointer() != nullptr && dynamic_cast<gfAreaRectangle*>(getAreaPointer()) != nullptr) {
        dynamic_cast<gfAreaRectangle*>(getAreaPointer())->setShape(
            Vec2f(windData->m_areaData.m_offsetPos.m_x + windData->m_pos.m_x,
                  windData->m_areaData.m_offsetPos.m_y + windData->m_pos.m_y),
            Vec2f(windData->m_areaData.m_range.m_x, windData->m_areaData.m_range.m_y));
    }
    stMovementAreaInfoData info;
    info.m_data.m_gimmickKind = Gimmick::Area_Wind_2nd;
    info.m_data.m_speed = windData->m_speed;
    info.m_data.m_vector = windData->m_vector;
    info.m_data._0xC = windData->m_60;
    info.m_data._0x10 = windData->m_64;
    info.m_data._0x14 = windData->m_68;
    info.m_data._0x1c = windData->m_72;
    getAreaID(&info.m_areaId);
    if (flag == 1) {
        info.m_data.m_gimmickKind = Gimmick::Area_Wind;
    }
    stAreaManager::getInstance()->setWindParam(&info, m_windIndex);
}

stObsTriggerSquareBeltConveyorCB::stObsTriggerSquareBeltConveyorCB(bool* flag, grGimmickBeltConveyorData* beltData)
    : stObsTriggerArea(flag, false) {
    beltData->m_areaData.m_group = gfArea::Stage_Group_Space_Movement_Area;
    createArea(&beltData->m_areaData, Vec2f(beltData->m_pos.m_x, beltData->m_pos.m_y));
    if (beltData->m_isValidTriggerData.m_triggerId != 0) {
        bool isValid;
        stTrigger* trigger = g_stTriggerMng->createTrigger(Gimmick::Area_None, &beltData->m_isValidTriggerData);
        if (beltData->m_isValidTriggerData.m_isValid) {
            isValid = true;
            gfArea* area = getAreaPointer();
            area->m_isDrawFill = false;
        } else {
            isValid = false;
        }
        trigger->setValidEdgeCallback(new (Heaps::StageInstance) stActTriggerGfAreaValid(isValid, getAreaPointer()));
        trigger->setUnValidEdgeCallback(new (Heaps::StageInstance) stActTriggerGfAreaValid(!isValid, getAreaPointer()));
    }
    stMovementAreaInfoData info;
    info.m_data.m_gimmickKind = Gimmick::Area_BeltConveyor;
    info.m_data.m_speed = beltData->m_speed;
    info.m_data._0xC = 0.0f;
    info.m_data._0x10 = 0.0f;
    if (beltData->m_isRight) {
        info.m_data.m_vector = 0.0f;
    }
    if (!beltData->m_isRight) {
        info.m_data.m_vector = 180.0f;
    }
    info.m_data._0x1c = 0;
    getAreaID(&info.m_areaId);
    m_beltConveyorIndex = stAreaManager::getInstance()->setBelt(&info);
}

stObsTriggerSquareBeltConveyorCB::stObsTriggerSquareBeltConveyorCB(bool* flag, grGimmickPressureAreaData* beltData)
    : stObsTriggerArea(flag, false) {
    beltData->m_areaData.m_group = gfArea::Stage_Group_Space_Movement_Area;
    createArea(&beltData->m_areaData, Vec2f(beltData->m_pos.m_x, beltData->m_pos.m_y));
    stMovementAreaInfoData info;
    if (beltData->m_isPow == true) {
        info.m_data.m_gimmickKind = Gimmick::Area_Pow;
    } else {
        info.m_data.m_gimmickKind = Gimmick::Area_Yuka;
    }
    info.m_data.m_speed = beltData->m_speed;
    info.m_data._0xC = 0.0f;
    info.m_data._0x10 = 0.0f;
    info.m_data.m_vector = beltData->m_vector;
    info.m_data.m_taskId = beltData->m_taskId;
    info.m_data._0x1c = 0;
    getAreaID(&info.m_areaId);
    m_beltConveyorIndex = stAreaManager::getInstance()->setBelt(&info);
}

stObsTriggerSquareBeltConveyorCB::~stObsTriggerSquareBeltConveyorCB() { }

void stObsTriggerSquareBeltConveyorCB::setParam(grGimmickBeltConveyorData* beltData) {
    if (getAreaPointer() != nullptr && dynamic_cast<gfAreaRectangle*>(getAreaPointer()) != nullptr) {
        dynamic_cast<gfAreaRectangle*>(getAreaPointer())->setShape(
            Vec2f(beltData->m_areaData.m_offsetPos.m_x + beltData->m_pos.m_x,
                  beltData->m_areaData.m_offsetPos.m_y + beltData->m_pos.m_y),
            Vec2f(beltData->m_areaData.m_range.m_x, beltData->m_areaData.m_range.m_y));
    }
    stMovementAreaInfoData info;
    info.m_data.m_gimmickKind = Gimmick::Area_BeltConveyor;
    info.m_data.m_speed = beltData->m_speed;
    info.m_data._0xC = 0.0f;
    info.m_data._0x10 = 0.0f;
    if (beltData->m_isRight) {
        info.m_data.m_vector = 0.0f;
    }
    if (!beltData->m_isRight) {
        info.m_data.m_vector = 180.0f;
    }
    info.m_data._0x1c = 0;
    getAreaID(&info.m_areaId);
    stAreaManager::getInstance()->setBeltParam(&info, m_beltConveyorIndex);
}

void stObsTriggerSquareBeltConveyorCB::setParam(grGimmickPressureAreaData* beltData) {
    if (getAreaPointer() != nullptr && dynamic_cast<gfAreaRectangle*>(getAreaPointer()) != nullptr) {
        dynamic_cast<gfAreaRectangle*>(getAreaPointer())->setShape(
            Vec2f(beltData->m_areaData.m_offsetPos.m_x + beltData->m_pos.m_x,
                  beltData->m_areaData.m_offsetPos.m_y + beltData->m_pos.m_y),
            Vec2f(beltData->m_areaData.m_range.m_x, beltData->m_areaData.m_range.m_y));
    }
    stMovementAreaInfoData info;
    if (beltData->m_isPow == true) {
        info.m_data.m_gimmickKind = Gimmick::Area_Pow;
    } else {
        info.m_data.m_gimmickKind = Gimmick::Area_Yuka;
    }
    info.m_data.m_speed = beltData->m_speed;
    info.m_data._0xC = 0.0f;
    info.m_data._0x10 = 0.0f;
    info.m_data.m_vector = beltData->m_vector;
    info.m_data.m_taskId = beltData->m_taskId;
    info.m_data._0x1c = 0;
    getAreaID(&info.m_areaId);
    stAreaManager::getInstance()->setBeltParam(&info, m_beltConveyorIndex);
}

stObsTriggerTriBeltConveyorCB::stObsTriggerTriBeltConveyorCB(bool* flag, stEarthBeltData* beltData)
    : stObsTriggerArea(flag, false) {
    beltData->m_areaData.m_group = gfArea::Stage_Group_Space_Movement_Area;
    clTriangle2D triangle(Vec2f(beltData->m_areaData.m_offsetPos.m_x + beltData->m_points[0].m_x,
                                beltData->m_areaData.m_offsetPos.m_y + beltData->m_points[0].m_y),
                          Vec2f(beltData->m_areaData.m_offsetPos.m_x + beltData->m_points[1].m_x,
                                beltData->m_areaData.m_offsetPos.m_y + beltData->m_points[1].m_y),
                          Vec2f(beltData->m_areaData.m_offsetPos.m_x + beltData->m_points[2].m_x,
                                beltData->m_areaData.m_offsetPos.m_y + beltData->m_points[2].m_y));
    createArea(&beltData->m_areaData, triangle);
    if (beltData->m_triggerData.m_triggerId != 0) {
        bool isValid;
        stTrigger* trigger = g_stTriggerMng->createTrigger(Gimmick::Area_None, &beltData->m_triggerData);
        if (beltData->m_triggerData.m_isValid) {
            isValid = true;
            gfArea* area = getAreaPointer();
            area->m_isDrawFill = false;
        } else {
            isValid = false;
        }
        trigger->setValidEdgeCallback(new (Heaps::StageInstance) stActTriggerGfAreaValid(isValid, getAreaPointer()));
        trigger->setUnValidEdgeCallback(new (Heaps::StageInstance) stActTriggerGfAreaValid(!isValid, getAreaPointer()));
    }
    stMovementAreaInfoData info;
    info.m_data.m_gimmickKind = Gimmick::Area_BeltConveyor;
    info.m_data.m_speed = beltData->m_speed;
    info.m_data._0xC = 0.0f;
    info.m_data._0x10 = 0.0f;
    if (beltData->m_isRight) {
        info.m_data.m_vector = 0.0f;
    }
    if (!beltData->m_isRight) {
        info.m_data.m_vector = 180.0f;
    }
    info.m_data._0x1c = 0;
    getAreaID(&info.m_areaId);
    m_beltConveyorIndex = stAreaManager::getInstance()->setBelt(&info);
}

stObsTriggerTriBeltConveyorCB::~stObsTriggerTriBeltConveyorCB() { }

extern "C" void OSReport(const char* fmt, ...);

void stObsTriggerArea::createArea(stGimmickAreaData* __restrict areaData, clTriangle2D triangle) {
    m_gimmickAreaData = *areaData;
    switch (m_gimmickAreaData.m_shapeType) {
    case gfArea::Shape_Triangle: {
        gfAreaTriangle* area = new (Heaps::StageInstance) gfAreaTriangle(Vec2f(0.0f, 0.0f), true);
        area->m_triangle = triangle;
        OSReport("(%f %f) (%f %f) (%f %f)\n", triangle.m_vertices[0].m_x, triangle.m_vertices[0].m_y, triangle.m_vertices[1].m_x,
                 triangle.m_vertices[1].m_y, triangle.m_vertices[2].m_x, triangle.m_vertices[2].m_y);
        area->m_isDrawFill = true;
        setArea(area);
        break;
    }
    default:
        return;
    }
    gfArea* area = getAreaPointer();
    if (area != NULL) {
        stGimmickAreaData* data = getAreaDataPointer();
        if (data != NULL) {
            area->m_category = 2;
            area->m_group = data->m_group;
            area->m_checkTargetGroup = data->m_checkTargetGroup;
            area->m_checkTargetLocalGroup = data->m_checkTargetLocalGroup;
        }
    }
}

void stObsTriggerArea::setArea(gfArea* area) {
    m_area = area;
}

stGimmickAreaData* stObsTriggerArea::getAreaDataPointer() {
    return &m_gimmickAreaData;
}

void stObsTriggerTriBeltConveyorCB::setParam(stEarthBeltData* beltData) {
    if (getAreaPointer() != nullptr && dynamic_cast<gfAreaTriangle*>(getAreaPointer()) != nullptr) {
        clTriangle2D triangle(Vec2f(beltData->m_areaData.m_offsetPos.m_x + beltData->m_points[0].m_x,
                                    beltData->m_areaData.m_offsetPos.m_y + beltData->m_points[0].m_y),
                              Vec2f(beltData->m_areaData.m_offsetPos.m_x + beltData->m_points[1].m_x,
                                    beltData->m_areaData.m_offsetPos.m_y + beltData->m_points[1].m_y),
                              Vec2f(beltData->m_areaData.m_offsetPos.m_x + beltData->m_points[2].m_x,
                                    beltData->m_areaData.m_offsetPos.m_y + beltData->m_points[2].m_y));
        dynamic_cast<gfAreaTriangle*>(getAreaPointer())->m_triangle = triangle;
    }
    stMovementAreaInfoData info;
    info.m_data.m_gimmickKind = Gimmick::Area_BeltConveyor;
    info.m_data.m_speed = beltData->m_speed;
    info.m_data._0xC = 0.0f;
    info.m_data._0x10 = 0.0f;
    if (beltData->m_isRight) {
        info.m_data.m_vector = 0.0f;
    }
    if (!beltData->m_isRight) {
        info.m_data.m_vector = 180.0f;
    }
    info.m_data._0x1c = 0;
    getAreaID(&info.m_areaId);
    stAreaManager::getInstance()->setBeltParam(&info, m_beltConveyorIndex);
}

stObsTriggerSquareWaterCB::stObsTriggerSquareWaterCB(bool* flag, grGimmickWaterData* waterData)
    : stObsTriggerArea(flag, false) {
    waterData->m_areaData.m_group = gfArea::Stage_Group_Space_Water;
    createArea(&waterData->m_areaData, Vec2f(0.0f, 0.0f));
    stWaterAreaInfoData info;
    info.m_data.m_gimmickKind = Gimmick::Area_Water;
    info.m_data.m_swimHeight = waterData->m_swimHeight;
    info.m_data.m_0xc = waterData->m_canDrown != false;
    info.m_data.m_currentSpeed = waterData->m_speed;
    getAreaID(&info.m_areaId);
    m_waterIndex = stAreaManager::getInstance()->setWater(&info);
}

stObsTriggerSquareWaterCB::~stObsTriggerSquareWaterCB() { }

void stObsTriggerSquareWaterCB::setParam(grGimmickWaterData* waterData) {
    if (getAreaPointer() != nullptr && dynamic_cast<gfAreaRectangle*>(getAreaPointer()) != nullptr) {
        dynamic_cast<gfAreaRectangle*>(getAreaPointer())->setShape(
            Vec2f(waterData->m_areaData.m_offsetPos.m_x, waterData->m_areaData.m_offsetPos.m_y),
            Vec2f(waterData->m_areaData.m_range.m_x, waterData->m_areaData.m_range.m_y));
    }
    stWaterAreaInfoData info;
    info.m_data.m_gimmickKind = Gimmick::Area_Water;
    info.m_data.m_swimHeight = waterData->m_swimHeight;
    info.m_data.m_0xc = waterData->m_canDrown != false;
    info.m_data.m_currentSpeed = waterData->m_speed;
    getAreaID(&info.m_areaId);
    stAreaManager::getInstance()->setWaterParam(&info, m_waterIndex);
}

stObsTriggerSquareHitPointEffectCB::stObsTriggerSquareHitPointEffectCB(bool* flag, grGimmickHitPointEffectData* effectData)
    : stObsTriggerArea(flag, false) {
    effectData->m_areaData.m_group = gfArea::Stage_Group_Space_Normal;
    createArea(&effectData->m_areaData, Vec2f(0.0f, 0.0f));
    if (effectData->m_isValidTriggerData.m_triggerId != 0) {
        bool isValid;
        stTrigger* trigger = g_stTriggerMng->createTrigger(Gimmick::Area_None, &effectData->m_isValidTriggerData);
        if (effectData->m_isValidTriggerData.m_isValid) {
            isValid = true;
            gfArea* area = getAreaPointer();
            area->m_isDrawFill = false;
        } else {
            isValid = false;
        }
        trigger->setValidEdgeCallback(new (Heaps::StageInstance) stActTriggerGfAreaValid(isValid, getAreaPointer()));
        trigger->setUnValidEdgeCallback(new (Heaps::StageInstance) stActTriggerGfAreaValid(!isValid, getAreaPointer()));
    }
    stHitPointEffectAreaInfoData info;
    info.m_data.m_gimmickKind = Gimmick::Area_HitPoint_Effect;
    if (!effectData->m_isHeal) {
        info.m_data.m_damage = effectData->m_damage;
    } else {
        info.m_data.m_damage = -effectData->m_damage;
    }
    info.m_data.m_serialHitFrame = effectData->m_serialHitFrame;
    getAreaID(&info.m_areaId);
    m_hitPointEffectIndex = stAreaManager::getInstance()->setHitPointEffect(&info);
}

stObsTriggerSquareHitPointEffectCB::~stObsTriggerSquareHitPointEffectCB() { }

stObsTriggerFrameCB::stObsTriggerFrameCB(bool* flag, float frame) : stObsTriggerCB(flag, false), unk10(frame), unk14(0.0f) { }

void stObsTriggerFrameCB::userProc() {
    if (unk14 >= unk10) {
        *unk8 = true;
    }
    float delta = g_stGameFrame.m_frameDelta;
    unk14 += delta;
}

stObsTriggerCameraReactionCB::stObsTriggerCameraReactionCB(bool* flag, Rect2D* area, bool keep)
    : stObsTriggerCB(flag, keep) {
    __memcpy(&unk10, area, sizeof(unk10));
}

stObsTriggerCameraReactionCB::~stObsTriggerCameraReactionCB() { }

void stObsTriggerCameraReactionCB::userProc() {
    if (CameraController::getInstance() != nullptr && CameraController::getInstance()->isIntersect(&unk10)) {
        *unk8 = true;
    }
}

stObsTriggerPlayerIncludeAreaCB::stObsTriggerPlayerIncludeAreaCB(bool* flag, Rect2D* area, bool keep)
    : stObsTriggerCB(flag, keep) {
    __memcpy(&unk10, area, sizeof(unk10));
    unk20 = 0;
    unk24 = false;
    if (g_GameGlobal->m_advData->m_flags.m_unk0 == true) {
        unk24 = true;
    }
}

stObsTriggerPlayerIncludeAreaCB::~stObsTriggerPlayerIncludeAreaCB() { }

// HYPOTHESIS: the rectangle query returns one position per entry, as in gr_plankton_bg.cpp.
extern "C" int enumIncludeEntryId__9ftManagerCFPfPiP5Vec3fi(const ftManager* manager, Rect2D* area, int* ids, Vec3f* positions, int flag);

void stObsTriggerPlayerIncludeAreaCB::userProc() {
    int ids[16];
    Vec3f positions[16];
    if (g_ftManager != NULL) {
        s32 count = enumIncludeEntryId__9ftManagerCFPfPiP5Vec3fi(g_ftManager, &unk10, ids, positions, 0);
        for (s32 i = 0; i < count; i++) {
            if (unk20 == g_ftManager->getPlayerNo(ids[i])) {
                *unk8 = true;
            }
        }
        if (unk24) {
            for (s32 i = 0; i < count; i++) {
                if (g_ftManager->getPlayerNo(ids[i]) == 1) {
                    *unk8 = true;
                }
            }
        }
    }
}
