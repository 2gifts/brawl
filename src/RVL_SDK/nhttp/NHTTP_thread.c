#include <revolution/NHTTP/nhttp_internal.h>

static const char nhttpPostDisposition[] = "Content-Disposition: form-data; name=\"";
static const char nhttpPostBinaryType[] = "Content-Type: application/octet-stream\r\nContent-Transfer-Encoding: binary\r\n";
static const char nhttpPostEncodedType[] = "Content-Type: application/x-www-form-urlencoded\r\n";
static const char nhttpPostMultipartType[] = "Content-Type: multipart/form-data; boundary=";
void NHTTPi_InitThreadInfo(NHTTPThreadInfo* info) {
    info->createMessageQueue = 0;
}

void NHTTPi_IsCreateCommThreadMessageQueueOn(NHTTPThreadInfo* info) {
    info->createMessageQueue = 1;
}

s32 NHTTPi_IsCreateCommThreadMessageQueue(NHTTPThreadInfo* info) {
    return info->createMessageQueue;
}

int NHTTP_GetProgress(void* sys, int received, int total) {
    void* mutex = NHTTPi_GetMutexInfoP(sys);
    u8* head = *(u8**)NHTTPi_GetReqInfoP(sys);
    s32* outR = (s32*)received;
    s32* outT = (s32*)total;
    int ret;
    *outR = 0;
    *outT = 0;
    NHTTPi_lockReqList((OSMutex*)mutex);
    if (head != 0) {
        if (*(s32*)(*(u8* volatile*)(*(u8* volatile*)(head + 0xc) + 0x2c) + 0xc) != 0) {
            s32 len;
            *outR = *(s32*)(*(u8* volatile*)(*(u8* volatile*)(head + 0xc) + 0x2c) + 4);
            len = *(s32*)(*(u8* volatile*)(*(u8* volatile*)(head + 0xc) + 0x2c) + 0xc);
            if ((unsigned)(len + 0x10000) == 0xFFFFu) {
                len = 0;
            } else {
                len = *(s32*)(*(u8* volatile*)(*(u8* volatile*)(head + 0xc) + 0x2c) + 0xc);
            }
            *outT = len;
        }
        ret = 1;
    } else {
        ret = *(void**)NHTTPi_GetListInfoP(sys) != 0;
    }
    NHTTPi_unlockReqList((OSMutex*)mutex);
    return ret;
}

// The last four header bytes sit in a 4-byte window. len is the write count.
int fn_803931A8(u8* buf, int len) {
    u8 prev = buf[(len - 2) & 3];
    if ((s8)prev == 0x0d) {
        if ((s8)buf[(len - 1) & 3] == 0x0d) {
            return 1;
        }
    }
    if ((s8)prev == 0x0a) {
        if ((s8)buf[(len - 1) & 3] == 0x0a) {
            return 1;
        }
    }
    if ((s8)buf[(len - 4) & 3] == 0x0d && (s8)buf[(len - 3) & 3] == 0x0a && (s8)prev == 0x0d &&
        (s8)buf[(len - 1) & 3] == 0x0a) {
        return 1;
    }
    return 0;
}

// NHTTPi_SaveBuf
int fn_80393270(s32* a, u8* buf, int sock, s32* fill, u8* src, int len) {
    int n;
    int rem = len;
    while (rem > 0) {
        int sent;
        if (*a != 0) {
            return -1;
        }
        n = rem;
        if (n > 0x100 - *fill) {
            n = 0x100 - *fill;
        }
        NHTTPi_memcpy(buf + *fill, src, n);
        src += n;
        rem -= n;
        *fill = *fill + n;
        if (*fill == 0x100) {
            sent = fn_803925B8((u8*)a, sock, (char*)buf, 0x100, 0);
            if (sent <= 0) {
                return sent;
            }
            *fill = *fill - sent;
        }
    }
    return len;
}

// NHTTPi_GetPostContentlength
int fn_80393350(int a, s32* obj, void* data, int* out, int mode) {
    int total = 0;
    u8* req = (u8*)NHTTPi_Request2Connection(a, (int)obj);
    if (req == 0) {
        return 0;
    }
    *(s32*)(req + 0x24) = 0;
    for (;;) {
        int len;
        u8* p;
        if (*obj != 0) {
            return 0;
        }
        *(s32*)(req + 0x28) = 0;
        if (NHTTPi_PostSendCallback(a, req, data, total) < 0) {
            return 0;
        }
        len = *(s32*)(req + 0x28);
        p = *(u8**)(req + 0x24);
        if (len == 0) {
            break;
        }
        if (p == 0) {
            return 0;
        }
        total += len;
        switch (mode) {
        case 0:
        case 1:
            *out += len;
            break;
        case 2:
            *out += fn_80392880((const char*)p, len);
            break;
        }
    }
    return 1;
}

int NHTTPi_SendPostData(int mutex, s32* req, u8* buffer, void* body, int socket, s32* fill, int mode) {
    int result;
    int offset;
    unsigned int length;
    unsigned int i;
    NHTTPConnectionStatus* conn;
    offset = 0;
    conn = NHTTPi_Request2Connection(mutex, (int)req);
    if (conn == 0) return 3;
    conn->postData = 0;
    for (;;) {
        u8* data;

        if (*req != 0) return 3;
        conn->postLength = 0;
        if (NHTTPi_PostSendCallback(mutex, conn, body, offset) < 0) return 3;
        length = conn->postLength;
        data = conn->postData;
        if (length == 0) break;
        if (data == 0) return 3;
        offset += length;
        switch (mode) {
        case 0:
        case 1:
            result = fn_80393270(req, buffer, socket, fill, data, length);
            if (result < 0) return 1;
            if (result == 0) return 2;
            break;
        case 2:
            {
                for (i = 0; i < length; i++) {
                    u8 encoded[3];
                    int count;
                    NHTTPi_memclr(encoded, 3);
                    count = NHTTPi_encodeUrlChar(encoded, data[i]);
                    result = fn_80393270(req, buffer, socket, fill, encoded, count);
                    if (result < 0) return 1;
                    if (result == 0) return 2;
                }
            }
            break;
        }
    }
    return 0;
}

