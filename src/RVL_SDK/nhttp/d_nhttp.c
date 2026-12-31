#include <revolution/NHTTP/nhttp_internal.h>

// HYPOTHESIS: untyped placeholders for the zero-initialized .bss of this unit, sizes and order from the original layout.
unsigned char lbl_805365E0[0x40] __attribute__((aligned(8))) = { 0 };
unsigned char lbl_80536620[0xca0] __attribute__((aligned(8))) = { 0 };
// HYPOTHESIS: untyped placeholders for the zero-initialized .sbss of this unit, sizes and order from the original layout.
unsigned char lbl_805A1148[0x8] __attribute__((aligned(4))) = { 0 };
unsigned char lbl_805A1150[0x4] __attribute__((aligned(4))) = { 0 };
unsigned char lbl_805A1154[0x4] __attribute__((aligned(4))) = { 0 };
const char* __NHTTPVersion = "<< RVL_SDK - NHTTP \trelease build: Jun 27 2007 16:27:59 (0x4199_60726) >>";
// HYPOTHESIS: nothing in the game reads this one, so the linker drops the pointer and only its string is left.
const char* __NHTTPVersionUnofficial = "<< RVL_SDK - NHTTP \trelease build: Jun 27 2007 16:27:59 (0x4199_60726) UNOFFICIAL >>";

// HYPOTHESIS: connection record is 0x8060 bytes: request at +0x10, response at +0x14, callback at +0x1c.
int NHTTPCreateConnection(int url, int method, int buffer, int size, int cb, int ctx) {
    u8* conn;
    void* sys;
    void* bgn;
    void* mutex;
    u8* req;
    sys = NHTTPi_GetSystemInfoP();
    bgn = NHTTPi_GetBgnEndInfoP(sys);
    mutex = NHTTPi_GetMutexInfoP(sys);
    conn = (u8*)NHTTPi_alloc(0x8060, 0x20);
    if (conn == 0) {
        NHTTPi_SetError((NHTTPBgnEndInfo*)bgn, 1);
        return 0;
    }
    NHTTPi_memclr(conn, 0x8060);
    req = (u8*)fn_803911C8(bgn, url, method, buffer, size, ctx, 0, 0);
    *(u8**)(conn + 0x10) = req;
    if (req == 0) {
        NHTTPi_free(conn);
        return 0;
    }
    *(s32*)(conn + 0x14) = *(s32*)(req + 0x2c);
    *(s32*)(conn + 0) = 0;
    *(s32*)(conn + 0x1c) = cb;
    *(s32*)(conn + 0x24) = 0;
    *(s32*)(conn + 0x28) = 0;
    *(s32*)(conn + 0x18) = -1;
    NHTTPi_CommitConnectionList((int)mutex, (int)conn);
    *(s32*)(conn + 4) = 0xf;
    *(s32*)(conn + 8) = 0;
    *(s32*)(conn + 0xc) = 1;
    NHTTPi_SetVirtualContentLength((NHTTPVirtLen*)conn, 0);
    *(s32*)(conn + 0x30) = 0;
    *(s32*)(conn + 0x8040) = 0;
    *(s32*)(conn + 0x8044) = 0;
    NHTTPi_memclr(conn + 0x40, 0x8000);
    return (int)conn;
}

static inline void nhttpWaitConnection(NHTTPConnectionStatus* conn) {
    void* waitSys = NHTTPi_GetSystemInfoP();
    void* waitThread = NHTTPi_GetThreadInfoP(waitSys);
    NHTTPConnectionStatus* waiting = NHTTPi_GetConnection((int)NHTTPi_GetMutexInfoP(waitSys), (int)conn);
    if (waiting != 0) {
        NHTTPConnectionStatus* found = NHTTPi_GetConnection((int)NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP()), (int)conn);
        int status;
        if (found == 0) {
            status = -1;
        } else {
            status = found->status;
        }
        NHTTPi_CheckCurrentThread(waitThread, 1);
        if (status != -1 && status != 0) {
            int error;
            found = NHTTPi_GetConnection((int)NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP()), (int)conn);
            if (found != 0) {
                error = found->error;
            } else {
                error = -1;
            }
            if (error == 15) {
                fn_80396DE8((u8*)waiting);
            }
        }
    }
}

