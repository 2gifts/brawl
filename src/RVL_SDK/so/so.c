// TODO: clean up - raw offset accesses kept to get a match; define the struct with named fields and replace the *(T*)(p + 0x..) casts with readable member accesses
// socket library (SO). talks to the IOS network stack through /dev/net/ip/top ioctls.
// structure and ioctl numbers follow the ref socket layer, the "enter / alloc / ioctl / free / leave"
// shape of every call is the same, only the helper names are my own guesses (HYPOTHESIS).
#include <revolution/so/SOInternal.h>
#include <cstring>

// BYTES: the helpers below (state check, alloc, error save) were not inlined in the original,
// so keep the auto inliner off for the whole file.
#pragma auto_inline off

static SOLib lib;

static s32 versionRegistered;
static s32 errorNoThread;
// 0 = not initialised, 1 = SOInit done, 2 = started
static u8 state;

const char *__SOVersion = "<< RVL_SDK - SO \trelease build: Jun 28 2007 18:29:42 (0x4199_60831) >>";
s32 __SOCheckMem2 = 1;

#define SO_SAVE_ERROR(rv)                \
    do {                                 \
        OSThread *t = OSGetCurrentThread(); \
        if (t != NULL) {                 \
            t->error = (rv);             \
        } else {                         \
            errorNoThread = (rv);        \
        }                                \
    } while (0)

// the nwc24 scheduler (kd) has to be told when the network goes up or down; these four live in
// nwc24.c and are plain "no parameter" scheduler commands 6..9
extern int NWC24iExecCmd6(int *out);
extern int NWC24iExecCmd7(int *out);
extern int NWC24iExecCmd8(void);
extern int NWC24iExecCmd9(void);
// HYPOTHESIS: reads the link state from the net config lib (ncd). 3..5 means the link is usable
extern int NCDGetLinkStatus(void);
#define SO_ERR_LINK_DOWN -112
// maps a kd/net-config failure into the matching SO error, same table in startup, cleanup and enter-config
static inline int SOiMapKdError(int r, int out) {
    int rv = SO_EINVAL;

    switch (r + 0x21) {
    case 0x21:
        rv = 0;
        break;
    case 0x0B:
    case 0x14:
        rv = -0x30;
        break;
    case 0x00:
    case 0x1F:
        rv = out;
        break;
    case 0x20:
        rv = SO_ERR_NETRM_NOTAVAIL;
        break;
    case 0x04:
        rv = SO_EINPROGRESS;
        break;
    }

    return rv;
}

#define TICKS_PER_MS (OS_TIMER_CLOCK / 1000)

int SOCleanup(void);
int SOiWaitConfig(u32 timeoutMs);

int SOInit(const SOLibraryConfig *config) {
    int rv = 0;
    BOOL enabled = OSDisableInterrupts();
    void *buf;

    if (versionRegistered == 0) {
        OSRegisterVersion(__SOVersion);
        versionRegistered = 1;
    }

    switch (state) {
    case 1:
    case 2:
        rv = SO_EALREADY;
        break;
    case 0:
    default:
        if (config == NULL || config->alloc == NULL || config->free == NULL) {
            rv = SO_EINVAL;
            break;
        }

        memset(&lib, 0, sizeof(lib));
        lib.alloc = config->alloc;
        lib.free = config->free;
        lib.allocCount = 0;
        lib.status = -2;
        lib.fd = -1;

        if (lib.alloc != NULL) {
            buf = lib.alloc(SO_MEM_IPCBUF, 0x460);
            if (buf != NULL) {
                lib.allocCount++;

                if (__SOCheckMem2) {
                    u32 addr = (u32)buf & 0x1FFFFFFF;

                    if (addr < 0x10000000 || addr >= 0x18000000) {
                        // not in mem2, ipc can't dma from there
                        if (buf != NULL && lib.free != NULL) {
                            lib.allocCount--;
                            lib.free(SO_MEM_IPCBUF, buf, 0x460);
                        }

                        buf = NULL;
                    }
                }
            }
        } else {
            buf = NULL;
        }

        lib.scratch = buf;
        if (buf == NULL) {
            rv = SO_ENOMEM;
        }

        if (buf != NULL) {
            state = 1;
        }
        break;
    }

    SO_SAVE_ERROR(rv);
    OSRestoreInterrupts(enabled);
    return rv;
}

