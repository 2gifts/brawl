#define GF_FILE_IO_MANAGER_THREAD
#include <ut/ut_bit_array.h>
#include <gf/gf_file_io.h>
#include <gf/gf_file_io_manager.h>
#include <gf/gf_file_io_request.h>
#include <gf/gf_file_io_notify.h>
#include <revolution/OS/OSMutex.h>
#include <types.h>
#include <new>
#include <gf/gf_heap_manager.h>
#include <revolution/DVD/dvdfatal.h>
#include <revolution/NAND/NANDCore.h>
#include <ip/ip_switch.h>
#include <nt/network.h>
#include <revolution/OS/OSError.h>
#include <revolution/OS/OSThread.h>
#include <revolution/OS/OSTime.h>
#include <revolution/VF/d_vf.h>

extern "C" s32 VFInitEx(void* buffer, u32 size);

// HYPOTHESIS: name; the replay key recorder notifies this object of sync commands.
static gfFileIOReplayCallback s_replayCallback;
gfFileIOManager* g_gfFileIOManager;

gfFileIOManager* gfFileIOManager::create() {
    new (Heaps::SystemFW) gfFileIOManager;
    return g_gfFileIOManager;
}

gfFileIOManager::gfFileIOManager() : m_state(0), m_thread(NULL), m_queue1(NULL), m_requestPool(NULL) {
    unk98 = false;
    m_isIdle = false;
    unk98_b5 = false;
    unk98_b4 = true;
    g_gfFileIOManager = this;
    char homeDir[0x40];
    NANDGetHomeDir(homeDir);
    gfFileIO::initialize();
    if (VFIsAvailable() == 0) {
        VFInitEx(gfHeapManager::alloc(Heaps::SystemFW, 0x4000), 0x4000);
    }
    m_requestPool = new (Heaps::SystemFW) gfFileIORequestPool;
    m_queue1 = new (Heaps::SystemFW) gfFileIORequestQueue;
    m_queue2 = new (Heaps::SystemFW) gfFileIORequestQueue;
    m_thread = new (Heaps::SystemFW) gfFileIOThread;
    m_thread->resume();
    unk98_b5 = true;
    DVDSetAutoFatalMessaging(FALSE);
    m_state = 1;
}

void gfFileIOManager::syncCallback(u8 command, u16 value) {
    g_gfFileIOManager->callback(command, value);
}

void gfFileIOManager::ipSwitchCallback() {
    ipSwitch::getInstance()->m_keyRecorder->addCallBack((ipKeyRecorder::CallBack*)&s_replayCallback);
}

// A sync command from the replay recorder: marks the pending read request with the matching checksum as released, or
// queues the command when no such request exists yet.
void gfFileIOManager::callback(u8 command, u16 value_) {
    u16 value = value_ & 0xFFFF;
    bool found = false;
    OSLockMutex(&m_queue1->m_mtx);
    u16 count1 = m_queue1->m_queue->getCount();
    for (u32 i = 0; i < count1; i++) {
        gfFileIORequest* req = m_queue1->m_queue->get(i);
        if (req->m_kind == gfFileIORequest::Read && req->unk17_b1 && req->m_crc16 == value) {
            req->unk17_b0 = 1;
            found = true;
            break;
        }
    }
    OSUnlockMutex(&m_queue1->m_mtx);
    if (!found) {
        OSLockMutex(&m_queue2->m_mtx);
        u16 count2 = m_queue2->m_queue->getCount();
        for (u32 i = 0; i < count2; i++) {
            gfFileIORequest* req = m_queue2->m_queue->get(i);
            if (req->m_kind == gfFileIORequest::Read && req->unk17_b1 && req->m_crc16 == value) {
                req->unk17_b0 = 1;
                found = true;
                break;
            }
        }
        OSUnlockMutex(&m_queue2->m_mtx);
        if (!found && m_syncCommands.hasSpace()) {
            m_syncCommands.push(command, value);
        }
    }
}

