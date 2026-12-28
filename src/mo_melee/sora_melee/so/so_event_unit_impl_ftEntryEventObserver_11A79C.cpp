#include <so/event/so_event_system.h>

class ftEntryEventObserver;

// MATCH-ONLY: stand-ins whose first virtual is defined nowhere here, so the vtables stay external and the unit
// emits the event unit destructor alone.
template <>
class soEventUnitWrapper<ftEntryEventObserver> {
public:
    virtual void unitKey();
    s16 m_managerID;
    s16 m_eventID;
    bool isValid() const { return m_managerID != -1; }
    virtual ~soEventUnitWrapper() {
        if (isValid())
            soEventSystem::getInstance()->getManager(m_managerID)->eraseUnit(m_eventID);
    }
};

template <>
class soEventUnitImpl<ftEntryEventObserver> : public soEventUnitWrapper<ftEntryEventObserver> {
public:
    virtual void unitKey1();
    void* m_observerListPtr;
    virtual ~soEventUnitImpl();
};

__declspec(weak) soEventUnitImpl<ftEntryEventObserver>::~soEventUnitImpl() { }
