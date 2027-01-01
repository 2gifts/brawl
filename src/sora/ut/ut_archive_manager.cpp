#include <string.h>
#include <cstring>
#include <gf/gf_archive.h>
#include <gf/gf_archive_db.h>
#include <memory.h>
#include <revolution/OS/OSError.h>
#include <sr/sr_common.h>
#include <types.h>
#include <ut/ut_archive_manager.h>
#include <ut/ut_list.h>
#include <ut/ut_relocate.h>

// BYTES: gfArchive::readFileRequest called raw; reqLoad passes its int size straight into the bool parameter,
// and the member call adds a normalization the original does not have.
extern "C" u32 readFileRequest__9gfArchiveFPCcQ25Heaps8HeapTypeibQ25Heaps8HeapType(gfArchive* archive, const char* path, Heaps::HeapType heap, int offset, int size, u32 id);

extern "C" {
// HYPOTHESIS: unnamed gfArchive entry points (map: gfArchive __ct/getName/getPath/readFile/
// readFileRequest/cancelRequest/isCanceled/getReturnStatus/isExistEffect); types from register use.
u32 fn_80014ED4(gfArchive* archive, const char* path, Heaps::HeapType heap, int offset);
// gfArchive::cancelRequest; the member of gf_archive.h returns bool, the callers here test a whole word.
u32 cancelRequest__9gfArchiveFv(gfArchive* archive);
}

utArchiveManager::utArchiveManager(u32 taskCount) : m_database(nullptr), m_taskCount(taskCount) {
    m_freeList.m_head = m_freeList.m_tail = nullptr;
    m_freeList.m_length = 0;
    m_loadingList.m_head = m_loadingList.m_tail = nullptr;
    m_loadingList.m_length = 0;
    m_loadedList.m_head = m_loadedList.m_tail = nullptr;
    m_loadedList.m_length = 0;
    m_removeList.m_head = m_removeList.m_tail = nullptr;
    m_removeList.m_length = 0;
    m_cancelList.m_head = m_cancelList.m_tail = nullptr;
    m_cancelList.m_length = 0;
    m_database = gfArchiveDatabase::create(taskCount, Heaps::System);
    m_tasks = new (Heaps::System) LoadTask[taskCount];
    for (u32 i = 0; i < taskCount; i++) {
        m_tasks[i].clear();
        m_freeList.addTail(&m_tasks[i]);
    }
}

// BYTES: this report precedes the request error even though releaseTask is inline.
static char s_releaseMessage[] = "already release %d \n";

// HYPOTHESIS: inline task release (no out-of-line copy exists); it unlinks the task, drops the
// database reference and returns the task to the free list.
inline void utArchiveManager::releaseTask(LoadTask* task) {
    if (m_removeList.isExistNode(task) != -1) {
        m_removeList.remove(task);
    }
    if (m_loadedList.isExistNode(task) != -1) {
        m_loadedList.remove(task);
    }
    if (m_loadingList.isExistNode(task) != -1) {
        m_loadingList.remove(task);
    }
    if (m_cancelList.isExistNode(task) != -1) {
        m_cancelList.remove(task);
    }
    if (task->m_archive->m_refCount <= 0) {
        OSReport(s_releaseMessage, task->m_archive->m_archiveFilePath);
    }
    m_database->release(task->m_resourceId);
    task->clear();
    m_freeList.addTail(task);
}

// BYTES: passing the removal list node through this helper keeps the first task
// in the original register while the archive database drops its reference.
static inline void releaseRemovedTask(utArchiveManager* manager, utListNode* node) {
    utArchiveManager::LoadTask* task = static_cast<utArchiveManager::LoadTask*>(node);
    manager->releaseTask(task);
}

utArchiveManager::~utArchiveManager() {
    while (m_removeList.m_length != 0) {
        releaseRemovedTask(this, m_removeList.getNode(0));
    }
    // BUG: the original checks the loading list but takes the node from the loaded list.
    while (m_loadingList.m_length != 0) {
        releaseTask(static_cast<LoadTask*>(m_loadedList.getNode(0)));
    }
    while (m_loadedList.m_length != 0) {
        releaseTask(static_cast<LoadTask*>(m_loadedList.getNode(0)));
    }
    while (m_cancelList.m_length != 0) {
        releaseTask(static_cast<LoadTask*>(m_cancelList.getNode(0)));
    }
    delete[] m_tasks;
    m_tasks = nullptr;
    delete m_database;
    m_database = nullptr;
}

// BYTES: getName and getPath return MSL strings in caller storage. The right
// operand's long-string flag stays live across strcmp and its cleanup.
// Calling c_str() on both temporaries reloads that flag after the comparison.
struct ArchivePathPart {
    u32 flags;
    u32 length;
    char* data;

