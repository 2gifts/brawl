// TODO: clean up - raw offset accesses kept to get a match; define the struct with named fields and replace the *(T*)(p + 0x..) casts with readable member accesses
// socket calls of the socket library (SO). The library state and the start-up functions are in so.c; this file has its own
// version string ("SOCKET", built one second after "SO") and its own data.
#include <revolution/so/SOInternal.h>
#include <cstdio>
#include <cstring>
#include <cstdarg>

// BYTES: the helpers below (state check, alloc, error save) were not inlined in the original,
// so keep the auto inliner off for the whole file.
#pragma auto_inline off

static char ntoaBuf[0x28];
static s32 socketVersionRegistered;

const char *__SOSocketVersion = "<< RVL_SDK - SOCKET \trelease build: Jun 28 2007 18:29:43 (0x4199_60831) >>";

int SOiListen(int s, int backlog);
int SOiRecvFrom(int unused, int s, void *buf, int len, int flags, SOSockAddr *from);
int SOiSendTo(int unused, int s, const void *buf, int len, int flags, const SOSockAddr *to);
int SOGetHostID(void);
int SOiGetInterfaceOpt(int unused, int level, int optname, void *optval, int *optlen);

static inline BOOL SOiIsMem2(const void *buf) {
    u32 addr = (u32)buf & 0x1FFFFFFF;
    BOOL inRange = FALSE;

    if (addr >= 0x10000000 && addr < 0x18000000) {
        inRange = TRUE;
    }
    return inRange;
}

static inline BOOL SOiIsAligned(const void *buf, int len) {
    BOOL aligned = FALSE;

    if (((u32)buf & 0x1F) == 0 && (len % 32) == 0) {
        aligned = TRUE;
    }
    return aligned;
}

static inline BOOL SOiCheckMem2Range(const void *buf) {
    BOOL mem2ok = TRUE;

    if (SOiGetCheckMem2()) {
        if (!SOiIsMem2(buf)) {
            mem2ok = FALSE;
        }
    }
    return mem2ok;
}

static inline BOOL SOiIsDmaBuffer(const void *buf, int len) {
    BOOL ok = FALSE;

    if (SOiIsAligned(buf, len)) {
        if (SOiCheckMem2Range(buf)) {
            ok = TRUE;
        }
    }
    return ok;
}

static inline BOOL SOiCanDmaDirect(void *buf, int len) {
    BOOL direct = TRUE;

    if (len != 0) {
        if (!SOiIsDmaBuffer(buf, len)) {
            direct = FALSE;
        }
    }

    return direct;
}

int SOiSocket(int af, int type, int protocol) {
    int fd;
    int rv;
    int *args;

    rv = SOiEnter(0, &fd);
    if (rv == 0) {
        if (af == 0x17) {
            rv = SO_EAFNOSUPPORT;
        } else {
            args = (int *)SOiAlloc(SO_MEM_IPC, 0x20);
            if (args == NULL) {
                rv = SO_ENOMEM;
            } else {
                args[0] = af;
                args[1] = type;
                args[2] = protocol;

                rv = IOS_Ioctl(fd, NET_SO_SOCKET, args, 0xC, NULL, 0);
                SOiFree(SO_MEM_IPC, args, 0x20);
            }
        }

        rv = SOiLeave(0, rv);
    }

    return rv;
}

int SOSocket(int af, int type, int protocol) {
    int fd;
    int *args;
    int rv;

    if (socketVersionRegistered == 0) {
        OSRegisterVersion(__SOSocketVersion);
        socketVersionRegistered = 1;
    }

    rv = SOiEnter(0, &fd);
    if (rv == 0) {
        if (af == 0x17) {
            rv = SO_EAFNOSUPPORT;
        } else {
            args = (int *)SOiAlloc(SO_MEM_IPC, 0x20);
            if (args == NULL) {
                rv = SO_ENOMEM;
            } else {
                args[0] = af;
                args[1] = type;
                args[2] = protocol;

                rv = IOS_Ioctl(fd, NET_SO_SOCKET, args, 0xC, NULL, 0);
                SOiFree(SO_MEM_IPC, args, 0x20);
            }
        }

        rv = SOiLeave(0, rv);
    }

    return rv;
}