// NHTTPi_BufFull
int fn_803935E4(int a, u32* b) {
    int r = 0;
    int full = fn_80391144(b, b[1]);
    if (b[7] == 0 || b[10] == 0 || full != 0) {
        void* resp = NHTTPi_Response2Connection(a, (int)b);
        if (resp != 0) {
            NHTTPi_BufferFullCallback(a, resp);
            if (b[10] != 0 && b[7] != 0) {
                if (fn_80391144(b, b[1]) == 0) {
                    r = 1;
                }
            }
        }
    } else if (full == 0) {
        r = 1;
    }
    return r;
}

// NHTTPi_SendData
int fn_803936B0(u8* obj, void* buf, int len) {
    void* sys = NHTTPi_GetSystemInfoP();
    NHTTPBgnEndInfo* bgn = (NHTTPBgnEndInfo*)NHTTPi_GetBgnEndInfoP(sys);
    u8* thr = (u8*)NHTTPi_GetThreadInfoP(sys);
    s32** req = (s32**)NHTTPi_GetReqInfoP(sys);
    void* q = (void*)(*req)[3];
    void* t = thr + 0x360;
    int r;
    if (len == 0) {
        return 0;
    }
    r = fn_80393270(q, t, bgn->unk_7d0, (s32*)(obj + 0x324), buf, len);
    if (r < 0) {
        return 1;
    }
    if (r == 0) {
        return 2;
    }
    return 0;
}

static inline int nhttpSendProxyAuthorization(NHTTPThreadState* thread) {
    NHTTPThreadRequest* req = (*(NHTTPActiveRequest**)NHTTPi_GetReqInfoP(NHTTPi_GetSystemInfoP()))->request;
    int result;
    if (req->proxyAuthLength == 0) return 0;
    result = fn_803936B0((u8*)thread, (void*)"Proxy-Authorization: Basic ", 27);
    if (result != 0) return result;
    result = fn_803936B0((u8*)thread, req->proxyAuth, req->proxyAuthLength);
    if (result != 0) return result;
    result = fn_803936B0((u8*)thread, "\r\n", 2);
    return result != 0 ? result : 0;
}

// NHTTPi_SendProxyConnectMethod
int fn_8039375C(NHTTPThreadState* thread) {
    void* sys = NHTTPi_GetSystemInfoP();
    NHTTPThreadRequest* req = (*(NHTTPActiveRequest**)NHTTPi_GetReqInfoP(sys))->request;
    u8* threadInfo = NHTTPi_GetThreadInfoP(sys);
    NHTTPBgnEndInfo* bgn = NHTTPi_GetBgnEndInfoP(sys);
    u8* scratch = threadInfo + 0x360;
    char port[12];
    int digits = NHTTPi_intToStr(port, req->port);
    int result;
    result = fn_803936B0((u8*)thread, (void*)"CONNECT ", 8);
    if (result != 0) return result;
    result = fn_803936B0((u8*)thread, req->url + 8, req->hostLength - 8);
    if (result != 0) return result;
    result = fn_803936B0((u8*)thread, ":", 1);
    if (result != 0) return result;
    result = fn_803936B0((u8*)thread, port, digits);
    if (result != 0) return result;
    result = fn_803936B0((u8*)thread, (void*)" HTTP/1.1\r\n", 11);
    if (result != 0) return result;
    result = fn_803936B0((u8*)thread, "Host: ", 6);
    if (result != 0) return result;
    result = fn_803936B0((u8*)thread, req->url + 8, req->hostLength - 8);
    if (result != 0) return result;
    result = fn_803936B0((u8*)thread, ":", 1);
    if (result != 0) return result;
    result = fn_803936B0((u8*)thread, port, digits);
    if (result != 0) return result;
    result = fn_803936B0((u8*)thread, "\r\n", 2);
    if (result != 0) return result;
    result = fn_803936B0((u8*)thread, (void*)"Content-Length: 0\r\nPragma: no-cache\r\n", 37);
    if (result != 0) return result;
    result = nhttpSendProxyAuthorization(thread);
    if (result != 0) return result;
    fn_803936B0((u8*)thread, "\r\n", 2);
    if (thread->sent > 0) {
        result = fn_803925B8((u8*)req, bgn->unk_7d0, (char*)scratch, thread->sent, 0);
        if (result < 0) return 1;
        if (result == 0) return 2;
    }
    thread->sent = 0;
    NHTTPi_memclr(scratch, 0x100);
    return 0;
}

// NHTTPi_RecvProxyConnectHeader
int fn_80393A04(NHTTPThreadState* thread) {
    void* sys = NHTTPi_GetSystemInfoP();
    NHTTPActiveRequest** active = NHTTPi_GetReqInfoP(sys);
    u8* threadInfo = NHTTPi_GetThreadInfoP(sys);
    NHTTPBgnEndInfo* bgn = NHTTPi_GetBgnEndInfoP(sys);
    void* mutex = NHTTPi_GetMutexInfoP(sys);
    u8* scratch = threadInfo + 0x360;
    NHTTPThreadRequest* req = (*active)->request;
    NHTTPThreadResponse* response = req->response;
    int success = 0;
    int length = 0;
    char header[0x200];
    for (;;) {
        int count = NHTTPi_SocRecv(mutex, req, bgn->unk_7d0, header + length, 0x200 - length, 0);
        char* p;
        int i;
        int ended;
        length += count;
        response->statusCode = NHTTPi_strToInt((u8*)(header + 9), 3);
        if (fn_80392744((char*)header, "HTTP/", 5) == 0 && header[8] == ' ' && response->statusCode == 200) {
            success = 1;
        }
        i = 0;
        ended = 0;
        for (p = header; i < length; p++, i++) {
            if (i > 1 && p[-1] == '\r' && p[0] == '\r') {
                ended = 1;
            } else if (i > 1 && p[-1] == '\n' && p[0] == '\n') {
                ended = 1;
            } else if (i > 3 && p[-3] == '\r' && p[-2] == '\n' && p[-1] == '\r' && p[0] == '\n') {
                ended = 1;
            }
        }
        if (ended != 0) {
            return success != 0;
        }
        if (count < 0) {
            return 0;
        }
        if (length < 0x200) {
            continue;
        }
        count = NHTTPi_SocRecv(mutex, req, bgn->unk_7d0, scratch, 1, 0);
        if (count < 0) {
            return 0;
        }
        if (count != 0) {
            return 0;
        }
    }
}