// NHTTPDeleteConnection
int NHTTPDeleteConnection(int id) {
    void* sys = NHTTPi_GetSystemInfoP();
    int mutex = (int)NHTTPi_GetMutexInfoP(sys);
    void* thread = NHTTPi_GetThreadInfoP(sys);
    NHTTPConnectionStatus* conn = NHTTPi_GetConnection(mutex, id);
    if (conn == 0) {
        return -1;
    }
    NHTTPi_CheckCurrentThread(thread, 1);
    if (conn->requestId >= 0) {
        NHTTP_CancelRequestAsync(sys, conn->requestId);
        conn->requestId = -1;
    }
    if (conn->request != 0 && conn->request->state == 0) {
        fn_80391784(sys, (int)conn->request);
    }
    if (conn->response != 0) {
        if (conn->request == 0) {
            fn_80391B8C((void*)mutex, (int)conn->response);
        } else {
            nhttpWaitConnection(conn);
            fn_80391B8C((void*)mutex, (int)conn->response);
        }
    }
    NHTTPi_OmitConnectionList(mutex, (int)conn);
    NHTTPi_free(conn);
    return 0;
}

int NHTTPStartConnection(void* conn) {
    void* sys = NHTTPi_GetSystemInfoP();
    u8* found = (u8*)NHTTPi_GetConnection((int)NHTTPi_GetMutexInfoP(sys), (int)conn);
    int r;
    if (found == 0) {
        return -1;
    }
    if (*(void**)(found + 0x10) == 0) {
        return -1;
    }
    r = fn_80391960(sys, *(void**)(found + 0x10));
    *(s32*)(found + 0x18) = r;
    if (r >= 0) {
        *(s32*)found = 1;
    }
    return 0;
}

// NHTTPCancelConnection
int NHTTPCancelConnection(int id) {
    void* sys = NHTTPi_GetSystemInfoP();
    u8* conn = (u8*)NHTTPi_GetConnection((int)NHTTPi_GetMutexInfoP(sys), id);
    s32 handle;
    if (conn == 0) {
        return -1;
    }
    handle = *(s32*)(conn + 0x18);
    if (handle >= 0) {
        NHTTP_CancelRequestAsync(sys, handle);
        return 0;
    }
    return -1;
}

int NHTTPGetConnectionStatus(int id) {
    u8* conn = (u8*)NHTTPi_GetConnection((int)NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP()), id);
    if (conn == 0) {
        return -1;
    }
    return *(s32*)conn;
}

int NHTTPGetBodyBuffer(void* conn, void* out, int* local) {
    void* mutex = NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP());
    void* found = NHTTPi_GetConnection((int)mutex, (int)conn);
    if (found != 0) {
        u8* resp = (u8*)NHTTPi_Connection2Response((int)mutex, (int)found);
        if (resp != 0) {
            *(void**)out = *(void**)(resp + 0x28);
            *local = *(s32*)(resp + 0x1c);
            return *(s32*)(resp + 4);
        } else return -1;
    } else return -1;
}

// NHTTPGetUserParam
void* fn_80396188(int id) {
    void* mutex = NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP());
    void* conn = NHTTPi_GetConnection((int)mutex, id);
    if (conn != 0) {
        u8* resp = (u8*)NHTTPi_Connection2Response((int)mutex, (int)conn);
        if (resp != 0) return *(void**)(resp + 0x438);
        else return 0;
    } else return 0;
}

int NHTTPGetConnectionError(int id) {
    u8* conn = (u8*)NHTTPi_GetConnection((int)NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP()), id);
    if (conn != 0) {
        return *(s32*)(conn + 4);
    }
    return -1;
}

int NHTTPStartup(NHTTPAlloc alloc, NHTTPFree free, u32 priority) {
    void* sys = NHTTPi_GetSystemInfoP();
    if (*(s32*)lbl_805A1148 == 0) {
        OSRegisterVersion(__NHTTPVersion);
        *(s32*)lbl_805A1148 = 1;
    }
    return -!fn_803900FC(sys, (void*)alloc, (void*)free, (int)priority);
}

