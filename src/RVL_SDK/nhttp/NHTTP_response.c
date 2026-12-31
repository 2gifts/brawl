#include <revolution/NHTTP/nhttp_internal.h>

int NHTTPi_getHeaderValue(const NHTTPHdrRecvBuf* buf, const char* name, int* start) {
    int colon;
    int kind = 0;
    int pos;
    int next;
    pos = fn_80390B20((NHTTPHdrRecvBuf*)buf, 12, buf->length, &colon, &kind);
    while (pos > 0) {
        next = fn_80390B20((NHTTPHdrRecvBuf*)buf, pos, buf->length, &colon, &kind);
        if (colon > 0 && fn_80390E10((NHTTPHdrRecvBuf*)buf, pos, colon, name, 0) == 0) {
            if (colon + 1 < buf->length) {
                int end;
                next = fn_80390B20((NHTTPHdrRecvBuf*)buf, colon + 1, buf->length, 0, &kind);
                if (next <= 0) {
                    end = buf->length;
                } else {
                    if (next < kind) return -1;
                    end = next - kind;
                }
                pos = fn_80390D18((NHTTPHdrRecvBuf*)buf, colon + 1, end);
                if (pos < 0) pos = end;
                *start = pos;
                return end - pos;
            }
            return 0;
        }
        pos = next;
    }
    return -1;
}

// NHTTP_GetHeaderField
int fn_80391D8C(u8* resp, const char* name, char** out) {
    int start;
    int n;
    if (*(s32*)(resp + 0x14) == 0) {
        return -1;
    }
    if (*(void**)(resp + 0x24) != 0) {
        NHTTPi_free(*(void**)(resp + 0x24));
        *(void**)(resp + 0x24) = 0;
    }
    n = NHTTPi_getHeaderValue((NHTTPHdrRecvBuf*)resp, name, &start);
    if (n >= 0) {
        char* p = (char*)NHTTPi_alloc(n + 1, 4);
        *(char**)(resp + 0x24) = p;
        if (p == 0) {
            return -1;
        }
        p[n] = 0;
        NHTTPi_loadFromHdrRecvBuf(resp, *(char**)(resp + 0x24), start, n);
        *out = *(char**)(resp + 0x24);
        return n;
    }
    if (NHTTPi_strcmp("HTTPSTATUSCODE", name) == 0) {
        char* p = (char*)NHTTPi_alloc(4, 4);
        *(char**)(resp + 0x24) = p;
        if (p == 0) {
            return -1;
        }
        p[3] = 0;
        NHTTPi_loadFromHdrRecvBuf(resp, *(char**)(resp + 0x24), 9, 3);
        *out = *(char**)(resp + 0x24);
        return 3;
    }
    return -1;
}

// NHTTPi_SocOpen
int fn_80391ED0(void* req) {
    int fd = SOiSocket(2, 1, 0);
    int opt = 0;
    if (req != 0) {
        opt = *(s32*)((u8*)req + 0x244);
    }
    if (fd >= 0) {
        if (opt != 0) {
            SOSetSockOpt(fd, 0xFFFF, 0x1002, &opt, 4);
        }
    }
    return fd;
}

// NHTTPi_SocClose
int fn_80391F5C(void* mutex, u8* req, int sock) {
    int ssl;
    NHTTPi_lockReqList((OSMutex*)mutex);
    ssl = *(s32*)(req + 0xac);
    if (ssl > 0) {
        SSLShutdown(ssl);
        *(s32*)(req + 0xac) = -1;
    }
    NHTTPi_unlockReqList((OSMutex*)mutex);
    return SOClose(sock);
}