// NHTTPi_SendHeaderList
int fn_80393BFC(u8* obj) {
    u8* req = (u8*)*(s32**)NHTTPi_GetReqInfoP(NHTTPi_GetSystemInfoP());
    u8* conn = *(u8**)(req + 0xc);
    NHTTPHdrNode* node = (NHTTPHdrNode*)NHTTPi_getHdrFromList((NHTTPLink**)(conn + 0x30));
    int r;
    while (node != 0) {
        r = fn_803936B0(obj, (void*)node->name, NHTTPi_strlen(node->name));
        if (r != 0) {
            return r;
        }
        r = fn_803936B0(obj, ": ", 2);
        if (r != 0) {
            return r;
        }
        r = fn_803936B0(obj, (void*)node->value, NHTTPi_strlen(node->value));
        if (r != 0) {
            return r;
        }
        r = fn_803936B0(obj, "\r\n", 2);
        if (r != 0) {
            return r;
        }
        NHTTPi_free(node);
        node = (NHTTPHdrNode*)NHTTPi_getHdrFromList((NHTTPLink**)(conn + 0x30));
    }
    return 0;
}

// NHTTPi_SendProcPostDataRaw
int fn_80393CF4(u8* obj) {
    void* sys = NHTTPi_GetSystemInfoP();
    int mutex = (int)NHTTPi_GetMutexInfoP(sys);
    u8* conn = (u8*)((s32**)NHTTPi_GetReqInfoP(sys))[0][3];
    u8* thr = (u8*)NHTTPi_GetThreadInfoP(sys);
    NHTTPBgnEndInfo* bgn = (NHTTPBgnEndInfo*)NHTTPi_GetBgnEndInfoP(sys);
    int len = 0;
    void* t = thr + 0x360;
    char tmp[12];
    int n;
    int r;
    if (*(s32*)(conn + 0x248) == 0) {
        if (fn_80393350(mutex, (s32*)conn, 0, &len, 0) == 0) {
            return 3;
        }
    } else {
        len = *(s32*)(conn + 0x24c);
    }
    n = NHTTPi_intToStr(tmp, len);
    r = fn_803936B0(obj, (void*)"Content-Length: ", 0x10);
    if (r != 0) {
        return r;
    }
    r = fn_803936B0(obj, tmp, n);
    if (r != 0) {
        return r;
    }
    r = fn_803936B0(obj, "\r\n", 2);
    if (r != 0) {
        return r;
    }
    r = fn_803936B0(obj, "\r\n", 2);
    if (r != 0) {
        return r;
    }
    if (*(s32*)(conn + 0x248) == 0) {
        r = NHTTPi_SendPostData(mutex, (s32*)conn, (u8*)t, 0, bgn->unk_7d0, (s32*)(obj + 0x324), 0);
        if (r != 0) {
            return r;
        }
    } else {
        r = fn_803936B0(obj, *(void**)(conn + 0x248), *(s32*)(conn + 0x24c));
        if (r != 0) {
            return r;
        }
    }
    return 0;
}

// NHTTPi_SendProcPostDataBinary
int fn_80393E7C(NHTTPThreadState* thread) {
    void* sys = NHTTPi_GetSystemInfoP();
    int mutex = (int)NHTTPi_GetMutexInfoP(sys);
    NHTTPThreadRequest* req = (*(NHTTPActiveRequest**)NHTTPi_GetReqInfoP(sys))->request;
    u8* threadInfo = NHTTPi_GetThreadInfoP(sys);
    NHTTPBgnEndInfo* bgn = NHTTPi_GetBgnEndInfoP(sys);
    int length = 0;
    u8* scratch = threadInfo + 0x360;
    NHTTPHdrNode* node = req->postData;
    char buffer[12];
    int digits;
    int result;
    while (node != 0) {
        length += 22;
        length += NHTTPi_strlen(node->name) + 41;
        if (node->extra2 != 0) length += 75;
        length += 2;
        if (node->value == 0) {
            if (fn_80393350(mutex, (s32*)req, (void*)node->name, &length, 1) == 0) return 3;
        } else {
            length += node->extra;
        }
        length += 2;
        if (node == req->postData->next) break;
        node = node->prev;
    }
    length += 24;
    digits = NHTTPi_intToStr(buffer, length);
    result = fn_803936B0((u8*)thread, (void*)nhttpPostMultipartType, 44);
    if (result != 0) return result;
    result = fn_803936B0((u8*)thread, req->boundary + 2, 18);
    if (result != 0) return result;
    result = fn_803936B0((u8*)thread, "\r\n", 2);
    if (result != 0) return result;
    result = fn_803936B0((u8*)thread, (void*)"Content-Length: ", 16);
    if (result != 0) return result;
    result = fn_803936B0((u8*)thread, buffer, digits);
    if (result != 0) return result;
    result = fn_803936B0((u8*)thread, "\r\n", 2);
    if (result != 0) return result;
    result = fn_803936B0((u8*)thread, "\r\n", 2);
    if (result != 0) return result;
    node = req->postData;
    while (node != 0) {
        result = fn_803936B0((u8*)thread, req->boundary, 20);
        if (result != 0) return result;
        result = fn_803936B0((u8*)thread, "\r\n", 2);
        if (result != 0) return result;
        result = fn_803936B0((u8*)thread, (void*)nhttpPostDisposition, 38);
        if (result != 0) return result;
        result = fn_803936B0((u8*)thread, (void*)node->name, NHTTPi_strlen(node->name));
        if (result != 0) return result;
        result = fn_803936B0((u8*)thread, "\"\r\n", 3);
        if (result != 0) return result;
        if (node->extra2 != 0) {
            result = fn_803936B0((u8*)thread, (void*)nhttpPostBinaryType, 75);
            if (result != 0) return result;
        }
        result = fn_803936B0((u8*)thread, "\r\n", 2);
        if (result != 0) return result;
        if (node->value == 0) {
            result = NHTTPi_SendPostData(mutex, (s32*)req, scratch, (void*)node->name, bgn->unk_7d0, &thread->sent, 1);
            if (result != 0) return result;
        } else {
            result = fn_803936B0((u8*)thread, (void*)node->value, node->extra);
            if (result != 0) return result;
        }
        result = fn_803936B0((u8*)thread, "\r\n", 2);
        if (result != 0) return result;
        if (node == req->postData->next) break;
        node = node->prev;
    }
    result = fn_803936B0((u8*)thread, req->boundary, 20);
    if (result != 0) return result;
    result = fn_803936B0((u8*)thread, "--\r\n", 4);
    return result != 0 ? result : 0;
}