void NHTTPCleanupAsync(void* callback) {
    NHTTPi_CleanupAsync(NHTTPi_GetSystemInfoP(), callback);
}

s32 NHTTPSSLGetError(void) {
    return NHTTPi_GetSSLError(NHTTPi_GetSystemInfoP());
}

static inline int nhttpInvokePostCallback(int mutex, NHTTPConnectionStatus* conn, NHTTPCallbackData* data) {
    if (conn != 0) {
        NHTTPThreadRequest* req = NHTTPi_Connection2Request(mutex, (int)conn);
        if (req != 0) {
            int (*callback)(void*, void*, void*, int, void*) = req->postCallback;
            if (callback != 0) {
                return callback(data->body, &data->length, &data->unk8, data->offset, fn_80396188((int)conn));
            }
        }
    }
    return -1;
}

static inline void nhttpInvokeBufferCallback(int mutex, NHTTPConnectionStatus* conn, NHTTPCallbackData* data) {
    if (conn != 0) {
        NHTTPThreadResponse* response = NHTTPi_Connection2Response(mutex, (int)conn);
        if (response != 0) {
            void* (*callback)(void**, s32*, int, void* (*)(u32, s32), void (*)(void*), void*) = response->bufferCallback;
            if (callback != 0) {
                void* body = data->body;
                int length = NHTTPi_GetVirtualContentLength((NHTTPVirtLen*)conn);
                data->body = callback(&body, &data->length, length, NHTTPi_alloc, NHTTPi_free, fn_80396188((int)conn));
                if (data->body != 0 && body != 0) {
                    data->unk8 = 0;
                }
            }
        }
    }
}

static inline void nhttpInvokeCompleteCallback(int mutex, NHTTPConnectionStatus* conn) {
    if (conn != 0) {
        void (*callback)(int, void*, void*) = conn->completeCallback;
        if (callback != 0) {
            NHTTPThreadResponse* response = NHTTPi_Connection2Response(mutex, (int)conn);
            if (response != 0) {
                int error = NHTTPGetConnectionError((int)conn);
                callback(error, response, fn_80396188((int)conn));
            }
        }
    }
}

int NHTTPi_TemplateConnectionCallback(int id, int event, NHTTPCallbackData* data) {
    int mutex = (int)NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP());
    NHTTPConnectionStatus* conn = NHTTPi_GetConnection(mutex, id);
    int result = 0;
    switch (event) {
    case 1:
        result = nhttpInvokePostCallback(mutex, conn, data);
        break;
    case 2:
        nhttpInvokeBufferCallback(mutex, conn, data);
        result = 0;
        break;
    case 4:
        nhttpInvokeCompleteCallback(mutex, conn);
        result = 0;
        break;
    }
    return result;
}

// TODO: clean up, give variables real names
NHTTPRequestHandle* NHTTPCreateRequest(const char* url, NHTTPReqMethod method, char* buffer, size_t bufferSize, NHTTPReqCallback callback, void* userContext) {
    return fn_8039651C(url, method, buffer, bufferSize, callback, userContext, 0, 0);
}

// NHTTPCreateRequestEx
NHTTPRequestHandle* fn_8039651C(const char* url, NHTTPReqMethod method, char* buffer, size_t bufferSize, NHTTPReqCallback callback, void* userContext, int responseCb, int cleanup) {
    void* conn = (void*)NHTTPCreateConnection((int)url, (int)method, (int)buffer, (unsigned int)bufferSize, (int)NHTTPi_TemplateConnectionCallback, (int)userContext);
    u32 result = 0;
    if (conn != 0) {
        void* sys = NHTTPi_GetSystemInfoP();
        void* mutex = NHTTPi_GetMutexInfoP(sys);
        NHTTPThreadRequest* req;
        conn = NHTTPi_GetConnection((int)mutex, (int)conn);
        req = (NHTTPThreadRequest*)NHTTPi_Connection2Request((int)mutex, (int)conn);
        result = (u32)req;
        if (req != 0) {
            if (req->response != 0) {
                *(void**)((u8*)conn + 0x30) = (void*)callback;
                req->response->bufferCallback = (void*)responseCb;
                req->response->cleanupCallback = (void*)cleanup;
                return (NHTTPRequestHandle*)req;
            } else {
                fn_80391784(sys, (int)req);
                NHTTPi_OmitConnectionList((int)mutex, (int)conn);
                NHTTPi_free(conn);
                result = 0;
            }
        }
    }
    return (NHTTPRequestHandle*)result;
}

