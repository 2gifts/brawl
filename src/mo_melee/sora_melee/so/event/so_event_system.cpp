#define SO_INSTANCE_UNIT_LOCAL_TEMPLATE
#define SO_INSTANCE_UNIT_PTR_DTOR // the records have a destructor: the system builds its array through __construct_array
// BYTES: a destructor declared on the managers' base, as every other class of the family has; without it getInstance builds
// the instance with other registers. An opt-in because the header has some 2,100 users.
#define SO_INSTANCE_MANAGER_FIXED_DTOR_DECLARED
// BYTES: this unit holds the original's only copies of the templates it uses. The switches below make their members come out
// where the original has them: the simple manager's after their first callers, the rest with the pending templates.
#define SO_INSTANCE_MANAGER_SIMPLE_NATIVE
#define SO_INSTANCE_MANAGER_SIMPLE_MEMBERS
#define SO_INSTANCE_MANAGER_SIMPLE_SEARCH_RECORD
#define SO_INSTANCE_MANAGER_SIMPLE_CONTAIN_IN_CLASS
#define SO_INSTANCE_MANAGER_SIMPLE_DTOR_PENDING
#define SO_ARRAY_VECTOR_NATIVE
#define SO_ARRAY_VECTOR_INLINE_DTOR
#include <types.h>
// BYTES: MWCC generates the pending template functions class by class, the last declared one first: the manager is declared
// ahead of the arrays, so its vtables come before theirs.
template <class T, class U> class soInstanceManagerSimpleEntity;
#include <so/event/so_event_system.h>
#include <so/event/so_event_manage_module_impl.h>

// The null event manager getManager answers for an id that has none (a soEventManageModuleNull, so/null). It is
// declared through its base here: the null class needs the SO_NULL_UNIT form of the event interfaces.
extern soEventManageModule g_soEventManageModuleNull;

// The registry of the event managers: the fighters, items and stage objects add theirs and look the others up by id.
soEventSystem* soEventSystem::getInstance() {
    static soEventSystem instance;
    return &instance;
}

soEventManager* soEventSystem::getManager(s32 id) {
    s32 index = m_instanceManager.m_fixedSimple.searchIndex(id);
    if (index < 0) {
        soEventManager& nullManager = g_soEventManageModuleNull;
        return &nullManager;
    }
    return m_instanceManager.atIndex(index);
}

// Registers a manager under the next free id and returns it, -1 when there is no room.
s16 soEventSystem::addManager(soEventManager& manager) {
    soEventManager* managerPtr = &manager;
    return m_instanceManager.add(managerPtr, -1);
}

void soEventSystem::eraseManager(s16 id) {
    m_instanceManager.erase(id);
}