// NHTTPi_SendProcPostDataAscii
int fn_80394220(NHTTPThreadState* thread) {
    void* sys = NHTTPi_GetSystemInfoP();
    int mutex = (int)NHTTPi_GetMutexInfoP(sys);
    NHTTPThreadRequest* req = (*(NHTTPActiveRequest**)NHTTPi_GetReqInfoP(sys))->request;
    u8* threadInfo = NHTTPi_GetThreadInfoP(sys);
    NHTTPBgnEndInfo* bgn = NHTTPi_GetBgnEndInfoP(sys);
    int length = 0;
    u8* scratch = threadInfo + 0x360;
    NHTTPHdrNode* node = req->postData;
    char buffer[12];
    int digits;
    int result;
    while (node != 0) {
        int encoded = fn_80392810(node->name);
        length += encoded;
        length++;
        if (node->value == 0) {
            if (fn_80393350(mutex, (s32*)req, (void*)node->name, &length, 2) == 0) {
                return 3;
            }
        } else {
            length += fn_80392810(node->value);
        }
        if (node == req->postData->next) {
            break;
        }
        length++;
        node = node->prev;
    }
    digits = NHTTPi_intToStr(buffer, length);
    result = fn_803936B0((u8*)thread, (void*)nhttpPostEncodedType, 0x31);
    if (result != 0) {
        return result;
    }
    result = fn_803936B0((u8*)thread, (void*)"Content-Length: ", 0x10);
    if (result != 0) {
        return result;
    }
    result = fn_803936B0((u8*)thread, buffer, digits);
    if (result != 0) {
        return result;
    }
    result = fn_803936B0((u8*)thread, "\r\n", 2);
    if (result != 0) {
        return result;
    }
    result = fn_803936B0((u8*)thread, "\r\n", 2);
    if (result != 0) {
        return result;
    }
    node = req->postData;
    while (node != 0) {
        int i;
        for (i = 0; (s8)node->name[i] != 0; i++) {
            digits = NHTTPi_encodeUrlChar((u8*)buffer, node->name[i]);
            result = fn_803936B0((u8*)thread, buffer, digits);
            if (result != 0) {
                return result;
            }
        }
        result = fn_803936B0((u8*)thread, "=", 1);
        if (result != 0) {
            return result;
        }
        if (node->value == 0) {
            result = NHTTPi_SendPostData(mutex, (s32*)req, scratch, (void*)node->name, bgn->unk_7d0, &thread->sent, 2);
            if (result != 0) {
                return result;
            }
        } else {
            for (i = 0; (s8)node->value[i] != 0; i++) {
                digits = NHTTPi_encodeUrlChar((u8*)buffer, node->value[i]);
                result = fn_803936B0((u8*)thread, buffer, digits);
                if (result != 0) {
                    return result;
                }
            }
        }
        if (node == req->postData->next) {
            break;
        }
        result = fn_803936B0((u8*)thread, "&", 1);
        if (result != 0) {
            return result;
        }
        node = node->prev;
    }
    return 0;
}

// NHTTPi_ThreadReqEnd
void fn_803944E4(NHTTPThreadState* thread) {
    void* sys = NHTTPi_GetSystemInfoP();
    NHTTPBgnEndInfo* bgn = NHTTPi_GetBgnEndInfoP(sys);
    NHTTPActiveRequest** active = NHTTPi_GetReqInfoP(sys);
    OSMutex* mutex = NHTTPi_GetMutexInfoP(sys);
    NHTTPThreadRequest* req = (*active)->request;
    NHTTPThreadResponse* response = req->response;
    NHTTPConnectionStatus* conn = NHTTPi_Request2Connection((int)mutex, (int)req);
    if (req->cancelled != 0) {
        thread->error = 8;
        thread->reuseConnection = 0;
    }
    if (thread->reuseConnection == 0 && bgn->unk_7d0 >= 0) {
        if (fn_80391F5C(mutex, (u8*)req, bgn->unk_7d0) < 0) {
            thread->error = 10;
        }
        bgn->unk_7d0 = -1;
    }
    if (thread->error == 0) {
        response->completed = 1;
    } else {
        response->completed = 0;
        NHTTPi_SetError(bgn, thread->error);
        if (response->body == thread->unk104) {
            response->body = 0;
            response->capacity = 0;
        }
    }
    if (conn != 0) {
        conn->error = thread->error;
    }
    NHTTPi_lockReqList(mutex);
    NHTTPi_free(*active);
    *active = 0;
    NHTTPi_unlockReqList(mutex);
    fn_80391888(mutex, req);
    if (conn != 0 && response->completed != 0) {
        conn->status = 5;
    }
    fn_803974A4(mutex, conn);
    if (conn != 0) {
        fn_80396E70((u8*)conn);
    }
}