int SOClose(int s) {
    int fd;
    int rv;
    int *args;

    rv = SOiEnter(0, &fd);
    if (rv == 0) {
        args = (int *)SOiAlloc(SO_MEM_IPC, 0x20);
        if (args == NULL) {
            rv = SO_ENOMEM;
        } else {
            args[0] = s;

            rv = IOS_Ioctl(fd, NET_SO_CLOSE, args, 4, NULL, 0);
            SOiFree(SO_MEM_IPC, args, 0x20);
        }

        rv = SOiLeave(0, rv);
    }

    return rv;
}

int SOListen(int s, int backlog) {
    int fd;
    int rv;
    int *args;

    rv = SOiEnter(0, &fd);
    if (rv == 0) {
        args = (int *)SOiAlloc(SO_MEM_IPC, 0x20);
        if (args == NULL) {
            rv = SO_ENOMEM;
        } else {
            args[0] = s;
            args[1] = backlog;

            rv = IOS_Ioctl(fd, NET_SO_LISTEN, args, 8, NULL, 0);
            SOiFree(SO_MEM_IPC, args, 0x20);
        }

        rv = SOiLeave(0, rv);
    }

    return rv;
}

int SOAccept(int s, SOSockAddr *addr) {
    int size;
    int rv;
    u8 *args;
    u8 *out;
    int fd;

    rv = SOiEnter(0, &fd);
    if (rv == 0) {
        if (addr != NULL && (addr->len > 8 || addr->len < 8)) {
            rv = SO_EINVAL;
        } else {
            size = ((addr == NULL ? 4 : addr->len + 0x20) + 0x1F) & ~0x1F;

            args = (u8 *)SOiAlloc(SO_MEM_IPC, size);
            if (args == NULL) {
                rv = SO_ENOMEM;
            } else {
                *(int *)args = s;
                out = args + 0x20;

                if (addr == NULL) {
                    rv = IOS_Ioctl(fd, NET_SO_ACCEPT, args, 4, NULL, 0);
                } else {
                    memcpy(out, addr, addr->len);
                    rv = IOS_Ioctl(fd, NET_SO_ACCEPT, args, 4, out, addr->len);

                    if (rv >= 0) {
                        memcpy(addr, out, out[0]);
                    }
                }

                SOiFree(SO_MEM_IPC, args, size);
            }
        }

        rv = SOiLeave(0, rv);
    }

    return rv;
}

int SOBind(int s, const SOSockAddr *addr) {
    int fd;
    int rv;
    int *args;

    rv = SOiEnter(0, &fd);
    if (rv == 0) {
        if (addr == NULL || addr->len > 8 || addr->len < 8) {
            rv = SO_EINVAL;
        } else {
            args = (int *)SOiAlloc(SO_MEM_IPC, 0x40);
            if (args == NULL) {
                rv = SO_ENOMEM;
            } else {
                args[0] = s;
                args[1] = 1;
                memcpy(&args[2], addr, addr->len);

                rv = IOS_Ioctl(fd, NET_SO_BIND, args, 0x24, NULL, 0);
                SOiFree(SO_MEM_IPC, args, 0x40);
            }
        }

        rv = SOiLeave(0, rv);
    }

    return rv;
}

int SOConnect(int s, const SOSockAddr *addr) {
    int fd;
    int rv;
    int *args;

    rv = SOiEnter(0, &fd);
    if (rv == 0) {
        if (addr == NULL || addr->len > 8 || addr->len < 8) {
            rv = SO_EINVAL;
        } else {
            args = (int *)SOiAlloc(SO_MEM_IPC, 0x40);
            if (args == NULL) {
                rv = SO_ENOMEM;
            } else {
                args[0] = s;
                args[1] = 1;
                memcpy(&args[2], addr, addr->len);

                rv = IOS_Ioctl(fd, NET_SO_CONNECT, args, 0x24, NULL, 0);
                SOiFree(SO_MEM_IPC, args, 0x40);
            }
        }

        rv = SOiLeave(0, rv);
    }

    return rv;
}

