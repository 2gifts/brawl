#pragma force_active off
#include <so/event/so_event_unit_work_area_unit.h>
class soCollisionSearchEventObserver;

SO_EVENT_UNIT_WORK_AREA_DTOR_UNIT(soCollisionSearchEventObserver, 4);
typedef soEventUnitWithWorkArea<soCollisionSearchEventObserver, 4> Unit;

Unit::~soEventUnitWithWorkArea() { }
