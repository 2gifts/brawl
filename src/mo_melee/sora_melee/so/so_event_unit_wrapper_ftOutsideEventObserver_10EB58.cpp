#include <so/event/so_event_system.h>

class ftOutsideEventObserver;

// Stand-in for the wrapper: only the functions that live in this unit are defined here.
template <>
class soEventUnitWrapper<ftOutsideEventObserver> : public soEventUnit {
public:
    virtual ~soEventUnitWrapper();
    virtual s16 getEventId();

    s16 m_managerID;
    s16 m_eventID;
};

__declspec(weak) s16 soEventUnitWrapper<ftOutsideEventObserver>::getEventId() {
    return m_eventID;
}
