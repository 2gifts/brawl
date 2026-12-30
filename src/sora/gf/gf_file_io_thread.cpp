#define GF_FILE_IO_MANAGER_THREAD
#include <ut/ut_bit_array.h>
#include <gf/gf_file_io.h>
#include <gf/gf_file_io_manager.h>
#include <gf/gf_file_io_request.h>
#include <gf/gf_file_io_notify.h>
#include <revolution/OS/OSMutex.h>
#include <types.h>
#include <ip/ip_switch.h>
#include <nt/network.h>
#include <revolution/OS/OSError.h>
#include <revolution/OS/OSThread.h>
#include <revolution/OS/OSTime.h>

extern "C" int fn_800207FC(gfFileIORequest* req);
extern "C" void fn_80142BF0(NetworkUserData* data, int value);

static inline bool isSyncB5(const gfFileIOManager* m) { return m->unk98_b5; }

#pragma push
// MATCH-ONLY: opt_propagation off keeps the manager pointer in its own local (register order).
#pragma opt_propagation off
void gfFileIOThread::run() {
    gfFileIORequest* request;
    gfFileIORequestQueue* queue;
    gfFileIOManager* manager = g_gfFileIOManager;
    queue = manager->m_queue1;
    while (true) {
        request = NULL;
        if (!queue->isEmpty() && isSyncB5(manager)) {
            bool found = false;
            if (manager->unk98_b4 == 1) {
                for (u32 i = 0; i < queue->getCount(); i++) {
                    request = queue->get(i);
                }
                for (u32 i = 0; i < queue->getCount(); i++) {
                    request = queue->get(i);
                    if (!request->unk18_b4) {
                        found = true;
                        break;
                    }
                }
            }
            if (!found) {
                request = queue->front();
            }
            if (request->m_isCancelRequested) {
                request->m_isCanceled = true;
                request->m_isReady = 1;
            } else {
                procRequest(request);
                if (request->m_kind == gfFileIORequest::Read && !request->unk18_b7) {
                    manager->m_queue2->push(request);
                }
                if (request->m_isCancelRequested) {
                    request->m_isCanceled = true;
                }
            }
            if (!found) {
                queue->pop();
            } else {
                queue->remove(request);
            }
            OSSleepTicks(OS_MSEC_TO_TICKS(1));
        } else {
            OSSleepTicks(OS_MSEC_TO_TICKS(8LL));
        }
    }
}

#pragma pop

void gfFileIOThread::procRequest(gfFileIORequest* req) {
    req->m_isReady = 0;
    switch (req->m_kind) {
        case gfFileIORequest::Read:
            gfFileIO::readFile(req);
            break;
        case gfFileIORequest::Write:
            gfFileIO::writeFile(req);
            break;
        case gfFileIORequest::Del:
            gfFileIO::deleteFile(req);
            break;
        case gfFileIORequest::CreateDir:
            gfFileIO::createDir(req);
            break;
        case gfFileIORequest::CreateVFSystemFile:
            gfFileIO::createVFSystemFile(req);
            break;
        case gfFileIORequest::MountVF:
            gfFileIO::mountVFSystemFile(req);
            break;
        case gfFileIORequest::UnmountVF:
            gfFileIO::unmountVFSystemFile(req);
            break;
        case gfFileIORequest::FormatVF:
            gfFileIO::formatVFSystemFile(req);
            break;
        case gfFileIORequest::MountSD:
            gfFileIO::mountSD(req);
            break;
        case gfFileIORequest::UnmountSD:
            gfFileIO::unmountSD(req);
            break;
        case 11:
            gfFileIO::readDir(req);
            break;
        case gfFileIORequest::CheckFile:
            gfFileIO::checkFile(req);
            break;
        case gfFileIORequest::CheckDir:
            gfFileIO::checkDir(req);
            break;
        case gfFileIORequest::CheckFreeSize:
            gfFileIO::checkFreeSize(req);
            break;
        case gfFileIORequest::FindFirst:
            gfFileIO::findfirstFile(req);
            break;
        case gfFileIORequest::FindFileCount:
            gfFileIO::findFileCount(req);
            break;
        case 18:
            gfFileIO::copyToNANDCache(req);
            break;
        case 19:
            fn_800207FC(req);
            break;
        case gfFileIORequest::WriteNAND:
            gfFileIO::writeNandCacheFileCRC(req);
            break;
    }
    req->unk17_b5 = true;
    if (!req->m_isCancelRequested && req->m_notifyCallback != NULL) {
        u32* words = static_cast<u32*>(req->m_notifyCallback);
        const u32& state = static_cast<u32>(words[0]);
        u32 vtable = words[1];
        u32 region = (vtable >> 24) & 0xF0;
        if (state == 0x10000000) {
            bool isValid = false;
            if (region == 0x90 || region == 0x80) {
                isValid = true;
            }
            if (!isValid) {
                OSReport("address:%x, address:%x, [%s] \n", vtable, region, req->m_filepath);
            }
            static_cast<gfFileIONotify*>(req->m_notifyCallback)->notify(req);
        } else if (state == 0x20000000) {
            OSReport(" <gfFileIONotify> allready destroyed address:%x, address:%x, [%s] \n", vtable, region, req->m_filepath);
        } else {
            OSReport(" <gfFileIONotify> ileagalstatus: address:%x, state:0x%08x [%s]\n", vtable, state, req->m_filepath);
        }
    }
    if (req->unk17_b1 && req->m_kind == gfFileIORequest::Read) {
        if (ipSwitch::getInstance()->m_source == 1) {
            fn_80142BF0(g_Network.unk34, req->m_crc16);
        }
    } else if (static_cast<const gfFileIORequest*>(req)->m_kind == gfFileIORequest::Read) {
        if (req->unk18_b7) {
            req->m_isReady = 1;
        }
        if (!req->unk18_b5) {
            req->m_isReady = 1;
        }
    } else {
        req->m_isReady = 1;
    }
    if (req->m_isCancelRequested) {
        if (req->m_kind == gfFileIORequest::Read && req->m_dest != NULL) {
            if (req->m_heap != NULL) {
                gfHeapManager::free(req->m_dest);
            }
            req->m_dest = NULL;
        }
        req->m_isCanceled = true;
        req->m_isReady = 1;
    }
}