// NHTTPi_ThreadExecReqQueue
int fn_80394664(s32* out) {
    void* sys = NHTTPi_GetSystemInfoP();
    OSMutex* mutex = (OSMutex*)NHTTPi_GetMutexInfoP(sys);
    NHTTPLink* link;
    NHTTPi_lockReqList(mutex);
    link = NHTTPi_getReqFromReqQueue((NHTTPLink**)NHTTPi_GetListInfoP(sys));
    if (link != 0) {
        NHTTPLink** req = (NHTTPLink**)NHTTPi_GetReqInfoP(sys);
        *out = (s32)link->data;
        *req = link;
    } else {
        *out = -1;
    }
    NHTTPi_unlockReqList(mutex);
    if (*out < 0) {
        NHTTPi_idleCommThread((OSMessageQueue*)NHTTPi_GetThreadInfoP(sys));
        return 0;
    }
    return 1;
}

// NHTTPi_ThreadHostAddrProc
int fn_8039471C(NHTTPThreadState* thread) {
    NHTTPThreadRequest* req = (*(NHTTPActiveRequest**)NHTTPi_GetReqInfoP(NHTTPi_GetSystemInfoP()))->request;
    char* host = req->host;
    if (req->proxy != 0) {
        host = req->proxyHost;
    }
    if (NHTTPi_strlen(host) == 0 || NHTTPi_strcmp(host, thread->host) != 0) {
        thread->address = fn_803926B8(req, host);
        if (thread->address == 0) {
            if (req->proxy != 0) {
                thread->error = 12;
                return 0;
            }
            thread->error = 4;
            return 0;
        }
    } else {
        thread->address = thread->previousAddress;
    }
    NHTTPi_memclr(thread->host, 0x100);
    NHTTPi_memcpy(thread->host, host, NHTTPi_strlen(host));
    thread->port = req->port;
    if (req->proxy != 0) {
        thread->port = req->proxyPort;
    }
    if (thread->address != thread->previousAddress || thread->port != thread->previousPort || req->ssl == 1) {
        thread->reuseConnection = 0;
    }
    thread->previousAddress = thread->address;
    thread->previousPort = thread->port;
    return 1;
}

// NHTTPi_ThreadConnectProc
int fn_80394870(NHTTPThreadState* thread) {
    void* sys = NHTTPi_GetSystemInfoP();
    NHTTPBgnEndInfo* bgn = NHTTPi_GetBgnEndInfoP(sys);
    NHTTPActiveRequest** active = NHTTPi_GetReqInfoP(sys);
    NHTTPThreadRequest* req = (*active)->request;
    OSMutex* mutex = NHTTPi_GetMutexInfoP(sys);
    if (thread->reuseConnection == 0) {
        if (bgn->unk_7d0 >= 0) {
            if (fn_80391F5C(mutex, (u8*)req, bgn->unk_7d0) < 0) {
                bgn->unk_7d0 = -1;
                thread->error = 10;
                return 0;
            }
        }
        bgn->unk_7d0 = fn_80391ED0(req);
        if (bgn->unk_7d0 < 0) {
            thread->error = 3;
            return 0;
        }
        NHTTPi_lockReqList(mutex);
        (*active)->socket = bgn->unk_7d0;
        NHTTPi_unlockReqList(mutex);
        if (req->cancelled != 0) {
            return 0;
        }
        if (fn_80391FC8(bgn, mutex, (s32*)req, bgn->unk_7d0, thread->address, thread->port) < 0) {
            if (req->proxy != 0) {
                thread->error = 13;
                return 0;
            }
            if (NHTTPi_GetSSLError(bgn) != 0) {
                thread->error = 14;
                return 0;
            }
            thread->error = 5;
            return 0;
        }
    } else {
        NHTTPi_lockReqList(mutex);
        (*active)->socket = bgn->unk_7d0;
        NHTTPi_unlockReqList(mutex);
    }
    return 1;
}

// NHTTPi_ThreadProxyProc
int fn_803949F0(NHTTPThreadState* thread) {
    void* sys = NHTTPi_GetSystemInfoP();
    NHTTPBgnEndInfo* bgn = NHTTPi_GetBgnEndInfoP(sys);
    NHTTPActiveRequest** active = NHTTPi_GetReqInfoP(sys);
    void* mutex = NHTTPi_GetMutexInfoP(sys);
    NHTTPThreadRequest* req = (*active)->request;
    int result;
    thread->error = 10;
    thread->sent = 0;
    if (req->ssl != 0 && req->proxy != 0) {
        result = fn_8039375C(thread);
        if (result != 0) {
            return result;
        }
        if (fn_80393A04(thread) == 0) {
            return 1;
        }
        result = NHTTPi_SocSSLConnect(bgn, mutex, req, bgn->unk_7d0);
        if (result != 0) {
            if (result == -0x3ec) {
                if (NHTTPi_GetSSLError(bgn) != 0) {
                    thread->error = 16;
                }
                return 1;
            }
            if (result == -0x3ed) {
                if (NHTTPi_GetSSLError(bgn) != 0) {
                    thread->error = 17;
                }
                return 1;
            }
            if (NHTTPi_GetSSLError(bgn) != 0) {
                thread->error = 14;
            }
            return 1;
        }
    }
    return 0;
}

static inline int nhttpSendAuthorization(NHTTPThreadState* thread) {
    NHTTPThreadRequest* req = (*(NHTTPActiveRequest**)NHTTPi_GetReqInfoP(NHTTPi_GetSystemInfoP()))->request;
    int result;
    if (req->authorizationLength == 0) return 0;
    result = fn_803936B0((u8*)thread, (void*)"Authorization: Basic ", 21);
    if (result != 0) return result;
    result = fn_803936B0((u8*)thread, req->authorization, req->authorizationLength);
    if (result != 0) return result;
    result = fn_803936B0((u8*)thread, "\r\n", 2);
    return result != 0 ? result : 0;
}

