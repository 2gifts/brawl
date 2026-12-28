#define SO_INSTANCE_UNIT_LOCAL_TEMPLATE
#define SO_INSTANCE_MANAGER_FIXED_DTOR_DECLARED // MATCH-ONLY: see so_instance_manager.h.
#define SO_INSTANCE_UNIT_PTR_DTOR
#define SO_TEMPLATE_WEAK_8FA24
#include <so/event/so_event_system.h>
#include <so/event/so_event_manage_module_impl.h>
#include <so/templates/so_instance_manager_simple_impl.h>

// The null event manager getManager answers for an id that has none (a soEventManageModuleNull, so/null). It is
// declared through its base here: the null class needs the SO_NULL_UNIT form of the event interfaces.
extern soEventManageModule g_soEventManageModuleNull;

template <class T, class U>
soInstanceManagerSimpleEntity<T, U>::~soInstanceManagerSimpleEntity() { }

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