int SOGetSockName(int s, SOSockAddr *addr) {
    int size;
    int rv;
    int *args;
    SOSockAddr *out;
    int fd;

    rv = SOiEnter(0, &fd);
    if (rv == 0) {
        if (addr == NULL || addr->len > 8 || addr->len < 8) {
            rv = SO_EINVAL;
        } else {
            size = (addr->len + 0x3F) & ~0x1F;

            args = (int *)SOiAlloc(SO_MEM_IPC, size);
            if (args == NULL) {
                rv = SO_ENOMEM;
            } else {
                args[0] = s;
                out = (SOSockAddr *)((u8 *)args + 0x20);
                memcpy((u8 *)args + 0x20, addr, addr->len);

                rv = IOS_Ioctl(fd, NET_SO_GETSOCKNAME, args, 4, out, addr->len);
                if (rv >= 0) {
                    memcpy(addr, out, out->len);
                }

                SOiFree(SO_MEM_IPC, args, size);
            }
        }

        rv = SOiLeave(0, rv);
    }

    return rv;
}

int SORecvFrom(int s, void *buf, int len, int flags, SOSockAddr *from) {
    return SOiRecvFrom(0, s, buf, len, flags, from);
}

int SORecv(int s, void *buf, int len, int flags) {
    return SOiRecvFrom(0, s, buf, len, flags, NULL);
}

int SOSendTo(int s, const void *buf, int len, int flags, const SOSockAddr *to) {
    return SOiSendTo(0, s, buf, len, flags, to);
}

int SOSend(int s, const void *buf, int len, int flags) {
    return SOiSendTo(0, s, buf, len, flags, NULL);
}

int SOFcntl(int s, int cmd, ...) {
    int fd;
    int rv;
    int *args;
    int flag;
    va_list va;

    va_start(va, cmd);
    flag = va_arg(va, int);
    va_end(va);

    rv = SOiEnter(0, &fd);
    if (rv == 0) {
        args = (int *)SOiAlloc(SO_MEM_IPC, 0x20);
        if (args == NULL) {
            rv = SO_ENOMEM;
        } else {
            args[0] = s;
            args[1] = cmd;
            args[2] = flag;

            rv = IOS_Ioctl(fd, NET_SO_FCNTL, args, 0xC, NULL, 0);
            SOiFree(SO_MEM_IPC, args, 0x20);
        }

        rv = SOiLeave(0, rv);
    }

    return rv;
}

int SOShutdown(int s, int how) {
    int fd;
    int rv;
    int *args;

    rv = SOiEnter(0, &fd);
    if (rv == 0) {
        args = (int *)SOiAlloc(SO_MEM_IPC, 0x20);
        if (args == NULL) {
            rv = SO_ENOMEM;
        } else {
            args[0] = s;
            args[1] = how;

            rv = IOS_Ioctl(fd, NET_SO_SHUTDOWN, args, 8, NULL, 0);
            SOiFree(SO_MEM_IPC, args, 0x20);
        }

        rv = SOiLeave(0, rv);
    }

    return rv;
}

int SOPoll(SOPollFD fds[], unsigned nfds, s64 timeout) {
    int size;
    int bytes;
    int rv;
    u8 *args;
    u8 *copy;
    int fd;

    rv = SOiEnter(0, &fd);
    if (rv == 0) {
        if (fds == NULL) {
            rv = SO_EINVAL;
        } else {
            bytes = nfds * sizeof(SOPollFD);
            size = (bytes + 0x3F) & ~0x1F;

            args = (u8 *)SOiAlloc(SO_MEM_IPC, size);
            if (args == NULL) {
                rv = SO_ENOMEM;
            } else {
                copy = args + 0x20;

                if (timeout <= -1) {
                    memcpy(args, &timeout, 8);
                } else {
                    s64 ms = timeout / (OS_TIMER_CLOCK / 1000);
                    *(s64 *)args = ms;
                }

                memcpy(copy, fds, bytes);
                rv = IOS_Ioctl(fd, NET_SO_POLL, args, 8, copy, bytes);

                if (rv >= 0) {
                    memcpy(fds, copy, bytes);
                }

                SOiFree(SO_MEM_IPC, args, size);
            }
        }

        rv = SOiLeave(0, rv);
    }

    return rv;
}