int SOFinish(void) {
    int rv = 0;
    BOOL enabled = OSDisableInterrupts();

    switch (state) {
    case 0:
        rv = SO_EALREADY;
        break;
    case 1:
        if (lib.status > -2) {
            rv = SO_EBUSY;
        } else if (lib.allocCount > 1) {
            rv = SO_EAGAIN;
        } else {
            state = 0;

            if (lib.scratch != NULL && lib.free != NULL) {
                lib.allocCount--;
                lib.free(SO_MEM_IPCBUF, lib.scratch, 0x460);
            }
        }
        break;
    case 2:
        rv = SO_EINPROGRESS;
        break;
    }

    SO_SAVE_ERROR(rv);
    OSRestoreInterrupts(enabled);
    return rv;
}

int SOStartupEx(u32 timeoutMs) {
    int rv;
    int out;
    s64 deadline = 0;
    int retries = 4;

    if (timeoutMs != 0) {
        deadline = __OSGetSystemTime() + timeoutMs * TICKS_PER_MS;
    }

    retries = 4;

    do {
        BOOL enabled = OSDisableInterrupts();
        int link;
        int r;

        switch (state) {
        case 0:
        default:
            rv = SO_ENETRESET;
            break;
        case 2:
            rv = SO_EALREADY;
            break;
        case 1:
            if (lib.status > -2) {
                rv = SO_EBUSY;
            } else if (OSGetCurrentThread() == NULL) {
                rv = SO_ERR_NETRM_NOTAVAIL;
            } else {
                lib.status = -1;
                OSRestoreInterrupts(enabled);

                // wait for the link
                for (;;) {
                    link = NCDGetLinkStatus();
                    if (link != -8 && link != 1) {
                        break;
                    }

                    OSSleepTicks(OSMillisecondsToTicks((s64)100));
                    if (deadline != 0 && __OSGetSystemTime() > deadline) {
                        if (link == 1) {
                            rv = -0x79;
                        } else {
                            rv = SO_ERR_NETRM_NOTAVAIL;
                        }
                        goto done;
                    }
                }

                if (link < 0) {
                    rv = SO_ERR_NETRM_NOTAVAIL;
                    goto done;
                }

                if (link == 2) {
                    rv = -0x2D;
                    goto done;
                }

                // open the ip resource manager, it may still be busy coming up
                for (;;) {
                    lib.fd = IOS_Open("/dev/net/ip/top", 0);
                    if (lib.fd != -6) {
                        break;
                    }

                    OSSleepTicks(OSMillisecondsToTicks((s64)100));
                    if (deadline != 0 && __OSGetSystemTime() > deadline) {
                        rv = SO_ERR_NETRM_NOTAVAIL;
                        goto done;
                    }
                }

                if (lib.fd < 0) {
                    rv = SO_ERR_NETRM_NOTAVAIL;
                    goto done;
                }

                rv = 0;
                out = 0;

                for (;;) {
                    r = NWC24iExecCmd6(&out);
                    if (r != -0x1D) {
                        break;
                    }

                    OSSleepTicks(OSMillisecondsToTicks((s64)100));
                    if (deadline != 0 && __OSGetSystemTime() > deadline) {
                        rv = SO_ERR_NETRM_NOTAVAIL;
                        break;
                    }
                }

                if (rv == 0) {
                    rv = SOiMapKdError(r, out);
                }

                if (rv != 0) {
                    if (IOS_Close(lib.fd) < 0) {
                        rv = SO_ERR_NETRM_NOTAVAIL;
                    } else {
                        lib.fd = -1;
                    }
                }

            done:
                enabled = OSDisableInterrupts();
                if (rv == 0) {
                    state = 2;
                    lib.status = 0;
                } else {
                    state = 1;

                    if (rv != SO_ERR_NETRM_NOTAVAIL) {
                        lib.status = -2;
                    }
                }
            }
            break;
        }

        SO_SAVE_ERROR(rv);
        OSRestoreInterrupts(enabled);

        if (rv == 0) {
            s64 remaining;

            if (deadline != 0) {
                remaining = deadline - __OSGetSystemTime();
            } else {
                remaining = 0;
            }

            if (deadline != 0 && remaining <= 0) {
                rv = -0x4C;
            } else {
                rv = SOiWaitConfig((u32)(remaining / TICKS_PER_MS));
            }

            if (rv != 0) {
                SOCleanup();
            }
        }

        SO_SAVE_ERROR(rv);
    } while (rv == -0x70 && --retries >= 0);

    return rv;
}

