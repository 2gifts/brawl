#pragma force_active off
#include <so/event/so_event_unit_work_area_unit.h>
class soItemManageEventObserver;

SO_EVENT_UNIT_WORK_AREA_DTOR_UNIT(soItemManageEventObserver, 1);
typedef soEventUnitWithWorkArea<soItemManageEventObserver, 1> Unit;

Unit::~soEventUnitWithWorkArea() { }