int SOInetAtoN(const char *cp, SOInAddr *inp) {
    int size;
    int rv;
    u8 *args;
    u8 *str;
    int fd;
    int flag;

    rv = SOiEnterConfig(0, &fd, &flag);
    if (rv == 0) {
        if (cp == NULL) {
            rv = SO_EINVAL;
        } else {
            size = (strlen(cp) + 0x40) & ~0x1F;

            args = (u8 *)SOiAlloc(SO_MEM_IPC, size);
            if (args == NULL) {
                rv = SO_ENOMEM;
            } else {
                str = args + 0x20;
                if (cp != NULL) {
                    strcpy((char *)str, cp);
                }

                rv = IOS_Ioctl(fd, NET_SO_INETATON, str, strlen(cp), args, 4);
                if (rv >= 0 && inp != NULL) {
                    memcpy(inp, args, 4);
                }

                SOiFree(SO_MEM_IPC, args, size);
            }
        }

        rv = SOiLeaveConfig(0, rv, flag);
    }

    return rv;
}

char *SOInetNtoA(SOInAddr in) {
    u8 *p = (u8 *)&in;

    sprintf(ntoaBuf, "%d.%d.%d.%d", p[0], p[1], p[2], p[3]);
    return ntoaBuf;
}

u32 SONtoHl(u32 v) {
    return v;
}

u16 SONtoHs(u16 v) {
    return v;
}

u32 SOHtoNl(u32 v) {
    return v;
}

u16 SOHtoNs(u16 v) {
    return v;
}

int SOiRecvFrom(int unused, int s, void *buf, int len, int flags, SOSockAddr *from) {
    IOSIoVector *v;
    u8 *data;
    int argSize;
    int fd;
    u8 *args;
    BOOL direct;
    int rv;
    u8 *addr;
    u8 *block;

    if (len > 0x8000) {
        len = 0x8000;
    }

    rv = SOiEnter(unused, &fd);
    if (rv == 0) {
        if (from != NULL && (from->len > 8 || from->len < 8)) {
            rv = SO_EINVAL;
        } else if (len < 0 || (len > 0 && buf == NULL)) {
            rv = SO_EINVAL;
        } else {
            direct = SOiCanDmaDirect(buf, len);

            argSize = ((from == NULL ? 0 : from->len) + 0x5F) & ~0x1F;

            args = (u8 *)SOiAlloc(SO_MEM_IPC, argSize);
            data = !direct ? (u8 *)SOiAlloc(13, (len + 0x1F) & ~0x1F) : (u8 *)buf;

            if (args == NULL || data == NULL) {
                rv = SO_ENOMEM;
            } else {
                v = (IOSIoVector *)args;
                block = args + 0x20;
                *(int *)block = s;
                *(int *)(block + 4) = flags;
                addr = block + 0x20;

                v[0].base = block;
                v[0].length = 8;
                v[1].base = data;
                v[1].length = len;

                if (from == NULL) {
                    v[2].base = NULL;
                    v[2].length = 0;
                    rv = IOS_Ioctlv(fd, NET_SO_RECVFROM, 1, 2, v);
                } else {
                    memcpy(addr, from, from->len);
                    v[2].base = addr;
                    v[2].length = from->len;
                    rv = IOS_Ioctlv(fd, NET_SO_RECVFROM, 1, 2, v);

                    if (rv >= 0) {
                        u32 n = from->len;

                        memcpy(from, addr, n > addr[0] ? addr[0] : n);
                    }
                }

                if (rv >= 0 && !direct) {
                    memcpy(buf, data, len);
                }
            }

            if (!direct) {
                SOiFree(13, data, (len + 0x1F) & ~0x1F);
            }

            SOiFree(SO_MEM_IPC, args, argSize);
        }

        rv = SOiLeave(unused, rv);
    }

    return rv;
}

