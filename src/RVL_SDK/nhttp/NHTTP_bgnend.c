#include <revolution/NHTTP/nhttp_internal.h>

void NHTTPi_InitBgnEndInfo(NHTTPBgnEndInfo* info) {
    info->sslError = 0;
    info->error = 0;
    info->alloc = 0;
    info->freeFn = 0;
    info->unk_7cc = 0;
    info->unk_7d0 = -1;
    info->shutdown = 0;
    info->unk_7e0 = 0;
    info->unk_7e4 = 0;
}

static inline void* nhttpAlloc(u32 size, s32 align) {
    NHTTPBgnEndInfo* info = (NHTTPBgnEndInfo*)NHTTPi_GetSystemInfoP();
    void* (*alloc)(u32, s32) = info->alloc;
    if (alloc != 0) {
        return alloc(size, align);
    }
    return 0;
}

void* NHTTPi_alloc(u32 size, s32 align) { return nhttpAlloc(size, align); }

static inline void nhttpFree(void* ptr) {
    NHTTPBgnEndInfo* info = (NHTTPBgnEndInfo*)NHTTPi_GetSystemInfoP();
    void (*freeFn)(void*) = info->freeFn;
    if (freeFn != 0) {
        freeFn(ptr);
    }
}

void NHTTPi_free(void* ptr) { nhttpFree(ptr); }

void NHTTPi_SetError(NHTTPBgnEndInfo* info, s32 err) {
    info->error = err;
}

void NHTTPi_SetSSLError(NHTTPBgnEndInfo* info, s32 err) {
    info->sslError = err;
}

s32 NHTTPi_GetSSLError(NHTTPBgnEndInfo* info) {
    return info->sslError;
}

// NHTTPi_Startup
int fn_803900FC(void* sys, void* alloc, void* freeFn, int priority) {
    void* stack;
    NHTTPBgnEndInfo* info = (NHTTPBgnEndInfo*)NHTTPi_GetBgnEndInfoP(sys);
    void* list = NHTTPi_GetListInfoP(sys);
    int* req = (int*)NHTTPi_GetReqInfoP(sys);
    NHTTPReqListLock* mutex = (NHTTPReqListLock*)NHTTPi_GetMutexInfoP(sys);
    void* thread = NHTTPi_GetThreadInfoP(sys);
    info->alloc = alloc;
    info->freeFn = freeFn;
    info->error = 0;
    info->sslError = 0;
    info->shutdown = 0;
    NHTTPi_InitListInfo((NHTTPListInfo*)list);
    NHTTPi_InitRequestInfo(req);
    NHTTPi_initLockReqList(mutex);
    NHTTPi_InitConnectionList();
    info->unk_7d0 = -1;
    stack = nhttpAlloc(0x2000, 8);
    info->unk_7e0 = (s32)stack;
    if (stack == 0) {
        info->error = 1;
        NHTTPi_exitLockReqList();
        return 0;
    }
    if (fn_80390954(thread, priority, stack) == 0) {
        info->error = 9;
        nhttpFree((void*)info->unk_7e0);
        info->unk_7e0 = 0;
        NHTTPi_exitLockReqList();
        return 0;
    }
    {
        int ip = NCDGetCurrentIpConfig((void*)info);
        if (ip < 0) {
            OSReport("NCDGetCurrentIpConfig err = %d\n", ip);
            OSPanic("NHTTP_bgnend.c", 0xe6, "NCDGetCurrentIpConfig");
        }
    }
    info->unk_7cc = (void*)1;
    return 1;
}

void NHTTPi_CleanupAsync(void* sys, void* callback) {
    NHTTPBgnEndInfo* info = (NHTTPBgnEndInfo*)NHTTPi_GetBgnEndInfoP(sys);
    void* thread = NHTTPi_GetThreadInfoP(sys);
    void* stack;
    void (*freeCb)(void*);
    int count;
    NHTTPi_CheckCurrentThread(thread, 1);
    fn_80391AE4(sys);
    NHTTPi_destroyCommThread((NHTTPCommThread*)thread, info);
    stack = (void*)info->unk_7e0;
    freeCb = (void (*)(void*))((NHTTPBgnEndInfo*)NHTTPi_GetSystemInfoP())->freeFn;
    if (freeCb != 0) {
        freeCb(stack);
    }
    info->unk_7e0 = 0;
    NHTTPi_exitLockReqList();
    info->unk_7cc = 0;
    if (callback != 0) {
        ((void (*)(void))callback)();
    }
    count = NHTTPi_GetConnectionListLength();
    if (count != 0) {
        printf("*warning: %d connections rests! Please free connections.\n", count);
    }
    if (info->unk_7d0 >= 0) {
        SOClose(info->unk_7d0);
        info->unk_7d0 = -1;
    }
}