    bool isLong() const { return flags >> 31; }
    const char* localData() const { return reinterpret_cast<const char*>(this) + 1; }
};

extern "C" void getName__9gfArchiveFPCc(ArchivePathPart*, const char*);
extern "C" void getPath__9gfArchiveFPCc(ArchivePathPart*, const char*);

static inline bool compareAndFree(ArchivePathPart& stored, ArchivePathPart& requested) {
    bool longRequest = requested.isLong();
    const char* rhs = !longRequest ? requested.localData() : requested.data;
    const char* lhs = !stored.isLong() ? stored.localData() : stored.data;
    bool equal = strcmp(lhs, rhs) == 0;
    if (longRequest) {
        ::operator delete(requested.data);
    }
    if (stored.isLong()) {
        ::operator delete(stored.data);
    }
    return equal;
}

// BYTES: keep the path lookup out of line and both comparisons inside the loop.
#pragma push
#pragma opt_loop_invariants off
#pragma auto_inline off
utArchiveManager::LoadTask* utArchiveManager::isExist(utList* list, const char* path) {
    for (utListNode* node = list->getNode(0); node; node = node->m_next) {
        LoadTask* task = static_cast<LoadTask*>(node);
        ArchivePathPart storedName, requestedName;
        getName__9gfArchiveFPCc(&storedName, task->m_archive->m_archiveFilePath);
        getName__9gfArchiveFPCc(&requestedName, path);
        if (compareAndFree(storedName, requestedName)) {
            ArchivePathPart storedPath, requestedPath;
            getPath__9gfArchiveFPCc(&storedPath, task->m_archive->m_archiveFilePath);
            getPath__9gfArchiveFPCc(&requestedPath, path);
            if (compareAndFree(storedPath, requestedPath)) {
                return task;
            }
        }
    }
    return nullptr;
}
#pragma pop

u32 utArchiveManager::reqLoad(const char* path, Heaps::HeapType heap, u32 mode, int offset, int size, u32 id,
                              utArchiveEventObserver* observer, bool async) {
    LoadTask* source = nullptr;
    LoadTask* found = nullptr;
    if (path != nullptr) {
        found = isExist(&m_loadedList, path);
        if (found == nullptr) {
            found = isExist(&m_loadingList, path);
        }
    }
    if (found != nullptr) {
        if (mode == 1) {
            source = found;
        } else {
            found->m_refCount++;
            return found->m_resourceId;
        }
    }
    LoadTask* const& task = static_cast<LoadTask*>(m_freeList.getNode(0));
    if (task != nullptr) {
        m_freeList.remove(task);
        u32 result;
        u32 sourceId = 0xFFFF;
        task->init();
        result = 0;
        gfArchive* archive;
        if (source == nullptr) {
            archive = new (heap) gfArchive();
            if (strstr(path, ".lst") == nullptr) {
                if (async == true) {
                    result = readFileRequest__9gfArchiveFPCcQ25Heaps8HeapTypeibQ25Heaps8HeapType(archive, path, heap, offset, size, id);
                } else {
                    result = fn_80014ED4(archive, path, heap, offset);
                }
            }
        } else {
            gfArchive* copy = new (heap) gfArchive(heap, source->m_archive);
            sourceId = source->m_resourceId;
            archive = copy;
            result = 1;
        }
        if (result == 1) {
            task->m_resourceId = m_database->add(archive, true);
            task->m_archive = archive;
            task->m_sourceId = sourceId;
            if (async == true) {
                m_loadingList.addTail(task);
            } else {
                m_loadedList.addTail(task);
            }
        } else {
            OSReport("#failed utArchiveManager::reqLoad [%s] \n", path);
            delete archive;
            return 0xFFFF;
        }
        return task->m_resourceId;
    }
    return 0xFFFF;
}

inline utArchiveManager::LoadTask* utArchiveManager::getTask(gfArchive* archive) {
    if (archive != nullptr) {
        for (u32 i = 0; i < m_taskCount; i++) {
            LoadTask* task = &m_tasks[i];
            if (task->m_resourceId != 0xFFFF) {
                gfArchive* other = m_database->get(task->m_resourceId);
                if (other != nullptr) {
                    if (other == archive) {
                        return task;
                    }
                } else {
                    return nullptr;
                }
            }
        }
    }
    return nullptr;
}