int SOiSendTo(int unused, int s, const void *buf, int len, int flags, const SOSockAddr *to) {
    int fd;
    int rv;
    BOOL direct;
    u8 *data;
    u8 *args;
    u8 *block;

    rv = SOiEnter(unused, &fd);
    if (rv == 0) {
        if (to != NULL && (to->len > 8 || to->len < 8)) {
            rv = SO_EINVAL;
        } else if (len < 0 || (len > 0 && buf == NULL)) {
            rv = SO_EINVAL;
        } else {
            direct = SOiCanDmaDirect((void *)buf, len);

            args = (u8 *)SOiAlloc(SO_MEM_IPC, 0x60);
            data = !direct ? (u8 *)SOiAlloc(14, (len + 0x1F) & ~0x1F) : (u8 *)buf;

            if (args == NULL || data == NULL) {
                rv = SO_ENOMEM;
            } else {
                // args + 0x00: two iovecs, args + 0x20: the NETSoSend block (sock, flags, validAddr, addr)
                block = args + 0x20;
                *(int *)(args + 0x20) = s;
                *(int *)(args + 0x24) = flags;

                if (to == NULL) {
                    *(int *)(block + 8) = 0;
                } else {
                    *(int *)(block + 8) = 1;
                    memcpy(block + 0xC, to, to->len);
                }

                if (!direct) {
                    memcpy(data, buf, len);
                }

                ((IOSIoVector *)args)[0].base = data;
                ((IOSIoVector *)args)[0].length = len;
                ((IOSIoVector *)args)[1].base = block;
                ((IOSIoVector *)args)[1].length = 0x28;
                rv = IOS_Ioctlv(fd, NET_SO_SENDTO, 2, 0, (IOSIoVector *)args);
            }

            if (!direct) {
                SOiFree(14, data, (len + 0x1F) & ~0x1F);
            }

            SOiFree(SO_MEM_IPC, args, 0x60);
        }

        rv = SOiLeave(unused, rv);
    }

    return rv;
}

int SOGetHostID(void) {
    int fd;
    int enter;
    int rv = 0;

    enter = SOiEnter(0, &fd);
    if (enter == 0) {
        rv = IOS_Ioctl(fd, NET_SO_GETHOSTID, NULL, 0, NULL, 0);
        SOiLeave(0, enter);
    }

    return rv;
}

SOHostEnt *SOGetHostByName(const char *name) {
    int rv;
    int len;
    int size;
    SOHostEnt *result = NULL;
    int *p;
    int diff;
    char *buf;
    SOHostEnt *ent;
    int fd;

    rv = SOiEnter(0, &fd);
    if (rv == 0) {
        if (name == NULL) {
            rv = SO_EINVAL;
        } else {
            len = strlen(name);
            size = (len + 0x20) & ~0x1F;

            buf = (char *)SOiAlloc(SO_MEM_IPC, size);
            ent = (SOHostEnt *)SOiGetLib()->scratch;

            if (buf == NULL) {
                rv = SO_ENOMEM;
            } else {
                strcpy(buf, name);

                rv = IOS_Ioctl(fd, NET_SO_GETHOSTBYNAME, buf, len + 1, ent, 0x460);
                if (rv >= 0) {
                    // the stack filled it in with its own addresses, shift every pointer over to ours
                    diff = (int)((u8 *)ent + 0x10) - (int)ent->name;
                    p = (int *)((u8 *)ent + 0x340);

                    while (*p != 0) {
                        *p += diff;
                        p++;
                    }

                    ent->aliases = (char **)((int)ent->aliases + diff);
                    result = ent;
                    ent->name = (char *)((int)ent->name + diff);
                    ent->addrList = (u8 **)((int)ent->addrList + diff);
                }

                SOiFree(SO_MEM_IPC, buf, size);
            }
        }

        SOiLeave(0, rv);
    }

    return result;
}

