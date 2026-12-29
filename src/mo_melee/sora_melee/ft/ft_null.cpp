#define SO_NULL_UNIT
#define SO_INSTANCE_UNIT_LOCAL_TEMPLATE
#define SO_INSTANCE_UNIT_EXTERNAL_FULL_PROPERTY_DTOR
#define SO_ATTRIBUTE_FLAG_TRIVIAL_DTOR
#define SO_INSTANCE_UNIT_EXTERNAL_FULL_PROPERTY_CTOR
#include <so/event/so_event_presenter.h>

// The shared lists returned by presenters with no fighter observers.
class ftOutsideEventObserver;
class ftEntryEventObserver;

// BYTES: explicit specializations keep both lists and their construction guards in the same pool.
template <>
soInstanceManagerFullPropertyNull<ftOutsideEventObserver*> soEventPresenter<ftOutsideEventObserver>::g_nullObserverList;
template <>
soInstanceManagerFullPropertyNull<ftEntryEventObserver*> soEventPresenter<ftEntryEventObserver>::g_nullObserverList;
