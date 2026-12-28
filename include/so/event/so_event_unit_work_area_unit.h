#pragma once
#include <so/event/so_event_system.h>

// MATCH-ONLY: sora_melee keeps the constructor, destructor and observer count of some event units in units of
// their own. Such a unit declares the event unit and the parts it is made of as explicit specializations over
// stand-in bases whose virtual members are defined nowhere in the unit: every vtable is then external, so the unit
// emits its own members alone, without vtables, thunks or weak members. A unit that holds both the constructor and
// the destructor cannot use this: the destructors of the parts would be emitted with the constructor.

// The first part of an instance manager: eleven entries, the observer count at the fifth.
struct soEventUnitWorkAreaUnitManager {
    virtual void entry0(); virtual void entry1(); virtual void entry2(); virtual void entry3();
    virtual u32 size() const;
    virtual void entry5(); virtual void entry6(); virtual void entry7(); virtual void entry8();
    virtual void entry9(); virtual void entry10();
    bool m_unk0;
    soEventUnitWorkAreaUnitManager(bool p1) : m_unk0(p1) { }
};
struct soEventUnitWorkAreaUnitPriority { virtual void entry0(); };
struct soEventUnitWorkAreaUnitAttribute { virtual void entry0(); };
struct soEventUnitWorkAreaUnitVector {
    virtual void entry0(); virtual void entry1(); virtual void entry2(); virtual void entry3();
    virtual void entry4(); virtual void entry5(); virtual void entry6(); virtual void entry7();
    virtual void entry8(); virtual void entry9(); virtual void entry10(); virtual void entry11();
    virtual void entry12(); virtual void entry13(); virtual void entry14(); virtual void entry15();
};
struct soEventUnitWorkAreaUnitCalc { virtual void entry0(); };

#define SO_EVENT_UNIT_WORK_AREA_UNIT_PARTS(T, C, VECTOR_DTOR, MANAGER_DTOR, WRAPPER_DTOR, IMPL_DTOR)                \
    /* The observer records are built and destroyed by members that live in other units. */                        \
    template <> class soInstanceUnitFullProperty<T*> {                                                              \
        u32 m_words[3];                                                                                             \
                                                                                                                    \
    public:                                                                                                         \
        soInstanceUnitFullProperty();                                                                               \
        ~soInstanceUnitFullProperty();                                                                              \
    };                                                                                                              \
    template <> class soArrayVector<soInstanceUnitFullProperty<T*>, C> : public soEventUnitWorkAreaUnitVector,      \
                                                                        public soEventUnitWorkAreaUnitCalc {       \
        s32 m_topIndex : sizeof(bit_width<C>) + 1;                                                                  \
        s32 m_lastIndex : sizeof(bit_width<C>) + 1;                                                                 \
        s32 m_size : sizeof(bit_width<C>) + 1;                                                                      \
        u32 m_isFull : 1;                                                                                           \
        soInstanceUnitFullProperty<T*> m_elements[C];                                                               \
                                                                                                                    \
    public:                                                                                                         \
        virtual void unitKey();                                                                                     \
        soArrayVector() : m_topIndex(0), m_lastIndex(0), m_size(0), m_isFull(false) { }                             \
        ~soArrayVector() VECTOR_DTOR                                                                               \
    };                                                                                                              \
    template <> class soInstanceManagerFullPropertyVector<T*, C> : public soEventUnitWorkAreaUnitManager,           \
                                                                  public soEventUnitWorkAreaUnitPriority,          \
                                                                  public soEventUnitWorkAreaUnitAttribute {        \
        soArrayVector<soInstanceUnitFullProperty<T*>, C> m_arrayVector;                                             \
        bool m_unk1;                                                                                                \
                                                                                                                    \
    public:                                                                                                         \
        virtual void unitKey();                                                                                     \
        soInstanceManagerFullPropertyVector() : soEventUnitWorkAreaUnitManager(false), m_unk1(false) { }            \
        ~soInstanceManagerFullPropertyVector() MANAGER_DTOR                                                        \
    };                                                                                                              \
    template <> class soEventUnitWrapper<T> {                                                                       \
    public:                                                                                                         \
        virtual void unitKey();                                                                                     \
        s16 m_managerID;                                                                                            \
        s16 m_eventID;                                                                                              \
        soEventUnitWrapper(s16 mgrId, s16 p2) : m_managerID(mgrId), m_eventID(p2) {                                 \
            if (mgrId != -1) {                                                                                      \
                s16 eid = soEventSystem::getInstance()->getManager(m_managerID)->addUnit(                           \
                    reinterpret_cast<soEventUnit*>(this));                                                          \
                if (eid > -1)                                                                                       \
                    m_eventID = eid;                                                                                \
            }                                                                                                       \
        }                                                                                                           \
        bool isValid() const { return m_managerID != -1; }                                                          \
        ~soEventUnitWrapper() WRAPPER_DTOR                                                                         \
    };                                                                                                              \
    struct soEventUnitWorkAreaUnitImpl : public soEventUnitWrapper<T> {                                             \
        virtual void unitKey1();                                                                                    \
        void* m_observerListPtr;                                                                                    \
        soEventUnitWorkAreaUnitImpl(s16 mgrId, s16 p2, void* list)                                                  \
            : soEventUnitWrapper<T>(mgrId, p2), m_observerListPtr(list) { }                                         \
        ~soEventUnitWorkAreaUnitImpl() IMPL_DTOR                                                                   \
    };                                                                                                              \
    template <> class soEventUnitWithWorkArea<T, C> : public soEventUnitWorkAreaUnitImpl {                          \
        soInstanceManagerFullPropertyVector<T*, C> m_observerList;                                                  \
                                                                                                                    \
    public:                                                                                                         \
        virtual void unitKey2();                                                                                    \
        soEventUnitWithWorkArea(s16 mgrId, s16 p2);                                                                 \
        virtual ~soEventUnitWithWorkArea();                                                                         \
        virtual u32 getObserverNum() const;                                                                         \
    }

// A unit with the constructor: the destructors of the parts are only declared. If they were inline here, the
// compiler would emit them next to the constructor.
#define SO_EVENT_UNIT_WORK_AREA_UNIT(T, C) SO_EVENT_UNIT_WORK_AREA_UNIT_PARTS(T, C, ;, ;, ;, ;)

// A unit with the destructor alone: the destructors of the parts are inline and not virtual, so they are folded
// into the event unit's destructor and are not emitted on their own.
#define SO_EVENT_UNIT_WORK_AREA_DTOR_UNIT(T, C)                                                                     \
    SO_EVENT_UNIT_WORK_AREA_UNIT_PARTS(                                                                             \
        T, C, { }, { },                                                                                             \
        { if (isValid()) soEventSystem::getInstance()->getManager(m_managerID)->eraseUnit(m_eventID); }, { })