int SOGetAddrInfo(const char *node, const char *serv, const SOAddrInfo *hints, SOAddrInfo **res) {
    int rv;
    u8 *nodeBuf;
    u8 *servBuf;
    int size;
    int nodeLen;
    u8 *ai;
    u8 *pool;
    int servLen;
    SOAddrInfo *it;
    u8 *args;
    u8 *hintBuf;
    int fd;

    rv = SOiEnter(0, &fd);
    if (rv == 0) {
        // the sdk sizes the service string off the *node* name, which only works because they are short
        servLen = (serv == NULL) ? 0 : strlen(node) + 1;
        nodeLen = (node == NULL) ? 0 : strlen(node) + 1;

        size = ((((nodeLen + 0x1F) & ~0x1F) + ((servLen + 0x1F) & ~0x1F)) + 0x5F) & ~0x1F;

        args = (u8 *)SOiAlloc(SO_MEM_IPC, size);
        if (args == NULL) {
            rv = SO_ENOMEM;
        } else {
            ai = (u8 *)SOiAlloc(SO_MEM_ADDRINFO, 0x840);
            if (ai == NULL) {
                SOiFree(SO_MEM_IPC, args, size);
                rv = SO_ENOMEM;
            } else {
                nodeBuf = args + 0x20;
                nodeLen = (node == NULL) ? 0 : strlen(node) + 1;
                servBuf = nodeBuf + ((nodeLen + 0x1F) & ~0x1F);
                servLen = (serv == NULL) ? 0 : strlen(node) + 1;
                hintBuf = servBuf + ((servLen + 0x1F) & ~0x1F);

                if (node != NULL) {
                    strcpy((char *)nodeBuf, node);
                }

                ((u8 **)args)[0] = (node != NULL) ? nodeBuf : NULL;
                ((int *)args)[1] = (node == NULL) ? 0 : strlen(node);

                if (serv != NULL) {
                    strcpy((char *)servBuf, serv);
                }

                ((u8 **)args)[2] = (serv != NULL) ? servBuf : NULL;
                ((int *)args)[3] = (serv == NULL) ? 0 : strlen(serv);

                if (hints != NULL) {
                    memcpy(hintBuf, hints, 0x20);
                } else {
                    memset(hintBuf, 0, 0x20);
                }

                if (((SOAddrInfo *)hintBuf)->family == 0) {
                    ((SOAddrInfo *)hintBuf)->family = 2;
                }

                if (((SOAddrInfo *)hintBuf)->family == 0x17) {
                    *res = NULL;
                    rv = -0x44;
                    SOiFree(SO_MEM_ADDRINFO, ai, 0x840);
                } else {
                    ((u8 **)args)[4] = hintBuf;
                    ((int *)args)[5] = 0x20;
                    ((u8 **)args)[6] = ai;
                    ((int *)args)[7] = 0x834;

                    rv = IOS_Ioctlv(fd, NET_SO_GETADDRINFO, 3, 1, (IOSIoVector *)args);
                    if (rv >= 0) {
                        *res = (SOAddrInfo *)ai;

                        // the stack wrote this with its own pointers, point everything at our copy
                        it = (SOAddrInfo *)ai;
                        pool = ai + 0x460;
                        while (it != NULL) {
                            it->addr = (SOSockAddr *)pool;
                            if (it->next != NULL) {
                                it->next = (SOAddrInfo *)((u8 *)it + 0x20);
                            }

                            it = it->next;
                            pool += 0x1C;
                        }
                    } else {
                        *res = NULL;
                        SOiFree(SO_MEM_ADDRINFO, ai, 0x840);
                    }
                }

                SOiFree(SO_MEM_IPC, args, size);
            }
        }

        rv = SOiLeave(0, rv);
    }

    return rv;
}

void SOFreeAddrInfo(SOAddrInfo *ai) {
    BOOL enabled = OSDisableInterrupts();

    if (SOiIsInitialized() == TRUE && ai != NULL) {
        SOiFree(SO_MEM_ADDRINFO, ai, 0x840);
    }

    OSRestoreInterrupts(enabled);
}

