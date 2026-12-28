#pragma force_active off
#include <so/event/so_event_unit_work_area_unit.h>
class soAnimCmdEventObserver;

SO_EVENT_UNIT_WORK_AREA_DTOR_UNIT(soAnimCmdEventObserver, 33);
typedef soEventUnitWithWorkArea<soAnimCmdEventObserver, 33> Unit;

Unit::~soEventUnitWithWorkArea() { }

u32 Unit::getObserverNum() const {
    return m_observerList.size();
}
