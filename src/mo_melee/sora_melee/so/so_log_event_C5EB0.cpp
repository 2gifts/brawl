#define SO_LOG_EVENT_PRESENTER_FULL
#define SO_ARRAY_VECTOR_NATIVE
#include <so/event/so_log_event_presenter.h>
#include <gf/gf_task.h>
#include <gf/gf_heap_manager.h>
#include <so/so_array.h>
#include <so/so_module_accesser.h>
#include <so/stageobject.h>
#include <new>
#include <so/so_slow.h>
#include <gf/gf_task_scheduler.h>
#include <gf/gf_area_manager.h>
#include <gr/collision/gr_collision_manager.h>
#include <st/stage.h>

inline soLogEventPresenter::soLogEventPresenter()
    : soEventPresenter<soLogEventObserver>(g_soLogEventManager.m_module.getManageId(), 0, soEventPresenterLocalStore) { }

soLogEventPresenter lbl_27_bss_2CBC;

void soLogEventPresenter::notifyLogEventCollisionHit(float damage, int attackerTaskId, int defenderId, int unk) {
    soInstanceManagerFullProperty<soLogEventObserver*>* observerList = getObserverList();
    int count = observerList->size();
    for (int i = 0; i < count; i++) {
        observerList->atIndex(i)->notifyLogEventCollisionHit(damage, attackerTaskId, defenderId, unk);
    }
}

void soLogEventObserver::notifyLogEventCollisionHit(float, int, int, int) { }

void soLogEventPresenter::notifyLogEventGroundDamage(float damage, StageObject* stageObject) {
    soInstanceManagerFullProperty<soLogEventObserver*>* observerList = getObserverList();
    int count = observerList->size();
    for (int i = 0; i < count; i++) {
        observerList->atIndex(i)->notifyLogEventGroundDamage(damage, stageObject);
    }
}

void soLogEventObserver::notifyLogEventGroundDamage(float, StageObject*) { }

void soLogEventPresenter::notifyLogEventDead(int entryId1, int entryId2, int unk1, int unk2) {
    soInstanceManagerFullProperty<soLogEventObserver*>* observerList = getObserverList();
    int count = observerList->size();
    for (int i = 0; i < count; i++) {
        observerList->atIndex(i)->notifyLogEventDead(entryId1, entryId2, unk1, unk2);
    }
}

void soLogEventObserver::notifyLogEventDead(int, int, int, int) { }


// ---- soCutInManager ----
class soModuleAccesser;
class soCutInTransactor {
public:
    virtual ~soCutInTransactor() { }
    virtual bool processUpdate(soModuleAccesser* moduleAccesser) = 0;
};

class soCutInManagerBase {
public:
    virtual ~soCutInManagerBase() { }
};

class soCutInManager : public gfTask, public soCutInManagerBase {
public:
    static soCutInManager* create();
    soCutInManager();
    virtual ~soCutInManager();
    virtual void processBegin();
    virtual void processUpdate();
    virtual void processEnd();
    void requestStart(soModuleAccesser* moduleAccesser, soCutInTransactor* transactor);
    void requestEnd();
    int getTaskId(int index);
    void addTask(int taskId);
    int getTaskNum();
    bool isPlay();
    void reset();

    u32 m_cutInTaskId;
    soModuleAccesser* m_moduleAccesser;
    soCutInTransactor* m_transactor;
    soArrayVector<u32, 8> m_taskIds;
    MotionRatioBlend m_motionRatio;
    bool m_unk8C;
    bool m_isEnd;
    bool m_isPlay;
};


soCutInManager* lbl_27_bss_2CC8;

inline void soCutInManager::reset() {
    m_cutInTaskId = -1;
    m_moduleAccesser = 0;
    m_transactor = 0;
    m_taskIds.clear();
    m_isEnd = false;
    m_isPlay = false;
    m_motionRatio.m_target = 1.0f;
    m_motionRatio.m_start = 1.0f;
    m_motionRatio.m_endFrame = 0.0f;
    m_motionRatio.m_frame = 0.0f;
}

void soCutInManager::requestStart(soModuleAccesser* moduleAccesser, soCutInTransactor* transactor) {
    if (!m_isPlay) {
        m_cutInTaskId = moduleAccesser->m_stageObject->m_taskId;
        m_moduleAccesser = moduleAccesser;
        m_transactor = transactor;
        m_unk8C = true;
    }
}

void soCutInManager::requestEnd() {
    if (m_isPlay) {
        m_isEnd = true;
    }
}

int soCutInManager::getTaskId(int index) {
    return static_cast<const soArrayVector<u32, 8>&>(m_taskIds).at(index);
}

void soCutInManager::addTask(int taskId) {
    m_taskIds.push(taskId);
}

int soCutInManager::getTaskNum() {
    return m_taskIds.size();
}

bool soCutInManager::isPlay() {
    return m_isPlay;
}

void soCutInManager::processUpdate() {
    bool exists = m_cutInTaskId == -1 ? false : getTask(m_cutInTaskId) != NULL;
    if (!exists) {
        if (m_isPlay) {
            m_isEnd = true;
        }
    } else if (m_isPlay && m_transactor != 0) {
        if (soSlow::getInstance()->isAdjust() == true) {
            m_isEnd = m_transactor->processUpdate(m_moduleAccesser);
        }
    }
}
