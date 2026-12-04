#define SO_EVENT_UNIT_WRAPPER_LOCAL_ID
#define SO_DISPOSE_INSTANCE_MANAGER_BUILDER
#include <so/so_dispose_instance_manager.h>
#include <so/event/so_event_system.h>
#include <new>

void soDisposeInstanceManager::req(const soDisposeInstanceTerm& term) {
    m_terms.push(term);
}

bool soDisposeInstanceEventObserver::isObserv(u8) {
    return true;
}

void soDisposeInstanceEventObserver::notifyDrawDone() { }

typedef soEventUnitWithWorkArea<soDisposeInstanceEventObserver, 8> Unit;

// MATCH-ONLY: deleting the units and presenters forces their destructors into this unit.
void vela_AECD0_del_presenter(soEventPresenter<soDisposeInstanceEventObserver>* p) { delete p; }
void vela_AECD0_del_dpresenter(soDisposeInstanceEventPresenter* p) { delete p; }
void vela_AECD0_del_unit(Unit* p) { delete p; }
