#pragma once

// The registration body of the animation command observer, for the units whose observer template keeps
// addObserverPrivate below the class (SO_EVENT_OBSERVER_PRIVATE_OUT_OF_CLASS).
// BYTES: the same body as the template's, already known where this header is included, so the event unit wrapper's
// type record (the dynamic_cast) of this observer is made at that point of the unit and not with the other observers'
// in the pending-template sweep: it is the first item of the StageObject unit's .data and follows StageObject's own
// record in the Weapon unit.

#include <so/anim/so_anim_cmd_event_presenter.h>
#include <so/event/so_event_presenter.h>
#include <so/event/so_event_system.h>

template <>
inline s16 soEventObserver<soAnimCmdEventObserver>::addObserverPrivate(s32 manageId, soAnimCmdEventObserver* obsvr, s8 p3) {
    soEventManager* evtMgr = soEventSystem::getInstance()->getManager(manageId);
    if (!evtMgr->getObserverCapacity(obsvr->m_unitID))
        return -1;
    soEventUnitWrapper<soAnimCmdEventObserver>* evt =
        dynamic_cast<soEventUnitWrapper<soAnimCmdEventObserver>*>(evtMgr->getEventUnit(obsvr->m_unitID));
    if (!evt)
        return -1;
    s16 res = evt->addObserverSub(obsvr, p3);
    return res;
}
