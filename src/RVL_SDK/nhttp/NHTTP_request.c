#include <revolution/NHTTP/nhttp_internal.h>

// NHTTP_AddPostDataAscii checks that the multipart delimiter is absent from data.
const char nhttpMultipartBound[] = "--t9Sf4yfjf1RtvDu3AA";

void NHTTPi_InitRequestInfo(int *p) {
    *p = 0;
}

// NHTTP_CreateRequest
int fn_803911C8(void* bgn, int urlArg, int method, int buffer, int capacity, int userContext, int bufferCallback, int cleanupCallback) {
    int schemeLength;
    int remaining;
    int output;
    int path;
    u8* cursor;
    u8* authority;
    int hostSize;
    int i;
    int length;
    int size;
    int j;
    int escapes;
    int phase;
    NHTTPThreadRequest* req = 0;
    char url[0x100];
    if (method >= 3 || method < 0) {
        NHTTPi_SetError(bgn, 11);
        goto fail;
    }
    req = NHTTPi_alloc(0x254, 4);
    if (req == 0) {
        NHTTPi_SetError(bgn, 1);
        goto fail;
    }
    NHTTPi_memclr(req, 0x254);
    req->response = NHTTPi_alloc(0x43c, 4);
    if (req->response == 0) {
        NHTTPi_SetError(bgn, 1);
        goto fail;
    }
    NHTTPi_memclr(req->response, 0x43c);
    req->response->body = (void*)buffer;
    req->response->capacity = capacity;
    req->response->bufferCallback = (void*)bufferCallback;
    req->response->cleanupCallback = (void*)cleanupCallback;
    length = NHTTPi_strlen((const char*)urlArg);
    if (length <= 7) {
        NHTTPi_SetError(bgn, 4);
        goto fail;
    }
    NHTTPi_memclr(url, length);
    NHTTPi_memcpy(url, (void*)urlArg, length);
    req->port = 80;
    schemeLength = 7;
    if (fn_80392744(url, "http://", 7) != 0) {
        if (fn_80392744(url, "https://", 8) != 0) {
            NHTTPi_SetError(bgn, 4);
            goto fail;
        }
        req->ssl = 1;
        schemeLength = 8;
        req->port = 443;
    }
    remaining = length - schemeLength;
    authority = (u8*)url + schemeLength;
    if (remaining <= 0) {
        NHTTPi_SetError(bgn, 4);
        goto fail;
    }
    cursor = authority;
    i = 0;
    escapes = 0;
    phase = 0;
    for (; i < remaining && (s8)*cursor != '/'; i++, cursor++) {
        if (phase == 2) {
            phase--;
        } else if (phase == 1) {
            s8 c = fn_80392994(&authority[i - 1], 2);
            phase--;
            if (c < 0) {
                NHTTPi_SetError(bgn, 4);
                goto fail;
            }
            if (c == '/') {
                escapes--;
                break;
            }
        } else if ((s8)*cursor == '%') {
            phase = 2;
            escapes++;
        }
    }
    if (phase != 0) {
        NHTTPi_SetError(bgn, 4);
        goto fail;
    }
    size = schemeLength + remaining - escapes * 2 + 1;
    req->url = NHTTPi_alloc(size, 4);
    if (req->url == 0) {
        NHTTPi_SetError(bgn, 1);
        goto fail;
    }
    NHTTPi_memclr(req->url, size);
    NHTTPi_memcpy(req->url, url, schemeLength);
    i = 0;
    output = 0;
    phase = 0;
    path = 0;
    for (; i < remaining; i++) {
        if (phase == 2) {
            phase--;
        } else if (phase == 1) {
            s8 c = fn_80392994(&authority[i - 1], 2);
            phase--;
            req->url[output + schemeLength - 1] = c;
            if (c == '/') path = 1;
        } else {
            int c = authority[i];
            if (c == '/') path = 1;
            if ((path == 0) & ((s8)c == '%')) {
                phase = 2;
            } else {
                req->url[output + schemeLength] = c;
            }
            output++;
        }
    }
    req->url[schemeLength + output] = 0;
    {
        char* host = req->url + schemeLength;
        for (j = 0; j < output; j++) {
            if (host[j] == '/' || host[j] == ':') {
                req->hostLength = j + schemeLength;
                break;
            }
        }
        if (j == output) {
            req->hostLength = j + schemeLength;
            req->pathOffset = j + schemeLength;
        } else if (host[j] == '/') {
            req->pathOffset = req->hostLength;
        } else if (host[j] == ':') {
            for (; j < output; j++) {
                if (host[j] == '/') {
                    req->pathOffset = j + schemeLength;
                    break;
                }
            }
            if (j == output) {
                req->pathOffset = j + schemeLength;
            } else {
                int portStart = req->hostLength + 1;
                int port = NHTTPi_strtonum((u8*)req->url + portStart, req->pathOffset - portStart);
                if (port < 0) port = req->port;
                else if (port > 0xffff) {
                    NHTTPi_SetError(bgn, 4);
                    goto fail;
                }
                req->port = (u16)port;
            }
        }
    }
    hostSize = req->hostLength - ((req->ssl != 0) + 7);
    req->host = NHTTPi_alloc(hostSize + 1, 4);
    if (req->host == 0) {
        NHTTPi_SetError(bgn, 1);
        goto fail;
    }
    NHTTPi_memclr(req->host, hostSize + 1);
    {
        NHTTPi_memcpy(req->host, req->url + (req->ssl != 0 ? 8 : 7), hostSize);
    }
    NHTTPi_memcpy(req->boundary, nhttpMultipartBound, 20);
    req->method = method;
    req->sslHandle = 0;
    // HYPOTHESIS: SSL option and callback slots initialized by the SDK.
    ((s32*)req->unkB0)[0] = 0;
    ((s32*)req->unkB0)[1] = 0;
    ((s32*)req->unkB0)[2] = 0;
    ((s32*)req->unkB0)[3] = 0;
    ((s32*)req->unkB0)[4] = 0;
    ((s32*)req->unkB0)[5] = 0;
    ((s32*)req->unkB0)[6] = 0;
    ((s32*)req->unkB0)[7] = 0;
    ((s32*)req->unkD4)[0] = 0;
    req->response->userContext = (void*)userContext;
    req->proxy = 0;
    req->socketOption = 0;
    return (int)req;
fail:
    if (req != 0) {
        if (req->url != 0) NHTTPi_free(req->url);
        if (req->host != 0) NHTTPi_free(req->host);
        if (req->response != 0) NHTTPi_free(req->response);
        NHTTPi_free(req);
    }
    return 0;
}

