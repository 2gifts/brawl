#pragma force_active off
#include <so/event/so_event_unit_work_area_unit.h>
class soGimmickEventObserver;

SO_EVENT_UNIT_WORK_AREA_UNIT(soGimmickEventObserver, 9);
typedef soEventUnitWithWorkArea<soGimmickEventObserver, 9> Unit;

u32 Unit::getObserverNum() const {
    return m_observerList.size();
}