int NHTTPAddHeaderField(void* id, const char* name, const char* value) {
    void* sys = NHTTPi_GetSystemInfoP();
    void* req;
    void* bgn;
    req = NHTTPi_GetRequest((int)NHTTPi_GetMutexInfoP(sys), (int)id);
    bgn = NHTTPi_GetBgnEndInfoP(sys);
    if (req == 0) {
        return -1;
    }
    if (*(s32*)((u8*)req + 4) != 0) {
        printf("%s can be called before NHTTPStartConnection()\n", __FUNCTION__);
        return -1;
    }
    return NHTTP_AddHeaderField(req, bgn, name, value) ? 0 : -1;
}

int NHTTPAddPostDataAscii(void* id, const char* name, const char* value) {
    void* sys = NHTTPi_GetSystemInfoP();
    void* req;
    void* bgn;
    req = NHTTPi_GetRequest((int)NHTTPi_GetMutexInfoP(sys), (int)id);
    bgn = NHTTPi_GetBgnEndInfoP(sys);
    if (req == 0) {
        return -1;
    }
    if (*(s32*)((u8*)req + 4) != 0) {
        printf("%s can be called before NHTTPStartConnection()\n", __FUNCTION__);
        return -1;
    }
    return NHTTP_AddPostDataAscii((struct NHTTPThreadRequest*)req, bgn, name, value) ? 0 : -1;
}

// HYPOTHESIS: the next three are stripped from the final dol, only their strings survive. Bodies follow
// NHTTPAddPostDataAscii and NHTTPSetVerifyOption.
int NHTTPAddPostDataBinary(void* id, const char* name, const void* data, u32 length) {
    NHTTPThreadRequest* req = (NHTTPThreadRequest*)NHTTPi_GetRequest((int)NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP()), (int)id);
    if (req == 0) {
        return -1;
    }
    if (*(s32*)((u8*)req + 4) != 0) {
        printf("%s can be called before NHTTPStartConnection()\n", __FUNCTION__);
    }
    return -1;
}

int NHTTPAddPostDataRaw(void* id, const void* data, u32 length) {
    NHTTPThreadRequest* req = (NHTTPThreadRequest*)NHTTPi_GetRequest((int)NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP()), (int)id);
    if (req == 0) {
        return -1;
    }
    if (*(s32*)((u8*)req + 4) != 0) {
        printf("%s can be called before NHTTPStartConnection()\n", __FUNCTION__);
        return -1;
    }
    if (req->postData != 0) {
        printf("already called NHTTPAddPostDataAscii or NHTTPAddPostDataBinary (exclusive fucntion)\n");
    }
    return -1;
}

int NHTTPSetPostDataEncoding(void* id, int encoding) {
    NHTTPThreadRequest* req = (NHTTPThreadRequest*)NHTTPi_GetRequest((int)NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP()), (int)id);
    if (req == 0) {
        return -1;
    }
    if (*(s32*)((u8*)req + 4) != 0) {
        printf("%s can be called before NHTTPStartConnection()\n", __FUNCTION__);
    }
    return -1;
}

int NHTTPSendRequestAsync(NHTTPRequestHandle req) {
    u8* conn = (u8*)NHTTPi_Request2Connection((int)NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP()), (int)req);
    if (conn != 0 && NHTTPStartConnection(conn) == 0) {
        return *(s32*)(conn + 0x18);
    }
    return -1;
}

int NHTTPCancelRequestAsync(int conn) {
    return NHTTP_CancelRequestAsync(NHTTPi_GetSystemInfoP(), conn) ? 0 : -1;
}

int NHTTPGetProgress(int a, int b) {
    return NHTTP_GetProgress(NHTTPi_GetSystemInfoP(), a, b) ? 0 : -1;
}

