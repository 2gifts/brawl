#include <so/event/so_event_system.h>

class soDisposeInstanceEventObserver;

// Stand-in for the wrapper: only the functions that live in this unit are defined here.
template <>
class soEventUnitWrapper<soDisposeInstanceEventObserver> : public soEventUnit {
public:
    virtual ~soEventUnitWrapper();
    virtual s16 getEventId();

    s16 m_managerID;
    s16 m_eventID;
};

__declspec(weak) s16 soEventUnitWrapper<soDisposeInstanceEventObserver>::getEventId() {
    return m_eventID;
}
