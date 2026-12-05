// TODO(link): grGreenhillGuest (glue, active, callback) and grGreenhillGuestLine (glue, active, motion) are one translation
// unit in the original (.text 0xC06C..0xCD70): vtables come out in reverse class order (GuestLine .data 0x4280..0x44C0 before
// Guest 0x44C0..0x46E0, dtk reports a cyclic link order if they are carved as separate units) and both share the rodata
// pool at 0xE0..0xF8. Merge the six units, then carve .data 0x4280..0x46E0 and .rodata 0xE0..0xF8 on the merged unit.

#include <st_greenhill/gr_greenhill.h>
#include <gr/gr_calc_world_callback.h>

inline grGreenhillGuest::grGreenhillGuest(const char* taskName) : grGreenhill(taskName) {
    unk158 = NULL;
    grCalcWorldCallBack* callback = &m_calcWorldCallBack;
    if (callback == NULL) {
        return;
    }
    callback->m_numNodeCallbackData = 1;
    callback->initialize(false, Heaps::StageInstance);
    callback->m_nodeCallbackDatas[0].m_flags |= 8;
}

grGreenhillGuest* grGreenhillGuest::create(int mdlIndex, const char* nodeName, const char* taskName) {
    grGreenhillGuest* ground = new (Heaps::StageInstance) grGreenhillGuest(taskName);
    if (ground != NULL) {
        ground->setMdlIndex(mdlIndex);
        ground->setTgtNode(nodeName);
    }
    return ground;
}

grGreenhillGuest::~grGreenhillGuest() {
}

void grGreenhillGuest::update(float deltaFrame) {
    grGimmick::update(deltaFrame);
    if (m_isUpdate) {
        updateActive(deltaFrame);
        updateCallBack(deltaFrame);
    }
}