void NHTTPDestroyResponse(NHTTPResponseHandle id) {
    void* mutex = NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP());
    void* conn = NHTTPi_Response2Connection((int)mutex, (int)id);
    void* resp;
    if (conn == 0) {
        return;
    }
    resp = NHTTPi_Connection2Response((int)mutex, (int)conn);
    if (resp != 0) {
        fn_80391B8C(mutex, *(s32*)((u8*)conn + 0x14));
    }
    NHTTPi_OmitConnectionList((int)mutex, (int)conn);
    NHTTPi_free(conn);
}

// NHTTPGetHeaderField
int NHTTPGetHeaderField(int id, const char* name, char** out) {
    void* resp = NHTTPi_GetResponse((int)NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP()), id);
    if (resp == 0) {
        return -1;
    }
    return fn_80391D8C(resp, name, out);
}

int NHTTPGetBodyAll(NHTTPResponseHandle id, char** out) {
    void* conn = NHTTPi_Response2Connection((int)NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP()), (int)id);
    int local;
    if (conn != 0) {
        local = 0;
        return NHTTPGetBodyBuffer(conn, out, &local);
    }
    return -1;
}

int NHTTPGetResultCode(NHTTPResponseHandle id) {
    u8* resp = (u8*)NHTTPi_GetResponse((int)NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP()), (int)id);
    if (resp == 0) {
        return -1;
    }
    if (*(s32*)(resp + 0x14) != 0) {
        return *(s32*)(resp + 0x18);
    }
    return -1;
}

int NHTTPSetVerifyOption(int id, s32 option) {
    u8* req = (u8*)NHTTPi_GetRequest((int)NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP()), id);
    if (req == 0) {
        return -1;
    }
    *(s32*)(req + 0xcc) = option;
    return 0;
}

// NHTTPSetProxy
int fn_80396A74(void* id, const char* host, int port, const char* user, const char* password) {
    NHTTPThreadRequest* req;
    int hostLength;
    int userLength;
    int passwordLength;
    char credentials[0x41];
    req = NHTTPi_GetRequest((int)NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP()), (int)id);
    if (req == 0 || host == 0) {
        return -1;
    }
    hostLength = NHTTPi_strlen(host);
    if (hostLength > 0x100) {
        printf("proxy-address exceeded 256 characters\n");
        return -1;
    }
    NHTTPi_memcpy(req->proxyHost, host, hostLength);
    req->proxyPort = port;
    if (user != 0 && password != 0) {
        userLength = NHTTPi_strlen(user);
        passwordLength = NHTTPi_strlen(password);
        if (userLength > 0x20) {
            printf("username exceeded 32 characters\n");
            return -1;
        }
        if (passwordLength > 0x20) {
            printf("password exceeded 32 characters\n");
            return -1;
        }
        NHTTPi_memclr(credentials, 0x41);
        NHTTPi_memcpy(credentials, user, userLength);
        NHTTPi_memcpy(credentials + userLength, ":", 1);
        NHTTPi_memcpy(credentials + (userLength + 1), password, passwordLength);
        req->proxyAuthLength = fn_80392EC4(req->proxyAuth, credentials);
    }
    req->proxy = 1;
    return 0;
}

int NHTTPSetProxyDefault(int id) {
    void* sys = NHTTPi_GetSystemInfoP();
    NHTTPThreadRequest* req = (NHTTPThreadRequest*)NHTTPi_GetRequest((int)NHTTPi_GetMutexInfoP(sys), id);
    u8* bgn = NHTTPi_GetBgnEndInfoP(sys);
    NHTTPProxyConfig* proxy;
    const char* user;
    const char* password;
    int result;
    if (req->ssl != 0) {
        proxy = (NHTTPProxyConfig*)(bgn + 0x170);
    } else {
        proxy = (NHTTPProxyConfig*)(bgn + 0x28);
    }
    if (proxy->enabled == 1) {
        user = 0;
        password = 0;
        if (proxy->authenticated == 1) {
            user = proxy->user;
            password = proxy->password;
        }
        OSReport("Using proxy server %s:%d (%s/%s).\n", proxy->host, proxy->port,
                 user ? user : "[no-auth]",
                 password ? password : "[no-auth]");
        result = fn_80396A74(req, proxy->host, proxy->port, user, password);
        if (result < 0) {
            OSReport("NHTTPSetProxy failed.(%d)\n", result);
            OSPanic("d_nhttp.c", 0x37d, "NHTTPSetProxy");
        } else {
            return 0;
        }
    } else {
        printf("NCD proxy-settings are disabled\n");
    }
    return -1;
}

