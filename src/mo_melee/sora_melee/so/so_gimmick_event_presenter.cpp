#define SO_EVENT_PRESENTER_MGR_FIRST
#include <so/so_gimmick_event_presenter.h>
#include <so/so_module_accesser.h>
#include <so/stageobject.h>

void soGimmickEventPresenter::presentEventGimmick(soGimmickEventArgs* args, soModuleAccesser* acc, int observerID) {
    args->m_sendID = m_sendID;
    soArrayVector<soGimmickEventObserver*, 12> observers;
    s32 count = getObserverList()->size();
    for (s32 i = 0; i < count; i++)
        observers.push(getObserverList()->atIndex(i));

    int task[2];
    task[0] = acc->getStageObject().getTaskId();
    task[1] = acc->getStageObject().m_taskCategory;
    if (observerID == -1) {
        for (s32 i = 0; i < count; i++) {
            int id = observers.at(i)->getObserverId();
            if (id != m_sendID)
                observers.at(i)->notifyEventGimmick(args, task);
        }
    } else {
        for (s32 i = 0; i < count; i++) {
            int id = observers.at(i)->getObserverId();
            if (id != m_sendID && id == observerID)
                observers.at(i)->notifyEventGimmick(args, task);
        }
    }
}

void soGimmickEventObserver::notifyEventGimmick(soGimmickEventArgs*, int*) { }
