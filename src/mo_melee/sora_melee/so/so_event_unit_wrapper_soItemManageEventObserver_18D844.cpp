#include <so/event/so_event_system.h>

class soItemManageEventObserver;

// Stand-in for the wrapper: only the functions that live in this unit are defined here.
template <>
class soEventUnitWrapper<soItemManageEventObserver> : public soEventUnit {
public:
    // Declared first and defined nowhere, so the table stays outside this unit.
    virtual void unitKey();
    virtual s16 getEventId();
    virtual ~soEventUnitWrapper();

    bool isValid() const { return m_managerID != -1; }

    s16 m_managerID;
    s16 m_eventID;
};

__declspec(weak) soEventUnitWrapper<soItemManageEventObserver>::~soEventUnitWrapper() {
    if (isValid())
        soEventSystem::getInstance()->getManager(m_managerID)->eraseUnit(m_eventID);
}

__declspec(weak) s16 soEventUnitWrapper<soItemManageEventObserver>::getEventId() {
    return m_eventID;
}