// HYPOTHESIS: stripped from the final dol, only its string survives.
int NHTTPDisableVerifyOptionForDebug(int id) {
    u8* req = (u8*)NHTTPi_GetRequest((int)NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP()), id);
    if (req == 0) {
        return -1;
    }
    if (*(s32*)(req + 4) != 0) {
        printf("%s can be called before NHTTPStartConnection()\n", __FUNCTION__);
    }
    return -1;
}

int NHTTPSetRootCADefault(int id) {
    u8* req = (u8*)NHTTPi_GetRequest((int)NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP()), id);
    int ret;
    if (req == 0) {
        ret = -1;
    } else {
        *(s32*)(req + 0xd8) = 0;
        ret = 0;
        *(s32*)(req + 0xc0) = 0;
        *(s32*)(req + 0xc4) = 0;
    }
    return ret;
}

int NHTTPSetClientCertDefault(int id) {
    u8* req = (u8*)NHTTPi_GetRequest((int)NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP()), id);
    int ret;
    if (req == 0) {
        ret = -1;
    } else {
        *(s32*)(req + 0xdc) = 0;
        ret = 0;
        *(s32*)(req + 0xc8) = 1;
        *(s32*)(req + 0xb0) = 0;
        *(s32*)(req + 0xb4) = 0;
        *(s32*)(req + 0xb8) = 0;
        *(s32*)(req + 0xbc) = 0;
    }
    return ret;
}

// NHTTPi_WaitForCompletion. The condvar lives in the unit's .bss block.
void fn_80396DE8(u8* obj) {
    u8* base = lbl_805365E0;
    if (*(s32*)lbl_805365E0 == 0) {
        OSInitMutex((OSMutex*)(base + 4));
        OSInitCond((OSCond*)(base + 0x1c));
        *(s32*)base = 1;
    }
    OSLockMutex((OSMutex*)(base + 4));
    while (*(s32*)(obj + 0xc) != 0) {
        OSWaitCond((OSCond*)(base + 0x1c), (OSMutex*)(base + 4));
    }
    OSUnlockMutex((OSMutex*)(base + 4));
}

// NHTTPi_NotifyCompletion
void fn_80396E70(u8* obj) {
    u8* base = lbl_805365E0;
    if (*(s32*)lbl_805365E0 == 0) {
        OSInitMutex((OSMutex*)(base + 4));
        OSInitCond((OSCond*)(base + 0x1c));
        *(s32*)base = 1;
    }
    OSLockMutex((OSMutex*)(base + 4));
    *(s32*)(obj + 0xc) = 0;
    OSSignalCond((OSCond*)(base + 0x1c));
    OSUnlockMutex((OSMutex*)(base + 4));
}

// HYPOTHESIS: singly linked list head in lbl_805A1150, next at 0x20; op selects the match key.
int NHTTPi_ControlConnectionList(int sys, int key, int op) {
    u8* found = 0;
    u8* n;
    u8** pp;
    NHTTPi_lockReqList((OSMutex*)sys);
    if ((u32)op == 3) {
        *(u8**)(key + 0x20) = *(u8**)lbl_805A1150;
        *(u8**)lbl_805A1150 = (u8*)key;
        found = (u8*)key;
    } else {
        for (pp = (u8**)lbl_805A1150; (n = *pp) != 0; pp = (u8**)(*pp + 0x20)) {
            switch (op) {
            case 0:
                if ((u32)n == (u32)key) found = n;
                break;
            case 1:
                if (*(u32*)(n + 0x10) == (u32)key) found = n;
                break;
            case 2:
                if (*(u32*)(n + 0x14) == (u32)key) found = n;
                break;
            case 4:
                if ((u32)n == (u32)key) { *pp = *(u8**)(n + 0x20); found = n; }
                break;
            }
            if (found != 0) break;
        }
    }
    NHTTPi_unlockReqList((OSMutex*)sys);
    return (int)found;
}

