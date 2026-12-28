#pragma force_active off
#include <so/event/so_event_unit_work_area_unit.h>
class ftOutsideEventObserver;

SO_EVENT_UNIT_WORK_AREA_UNIT(ftOutsideEventObserver, 8);
typedef soEventUnitWithWorkArea<ftOutsideEventObserver, 8> Unit;

u32 Unit::getObserverNum() const {
    return m_observerList.size();
}
