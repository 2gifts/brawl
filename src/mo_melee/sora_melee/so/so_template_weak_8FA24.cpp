#define SO_INSTANCE_UNIT_LOCAL_TEMPLATE
#define SO_INSTANCE_UNIT_PTR_DTOR
#define SO_TEMPLATE_WEAK_8FA24
#include <so/event/so_event_system.h>
#include <so/templates/so_instance_manager_simple_impl.h>

typedef soInstanceUnit<soEventManager*> EvMgrUnit;
typedef soInstanceManagerSimple<soEventManager*, EvMgrUnit> EvMgrSimple;

template class soInstanceManagerFixedSimple<soEventManager*, EvMgrUnit, soArray<EvMgrUnit> >;
template class soInstanceManagerSimple<soEventManager*, EvMgrUnit>;

s16 soEventSystem::addManager(soEventManager& manager) {
    soEventManager* managerPtr = &manager;
    return m_instanceManager.add(managerPtr, -1);
}

void soEventSystem::eraseManager(s16 id) {
    m_instanceManager.erase(id);
}

#include <new>

typedef soArrayVector<EvMgrUnit, 500> EvMgrUnitVector;

// MATCH-ONLY: constructing a record and deleting the vector force their weak members into this unit.
#pragma dont_inline on
void tw8FA24_makeUnit(void* p) { new (p) EvMgrUnit(); }
void tw8FA24_deleteVector(EvMgrUnitVector* p) { delete p; }
#pragma dont_inline reset
