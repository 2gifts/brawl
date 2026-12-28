#pragma force_active off
#include <so/event/so_event_system.h>

class soArticleEventObserver;
template <class T>
class soEventObserver;

// MATCH-ONLY: stand-ins give the compiler the class shape; their first virtual is defined nowhere, so vtables stay external.
template <>
class soEventObserver<soArticleEventObserver> {
public:
    virtual void addObserver(s16 manageId, s8 sendId);
    s16 m_manageID;
    s16 m_unitID;
    s16 m_sendID;

    soEventObserver(s16 unitID) {
        m_manageID = -1;
        m_unitID = unitID;
        m_sendID = -1;
    }
};

class soArticleEventObserver : public soEventObserver<soArticleEventObserver> {
public:
    virtual void addObserver(s16 manageId, s8 sendId);
    soArticleEventObserver();
};

soArticleEventObserver::soArticleEventObserver() : soEventObserver<soArticleEventObserver>(11) {
    addObserver(-1, -1);
}
