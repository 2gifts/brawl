#define SO_PRESENTER_CTOR_CHECKED_LOOKUP
#define SO_LOG_EVENT_PRESENTER_FULL
#define SO_ARRAY_VECTOR_NATIVE
#include <so/event/so_log_event_presenter.h>
#include <gf/gf_task.h>
#include <gf/gf_heap_manager.h>
#include <so/so_array.h>
#include <so/so_module_accesser.h>
#include <so/stageobject.h>
#include <new>
#include <so/so_null.h>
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

class soCutInManager : public soNull, public gfTask {
public:
    static void create();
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

inline soCutInManager::soCutInManager()
    : gfTask("soCutInManager", Category_None, 0, 0, true), m_cutInTaskId(-1), m_moduleAccesser(0), m_transactor(0),
      m_unk8C(false), m_isEnd(false), m_isPlay(false) {
    reset();
}

void soCutInManager::create() {
    if (lbl_27_bss_2CC8 == NULL) {
        lbl_27_bss_2CC8 = new (Heaps::System) soCutInManager();
    }
}

soCutInManager::~soCutInManager() {
    reset();
}


extern grCollisionManager* lbl_805A0360;
extern const char* lbl_27_data_18698[2];

// HYPOTHESIS: an inline shared by processBegin and processEnd: the two drop-item operators (named in lbl_27_data_18698)
// keep running or stop with the cut-in.
static inline void setDropItemOperatorPaused(bool paused) {
    gfTaskScheduler* scheduler = gfTaskScheduler::getInstance();
    for (int i = 0; i < 2; i++) {
        gfTask* task = scheduler->getTask(lbl_27_data_18698[i]);
        if (task != NULL) {
            task->setPaused(paused);
        }
    }
}

void soCutInManager::processBegin() {
    bool exists = m_cutInTaskId == -1 ? false : getTask(m_cutInTaskId) != NULL;
    if (!exists) {
        if (m_isPlay) {
            m_isEnd = true;
        }
    }
    if (m_isEnd) {
        if (soSlow::getInstance()->isAdjust() == true) {
            gfTaskScheduler::getInstance()->setPauseCategory(static_cast<gfTask::Category>(0xB), false);
            gfTaskScheduler::getInstance()->setPauseCategory(static_cast<gfTask::Category>(0xA), false);
            gfTaskScheduler::getInstance()->setPauseCategory(static_cast<gfTask::Category>(0xC), false);
            gfTaskScheduler::getInstance()->setPauseCategory(static_cast<gfTask::Category>(0x6), false);
            gfTaskScheduler::getInstance()->setPauseCategory(static_cast<gfTask::Category>(0x21), false);
            gfTaskScheduler::getInstance()->setPauseCategory(static_cast<gfTask::Category>(0x9), false);
            gfTaskScheduler::getInstance()->setPauseCategory(static_cast<gfTask::Category>(0xE), false);
            gfTaskScheduler::getInstance()->setPauseCategory(static_cast<gfTask::Category>(0xF), false);
            lbl_8059FF90->m_unk74 = 0;
            lbl_805A0360->unk41 = 0;
            if (g_Stage != NULL) {
                g_Stage->restoreMotionRatio(&m_motionRatio);
            }
            setDropItemOperatorPaused(false);
            reset();
        }
    }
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

void soCutInManager::processEnd() {
    bool exists = m_cutInTaskId == -1 ? false : getTask(m_cutInTaskId) != NULL;
    if (!exists) {
        if (m_isPlay) {
            m_isEnd = true;
        }
    } else if (m_unk8C) {
        if (soSlow::getInstance()->isAdjust() == true) {
            gfTaskScheduler::getInstance()->setPauseCategory(static_cast<gfTask::Category>(0xB), true);
            gfTaskScheduler::getInstance()->setPauseCategory(static_cast<gfTask::Category>(0xA), true);
            gfTaskScheduler::getInstance()->setPauseCategory(static_cast<gfTask::Category>(0xC), true);
            gfTaskScheduler::getInstance()->setPauseCategory(static_cast<gfTask::Category>(0x6), true);
            gfTaskScheduler::getInstance()->setPauseCategory(static_cast<gfTask::Category>(0x21), true);
            gfTaskScheduler::getInstance()->setPauseCategory(static_cast<gfTask::Category>(0x9), true);
            gfTaskScheduler::getInstance()->setPauseCategory(static_cast<gfTask::Category>(0xE), true);
            gfTaskScheduler::getInstance()->setPauseCategory(static_cast<gfTask::Category>(0xF), true);
            lbl_8059FF90->m_unk74 = 1;
            lbl_805A0360->unk41 = 1;
            if (g_Stage != NULL) {
                g_Stage->saveMotionRatio(&m_motionRatio);
                g_Stage->setMotionRatio(0.0f, 0.0f);
            }
            setDropItemOperatorPaused(true);
            m_unk8C = false;
            m_isPlay = true;
        }
    }
}
