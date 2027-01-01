#pragma once
// soAreaContactLog and soAreaWind, the array elements of the area module (so_area_module_impl.h includes it in place; the
// fighter builder arrays name them, and the Enemy unit takes only these before its kinetic classes).
#include <StaticAssert.h>
#include <types.h>
#include <so/area/so_area_data.h>

// One contact of an area of the module with an area of another object.
// HYPOTHESIS: names, from the enemy area module's checks (checkArea), which hand m_areaId to
// ftManager::getEntryIdFromAreaId and compare m_area with the index of their own area.
struct soAreaContactLog {
    int m_area;     // 0x00 index of this module's area that was touched (getAreaContactCount / getAreaContactLog match it)
    int m_areaId;   // 0x04 gfArea id of the other area
    int unk8;
    u8 m_category;  // 0x0C soAreaData::Category of the owner of the other area
    u8 unkD;
#ifdef SO_AREA_MODULE_IMPL_FULL
    s8 unkE;    // HYPOTHESIS: height of the other area above this one, clamped to a byte
    u8 unkF;
    float unk10; // HYPOTHESIS: offset between the centres of the two areas
    float unk14;
#else
    u8 unkE;
    u8 unkF;
    int unk10;
    int unk14;
#endif
};
static_assert(sizeof(soAreaContactLog) == 0x18, "Class is wrong size!");

struct soAreaWind {
#ifdef SO_AREA_MODULE_IMPL_FULL
    int m_areaIndex; // HYPOTHESIS: index into m_areaInstanceArray, -1 when unused
#else
    char _0x0[4];
#endif
};
static_assert(sizeof(soAreaWind) == 0x4, "Class is wrong size!");
