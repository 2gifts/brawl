#include <revolution/NHTTP/nhttp_internal.h>

void NHTTPi_InitMutexInfo(NHTTPReqListLock* info) {
    info->initialized = 0;
}

void NHTTPi_initLockReqList(NHTTPReqListLock* info) {
    if (info->initialized == 0) {
        OSInitMutex(&info->mutex);
        info->initialized = 1;
    }
}

void NHTTPi_exitLockReqList(void) {
}

void NHTTPi_lockReqList(OSMutex* mutex) {
    OSLockMutex(mutex);
}

void NHTTPi_unlockReqList(OSMutex* mutex) {
    OSUnlockMutex(mutex);
}

// NHTTPi_createCommThread
int fn_80390954(NHTTPCommThread* thread, int priority, void* stack) {
    if (NHTTPi_IsCreateCommThreadMessageQueue((NHTTPThreadInfo*)thread) == 0) {
        OSInitMessageQueue((OSMessageQueue*)thread, (OSMessage*)((u8*)thread + 0x20), 3);
        NHTTPi_IsCreateCommThreadMessageQueueOn((NHTTPThreadInfo*)thread);
    }
    OSCreateThread(&thread->thread, NHTTPi_CommThreadProc, 0, (u8*)stack + 0x2000, 0x2000, priority, 0);
    OSResumeThread(&thread->thread);
    return 1;
}

void NHTTPi_destroyCommThread(NHTTPCommThread* thread, NHTTPBgnEndInfo* info) {
    info->shutdown = 1;
    OSSendMessage(&thread->queue, 0, 0);
    OSJoinThread(&thread->thread, 0);
}

void NHTTPi_idleCommThread(OSMessageQueue* queue) {
    OSMessage msg;
    OSReceiveMessage(queue, &msg, OS_MSG_BLOCKING);
}

void NHTTPi_kickCommThread(OSMessageQueue* queue) {
    OSSendMessage(queue, 0, 0);
}

void NHTTPi_CheckCurrentThread(void* info, int outside) {
    OSThread* cur = OSGetCurrentThread();
    OSThread* comm = (OSThread*)((u8*)info + 0x30);
    if (cur == 0) {
        return;
    }
    if (outside == 0) {
        if (cur != comm) {
            goto bad;
        }
    }
    if (outside == 0) {
        return;
    }
    if (cur != comm) {
        return;
    }
bad:
    OSReport("%s:illegal thread\n", __FUNCTION__);
    OSPanic("NHTTP_os_RVL.c", 0xdf, "halt\n");
}

void* NHTTPi_CommThreadProc(void* arg) {
    NHTTPi_CommThreadProcMain(arg);
    return 0;
}