// HYPOTHESIS: utArchiveManager::addNoManageArchive(gfArchive*); em_manager.cpp still calls it by this name.
static inline utArchiveManager::LoadTask* utFree(utArchiveManager* manager) {
    return static_cast<utArchiveManager::LoadTask*>(manager->m_freeList.getNode(0));
}
extern "C" u32 fn_800455E0(utArchiveManager* manager, gfArchive* archive) {
    utArchiveManager::LoadTask* found = manager->getTask(archive);
    if (found != nullptr) {
        found->m_refCount++;
        return found->m_resourceId;
    }
    utArchiveManager::LoadTask* task = utFree(manager);
    if (task != nullptr) {
        manager->m_freeList.remove(task);
        task->init();
        task->m_resourceId = manager->m_database->add(archive, false);
        task->m_archive = archive;
        manager->m_loadedList.addTail(task);
        return task->m_resourceId;
    }
    return 0xFFFF;
}

u32 utArchiveManager::addNoManageArchive(void* data, int size, Heaps::HeapType heap) {
    LoadTask* task = utFree(this);
    if (task != nullptr) {
        m_freeList.remove(task);
        gfArchive* archive = new (heap) gfArchive();
        archive->setFileImage(data, size, heap);
        task->init();
        task->m_resourceId = m_database->add(archive, false);
        task->m_archive = archive;
        m_loadedList.addTail(task);
        return task->m_resourceId;
    }
    return 0xFFFF;
}

// HYPOTHESIS: the next task of the list that the task is in.
static inline utArchiveManager::LoadTask* getNextTask(utArchiveManager::LoadTask* task) {
    return static_cast<utArchiveManager::LoadTask*>(task->m_next);
}

// HYPOTHESIS: inline lookup of a copy task that still waits for its source archive.
inline utArchiveManager::LoadTask* utArchiveManager::getWaitingCopy(utList* list, u32 sourceId) {
    for (utArchiveManager::LoadTask* task = static_cast<utArchiveManager::LoadTask*>(list->getNode(0));
         task != nullptr; task = getNextTask(task)) {
        if (task->m_sourceId == sourceId && !task->m_archive->unk9) {
            return task;
        }
    }
    return nullptr;
}

// HYPOTHESIS: inline reference drop shared by unload and process.
inline void utArchiveManager::unloadTask(LoadTask* task) {
    if (task->m_refCount != 0) {
        if (--task->m_refCount == 0) {
            if (m_loadingList.isExistNode(task) != -1 && !task->m_archive->unk9) {
                m_loadingList.remove(task);
                m_removeList.addTail(task);
            } else {
                releaseTask(task);
            }
        }
    } else {
        releaseTask(task);
    }
}

// HYPOTHESIS: names; the result an observer is told: 1 when the read ended without an error, 2 otherwise.
enum { Notify_Done = 1, Notify_Failed = 2 };

void utArchiveManager::process() {
    {
    LoadTask* next;
    LoadTask* task = static_cast<LoadTask*>(m_loadingList.m_head);
    while (task != nullptr) {
        next = getNextTask(task);
        if (task->m_archive->unk9 == true) {
            s32 status = task->m_archive->getReturnStatus();
            task->m_observer->notifyComp(task->m_resourceId, status == 0 ? Notify_Done : Notify_Failed);
            task->m_sourceId = 0xFFFF;
            m_loadingList.remove(task);
            m_loadedList.addTail(task);
        }
        task = next;
    }
    }

    {
    LoadTask* next;
    LoadTask* task = static_cast<LoadTask*>(m_removeList.m_head);
    while (task != nullptr) {
        next = getNextTask(task);
        bool waiting = false;
        if (getWaitingCopy(&m_loadingList, task->m_resourceId) != nullptr ||
            getWaitingCopy(&m_removeList, task->m_resourceId) != nullptr) {
            waiting = true;
        }
        if (!waiting && task->m_archive->unk9 == true) {
            unloadTask(task);
        }
        task = next;
    }
    }

    {
    LoadTask* task = static_cast<LoadTask*>(m_cancelList.m_head);
    while (task != nullptr) {
        LoadTask* next = getNextTask(task);
        if (task->m_archive->unk9 == true || task->m_archive->isCanceled() == 1) {
            releaseTask(task);
        }
        task = next;
    }
    }
}

// HYPOTHESIS: inline lookup of a list's task by resource id.
inline utArchiveManager::LoadTask* utArchiveManager::getListTask(utList* list, u32 resourceId) {
    if (resourceId != 0xFFFF) {
        for (utArchiveManager::LoadTask* task = static_cast<utArchiveManager::LoadTask*>(list->getNode(0));
             task != nullptr; task = static_cast<utArchiveManager::LoadTask*>(task->m_next)) {
            if (task->m_resourceId == resourceId) {
                return task;
            }
        }
    }
    return nullptr;
}