// NHTTP_DestroyRequest
void fn_80391784(void* sysv, int reqi) {
    u8* req = (u8*)reqi;
    NHTTPLink* n;
    NHTTPLink* nxt;
    void* m = NHTTPi_GetMutexInfoP(sysv);
    u8* conn = (u8*)NHTTPi_Request2Connection((int)m, reqi);
    if (conn != 0) {
        *(s32*)(conn + 0x14) = 0;
    }
    NHTTPi_free(*(void**)(req + 0x2c));
    conn = (u8*)NHTTPi_Request2Connection((int)m, reqi);
    if (conn != 0) {
        *(s32*)(conn + 0x10) = 0;
    }
    n = *(NHTTPLink**)(req + 0x30);
    while (n != 0) {
        NHTTPLink* head = n->next;
        if (n != head) {
            nxt = head->next;
            NHTTPi_free(head);
            n->next = nxt;
        } else {
            NHTTPi_free(n);
            n = 0;
        }
    }
    {
        NHTTPLink* k = *(NHTTPLink**)(req + 0x34);
        while (k != 0) {
            NHTTPLink* head = k->next;
            if (k != head) {
                NHTTPLink* nx = head->next;
                NHTTPi_free(head);
                k->next = nx;
            } else {
                NHTTPi_free(k);
                k = 0;
            }
        }
    }
    NHTTPi_free(*(void**)(req + 0x24));
    NHTTPi_free(*(void**)(req + 0x28));
    NHTTPi_free(req);
}

// NHTTPi_destroyRequestObject
int fn_80391888(void* sysv, void* reqv) {
    int sys = (int)sysv;
    u8* conn = (u8*)NHTTPi_Request2Connection(sys, (int)reqv);
    if (conn != 0) {
        *(s32*)(conn + 0x10) = 0;
    }
    {
        NHTTPLink* n = *(NHTTPLink**)((u8*)reqv + 0x30);
        while (n != 0) {
            NHTTPLink* head = n->next;
            if (n != head) {
                NHTTPLink* nxt = head->next;
                NHTTPi_free(head);
                n->next = nxt;
            } else {
                NHTTPi_free(n);
                n = 0;
            }
        }
    }
    {
        NHTTPLink* m = *(NHTTPLink**)((u8*)reqv + 0x34);
        while (m != 0) {
            NHTTPLink* head = m->next;
            if (m != head) {
                NHTTPLink* nx = head->next;
                NHTTPi_free(head);
                m->next = nx;
            } else {
                NHTTPi_free(m);
                m = 0;
            }
        }
    }
    NHTTPi_free(*(void**)((u8*)reqv + 0x24));
    NHTTPi_free(*(void**)((u8*)reqv + 0x28));
    NHTTPi_free(reqv);
    return 1;
}