int NHTTPi_CommitConnectionList(int a, int b) {
    // HYPOTHESIS: -1 when the list update returns 0, else 0.
    int v = NHTTPi_ControlConnectionList(a, b, 3);
    return ~(v | -v) >> 31;
}

int NHTTPi_OmitConnectionList(int a, int b) {
    // HYPOTHESIS: -1 when the list update returns 0, else 0.
    int v = NHTTPi_ControlConnectionList(a, b, 4);
    return ~(v | -v) >> 31;
}

void* NHTTPi_Connection2Request(int a, int b) {
    u8* link = (u8*)NHTTPi_ControlConnectionList(a, b, 0);
    if (link != 0) {
        return *(void**)(link + 0x10);
    }
    return 0;
}

void* NHTTPi_Connection2Response(int a, int b) {
    u8* link = (u8*)NHTTPi_ControlConnectionList(a, b, 0);
    if (link != 0) {
        return *(void**)(link + 0x14);
    }
    return 0;
}

void* NHTTPi_Request2Connection(int a, int b) {
    return (void*)NHTTPi_ControlConnectionList(a, b, 1);
}

void* NHTTPi_Response2Connection(int a, int b) {
    return (void*)NHTTPi_ControlConnectionList(a, b, 2);
}

void* NHTTPi_GetConnection(int a, int b) {
    return (void*)NHTTPi_ControlConnectionList(a, b, 0);
}

void* NHTTPi_GetRequest(int a, int b) {
    u8* link = (u8*)NHTTPi_ControlConnectionList(a, b, 0);
    if (link != 0) {
        return *(void**)(link + 0x10);
    }
    return (void*)b;
}

void* NHTTPi_GetResponse(int a, int b) {
    u8* link = (u8*)NHTTPi_ControlConnectionList(a, b, 0);
    if (link != 0) {
        return *(void**)(link + 0x14);
    }
    return (void*)b;
}

int NHTTPi_GetConnectionListLength(void) {
    NHTTPConnNode* node = *(NHTTPConnNode**)lbl_805A1150;
    int count = 0;
    while (node != 0) {
        node = node->next;
        count++;
    }
    return count;
}

int NHTTPi_PostSendCallback(int mutex, void* connection, void* body, int offset) {
    void* postData;
    int postLength;
    int result = -1;
    NHTTPConnectionStatus* conn = connection;
    if (NHTTPi_ControlConnectionList(mutex, (int)conn, 0) != 0) {
        NHTTPConnectionStatus* found = (void*)NHTTPi_ControlConnectionList(mutex, (int)conn, 0);
        NHTTPThreadResponse* response = found != 0 ? found->response : 0;
        if (response != 0 && conn->callback != 0) {
            NHTTPCallbackData data;
            data.body = body;
            data.length = (int)conn->postData;
            data.unk8 = conn->postLength;
            data.offset = offset;
            result = ((int (*)(void*, int, void*))conn->callback)(conn, 1, &data);
            postLength = data.unk8;
            postData = (void*)data.length;
            found = (void*)NHTTPi_ControlConnectionList(mutex, (int)conn, 0);
            if (found != 0) {
                found->postData = postData;
                found->postLength = postLength;
            }
        }
    }
    return result;
}

void NHTTPi_BufferFullCallback(int mutex, void* connection) {
    void* body;
    int length;
    int received;
    NHTTPConnectionStatus* conn = connection;
    if (NHTTPi_ControlConnectionList(mutex, (int)conn, 0) != 0) {
        NHTTPConnectionStatus* found = (void*)NHTTPi_ControlConnectionList(mutex, (int)conn, 0);
        NHTTPThreadResponse* response = found != 0 ? found->response : 0;
        if (response != 0 && conn->callback != 0) {
            NHTTPCallbackData data;
            data.body = response->body;
            data.length = response->capacity;
            data.unk8 = response->received;
            ((int (*)(void*, int, void*))conn->callback)(conn, 2, &data);
            received = data.unk8;
            length = data.length;
            body = data.body;
            found = (void*)NHTTPi_ControlConnectionList(mutex, (int)conn, 0);
            if (found != 0) {
                found = (void*)NHTTPi_ControlConnectionList(mutex, (int)found, 0);
                response = found != 0 ? found->response : 0;
                if (response != 0) {
                    response->body = body;
                    response->capacity = length;
                    response->received = received;
                }
            }
        }
    }
}

