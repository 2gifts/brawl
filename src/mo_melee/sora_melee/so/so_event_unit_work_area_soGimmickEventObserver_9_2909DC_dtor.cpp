#pragma force_active off
#include <so/event/so_event_unit_work_area_unit.h>
class soGimmickEventObserver;

SO_EVENT_UNIT_WORK_AREA_DTOR_UNIT(soGimmickEventObserver, 9);
typedef soEventUnitWithWorkArea<soGimmickEventObserver, 9> Unit;

Unit::~soEventUnitWithWorkArea() { }