int SOCleanup(void) {
    int rv = 0;
    int out;
    int r;
    BOOL enabled = OSDisableInterrupts();

    out = 0;
    switch (state) {
    case 0:
    default:
        rv = SO_ENETRESET;
        break;
    case 1:
        rv = SO_EALREADY;
        break;
    case 2:
        if (lib.status < 0) {
            rv = SO_EBUSY;
        } else if (OSGetCurrentThread() == NULL) {
            rv = SO_ERR_NETRM_NOTAVAIL;
        } else {
            lib.status = -1;
            OSRestoreInterrupts(enabled);

            r = NWC24iExecCmd7(&out);
            rv = SOiMapKdError(r, out);

            if (rv == 0) {
                if (IOS_Close(lib.fd) < 0) {
                    rv = SO_ERR_NETRM_NOTAVAIL;
                } else {
                    lib.fd = -1;
                }
            }

            enabled = OSDisableInterrupts();
            if (rv == 0) {
                state = 1;
                lib.status = -2;
            } else if (rv != SO_ERR_NETRM_NOTAVAIL) {
                state = 2;
                lib.status = 0;
            }
        }
        break;
    }

    SO_SAVE_ERROR(rv);
    OSRestoreInterrupts(enabled);
    return rv;
}

SOLib *SOiGetLib(void) {
    return &lib;
}

int SOiGetCheckMem2(void) {
    return __SOCheckMem2;
}

BOOL SOiIsInitialized(void) {
    BOOL result = FALSE;
    BOOL enabled = OSDisableInterrupts();

    switch (state) {
    case 1:
    case 2:
        result = TRUE;
        break;
    }

    OSRestoreInterrupts(enabled);
    return result;
}

void *SOiAlloc(u32 name, s32 size) {
    void *p;

    if (size > 0 && lib.alloc != NULL) {
        p = lib.alloc(name, size);

        if (p != NULL) {
            lib.allocCount++;

            if (__SOCheckMem2) {
                u32 addr = (u32)p & 0x1FFFFFFF;

                if (addr < 0x10000000 || addr >= 0x18000000) {
                    if (p != NULL && lib.free != NULL) {
                        lib.allocCount--;
                        lib.free(name, p, size);
                    }

                    p = NULL;
                }
            }
        }

        return p;
    }

    return NULL;
}

void SOiFree(u32 name, void *ptr, s32 size) {
    if (ptr == NULL) {
        return;
    }

    if (lib.free == NULL) {
        return;
    }

    lib.allocCount--;
    lib.free(name, ptr, size);
}

// checks the library is up and hands out the ip resource manager fd. returns 0 or an SO error
int SOiEnter(int unused, int *fd) {
    int rv = 0;
    BOOL enabled = OSDisableInterrupts();

    switch (state) {
    case 0:
        rv = SO_ENETRESET;
        break;
    default:
        rv = SO_EINVAL;
        break;
    case 2:
        if (lib.status < 0) {
            rv = SO_EBUSY;
        } else if (OSGetCurrentThread() == NULL) {
            rv = SO_ERR_NETRM_NOTAVAIL;
        } else {
            *fd = lib.fd;
        }
        break;
    }

    if (rv != 0) {
        SO_SAVE_ERROR(rv);
    }

    OSRestoreInterrupts(enabled);
    return rv;
}

int SOiLeave(int unused, int rv) {
    BOOL enabled = OSDisableInterrupts();

    SO_SAVE_ERROR(rv);
    OSRestoreInterrupts(enabled);
    return rv;
}