bool gfFileIOManager::update() {
    if (m_state != 1) {
        return m_isIdle;
    }
    bool isIdle = true;
    OSLockMutex(&m_queue1->m_mtx);
    u32 count1 = m_queue1->m_queue->getCount();
    for (u32 i = 0; i < count1; i++) {
        gfFileIORequest* req = m_queue1->m_queue->get(i);
        if (req->m_kind == gfFileIORequest::Read && req->unk17_b1) {
            if (m_syncCommands.m_count != 0) {
                for (u32 j = 0; j < m_syncCommands.m_count; j++) {
                    SyncCommand command = m_syncCommands.m_elements[j];
                    if (command.value == req->m_crc16) {
                        for (int k = j; k < m_syncCommands.m_count - 1; k++) {
                            m_syncCommands.m_elements[k] = m_syncCommands.m_elements[k + 1];
                        }
                        m_syncCommands.m_count--;
                        req->unk17_b0 = true;
                        break;
                    }
                }
            }
            if (req->unk17_b0) {
                isIdle = false;
                break;
            }
        }
    }
    OSUnlockMutex(&m_queue1->m_mtx);
    OSLockMutex(&m_queue2->m_mtx);
    u32 count2 = m_queue2->m_queue->getCount();
    for (u32 i = 0; count2 > i; i++) {
        gfFileIORequest* req = m_queue2->m_queue->get(i);
        if (req->m_kind == gfFileIORequest::Read) {
            if (req->unk17_b1) {
                if (req->unk17_b0) {
                    req->m_isReady = 1;
                } else if (m_syncCommands.m_count != 0) {
                    for (u32 j = 0; j < m_syncCommands.m_count; j++) {
                        SyncCommand command = m_syncCommands.m_elements[j];
                        if (command.value == req->m_crc16) {
                            for (int k = j; k < m_syncCommands.m_count - 1; k++) {
                                m_syncCommands.m_elements[k] = m_syncCommands.m_elements[k + 1];
                            }
                            m_syncCommands.m_count--;
                            req->unk17_b0 = true;
                            req->m_isReady = 1;
                            break;
                        }
                    }
                }
            } else {
                req->m_isReady = 1;
            }
            if (req->m_isReady == 1) {
                if (req->unk18_b5) {
                    if (!req->unk18_b6) {
                        ipKeyRecorder* recorder = ipSwitch::getInstance()->m_keyRecorder;
                        if (recorder->m_mode == ipKeyRecorder::Recording) {
                            recorder->setSyncCommand(0, req->m_crc16);
                        }
                    }
                    req->unk18_b6 = true;
                }
                m_queue2->removeUnlocked(req);
                if (req->unk17_b2) {
                    freeRequest(req);
                }
                count2--;
                i--;
            }
        }
    }
    OSUnlockMutex(&m_queue2->m_mtx);
    m_isIdle = isIdle;
    return isIdle;
}

void gfFileIOManager::push(gfFileIORequest* req) {
    m_queue1->push(req);
}

gfFileIORequest* gfFileIOManager::allocRequest() {
    gfFileIORequestPool* pool = m_requestPool;
    gfFileIORequest* req;
    if (pool->m_usedBits->hasUnsetBit()) {
        s32 idx = pool->m_usedBits->getUnsetBit();
        pool->m_usedBits->m_bits[idx >> 5] |= 1 << (idx & 0x1F);
        req = &pool->m_requests[idx];
    } else {
        req = NULL;
    }
    gfFileIORequest* result = NULL;
    if (req != NULL) {
        result = new (req) gfFileIORequest;
    }
    return result;
}

bool gfFileIOManager::freeRequest(gfFileIORequest* req) {
    if (!m_queue1->remove(req)) {
        m_queue2->remove(req);
    }
    gfFileIORequestPool* pool = m_requestPool;
    s32 idx = req - pool->m_requests;
    pool->m_usedBits->m_bits[idx >> 5] &= ~(1 << (idx & 0x1F));
    req->~gfFileIORequest();
    return true;
}

void gfFileIOManager::setSyncMode(bool enable) {
    unk98 = enable;
    m_syncCommands.clear();
    if (!unk98) {
        OSLockMutex(&m_queue1->m_mtx);
        u16 count1 = m_queue1->m_queue->getCount();
        for (u32 i = 0; i < count1; i++) {
            gfFileIORequest* req = m_queue1->m_queue->get(i);
            if (req->m_kind == gfFileIORequest::Read) {
                req->unk17_b1 = 0;
            }
        }
        OSUnlockMutex(&m_queue1->m_mtx);
        OSLockMutex(&m_queue2->m_mtx);
        u16 count2 = m_queue2->m_queue->getCount();
        for (u32 j = 0; j < count2; j++) {
            gfFileIORequest* req = m_queue2->m_queue->get(j);
            if (req->m_kind == gfFileIORequest::Read) {
                req->unk17_b1 = 0;
            }
        }
        OSUnlockMutex(&m_queue2->m_mtx);
    }
}

inline int gfFileIOReplayCallback::notify_SyncCommand(u8 command, u16 value) {
    if (command != 0) {
        return 0;
    }
    g_gfFileIOManager->callback(command, value);
    return 1;
}