static inline int nhttpPostUsesMultipart(NHTTPThreadRequest* req) {
    NHTTPHdrNode* node;
    int mode = req->postMode;
    int binary;
    if (mode == 0) {
        NHTTPHdrNode* first = req->postData;
        binary = 0;
        node = first;
        while (node != 0) {
            if (node->extra2 != 0) {
                binary = 1;
                break;
            }
            if (node == first->next) break;
            node = node->prev;
        }
    } else {
        binary = mode == 2;
    }
    return binary;
}

// NHTTPi_ThreadSendProc
int fn_80394B44(NHTTPThreadState* thread) {
    void* sys = NHTTPi_GetSystemInfoP();
    NHTTPThreadRequest* req = (*(NHTTPActiveRequest**)NHTTPi_GetReqInfoP(sys))->request;
    int mutex = (int)NHTTPi_GetMutexInfoP(sys);
    NHTTPBgnEndInfo* bgn = NHTTPi_GetBgnEndInfoP(sys);
    NHTTPConnectionStatus* conn = NHTTPi_Request2Connection(mutex, (int)req);
    int schemeLength;
    u8* scratch = (u8*)NHTTPi_GetThreadInfoP(sys) + 0x360;
    int urlLength = NHTTPi_strlen(req->url);
    int result = 0;
    thread->error = 10;
    if (conn != 0) conn->status = 2;
    thread->sent = 0;
    switch (req->method) {
    case 0: result = fn_803936B0((u8*)thread, "GET ", 4); break;
    case 1: result = fn_803936B0((u8*)thread, "POST ", 5); break;
    case 2: result = fn_803936B0((u8*)thread, "HEAD ", 5); break;
    }
    if (result != 0) return result;
    if (req->proxy != 0 && req->ssl == 0) {
        result = fn_803936B0((u8*)thread, req->url, urlLength);
        if (result != 0) return result;
    } else if (urlLength > req->pathOffset) {
        result = fn_803936B0((u8*)thread, req->url + req->pathOffset, urlLength - req->pathOffset);
        if (result != 0) return result;
    } else {
        result = fn_803936B0((u8*)thread, "/", 1);
        if (result != 0) return result;
    }
    result = fn_803936B0((u8*)thread, (void*)" HTTP/1.1\r\n", 11);
    if (result != 0) return result;
    schemeLength = (req->ssl != 0) + 7;
    result = fn_803936B0((u8*)thread, "Host: ", 6);
    if (result != 0) return result;
    result = fn_803936B0((u8*)thread, req->url + schemeLength, req->hostLength - schemeLength);
    if (result != 0) return result;
    result = fn_803936B0((u8*)thread, "\r\n", 2);
    if (result != 0) return result;
    if (req->proxy != 0 && req->ssl == 0) {
        result = nhttpSendProxyAuthorization(thread);
        if (result != 0) return result;
    }
    result = nhttpSendAuthorization(thread);
    if (result != 0) return result;
    result = fn_80393BFC((u8*)thread);
    if (result != 0) return result;
    if (req->method == 1) {
        if (req->rawPost != 0) result = fn_80393CF4((u8*)thread);
        else if (nhttpPostUsesMultipart(req)) result = fn_80393E7C(thread);
        else result = fn_80394220(thread);
        if (result != 0) {
            if (result == 3) thread->error = 3;
            return result;
        }
    } else {
        result = fn_803936B0((u8*)thread, "\r\n", 2);
        if (result != 0) return result;
    }
    result = 0;
    if (thread->sent > 0) {
        int count = fn_803925B8((u8*)req, bgn->unk_7d0, (char*)scratch, thread->sent, 0);
        thread->sent = 0;
        NHTTPi_memclr(scratch, 0x100);
        if (count < 0) result = 1;
        if (count == 0) result = 2;
    }
    thread->sent = 0;
    NHTTPi_memclr(scratch, 0x100);
    return result;
}

// NHTTPi_ThreadRecvHeaderProc
int fn_80394FE0(NHTTPThreadState* thread) {
    NHTTPThreadRequest* req;
    NHTTPThreadResponse* response;
    int mutex;
    NHTTPConnectionStatus* conn;
    NHTTPBgnEndInfo* bgn;
    int offset;
    s8* dest;
    NHTTPHdrBlock* block;
    int count;
    void* sys;
    u8 recent[4];
    sys = NHTTPi_GetSystemInfoP();
    req = (*(NHTTPActiveRequest**)NHTTPi_GetReqInfoP(sys))->request;
    response = req->response;
    mutex = (int)NHTTPi_GetMutexInfoP(sys);
    conn = NHTTPi_Request2Connection(mutex, (int)req);
    bgn = NHTTPi_GetBgnEndInfoP(sys);
    // BYTES: the original clears this four-byte ring with one word store.
    *(u32*)recent = 0;
    if (conn != 0) conn->status = 3;
    response->headerLength = 0;
    NHTTPi_memclr(thread->statusLine, 14);
    block = response->blocks;
    thread->received = 0;
    for (;;) {

        if (req->cancelled != 0) return 0;
        if (thread->received < 0x400) {
            count = NHTTPi_SocRecv(mutex, req, bgn->unk_7d0,
                response->inlineHeader + thread->received, 1, 0);
            recent[thread->received & 3] = response->inlineHeader[thread->received];
        } else {
            offset = thread->received & 0x1ff;
            if (offset == 0) {
                if (block != 0) {
                    block->next = NHTTPi_alloc(sizeof(NHTTPHdrBlock), 4);
                    block = block->next;
                } else {
                    block = NHTTPi_alloc(sizeof(NHTTPHdrBlock), 4);
                    response->blocks = block;
                }
                if (block == 0) {
                    thread->error = 1;
                    return 0;
                }
                block->next = 0;
            }
            dest = block->data + offset;
            count = NHTTPi_SocRecv(mutex, req, bgn->unk_7d0, dest, 1, 0);
            recent[thread->received & 3] = *dest;
        }
        if (count <= 0) {
            thread->error = 10;
            return 0;
        }
        thread->received += count;
        if (fn_803931A8(recent, thread->received) != 0) break;
    }
    response->headerLength = thread->received;
    if (response->headerLength == 0) {
        thread->error = 7;
        return 0;
    }
    return 1;
}

