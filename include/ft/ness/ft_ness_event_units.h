#pragma once

// Included by the article pool headers of Ness and Lucas, in the fighter units only (after wn/wn_module_accesser_builder.h).
// The teardown of PK Starstorm and of the Yo-Yo / Rope Snake calls these shared sora_melee destructors out of line (same
// pattern as ft/samus/ft_samus_event_units.h).
template <> class soEventUnitWithWorkArea<soAnimCmdEventObserver, 24> : public soEventUnitImpl<soAnimCmdEventObserver> {
    soInstanceManagerFullPropertyVector<soAnimCmdEventObserver*, 24> m_observerList;
public:
    soEventUnitWithWorkArea(s16 managerId, s16 eventId) : soEventUnitImpl<soAnimCmdEventObserver>(managerId, eventId) { }
    virtual ~soEventUnitWithWorkArea();
    virtual u32 getObserverNum() const { return m_observerList.size(); }
};
template <> class soEventUnitWithWorkArea<soModelEventObserver, 5> : public soEventUnitImpl<soModelEventObserver> {
    soInstanceManagerFullPropertyVector<soModelEventObserver*, 5> m_observerList;
public:
    soEventUnitWithWorkArea(s16 managerId, s16 eventId) : soEventUnitImpl<soModelEventObserver>(managerId, eventId) { }
    virtual ~soEventUnitWithWorkArea();
    virtual u32 getObserverNum() const { return m_observerList.size(); }
};
template <> class soEventUnitWithWorkArea<soCollisionShieldEventObserver, 1> : public soEventUnitImpl<soCollisionShieldEventObserver> {
    soInstanceManagerFullPropertyVector<soCollisionShieldEventObserver*, 1> m_observerList;
public:
    soEventUnitWithWorkArea(s16 managerId, s16 eventId) : soEventUnitImpl<soCollisionShieldEventObserver>(managerId, eventId) { }
    virtual ~soEventUnitWithWorkArea();
    virtual u32 getObserverNum() const { return m_observerList.size(); }
};
template <> class soEventUnitWithWorkArea<soTurnEventObserver, 6> : public soEventUnitImpl<soTurnEventObserver> {
    soInstanceManagerFullPropertyVector<soTurnEventObserver*, 6> m_observerList;
public:
    soEventUnitWithWorkArea(s16 managerId, s16 eventId) : soEventUnitImpl<soTurnEventObserver>(managerId, eventId) { }
    virtual ~soEventUnitWithWorkArea();
    virtual u32 getObserverNum() const { return m_observerList.size(); }
};
// The kinetic energy list of PK Starstorm holds two entries (as in wn/samus/wn_szerosuit_armor.h).
template <>
soArrayVector<soInstanceUnitFullProperty<soKineticEnergy*>, 2>::~soArrayVector();
