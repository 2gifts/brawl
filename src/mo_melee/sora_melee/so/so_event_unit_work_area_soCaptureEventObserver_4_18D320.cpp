#pragma force_active off
#include <so/event/so_event_unit_work_area_unit.h>
class soCaptureEventObserver;

SO_EVENT_UNIT_WORK_AREA_DTOR_UNIT(soCaptureEventObserver, 4);
typedef soEventUnitWithWorkArea<soCaptureEventObserver, 4> Unit;

Unit::~soEventUnitWithWorkArea() { }
