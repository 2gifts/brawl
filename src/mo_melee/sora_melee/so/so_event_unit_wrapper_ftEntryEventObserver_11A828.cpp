#include <so/event/so_event_system.h>

class ftEntryEventObserver;

// Stand-in for the wrapper: only the functions that live in this unit are defined here.
template <>
class soEventUnitWrapper<ftEntryEventObserver> : public soEventUnit {
public:
    virtual s16 getEventId();
    virtual ~soEventUnitWrapper();

    bool isValid() const { return m_managerID != -1; }

    s16 m_managerID;
    s16 m_eventID;
};

__declspec(weak) soEventUnitWrapper<ftEntryEventObserver>::~soEventUnitWrapper() {
    if (isValid())
        soEventSystem::getInstance()->getManager(m_managerID)->eraseUnit(m_eventID);
}
