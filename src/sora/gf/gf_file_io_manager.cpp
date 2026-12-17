#include <ut/ut_bit_array.h>
#include <gf/gf_file_io_manager.h>
#include <gf/gf_file_io_request.h>
#include <revolution/OS/OSMutex.h>
#include <types.h>
#include <new>
#include <gf/gf_heap_manager.h>
#include <revolution/DVD/dvdfatal.h>
#include <revolution/NAND/NANDCore.h>
#include <revolution/OS/OSThread.h>
#include <revolution/VF/d_vf.h>

extern "C" void fn_8001BBB8();
extern "C" s32 VFInitEx(void* buffer, u32 size);

// HYPOTHESIS: name; the replay key recorder notifies this object of sync commands.
static gfFileIOReplayCallback s_replayCallback;

int gfFileIOReplayCallback::notify_SyncCommand(u8 command, u16 value) {
    if (command != 0) {
        return 0;
    }
    g_gfFileIOManager->callback(command, value);
    return 1;
}

gfFileIOManager::gfFileIOManager() : m_state(0), m_thread(NULL), m_queue1(NULL), m_requestPool(NULL) {
    unk98 = false;
    m_isIdle = false;
    unk98_b5 = false;
    unk98_b4 = true;
    g_gfFileIOManager = this;
    char homeDir[0x40];
    NANDGetHomeDir(homeDir);
    fn_8001BBB8();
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

gfFileIOManager* gfFileIOManager::create() {
    new (Heaps::SystemFW) gfFileIOManager;
    return g_gfFileIOManager;
}

void gfFileIOManager::syncCallback(u8 command, u16 value) {
    g_gfFileIOManager->callback(command, value);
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

// A sync command from the replay recorder: marks the pending read request with the matching checksum as released, or
// queues the command when no such request exists yet.
void gfFileIOManager::callback(u8 command, u16 value) {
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

// TODO: clean up, give variables real names
namespace jj_80022DE4 {
class ipSwitch {
public:
    static ipSwitch* getInstance();
    u8 pad[0x18];
    void* m_18;
};

extern "C" void fn_8004B780(void*, void*);
extern "C" void* lbl_8059FFF0;

// TODO: clean up, give variables real names
extern "C" void fn_80022DE4() {
    fn_8004B780(ipSwitch::getInstance()->m_18, &lbl_8059FFF0);
}
}

