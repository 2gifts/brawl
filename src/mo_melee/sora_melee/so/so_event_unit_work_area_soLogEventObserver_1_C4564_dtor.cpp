#pragma force_active off
#include <so/so_array.h>
#include <so/event/so_event_system.h>

class soLogEventObserver;

// MATCH-ONLY: stand-ins give the compiler the class shape; their first virtual is defined nowhere, so vtables stay external.
template <>
class soInstanceUnitFullProperty<soLogEventObserver*> {
    u32 m_words[3];

public:
    soInstanceUnitFullProperty();
    ~soInstanceUnitFullProperty();
};

template <>
class soEventUnitWrapper<soLogEventObserver> {
public:
    virtual void unitKey();
    s16 m_managerID;
    s16 m_eventID;
    bool isValid() const { return m_managerID != -1; }
    virtual ~soEventUnitWrapper() {
        s16 managerId = m_managerID;
        if (managerId != -1)
            soEventSystem::getInstance()->getManager(managerId)->eraseUnit(m_eventID);
    }
};

struct VelaVector {
    u32 m_words[3];
    soInstanceUnitFullProperty<soLogEventObserver*> m_elements[1];
    ~VelaVector() { }
};
struct VelaList {
    u32 m_words[4];
    VelaVector m_vector;
    ~VelaList() { }
};

struct VelaImpl : public soEventUnitWrapper<soLogEventObserver> {
    u32 m_observerListPtr;
    ~VelaImpl() { }
};

template <>
class soEventUnitWithWorkArea<soLogEventObserver, 1> : public VelaImpl {
    VelaList m_observerList;

public:
    virtual void unitKey2();
    virtual ~soEventUnitWithWorkArea();
};

soEventUnitWithWorkArea<soLogEventObserver, 1>::~soEventUnitWithWorkArea() { }
