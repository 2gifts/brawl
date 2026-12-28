#pragma force_active off
#include <so/event/so_event_unit_work_area_unit.h>
class soAnimCmdEventObserver;

SO_EVENT_UNIT_WORK_AREA_UNIT(soAnimCmdEventObserver, 30);
typedef soEventUnitWithWorkArea<soAnimCmdEventObserver, 30> Unit;

u32 Unit::getObserverNum() const {
    return m_observerList.size();
}
