// Local BrawlHeaders shadow: adds the (manageId, p2) constructor that soShadowModuleImpl's constructor inlines
// (unit id 9, then addObserver), like soStatusEventObserver's and soAnimCmdEventObserver's.
#pragma once

#include <StaticAssert.h>
#include <types.h>
#include <so/event/so_event_presenter.h>

class soModuleAccesser;

class soModelEventObserver : public soEventObserver<soModelEventObserver> {
public:
    soModelEventObserver(short unitID) : soEventObserver<soModelEventObserver>(unitID) {};
    soModelEventObserver(short manageId, s8 p2) : soEventObserver<soModelEventObserver>(0x9) { initialize(manageId, p2); }

// SO_OBSERVER_INTERFACES_NATIVE (opt-in, so_effect_module_impl): the observer interface as the original declares it, addObserver
// inline and the handlers pure, so the unit writes a weak copy of the vtable (the original's dead copies in .data).
#if defined(SO_OBSERVER_INTERFACES_NATIVE)
    virtual void addObserver(short param1, s8 param2) { addObserverSub(param1, this, param2); }
    virtual void notifyEventConstructInstance(bool, soModuleAccesser* moduleAccesser) { }
    virtual void notifyEventDestructInstance(soModuleAccesser* moduleAccesser) = 0;
#else
    virtual void addObserver(short param1, s8 param2);
    virtual void notifyEventConstructInstance(bool, soModuleAccesser* moduleAccesser);
    virtual void notifyEventDestructInstance(soModuleAccesser* moduleAccesser);
#endif
};
static_assert(sizeof(soModelEventObserver) == 12, "Class is wrong size!");