int SOGetSockOpt(int s, int level, int optname, void *optval, int *optlen) {
    int fd;
    int rv;
    int *args;

    rv = SOiEnter(0, &fd);
    if (rv == 0) {
        args = (int *)SOiAlloc(SO_MEM_IPC, 0x20);
        if (args == NULL) {
            rv = SO_ENOMEM;
        } else {
            args[0] = s;
            args[1] = level;
            args[2] = optname;

            rv = IOS_Ioctl(fd, NET_SO_GETSOCKOPT, NULL, 0, args, 0x18);
            if (rv >= 0 && optlen != NULL) {
                if (*optlen >= args[3]) {
                    if (optval != NULL) {
                        memcpy(optval, &args[4], args[3]);
                    }

                    *optlen = args[3];
                } else {
                    *optlen = args[3];
                    rv = SO_EINVAL;
                }
            }

            SOiFree(SO_MEM_IPC, args, 0x20);
        }

        rv = SOiLeave(0, rv);
    }

    return rv;
}

int SOSetSockOpt(int s, int level, int optname, const void *optval, int optlen) {
    int fd;
    int rv;
    int *args;

    rv = SOiEnter(0, &fd);
    if (rv == 0) {
        if (optlen < 0 || optlen > 0x14) {
            rv = SO_EINVAL;
        } else {
            args = (int *)SOiAlloc(SO_MEM_IPC, 0x40);
            if (args == NULL) {
                rv = SO_ENOMEM;
            } else {
                args[0] = s;
                args[1] = level;
                args[2] = optname;
                args[3] = optlen;

                if (optval != NULL) {
                    memcpy(&args[4], optval, optlen);
                } else {
                    memset(&args[4], 0, optlen);
                }

                rv = IOS_Ioctl(fd, NET_SO_SETSOCKOPT, args, 0x24, NULL, 0);
                SOiFree(SO_MEM_IPC, args, 0x40);
            }
        }

        rv = SOiLeave(0, rv);
    }

    return rv;
}

int SOiGetInterfaceOpt(int unused, int level, int optname, void *optval, int *optlen) {
    int *hdr;
    int fd;
    int len;
    int size;
    int rv;
    int flag;
    u8 *args;
    int *lenBuf;
    u8 *data;

    rv = SOiEnterConfig(0, &fd, &flag);
    if (rv == 0) {
        if ((u32)(optname - 0x1001) <= 1) {
            rv = SO_EINVAL;
        } else {
            len = (optlen == NULL || *optlen < 0) ? 0 : *optlen;
            size = (len + 0x7F) & ~0x1F;

            args = (u8 *)SOiAlloc(SO_MEM_IPC, size);
            if (args == NULL) {
                rv = SO_ENOMEM;
            } else {
                hdr = (int *)(args + 0x20);
                lenBuf = hdr + 8;
                data = (u8 *)(lenBuf + 8);

                ((int *)(args + 0x20))[0] = level;
                ((int *)(args + 0x20))[1] = optname;
                *lenBuf = (optlen == NULL || *optlen < 0) ? 0 : *optlen;

                ((IOSIoVector *)args)[0].base = (u8 *)hdr;
                ((IOSIoVector *)args)[0].length = 8;
                ((IOSIoVector *)args)[1].base = data;
                ((IOSIoVector *)args)[1].length = (optlen == NULL || *optlen < 0) ? 0 : *optlen;
                ((IOSIoVector *)args)[2].base = (u8 *)lenBuf;
                ((IOSIoVector *)args)[2].length = 4;

                rv = IOS_Ioctlv(fd, 0x1C, 1, 2, (IOSIoVector *)args);
                if (rv >= 0 && optlen != NULL) {
                    if (*optlen >= *lenBuf) {
                        if (optval != NULL) {
                            memcpy(optval, data, *lenBuf);
                        }

                        *optlen = *lenBuf;
                    } else {
                        *optlen = *lenBuf;
                        rv = SO_EINVAL;
                    }
                }

                SOiFree(SO_MEM_IPC, args, size);
            }
        }

        rv = SOiLeaveConfig(0, rv, flag);
    }

    return rv;
}
