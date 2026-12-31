#include <revolution/NHTTP/nhttp_internal.h>

// NHTTPi_SocConnect
int fn_80391FC8(void* a, void* b, s32* c, int sock, int addr, int port) {
    u8 sa[8];
    sa[0] = 8;
    sa[1] = 2;
    *(u16*)(sa + 2) = SOHtoNs(port);
    *(s32*)(sa + 4) = addr;
    if (SOConnect(sock, sa) < 0) {
        int e = -0x3e9;
        if (c[0] != 0) {
            e = -0x3ea;
        }
        return e;
    }
    if (c[2] != 0 && c[3] == 0) {
        return NHTTPi_SocSSLConnect(a, b, c, sock);
    }
    return 0;
}

// HYPOTHESIS: SSL connect step; the SSL handle is at +0xac of the connection record and its options at +0xb0..+0xdc.
#define CF(o) (*(int*)((u8*)connv + (o)))
int NHTTPi_SocSSLConnect(void* sysv, void* av, void* connv, int sock) {
    int done = 0;
    int err;
    u8* req;
    CF(0xac) = fn_803A88D4(CF(0xcc), CF(0x28));
    if (*(void**)((u8*)sysv + 0x7e4) != 0 && CF(0xd4) != 0) {
        ((void (*)(int, int))*(void**)((u8*)sysv + 0x7e4))(CF(0xac), CF(0xd4));
    }
    if (CF(0xc8) == 1) {
        if (fn_803A9558(CF(0xac), CF(0xdc)) != 0) {
            return -0x3ed;
        }
    } else {
        if (CF(0xb0) != 0 && CF(0xb8) != 0) {
            if (SSLSetClientCert(CF(0xac), CF(0xb0), CF(0xb4), CF(0xb8), CF(0xbc)) != 0) {
                return -0x3ed;
            }
        }
    }
    if (CF(0xc0) != 0) {
        if (SSLSetRootCA(CF(0xac), CF(0xc0), CF(0xc4)) != 0) {
            return -0x3ec;
        }
    } else {
        if (fn_803A9490(CF(0xac), CF(0xd8)) != 0) {
            return -0x3ec;
        }
    }
    if (fn_803A8A2C(CF(0xac), sock) < -1) {
        return -0x3e9;
    }
    while (done == 0) {
        req = (u8*)NHTTPi_Request2Connection((int)av, (int)connv);
        err = fn_803A8AF4(CF(0xac));
        NHTTPi_SetSSLError((NHTTPBgnEndInfo*)sysv, err);
        if (req != 0) {
            *(int*)(req + 8) = err;
        }
        switch (err) {
        case 0:
            done = 1;
            break;
        case -2:
        case -3:
        case -7:
            break;
        default:
            return -0x3e9;
        }
    }
    return 0;
}
#undef CF

int fn_80392238(NHTTPBufferedConnection* state, int socket, void* output, unsigned int length, int flags) {
    u8* buffer = state->buffer;
    int result = 0;
    if ((int)length > 0) {
        if (state->available == 0) {
            int count = SORecv(socket, buffer, 0x8000, flags);
            if (count > 0) {
                state->available = count;
                state->offset = 0;
            } else {
                return count;
            }
        }
        if (state->available != 0) {
            length = length > state->available ? state->available : length;
            NHTTPi_memcpy(output, buffer + state->offset, length);
            if ((state->available -= length) == 0) {
                NHTTPi_memclr(buffer, 0x8000);
                state->offset = 0;
            } else {
                state->offset += length;
            }
            result = length;
        }
    }
    return result;
}

int NHTTPi_SocRecv(int mutex, NHTTPThreadRequest* req, int socket, void* buffer, unsigned int length, int flags) {
    int result;
    if (req->sslHandle > 0) {
        result = fn_803A8BA0(req->sslHandle, buffer, length);
    } else {
        void* conn = NHTTPi_Request2Connection(mutex, (int)req);
        if (conn != 0) {
            result = fn_80392238((NHTTPBufferedConnection*)conn, socket, buffer, length, flags);
        } else {
            return -1001;
        }
    }
    if (result < 0) {
        if (req->cancelled != 0) return -1002;
        if (req->sslHandle > 0) {
            if (result == -7 || result == -6) return 0;
        } else if (result == -56) return 0;
        return -1001;
    }
    return result;
}

int NHTTPi_SocSend_sub(int a, char *buf, unsigned int len, int d) {
    char tmp[32] __attribute__((aligned(32)));
    unsigned int head = (unsigned int)buf & 31 ? 32 - ((unsigned int)buf & 31) : 0;
    int total = 0;
    unsigned int n;
    int r;
    NHTTPi_memclr(tmp, 32);
    if (head != 0) {
        if (head > len) head = len;
        NHTTPi_memcpy(tmp, buf, head);
        r = SOSend(a, tmp, head, d);
        if (r > 0) {
            total = r;
            if ((unsigned int)r < head) return r;
            buf += r;
            len -= r;
        } else return r;
    }
    if ((int)len > 0 && (n = len & ~31) != 0) {
        r = SOSend(a, buf, n, d);
        if (r > 0) {
            total += r;
            if ((unsigned int)r < n) return total;
            buf += r;
            len -= r;
        } else {
            if (total > 0) return total;
            return r;
        }
    }
    if ((int)len > 0 && (n = len & 31) != 0) {
        NHTTPi_memclr(tmp, 32);
        NHTTPi_memcpy(tmp, buf, n);
        r = SOSend(a, tmp, n, d);
        if (r > 0) {
            total += r;
        } else {
            if (total > 0) return total;
            return r;
        }
    }
    return total;
}

// NHTTPi_SocSend
int fn_803925B8(const u8* obj, int sock, char* buf, unsigned int len, int flags) {
    int r;
    if (*(s32*)(obj + 0xac) > 0) {
        r = SSLWrite(*(s32*)(obj + 0xac), buf, len);
    } else {
        r = NHTTPi_SocSend_sub(sock, buf, len, flags);
    }
    if (r < 0) {
        if (*(s32*)obj != 0) {
            r = -0x3ea;
        } else {
            if (*(s32*)(obj + 0xac) > 0) {
                if ((unsigned int)(r + 7) <= 1) {
                    return 0;
                }
            } else if (r == -0x38) {
                return 0;
            }
            r = -0x3e9;
        }
    }
    return r;
}

// NHTTPi_SocCancel
void fn_80392664(void* mutex, void* unused, int sock) {
    (void)unused;
    NHTTPi_lockReqList((OSMutex*)mutex);
    if (sock >= 0) {
        SOShutdown(sock, 2);
    }
    NHTTPi_unlockReqList((OSMutex*)mutex);
}

// NHTTPi_resolveHostname
u32 fn_803926B8(void* unused, const char* host) {
    struct {
        void* info;
        u32 addr;
    } loc;
    (void)unused;
    loc.addr = 0;
    if (SOGetAddrInfo(host, 0, 0, &loc.info) == 0) {
        u8* ai = *(u8**)((u8*)loc.info + 0x18);
        NHTTPi_memcpy(&loc.addr, ai + 4, 4);
        SOFreeAddrInfo(loc.info);
    } else {
        loc.addr = 0;
    }
    return loc.addr;
}
