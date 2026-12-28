#pragma force_active off
#include <so/event/so_event_unit_work_area_unit.h>
class soCollisionAttackEventObserver;

SO_EVENT_UNIT_WORK_AREA_DTOR_UNIT(soCollisionAttackEventObserver, 4);
typedef soEventUnitWithWorkArea<soCollisionAttackEventObserver, 4> Unit;

Unit::~soEventUnitWithWorkArea() { }
