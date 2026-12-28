// BYTES: expand the event unit and both one-element lists in the static initializer.
#define SO_LOG_EVENT_MANAGER_BUILDER
#define SO_EVENT_UNIT_WRAPPER_LOCAL_ID
#define SO_ARRAY_VECTOR_NATIVE
#define SO_EVENT_UNIT_IMPL_OUT_OF_CLASS
#define SO_EVENT_UNIT_WORK_AREA_DTOR_OWNER
#define SO_INSTANCE_MANAGER_SIMPLE_NATIVE
#define SO_INSTANCE_MANAGER_ADD_PLAIN_RECORD
#define SO_INSTANCE_UNIT_LOCAL_TEMPLATE
#define SO_INSTANCE_UNIT_PTR_DTOR
#define SO_INSTANCE_UNIT_DEFAULT_IN_CLASS

#include <so/event/so_log_event_presenter.h>
#include <so/templates/so_instance_manager_simple_impl.h>

soLogEventManager g_soLogEventManager;

inline soLogEventManager::~soLogEventManager() { }