void fn_8039738C(int mutex, void* connection) {
    void* body;
    int length;
    int received;
    NHTTPConnectionStatus* conn = connection;
    if (NHTTPi_ControlConnectionList(mutex, (int)conn, 0) != 0) {
        NHTTPConnectionStatus* found = (void*)NHTTPi_ControlConnectionList(mutex, (int)conn, 0);
        NHTTPThreadResponse* response = found != 0 ? found->response : 0;
        if (response != 0 && conn->callback != 0) {
            NHTTPCallbackData data;
            data.body = response->body;
            data.length = response->capacity;
            data.unk8 = response->received;
            ((int (*)(void*, int, void*))conn->callback)(conn, 3, &data);
            received = data.unk8;
            length = data.length;
            body = data.body;
            found = (void*)NHTTPi_ControlConnectionList(mutex, (int)conn, 0);
            if (found != 0) {
                found = (void*)NHTTPi_ControlConnectionList(mutex, (int)found, 0);
                response = found != 0 ? found->response : 0;
                if (response != 0) {
                    response->body = body;
                    response->capacity = length;
                    response->received = received;
                }
            }
        }
    }
}

// NHTTPi_CompleteCallback
int fn_803974A4(void* sys, void* conn) {
    typedef void (*NHTTPConnCb)(void*, int, int);
    if (NHTTPi_ControlConnectionList((int)sys, (int)conn, 0) != 0) {
        NHTTPConnCb cb = *(NHTTPConnCb*)((u8*)conn + 0x1c);
        if (cb != 0) {
            cb(conn, 4, 0);
        }
    }
}

void* NHTTPi_GetSystemInfoP(void) {
    if (*(s32*)lbl_805A1154 == 0) {
        u8* sys = lbl_80536620;
        *(u8**)lbl_805A1154 = sys;
        NHTTPi_InitBgnEndInfo((NHTTPBgnEndInfo*)sys);
        NHTTPi_InitListInfo((NHTTPListInfo*)(sys + 0x800));
        NHTTPi_InitRequestInfo((int*)(sys + 0x808));
        NHTTPi_InitMutexInfo((NHTTPReqListLock*)(sys + 0x80c));
        NHTTPi_InitThreadInfo((NHTTPThreadInfo*)(sys + 0x840));
    }
    return *(void**)lbl_805A1154;
}

void* NHTTPi_GetBgnEndInfoP(void* sys) {
    return sys;
}

void* NHTTPi_GetListInfoP(void* sys) {
    return (u8*)sys + 0x800;
}

void* NHTTPi_GetReqInfoP(void* sys) {
    return (u8*)sys + 0x808;
}

void* NHTTPi_GetThreadInfoP(void* sys) {
    return (u8*)sys + 0x840;
}

void* NHTTPi_GetMutexInfoP(void* sys) {
    return (u8*)sys + 0x80c;
}

void NHTTPi_SetVirtualContentLength(NHTTPVirtLen* obj, s32 len) {
    if (obj == 0) {
        return;
    }
    obj->virtualContentLength = len;
}

s32 NHTTPi_GetVirtualContentLength(NHTTPVirtLen* obj) {
    if (obj != 0) {
        return obj->virtualContentLength;
    }
    return 0;
}

void NHTTPi_InitConnectionList(void) {
    NHTTPConnNode* node = *(NHTTPConnNode**)lbl_805A1150;
    if (node != 0) {
        int count = 0;
        while (node != 0) {
            node = node->next;
            count++;
        }
        if (count != 0) {
            printf("*warning: %d connections rests! Please free connections.\n", count);
        }
    }
    *(s32*)lbl_805A1150 = 0;
}