// NHTTP_SendRequestAsync
int fn_80391960(void* sys, void* reqv) {
    NHTTPBgnEndInfo* bgn = (NHTTPBgnEndInfo*)NHTTPi_GetBgnEndInfoP(sys);
    void* thr = NHTTPi_GetThreadInfoP(sys);
    OSMutex* mutex = (OSMutex*)NHTTPi_GetMutexInfoP(sys);
    int r;
    if (((s32*)reqv)[1] != 0) {
        NHTTPi_SetError(bgn, 0xb);
        return -1;
    }
    NHTTPi_lockReqList(mutex);
    r = fn_803906BC(NHTTPi_GetListInfoP(sys), reqv);
    if (r >= 0) {
        ((s32*)reqv)[1] = 1;
        NHTTPi_kickCommThread((OSMessageQueue*)thr);
    } else {
        NHTTPi_SetError(bgn, 1);
    }
    NHTTPi_unlockReqList(mutex);
    return r;
}

int NHTTP_CancelRequestAsync(void* sys, int id) {
    int ret = 0;
    void* reqInfo = NHTTPi_GetReqInfoP(sys);
    void* mutex = NHTTPi_GetMutexInfoP(sys);
    u8* head = *(u8**)reqInfo;
    NHTTPi_lockReqList((OSMutex*)mutex);
    if (head != 0 && *(s32*)(head + 8) == id && *(s32*)(*(u8* volatile*)(head + 0xc)) == 0) {
        *(s32*)(*(u8* volatile*)(head + 0xc)) = 1;
        fn_80392664(mutex, *(void* volatile*)(head + 0xc), *(s32*)(head + 0x10));
        ret = 1;
    }
    if (ret == 0) {
        ret = NHTTPi_freeReqQueue((NHTTPLink**)NHTTPi_GetListInfoP(sys), (int)mutex, (void*)id);
    }
    NHTTPi_unlockReqList((OSMutex*)mutex);
    return ret;
}

int fn_80391AE4(void* sys) {
    void* reqInfo = NHTTPi_GetReqInfoP(sys);
    void* list = NHTTPi_GetListInfoP(sys);
    void* mutex = NHTTPi_GetMutexInfoP(sys);
    u8* head = *(u8**)reqInfo;
    NHTTPi_lockReqList((OSMutex*)mutex);
    if (head != 0 && *(s32*)(*(u8* volatile*)(head + 0xc)) == 0) {
        *(s32*)(*(u8* volatile*)(head + 0xc)) = 1;
        fn_80392664(mutex, *(void* volatile*)(head + 0xc), *(s32*)(head + 0x10));
    }
    NHTTPi_allFreeReqQueue((NHTTPLink**)list, (int)mutex);
    NHTTPi_unlockReqList((OSMutex*)mutex);
}

// NHTTP_DestroyResponse
int fn_80391B8C(void* mutex, int respId) {
    typedef void (*NHTTPFreeFn)(void*);
    typedef void (*NHTTPCleanupCb)(void*, NHTTPFreeFn, void*);
    u8* next;
#define resp ((u8*)respId)
    while (*(u8**)(resp + 0x34) != 0) {
        u8* node = *(u8**)(resp + 0x34);
        next = *(u8**)node;
        NHTTPi_free(node);
        *(u8**)(resp + 0x34) = next;
    }
    {
        u8* node = *(u8**)(resp + 0x20);
        if (node != 0) {
            NHTTPi_free(node);
        }
    }
    {
        u8* node = *(u8**)(resp + 0x24);
        if (node != 0) {
            NHTTPi_free(node);
        }
    }
    {
        NHTTPCleanupCb cb = *(NHTTPCleanupCb*)(resp + 0x30);
        if (cb != 0) {
            cb(*(void**)(resp + 0x28), NHTTPi_free, *(void**)(resp + 0x438));
            *(s32*)(resp + 0x28) = 0;
            *(s32*)(resp + 0x1c) = 0;
        }
    }
    {
        void* conn = NHTTPi_Response2Connection((int)mutex, (int)resp);
        if (conn != 0) {
            *(s32*)((u8*)conn + 0x14) = 0;
        }
    }
    NHTTPi_free(resp);
#undef resp
}