// like SOiEnter, but if the stack hasn't been started this does a temporary start of the ip
// resource manager so config calls still work (flag is set to 1 in that case)
int SOiEnterConfig(int unused, int *fd, int *flag) {
    int rv = 0;
    BOOL enabled = OSDisableInterrupts();
    int r;
    int link;

    switch (state) {
    case 0:
        rv = SO_ENETRESET;
        break;
    default:
        if (lib.status > -2) {
            rv = SO_EBUSY;
            break;
        }

        if (OSGetCurrentThread() == NULL) {
            rv = SO_ERR_NETRM_NOTAVAIL;
            break;
        }

        lib.status = -1;
        OSRestoreInterrupts(enabled);

        lib.fd = IOS_Open("/dev/net/ip/top", 0);
        if (lib.fd < 0) {
            enabled = OSDisableInterrupts();

            if (lib.fd == -6) {
                lib.status = -2;
                rv = SO_EINPROGRESS;
            } else {
                rv = SO_ERR_NETRM_NOTAVAIL;
            }
            break;
        }

        *fd = lib.fd;
        r = NWC24iExecCmd8();
        if (r == 0) {
            link = NCDGetLinkStatus();
            switch (link) {
            case 3:
            case 4:
            case 5:
                rv = IOS_Ioctl(lib.fd, NET_SO_INIT, NULL, 0, NULL, 0);
                if (rv == 0) {
                    *flag = 1;
                } else {
                    rv = SOiLeaveConfig(unused, rv, 1);
                }
                break;
            case -8:
                rv = SOiLeaveConfig(unused, SO_EINPROGRESS, 1);
                break;
            case -2:
            case -1:
                rv = SOiLeaveConfig(unused, SO_ERR_NETRM_NOTAVAIL, 1);
                break;
            default:
                rv = SOiLeaveConfig(unused, -0x30, 1);
                break;
            }

            enabled = OSDisableInterrupts();
        } else {
            // a jump table needs enough separate case ranges: the listed kd codes share the default
            switch (r) {
            case -0x1D:
                rv = SO_EINPROGRESS;
                break;
            case -2:
                rv = SO_ENETRESET;
                break;
            case -0xF:
                rv = -0x30;
                break;
            case -28:
            case -26:
            case -1:
            default:
                rv = SO_ERR_NETRM_NOTAVAIL;
                break;
            }

            if (IOS_Close(lib.fd) < 0) {
                rv = SO_ERR_NETRM_NOTAVAIL;
            }

            enabled = OSDisableInterrupts();
            if (rv != SO_ERR_NETRM_NOTAVAIL) {
                lib.fd = -1;
                lib.status = -2;
            }
        }
        break;
    case 2:
        if (lib.status < 0) {
            rv = SO_EBUSY;
        } else if (OSGetCurrentThread() == NULL) {
            rv = SO_ERR_NETRM_NOTAVAIL;
        } else {
            *flag = 0;
            *fd = lib.fd;
        }
        break;
    }

    if (rv != 0) {
        SO_SAVE_ERROR(rv);
    }

    OSRestoreInterrupts(enabled);
    return rv;
}

// undoes a temporary start made by SOiEnterConfig when flag == 1, then records rv
int SOiLeaveConfig(int unused, int rv, int flag) {
    BOOL enabled;
    int r;

    if (flag == 1) {
        r = NWC24iExecCmd9();

        switch (r) {
        case -0x1D:
            rv = SO_EINPROGRESS;
            break;
        case 0:
            break;
        case -1:
        default:
            rv = SO_ERR_NETRM_NOTAVAIL;
            break;
        }

        if (IOS_Close(lib.fd) < 0) {
            rv = SO_ERR_NETRM_NOTAVAIL;
        }

        enabled = OSDisableInterrupts();

        if (rv != SO_ERR_NETRM_NOTAVAIL) {
            lib.fd = -1;
            lib.status = -2;
        }
    } else {
        enabled = OSDisableInterrupts();
    }

    SO_SAVE_ERROR(rv);
    OSRestoreInterrupts(enabled);
    return rv;
}

// polls the stack's config error / host id every 10ms until it has an address (or the deadline passes)
int SOiWaitConfig(u32 timeoutMs) {
    int rv = 0;
    s64 deadline = 0;
    int optval;
    int optlen;

    if (timeoutMs != 0) {
        deadline = __OSGetSystemTime() + timeoutMs * TICKS_PER_MS;
    }

    for (;;) {
        int r;

        OSSleepTicks(OSMillisecondsToTicks((s64)10));

        optlen = 4;
        r = SOiGetInterfaceOpt(0, 0xFFFE, 0x1003, &optval, &optlen);
        if (r != 0) {
            rv = r;
            break;
        }

        if (r == 0 && optval != 0) {
            rv = optval;
            break;
        }

        if (SOGetHostID() != 0) {
            break;
        }

        if (deadline != 0 && __OSGetSystemTime() > deadline) {
            rv = -0x4C;
            break;
        }
    }

    return rv;
}

// same as SOSocket without the version registration; nothing in the demo code explains why it is duplicated
