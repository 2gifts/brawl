#pragma force_active off
#include <so/event/so_event_unit_work_area_unit.h>
class soLogEventObserver;

SO_EVENT_UNIT_WORK_AREA_UNIT(soLogEventObserver, 1);
typedef soEventUnitWithWorkArea<soLogEventObserver, 1> Unit;

u32 Unit::getObserverNum() const {
    return m_observerList.size();
}
