#pragma once

// The yakumono data blocks on their own (from yakumono.h): the stage ground headers hold them by value without
// the Yakumono class (GR_UNIT_CLASS_FIRST).
#ifdef YK_STAGE_FULL // the copy layout of the stage RELs, see so/collision/so_collision_hit_part.h
#include <so/collision/templates/so_collision_hit_data.h>
#else
#include <so/collision/so_collision_hit_part.h>
#endif
#include <types.h>

template <class T> class soSet;
struct soAreaData;
class grYakumono;
class Vec3f;

struct ykDataGroup {
    u32 m_hitGroupIndex;
    soSet<soCollisionHitData::Simple>* m_hitDataSimpleSet;
    soSet<soCollisionHitData>* m_hitDataSet;

#ifdef YK_DATA_INLINE_CTOR // defined by the units whose RELs construct these inline (the members are cleared)
    ykDataGroup() : m_hitGroupIndex(0), m_hitDataSimpleSet(NULL), m_hitDataSet(NULL) { }
#endif
};

struct ykData {
    int m_dataGroupNum;
    ykDataGroup* m_dataGroups;

#ifdef YK_DATA_INLINE_CTOR
    ykData() : m_dataGroupNum(0), m_dataGroups(NULL) { }
#else
    ykData();
#endif
    inline ykData(int numDataGroups, ykDataGroup* dataGroups) {
        m_dataGroupNum = numDataGroups;
        m_dataGroups = dataGroups;
    }
};

struct ykAreaData : ykData {
    soSet<soAreaData>* m_areaDataSet;
};

// HYPOTHESIS: what a stage gimmick hands to its Yakumono when it creates it (the gimmick, its model, a flag word, the
// position the hit areas follow and the gimmick's work area). Only the layout is verified.
struct ykInitInfo {
    grYakumono* m_ground;
    void* m_node;
    int m_unk8;
    Vec3f* m_pos;
    void* m_work;
};

