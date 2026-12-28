#pragma force_active off
#include <so/event/so_event_unit_work_area_unit.h>
class ftEntryEventObserver;

SO_EVENT_UNIT_WORK_AREA_UNIT(ftEntryEventObserver, 4);
typedef soEventUnitWithWorkArea<ftEntryEventObserver, 4> Unit;

u32 Unit::getObserverNum() const {
    return m_observerList.size();
}
