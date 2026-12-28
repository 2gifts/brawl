#pragma force_active off
#include <so/event/so_event_unit_work_area_unit.h>
class soStatusEventObserver;

SO_EVENT_UNIT_WORK_AREA_UNIT(soStatusEventObserver, 20);
typedef soEventUnitWithWorkArea<soStatusEventObserver, 20> Unit;

Unit::soEventUnitWithWorkArea(s16 mgrId, s16 p2) : soEventUnitWorkAreaUnitImpl(mgrId, p2, &m_observerList) { }