// NHTTPi_ThreadParseHeaderProc
int fn_803951CC(NHTTPThreadState* thread) {
    NHTTPThreadResponse* response;
    NHTTPThreadRequest* req;
    void* sys;
    u8* scratch;
    int colon;
    int start;
    int length;
    sys = NHTTPi_GetSystemInfoP();
    req = (*(NHTTPActiveRequest**)NHTTPi_GetReqInfoP(sys))->request;
    response = req->response;
    scratch = (u8*)NHTTPi_GetThreadInfoP(sys) + 0x360;
    if (NHTTPi_loadFromHdrRecvBuf(response, thread->statusLine, 0, 14) == 0) {
        thread->error = 7;
        return 0;
    }
    if (fn_80392744(thread->statusLine, "HTTP/", 5) != 0) {
        thread->error = 7;
        return 0;
    }
    if (thread->statusLine[8] != ' ') {
        thread->error = 7;
        return 0;
    }
    response->statusCode = NHTTPi_strToInt((u8*)thread->statusLine + 9, 3);
    if (response->statusCode < 0) {
        thread->error = 7;
        return 0;
    }
    if (fn_80390B20((NHTTPHdrRecvBuf*)response, 12, response->headerLength, &colon, 0) < 0) {
        thread->error = 7;
        return 0;
    }
    length = NHTTPi_getHeaderValue((NHTTPHdrRecvBuf*)response, "Content-Length", &start);
    thread->contentLength = length;
    if (length == 0) {
        thread->error = 0;
        return 0;
    }
    if (length > 0x100) {
        thread->error = 7;
        return 0;
    }
    if (length > 0) {
        if (NHTTPi_loadFromHdrRecvBuf(response, scratch, start, length) == 0) {
            thread->error = 7;
            return 0;
        }
        thread->contentLength = NHTTPi_strToInt(scratch, thread->contentLength);
        if (thread->contentLength < 0) {
            thread->error = 7;
            return 0;
        }
        response->contentLength = thread->contentLength;
    } else {
        response->contentLength = -1;
    }
    if (req->ssl != 0) {
        thread->reuseConnection = 0;
    } else {
        length = NHTTPi_getHeaderValue((NHTTPHdrRecvBuf*)response, "Connection", &start);
        if (length == 0) {
            thread->error = 7;
            thread->reuseConnection = 0;
            return 0;
        }
        if (length > 0x100) {
            thread->reuseConnection = 0;
        } else if (length > 0) {
            int keep = 0;
            int* keepPtr = &keep; // MATCH-ONLY: reading keep through a pointer keeps the zero in its register.
            if (fn_80390E10((NHTTPHdrRecvBuf*)response, start, start + length, "Keep-Alive", 0) == 0) {
                thread->reuseConnection = 1;
            } else {
                thread->reuseConnection = *keepPtr;
            }
        } else {
            thread->reuseConnection = 0;
        }
    }
    length = NHTTPi_getHeaderValue((NHTTPHdrRecvBuf*)response, "Transfer-Encoding", &start);
    thread->chunked = length;
    if (length == 0) {
        thread->error = 7;
        return 0;
    }
    if (length > 0x100) {
        thread->chunked = 0;
    } else {
        thread->chunked = length > 0 ? fn_80390E10((NHTTPHdrRecvBuf*)response, start, start + length, "chunked", ';') == 0 : 0;
    }
    thread->error = 0;
    response->headerParsed = 1;
    return 1;
}

static inline int nhttpReadLineEnd(int mutex, NHTTPThreadRequest* req, int socket) {
    char recent[2];
    int i;
    int total;
    total = 0;
    recent[0] = 0;
    i = 0;
    recent[1] = 0;
    while (recent[i & 1] != '\r' || recent[(i - 1) & 1] != '\n') {
        int count = NHTTPi_SocRecv(mutex, req, socket, &recent[i & 1], 1, 0);
        if (count <= 0) return count;
        total += count;
        i++;
    }
    return total;
}