s32 utArchiveManager::getLoadResult(u32 resourceId, s32* status) {
    if (resourceId != 0xFFFF) {
        utArchiveManager::LoadTask* task = getListTask(&m_loadedList, resourceId);
        if (task != nullptr) {
            s32 result = task->m_archive->getReturnStatus();
            if (status != nullptr) {
                *status = result;
            }
            s32 ret = 2;
            if (result == 0) {
                ret = 1;
            }
            return ret;
        }
    }
    return 0;
}

// HYPOTHESIS: inline lookup of a task slot by resource id.
inline utArchiveManager::LoadTask* utArchiveManager::getTask(u32 resourceId) {
    if (resourceId != 0xFFFF) {
        for (u32 i = 0; i < m_taskCount; i++) {
            LoadTask* tasks = m_tasks;
            LoadTask* task = &tasks[i];
            if (resourceId == task->m_resourceId) {
                return &tasks[i];
            }
        }
    }
    return nullptr;
}

// HYPOTHESIS: utArchiveManager::unload(u32); em_manager.cpp still calls it by this name.
extern "C" void fn_80045E64(utArchiveManager* manager, u32 resourceId) {
    utArchiveManager::LoadTask* task = manager->getTask(resourceId);
    if (task != nullptr) {
        manager->unloadTask(task);
    }
}

void utArchiveManager::cancel(u32 resourceId) {
    LoadTask* task = getTask(resourceId);
    if (task != nullptr) {
        if (task->m_refCount != 0) {
            if (--task->m_refCount == 0) {
                if (m_loadingList.isExistNode(task) != -1 && !task->m_archive->unk9) {
                    m_loadingList.remove(task);
                    if (cancelRequest__9gfArchiveFv(task->m_archive) == 1) {
                        m_cancelList.addTail(task);
                        return;
                    }
                }
                releaseTask(task);
            }
        } else {
            releaseTask(task);
        }
    }
}

void* utArchiveManager::getData(u32 resourceId, ARCNodeType type, int fileIndex, int* size, int groupID, s32 archiveId) const {
    gfArchive* archive = m_database->get(resourceId);
    if (archive != nullptr) {
        if (archiveId == -1) {
            return archive->getData(groupID, type, fileIndex, size, 0xFFFE);
        }
        return archive->getData(groupID, type, fileIndex, size, archiveId);
    }
    return nullptr;
}

nw4r::g3d::ResFileData* utArchiveManager::getResFileFromId(s32 p1, ARCNodeType type, u32 p3, u32 p4, u32 p5) const {
    int size = 0;
    return static_cast<nw4r::g3d::ResFileData*>(getData(p1, type, p3, &size, p4, p5));
}

void* utArchiveManager::getPublicAddress(u32 paramArcId, const char* nodeName, u16 fileIndex, u32 groupID, u32 endian) const {
    int size = 0;
    u8* data = static_cast<u8*>(getData(paramArcId, Data_Type_Misc, fileIndex, &size, groupID, endian));
    if (data != nullptr) {
        utRelocate relocate(data, size);
        return relocate.getPublicAddress(nodeName);
    }
    return nullptr;
}

void utArchiveManager::resolveReference(u32 paramArcId, u32 emCommonArcId, u32 p3, u32 p4, u32 p5, u32 p6) const {
    int size = 0;
    utRelocate relocate(static_cast<u8*>(getData(paramArcId, Data_Type_Misc, p3, &size, p5, -1)), size);
    int commonSize = 0;
    utRelocate common(static_cast<u8*>(getData(emCommonArcId, Data_Type_Misc, p4, &commonSize, p6, -1)), commonSize);
    relocate.resolveReference(&common);
}

void utArchiveManager::resolveReferenceExternalData(u8* data, u32 size, u32 resourceId, u32 fileIndex, u32 groupID) const {
    utRelocate relocate(data, size);
    int externalSize = 0;
    utRelocate external(static_cast<u8*>(getData(resourceId, Data_Type_Misc, fileIndex, &externalSize, groupID, -1)),
                        externalSize);
    relocate.resolveReference(&external);
}

bool utArchiveManager::isExistEffect(u32 resourceId) {
    if (resourceId != 0xFFFF) {
        gfArchive* archive = m_database->get(resourceId);
        if (archive != nullptr) {
            return archive->isExistEffect();
        }
    }
    return false;
}

u32 utArchiveManager::isExistRemoveTask() {
    return m_removeList.getLength() != 0;
}

u32 utArchiveManager::isExistCancelTask() {
    return m_cancelList.getLength() != 0;
}

utArchiveEventObserverNull lbl_805A00C0;
