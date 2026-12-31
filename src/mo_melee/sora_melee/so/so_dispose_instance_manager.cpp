#define SO_DISPOSE_INSTANCE_MANAGER_BUILDER
// BYTES: this unit holds the original's only copies of the templates it uses. The switches below put their members where
// the original generates them (native declaration order, and definitions below the class where it has them).
#define SO_EVENT_UNIT_WRAPPER_DTOR_BELOW_CLASS
#define SO_EVENT_UNIT_WORK_AREA_DTOR_OWNER
#define SO_EVENT_UNIT_IMPL_OUT_OF_CLASS
#define SO_INSTANCE_MANAGER_VECTOR_OWNER
#define SO_INSTANCE_MANAGER_SIMPLE_NATIVE
#define SO_INSTANCE_MANAGER_SIMPLE_DTOR_PENDING
#define SO_INSTANCE_MANAGER_SIMPLE_IS_CONTAIN
#define SO_ARRAY_VECTOR_NATIVE
#define SO_INSTANCE_UNIT_LOCAL_TEMPLATE
#define SO_INSTANCE_UNIT_DEFAULT_IN_CLASS
#define SO_INSTANCE_UNIT_PTR_DTOR // the event unit records have a destructor: the manager builds the array through __construct_array
#define SO_PRESENTER_CTOR_PARAM_ID
#define SO_EVENT_PRESENTER_MGR_FIRST
// MATCH-ONLY: a declared destructor on the fixed instance manager gives create() the original registers.
#define SO_INSTANCE_MANAGER_FIXED_DTOR_DECLARED
#include <types.h>
// BYTES: MWCC generates the pending template functions class by class, the last declared one first. These declarations
// give the original order: the event unit, the instance managers, the arrays and their bases.
template <class T, class U> class soInstanceManagerSimpleEntity;
template <class T> class soArrayFixed;
template <class T> class soArrayVectorAbstract;
template <class T, s32 C> class soArrayVector;
template <typename T> class soEventUnitWrapper;
template <typename T> class soInstanceUnitFullProperty;
template <typename T> class soEventUnitImpl;
template <class T, u32 C> class soInstanceManagerFullPropertyVector;
template <typename T, s32 C> class soEventUnitWithWorkArea;
#include <so/so_dispose_instance_manager.h>
#include <so/event/so_event_system.h>
#include <nw4r/g3d/g3d_obj.h>
#include <new>

void soDisposeInstanceManager::create() {
    g_soDisposeInstanceManager = new (Heaps::System) soDisposeInstanceManager;
}

void soDisposeInstanceManager::req(const soDisposeInstanceTerm& term) {
    m_terms.push(term);
}

// The original calls at() through the array's base type.
// MATCH-ONLY: the lookup as its own inline keeps the original's register order in notifyDrawDone.
static inline soDisposeInstanceTerm& getTerm(soArray<soDisposeInstanceTerm>& terms, s32 i) {
    return terms.at(i);
}

void soDisposeInstanceManager::notifyDrawDone() {
    s32 num = m_terms.size();
    for (s32 i = 0; i < num; i++) {
        soDisposeInstanceTerm& term = getTerm(m_terms, i);
        term.unk0->Destroy();
        m_presenter.notifyEventDisposeInstance(term);
    }
    m_terms.clear();
    m_presenter.notifyEventDrawDone();
}

bool soDisposeInstanceEventObserver::isObserv(u8) {
    return true;
}

void soDisposeInstanceEventObserver::notifyDrawDone() { }
