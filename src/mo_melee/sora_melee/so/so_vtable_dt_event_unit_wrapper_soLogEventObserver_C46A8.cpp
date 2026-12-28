#pragma force_active off
#include <so/event/so_event_system.h>

class soLogEventObserver;

// MATCH-ONLY: stand-ins give the compiler the class shape; their first virtual is defined nowhere, so vtables stay external.
template <>
class soEventUnitWrapper<soLogEventObserver> {
public:
    virtual void unitKey();
    s16 m_managerID;
    s16 m_eventID;
    virtual ~soEventUnitWrapper();
};

soEventUnitWrapper<soLogEventObserver>::~soEventUnitWrapper() {
    s16 managerId = m_managerID;
    if (managerId != -1)
        soEventSystem::getInstance()->getManager(managerId)->eraseUnit(m_eventID);
}
