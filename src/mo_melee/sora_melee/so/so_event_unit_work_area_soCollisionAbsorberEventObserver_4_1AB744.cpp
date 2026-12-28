#pragma force_active off
#include <so/event/so_event_unit_work_area_unit.h>
class soCollisionAbsorberEventObserver;

SO_EVENT_UNIT_WORK_AREA_UNIT(soCollisionAbsorberEventObserver, 4);
typedef soEventUnitWithWorkArea<soCollisionAbsorberEventObserver, 4> Unit;

Unit::soEventUnitWithWorkArea(s16 mgrId, s16 p2) : soEventUnitWorkAreaUnitImpl(mgrId, p2, &m_observerList) { }

u32 Unit::getObserverNum() const {
    return m_observerList.size();
}