// NHTTPi_ThreadRecvBodyProc
int fn_803954C8(NHTTPThreadState* thread) {
    void* sys = NHTTPi_GetSystemInfoP();
    NHTTPThreadRequest* req = (*(NHTTPActiveRequest**)NHTTPi_GetReqInfoP(sys))->request;
    NHTTPThreadResponse* response = req->response;
    NHTTPBgnEndInfo* bgn = NHTTPi_GetBgnEndInfoP(sys);
    int mutex = (int)NHTTPi_GetMutexInfoP(sys);
    NHTTPConnectionStatus* conn = NHTTPi_Request2Connection(mutex, (int)req);
    u8* scratch = (u8*)NHTTPi_GetThreadInfoP(sys) + 0x360;
    int count;
    if (req->method == 2 || response->statusCode == 204 || response->statusCode == 304 ||
        (response->statusCode >= 100 && response->statusCode < 200)) return 1;
    NHTTPi_SetVirtualContentLength((NHTTPVirtLen*)conn, 0);
    if (conn != 0) conn->status = 4;
    if (thread->contentLength >= 0) {
        NHTTPi_SetVirtualContentLength((NHTTPVirtLen*)conn, thread->contentLength);
        while (thread->contentLength > 0) {
            if (thread->error != 6) {
                if (fn_803935E4(mutex, (u32*)response) == 0) {
                    thread->error = 6;
                    response->body = thread->unk104;
                    response->capacity = 0x200;
                }
            }
            if (thread->error == 6) {
                count = fn_80391180((void*)mutex, req, (void*)bgn->unk_7d0, 0, thread->contentLength, 0);
            } else {
                count = fn_80391180((void*)mutex, req, (void*)bgn->unk_7d0, response->received, thread->contentLength, 0);
            }
            if (count < 0) return 0;
            if (count == 0) break;
            if (thread->error != 6) {
                response->received += count;
                response->totalReceived += count;
            }
            thread->contentLength -= count;
        }
        if (thread->error != 6) {
            if (thread->contentLength != 0) {
                thread->error = fn_80391144(response, response->received) != 0 ? 6 : 10;
            } else {
                thread->error = 0;
            }
        }
    } else {
        thread->error = 10;
        if (thread->chunked != 0) {
            int chunkLength = -1;
            char recent[2];
            for (;;) {
                char* last[1]; // MATCH-ONLY: one-element array colours the address after the inlined reader.
                last[0] = recent;
                recent[0] = 0;
                recent[1] = 0;
                thread->received = 0;
                while (thread->received < 0x100) {
                    int digits;
                    char c;
                    count = NHTTPi_SocRecv(mutex, req, bgn->unk_7d0, scratch + thread->received, 1, 0);
                    if (count < 0) return 0;
                    digits = thread->received;
                    last[0][digits & 1] = scratch[digits];
                    c = last[0][digits & 1];
                    if ((s8)c == ';' || ((s8)c == '\n' && last[0][(digits - 1) & 1] == '\r')) {
                        if ((s8)c == '\n') digits--;
                        else if (nhttpReadLineEnd(mutex, req, bgn->unk_7d0) <= 0) return 0;
                        if (digits == 0) return 0;
                        chunkLength = fn_80392994(scratch, digits);
                        if (chunkLength < 0) return 0;
                        break;
                    }
                    thread->received++;
                }
                if (thread->received == 0x100) {
                    thread->error = 7;
                    return 0;
                }
                if (chunkLength <= 0) break;
                NHTTPi_SetVirtualContentLength((NHTTPVirtLen*)conn, chunkLength);
                while (chunkLength > 0) {
                    if (thread->error != 6) {
                        if (fn_803935E4(mutex, (u32*)response) == 0) {
                            thread->error = 6;
                            response->body = thread->unk104;
                            response->capacity = 0x200;
                        }
                    }
                    if (thread->error == 6) {
                        count = fn_80391180((void*)mutex, req, (void*)bgn->unk_7d0, 0, chunkLength, 0);
                    } else {
                        count = fn_80391180((void*)mutex, req, (void*)bgn->unk_7d0, response->received, chunkLength, 0);
                    }
                    if (count <= 0) return 0;
                    chunkLength -= count;
                    response->received += count;
                    response->totalReceived += count;
                    if (chunkLength == 0) {
                        if (NHTTPi_SocRecv(mutex, req, bgn->unk_7d0, scratch, 2, 0) <= 0) return 0;
                    }
                }
            }
            nhttpReadLineEnd(mutex, req, bgn->unk_7d0);
            thread->error = 0;
        } else {
            for (;;) {
                if (fn_803935E4(mutex, (u32*)response) == 0) {
                    thread->error = 6;
                    response->body = thread->unk104;
                    response->capacity = 0x200;
                }
                if (thread->error == 6) count = fn_80391160((void*)mutex, req, (void*)bgn->unk_7d0, 0, 0);
                else count = fn_80391160((void*)mutex, req, (void*)bgn->unk_7d0, response->received, 0);
                if (count < 0) return 0;
                if (count == 0) {
                    if (thread->error != 6) thread->error = 0;
                    break;
                }
                response->received += count;
                response->totalReceived += count;
            }
        }
    }
    conn = NHTTPi_Response2Connection(mutex, (int)response);
    if (thread->error == 0 && conn != 0) fn_8039738C(mutex, conn);
    return 1;
}

void NHTTPi_CommThreadProcMain(void* arg) {
    void* sys = NHTTPi_GetSystemInfoP();
    NHTTPBgnEndInfo* bgn = NHTTPi_GetBgnEndInfoP(sys);
    NHTTPActiveRequest** active = NHTTPi_GetReqInfoP(sys);
    NHTTPThreadState thread;
    thread.unk0 = -1;
    NHTTPi_memclr(thread.host, 0x100);
    NHTTPi_memclr(thread.unk104, 0x200);
    thread.address = -1;
    thread.previousAddress = -1;
    thread.sent = 0;
    thread.reuseConnection = 0;
    thread.chunked = 0;
    thread.unk334 = 0;
    thread.contentLength = 0;
    thread.error = 0;
    while (!bgn->shutdown) {
        if (thread.unk334 == 0) {
            if (!fn_80394664((s32*)&thread)) continue;
            if ((*active)->request->cancelled) {
                fn_803944E4(&thread);
                continue;
            }
            if (!fn_8039471C(&thread)) {
                fn_803944E4(&thread);
                continue;
            }
        }
        if (thread.unk334 == 1) thread.unk334 = 0;
        if (!fn_80394870(&thread)) {
            fn_803944E4(&thread);
            continue;
        }
        switch (fn_803949F0(&thread)) {
        case 0:
            break;
        case 2:
            thread.unk334 = 1;
            continue;
        case 1:
            fn_803944E4(&thread);
            continue;
        }
        switch (fn_80394B44(&thread)) {
        case 0:
            break;
        case 2:
            thread.unk334 = 1;
            continue;
        case 1:
        case 3:
            fn_803944E4(&thread);
            continue;
        }
        if ((*active)->request->cancelled) {
            fn_803944E4(&thread);
            continue;
        }
        if (!fn_80394FE0(&thread)) {
            fn_803944E4(&thread);
            continue;
        }
        if (!fn_803951CC(&thread)) {
            fn_803944E4(&thread);
            continue;
        }
        fn_803954C8(&thread);
        fn_803944E4(&thread);
    }
}
