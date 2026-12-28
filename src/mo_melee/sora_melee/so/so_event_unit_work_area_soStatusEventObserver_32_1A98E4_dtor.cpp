#pragma force_active off
#include <so/event/so_event_unit_work_area_unit.h>
class soStatusEventObserver;

SO_EVENT_UNIT_WORK_AREA_DTOR_UNIT(soStatusEventObserver, 32);
typedef soEventUnitWithWorkArea<soStatusEventObserver, 32> Unit;

Unit::~soEventUnitWithWorkArea() { }

u32 Unit::getObserverNum() const {
    return m_observerList.size();
}
