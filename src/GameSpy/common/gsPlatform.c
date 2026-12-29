#include <revolution/OS/OSThread.h>
#include <types.h>
#include <revolution/OS/OSInterrupt.h>
#include <revolution/OS/OSTime.h>
#include <string.h>
#include <ctype.h>
#include <GameSpy/common/gsPlatform.h>
#include <GameSpy/common/gsCore.h>
#include <revolution/OS/OSMutex.h>

// HYPOTHESIS: untyped placeholders for the zero-initialized .bss of this unit, sizes and order from the original layout.
gsPlatformData lbl_80534638 = { 0 };
// HYPOTHESIS: names. The host cache of gethostbyname: a 31-slot open-addressing table (quadratic probing) of
// resolved hosts, keyed by name; a host entry as the SO library returns it plus the cached name.
typedef struct GSIHostCacheEntry {
    gs_hostent host;  // 0x0
    char* key;        // 0x10
} GSIHostCacheEntry;


// Function bodies below are derived from https://github.com/jj-link/brawl.

extern int SOInetAtoN(const char* name, u32* addr);

// TODO: clean up, give variables real names
int socket(int domain, int type, int protocol) {
    int result = SOSocket(domain, type, 0);

    if (result >= 0) {
        return result;
    }
    lbl_805A1044 = result;
    return -1;
}

// TODO: clean up, give variables real names
int closesocket(int s) {
    int result = SOClose(s);

    if (result >= 0) {
        return result;
    }
    lbl_805A1044 = result;
    return -1;
}

int shutdown(int s, int how) {
    int result = SOShutdown(s, how);

    if (result >= 0) {
        return result;
    }
    lbl_805A1044 = result;
    return -1;
}

int bind(int s, const void* name, int namelen) {
    u8 addr[8];
    int result;

    if (((const u16*)name)[1] == 0) {
        return 0;
    }
    memcpy(addr, name, 8);
    addr[0] = namelen;
    result = SOBind(s, addr);
    if (result >= 0) {
        return result;
    }
    lbl_805A1044 = result;
    return -1;
}

int connect(int s, const void* to, int tolen) {
    u8 addr[8];
    int result;

    memcpy(addr, to, 8);
    addr[0] = tolen;
    result = SOConnect(s, addr);
    if (result >= 0) {
        return result;
    }
    lbl_805A1044 = result;
    return -1;
}

// TODO: clean up, give variables real names
int listen(int s, int backlog) {
    int result = SOListen(s, backlog);

    if (result >= 0) {
        return result;
    }
    lbl_805A1044 = result;
    return -1;
}

int accept(int s, void* addr, int* addrlen) {
    int result;

    *(u8*)addr = *addrlen;
    result = SOAccept(s, addr);
    *addrlen = *(u8*)addr;
    if (result >= 0) {
        return result;
    }
    lbl_805A1044 = result;
    return -1;
}

// TODO: clean up, give variables real names
int recv(int s, char* buf, int len, int flags) {
    int result = SORecv(s, buf, len, 4);

    if (result >= 0) {
        return result;
    }
    lbl_805A1044 = result;
    return -1;
}

int recvfrom(int s, char* buf, int len, int flags, void* from, int* fromlen) {
    int result;

    *(u8*)from = *fromlen;
    result = SORecvFrom(s, buf, len, 4, from);
    *fromlen = *(u8*)from;
    if (result >= 0) {
        return result;
    }
    lbl_805A1044 = result;
    return -1;
}

// TODO: clean up, give variables real names
int send(int s, const char* buf, int len, int flags) {
    int result = SOSend(s, buf, len, flags);

    if (result >= 0) {
        return result;
    }
    lbl_805A1044 = result;
    return -1;
}

// TODO: clean up, give variables real names
int sendto(int s, const char* buf, int len, int flags, const void* to, int tolen) {
    u8 addr[8];
    int result;

    memcpy(addr, to, 8);
    addr[0] = tolen;
    result = SOSendTo(s, buf, len, flags, addr);
    if (result >= 0) {
        return result;
    }
    lbl_805A1044 = result;
    return -1;
}

int getsockname(int s, void* name, int* namelen) {
    int result;

    *(u8*)name = *namelen;
    result = SOGetSockName(s, name);
    *namelen = *(u8*)name;
    if (result >= 0) {
        return result;
    }
    lbl_805A1044 = result;
    return -1;
}

u32 inet_addr(const char* name) {
    u32 local;
    int result = SOInetAtoN(name, &local);
    if (result == 0) {
        return -1;
    }
    return local;
}

int GOAGetLastError(int s) {
    return lbl_805A1044;
}

// TODO: clean up, give variables real names
/* jj_8035C660 */
typedef struct { int fd; int events; int revents; } Poll;
extern int SOPoll(Poll *, int, long long);
int GSISocketSelect(int fd, int *readable, int *writable, int *error) {
    Poll p;
    int result;
    p.fd = fd;
    p.events = 0;
    if (readable) p.events |= 1;
    if (writable) p.events |= 8;
    p.revents = 0;
    result = SOPoll(&p, 1, 0);
    if (result < 0) return -1;
    if (readable) {
        if (result > 0 && (p.revents & 0x41)) *readable = 1;
        else *readable = 0;
    }
    if (writable) {
        if (result > 0 && (p.revents & 8)) *writable = 1;
        else *writable = 0;
    }
    if (error) {
        if (result > 0 && (p.revents & 0x20)) *error = 1;
        else *error = 0;
    }
    return result;
}

#define GSI_HOST_CACHE_SLOTS 31

extern gs_hostent* SOGetHostByName(const char* name);
static char s_clear[] = "clear";

gs_hostent* gethostbyname(const char* name) {
    GSIHostCacheEntry** cache;
    gs_hostent* host;
    int slot;
    u32 hash;
    u32 i;
    u32 j;
    u32 len;
    int count;
    // HYPOTHESIS: the host cache of gethostbyname (.sbss, size and order from the original layout). A function-local
    // static: the original never reloads it across the stores made through it.
    static GSIHostCacheEntry** lbl_805A1038 = NULL;

    if (strncmp(s_clear, name, strlen(s_clear)) == 0) {
        if (lbl_805A1038 != NULL) {
            for (i = 0; i < GSI_HOST_CACHE_SLOTS; i++) {
                if (lbl_805A1038[i] != NULL) {
                    for (j = 0; lbl_805A1038[i]->host.h_addr_list[j] != NULL; j++) {
                        gsifree(lbl_805A1038[i]->host.h_addr_list[j]);
                    }
                    gsifree(lbl_805A1038[i]->host.h_addr_list[j]);
                    gsifree(lbl_805A1038[i]->host.h_addr_list);
                    gsifree(lbl_805A1038[i]->key);
                }
                gsifree(lbl_805A1038[i]);
            }
            gsifree(lbl_805A1038);
            lbl_805A1038 = NULL;
        }
        return NULL;
    }
    if (lbl_805A1038 == NULL) {
        lbl_805A1038 = gsimalloc(GSI_HOST_CACHE_SLOTS * sizeof(GSIHostCacheEntry*));
        memset(lbl_805A1038, 0, GSI_HOST_CACHE_SLOTS * sizeof(GSIHostCacheEntry*));
    }

    len = strlen(name);
    hash = 0;
    for (i = 0; i < len; i++) {
        hash += (signed char)name[i] << ((i & 7) * 4);
    }
    hash %= GSI_HOST_CACHE_SLOTS;
    for (i = 0; i < 15; i++) {
        GSIHostCacheEntry* entry = lbl_805A1038[(hash + i * i) % GSI_HOST_CACHE_SLOTS];
        if (entry != NULL && strcmp(entry->key, name) == 0) {
            return &entry->host;
        }
    }
    if (lbl_805A1038[hash] != NULL) {
        for (i = 1; i < 15; i++) {
            int probe = (hash + i * i) % GSI_HOST_CACHE_SLOTS;
            if (lbl_805A1038[probe] == NULL) {
                hash = probe;
                break;
            }
        }
        if (i == 15) {
            return SOGetHostByName(name);
        }
    }

    host = SOGetHostByName(name);
    if (host == NULL) {
        return NULL;
    }
    lbl_805A1038[hash] = gsimalloc(sizeof(GSIHostCacheEntry));
    count = 0;
    while (host->h_addr_list[count] != NULL) {
        count++;
    }
    lbl_805A1038[hash]->host.h_addrtype = 2;
    lbl_805A1038[hash]->host.h_length = host->h_length;
    lbl_805A1038[hash]->host.h_name = NULL;
    lbl_805A1038[hash]->host.h_aliases = NULL;
    lbl_805A1038[hash]->host.h_addr_list = gsimalloc((count + 1) * sizeof(char*));
    for (i = 0; host->h_addr_list[i] != NULL; i++) {
        lbl_805A1038[hash]->host.h_addr_list[i] = gsimalloc(host->h_length);
        memcpy(lbl_805A1038[hash]->host.h_addr_list[i], host->h_addr_list[i], host->h_length);
    }
    lbl_805A1038[hash]->host.h_addr_list[i] = NULL;
    lbl_805A1038[hash]->key = gsimalloc(strlen(name) + 1);
    strcpy(lbl_805A1038[hash]->key, name);
    return host;
}

// HYPOTHESIS: the Wii socket fcntl, variadic like the SO library's.
int SOFcntl(int s, int cmd, ...);
u32 SONtoHl(u32 netlong);

int SetSockBlocking(int s, int blocking) {
    int flags = SOFcntl(s, 3, 0);

    if (blocking != 0) {
        flags &= ~4;
    } else {
        flags |= 4;
    }
    if (SOFcntl(s, 4, flags) == 0) {
        return 1;
    }
    return 0;
}

/* jj_8035CD7C */
extern int SOSetSockOpt(int a, int b, int c, const void *data, int length);
extern int lbl_805A1044;

// TODO: clean up, give variables real names
int SetReceiveBufferSize(int s, int value) {
    int tmp;
    int result;

    tmp = value;
    result = SOSetSockOpt(s, 0xFFFF, 0x1002, &tmp, 4);
    result = (result >= 0) ? result : (lbl_805A1044 = result, -1);
    return result != -1;
}

/* jj_8035CDD8 */
extern int SOSetSockOpt(int a, int b, int c, const void *data, int length);
extern int lbl_805A1044;

// TODO: clean up, give variables real names
int SetSendBufferSize(int s, int value) {
    int tmp;
    int result;
    tmp = value;
    result = SOSetSockOpt(s, 0xFFFF, 0x1001, &tmp, 4);
    result = (result >= 0) ? result : (lbl_805A1044 = result, -1);
    return result != -1;
}

int GetReceiveBufferSize(int sock) {
    int size;
    int len = 4;
    int result = SOGetSockOpt(sock, 0xFFFF, 0x1002, &size, &len);

    int status;

    if (result >= 0) {
        status = result;
    } else {
        lbl_805A1044 = result;
        status = -1;
    }
    if (status == -1) {
        return -1;
    }
    return size;
}

int GetSendBufferSize(int sock) {
    int size;
    int len = 4;
    int result = SOGetSockOpt(sock, 0xFFFF, 0x1001, &size, &len);

    int status;

    if (result >= 0) {
        status = result;
    } else {
        lbl_805A1044 = result;
        status = -1;
    }
    if (status == -1) {
        return -1;
    }
    return size;
}

// TODO: clean up, give variables real names
int CanReceiveOnSocket(int sock) {
    int readFlag = 0;

    if (GSISocketSelect(sock, &readFlag, NULL, NULL) == 1) {
        return readFlag;
    }
    return 0;
}

// TODO: clean up, give variables real names
int CanSendOnSocket(int sock) {
    int writeFlag = 0;

    if (GSISocketSelect(sock, NULL, &writeFlag, NULL) == 1) {
        return writeFlag;
    }
    return 0;
}

// HYPOTHESIS: getlocalhost's empty alias list. Defined here so that it follows gethostbyname's cache in .sbss.
char* lbl_805A103C = NULL;

// the SDK's getlocalhost for the Wii: a host entry listing the interface addresses
gs_hostent* getlocalhost(void) {
    // HYPOTHESIS: 23 entries; the statics fill the 0x168 bytes after the memory callbacks.
    static gs_hostent localhost;
    static char* ipPtrs[16];
    static gs_ip_addr_entry addrs[23];
    int num;
    int numLen = sizeof(num);
    int addrsLen;
    int i;

    SOiGetInterfaceOpt(0, 0xFFFE, 0x4002, &num, &numLen);
    memset(addrs, 0xBE, num * sizeof(gs_ip_addr_entry));
    addrsLen = num * sizeof(gs_ip_addr_entry);
    SOiGetInterfaceOpt(0, 0xFFFE, 0x4003, addrs, &addrsLen);
    localhost.h_name = "localhost";
    localhost.h_aliases = &lbl_805A103C;
    localhost.h_addrtype = 2;
    localhost.h_length = num;
    for (i = 0; i < num; i++) {
        ipPtrs[i] = (char*)&addrs[i];
    }
    ipPtrs[i] = NULL;
    localhost.h_addr_list = ipPtrs;
    return &localhost;
}

int IsPrivateIP(u32* addr) {
    u32 ip = SONtoHl(*addr);
    int first = ip >> 24;
    int second = (ip >> 16) & 0xFF;

    if (first == 10) {
        return 1;
    }
    if (first == 172 && second >= 16 && second <= 31) {
        return 1;
    }
    if (first == 192 && second == 168) {
        return 1;
    }
    return 0;
}

u32 gsiInterlockedIncrement(u32* value) {
    BOOL enabled = OSDisableInterrupts();
    u32 result = *value + 1;

    *value = result;
    OSRestoreInterrupts(enabled);
    return result;
}

s32 gsiInterlockedDecrement(s32 *arg0)
{
    BOOL enabled = OSDisableInterrupts();
    s32 old = *arg0;
    s32 result = old - 1;
    *arg0 = result;
    OSRestoreInterrupts(enabled);
    return result;
}

// TODO: clean up, give variables real names
void fn_8035D248(GSICriticalSection* theCrit) {
    OSInitMutex((OSMutex*)theCrit);
}

// TODO: clean up, give variables real names
void fn_8035D24C(GSICriticalSection* theCrit) {
    OSLockMutex((OSMutex*)theCrit);
}

// TODO: clean up, give variables real names
void fn_8035D250(GSICriticalSection* theCrit) {
    OSUnlockMutex((OSMutex*)theCrit);
}

// TODO: clean up, give variables real names
void fn_8035D254(GSICriticalSection* theCrit) {}

void gsiTimeInSec(s64* t) {
    s64 seconds = OS_TICKS_TO_SEC(OSGetTime());

    if (t != NULL) {
        *t = seconds;
    }
}

// TODO: clean up, give variables real names
static inline void gsiFreeThreadMemory(void* ptr) {
    if (ptr != NULL) {
        lbl_80534638.freeCB(ptr);
    }
}


// HYPOTHESIS: the state of a hostname lookup thread.
typedef struct GSIResolveHostnameInfo {
    char* mHostname;      // 0x0
    u32 mIP;              // 0x4
    int mFinished;        // 0x8
    GSIThread mThread;    // 0xC
} GSIResolveHostnameInfo;

// the SDK's gsiResolveHostnameThread; it resolves under its own static lock (lbl_805347B0, flag lbl_805A1040)
void gsiResolveHostnameThread(GSIResolveHostnameInfo* info) {
    gs_hostent* host;
    static GSICriticalSection hostnameCritSec;
    static int initialized;

    if (!initialized) {
        OSInitMutex(&hostnameCritSec);
        initialized = 1;
    }
    OSLockMutex(&hostnameCritSec);
    host = gethostbyname(info->mHostname);
    if (host != NULL) {
        info->mIP = inet_addr(SOInetNtoA(*(gs_in_addr*)host->h_addr_list[0]));
    } else {
        info->mIP = -1;
    }
    info->mFinished = 1;
    OSUnlockMutex(&hostnameCritSec);
}

/* jj_8035D364 */
typedef struct Allocator {
    void *(*alloc)(unsigned int);
    void (*free)(void *);
    unsigned char rest[0x170];
} Allocator;
typedef struct Context {
    char *name;
    int result;
    int active;
    int unknown;
    OSThread thread;
    char *stack;
    int tail;
} Context;
#define lbl_80534638 (*(Allocator*)&lbl_80534638)

// TODO: clean up, give variables real names
int gsiStartResolvingHostname(const char *name, Context **out)
{
    Context *p;
    char *copy;
    p = lbl_80534638.alloc(0x330);
    if (p == 0)
        return -1;
    if (name == 0) {
        copy = 0;
    } else {
        copy = lbl_80534638.alloc(strlen(name) + 1);
        if (copy != 0)
            strcpy(copy, name);
    }
    p->name = copy;
    if (copy == 0) {
        if (p != 0)
            lbl_80534638.free(p);
        return -1;
    }
    p->active = 0;
    p->stack = lbl_80534638.alloc(0x1000);
    OSCreateThread(&p->thread, (void* (*)(void*))gsiResolveHostnameThread, p, p->stack + 0x1000, 0x1000, 0x10, 1);
    OSResumeThread(&p->thread);
    *out = p;
    return 0;
}
#undef lbl_80534638

void gsiCancelResolvingHostname(GSIResolveHostnameInfo* info) {
    GSIThread copy = info->mThread;

    OSCancelThread(&copy.mThread);
    if (copy.mStack != NULL) {
        gsiFreeThreadMemory(copy.mStack);
        copy.mStack = NULL;
    }
    gsiFreeThreadMemory(info->mHostname);
    info->mHostname = NULL;
    gsiFreeThreadMemory(info);
}

// TODO: clean up, give variables real names
int gsiGetResolvedIP(GSIThreadID* thread) {
    GSIThread copy;
    int result;

    if (!thread->mIsRunning) {
        return 0;
    }
    result = thread->mResult;
    copy = thread->mThread;
    if (!OSIsThreadTerminated(&copy.mThread)) {
        OSCancelThread(&copy.mThread);
    }
    if (copy.mStack != NULL) {
        gsiFreeThreadMemory(copy.mStack);
        copy.mStack = NULL;
    }
    gsiFreeThreadMemory(thread->mUserData);
    gsiFreeThreadMemory(thread);
    return result;
}

char* goastrdup(const char* str) {
    char* copy;

    if (str == NULL) {
        return NULL;
    }
    copy = (char*)lbl_80534638.mallocCB(strlen(str) + 1);
    if (copy != NULL) {
        strcpy(copy, str);
    }
    return copy;
}

char* _strlwr(char* str) {
    char* start = str;

    while (*str != 0) {
        *str = tolower(*str);
        str++;
    }
    return start;
}

// TODO: clean up, give variables real names
/* jj_8035D720 */
void SocketStartUp(void) {}

/* jj_8035D724 */
void SocketShutDown(void) {}

u32 current_time(void) {
    return OS_TICKS_TO_MSEC(OSGetTime());
}

void current_time_hires(void) {
}

// TODO: clean up, give variables real names

void msleep(u32 msec) {
    OSSleepTicks(OS_MSEC_TO_TICKS((s64)msec));
}

// HYPOTHESIS: untyped placeholder for the .bss after the hostname lock.
unsigned char lbl_805347C8[0x40] __attribute__((aligned(8))) = { 0 };
int lbl_805A1044 = 0;

// HYPOTHESIS: cumulative day-of-year tables (leap, then non-leap) used by gsiSecondsToDate.
static int s_leapDays[] = { -1, 30, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334, 365 };
static int s_days[] = { -1, 30, 58, 89, 119, 150, 180, 211, 242, 272, 303, 333, 364 };

typedef struct {
    int tm_sec;
    int tm_min;
    int tm_hour;
    int tm_mday;
    int tm_mon;
    int tm_year;
    int tm_wday;
    int tm_yday;
    int tm_isdst;
} GSITime;

GSITime* gsiSecondsToDate(const s64* timer) {
    s64 t = *timer;
    int leap = 0;
    GSITime* tm = (GSITime*)lbl_805347C8;
    int year;
    int q;
    const int* table;
    const int* p;
    int days;
    int mon;
    int hour;
    int min;

    if (t < 0) {
        return NULL;
    }
    q = t / 126230400;
    t -= q * 126230400;
    year = q * 4 + 70;
    if (t >= 31536000) {
        t -= 31536000;
        year++;
        if (t >= 31536000) {
            t -= 31536000;
            year++;
            if (t >= 31622400) {
                year++;
                t -= 31622400;
            } else {
                leap = 1;
            }
        }
    }
    tm->tm_year = year;
    days = t / 86400;
    t -= days * 86400;
    tm->tm_yday = days;
    table = s_days;
    if (leap) {
        table = s_leapDays;
    }
    p = table + 1;
    mon = 1;
    while (*p < days) {
        p++;
        mon++;
    }
    mon--;
    tm->tm_mon = mon;
    tm->tm_mday = tm->tm_yday - table[mon];
    tm->tm_wday = ((int)(*timer / 86400) + 4) % 7;
    hour = t / 3600;
    t -= hour * 3600;
    tm->tm_hour = hour;
    min = t / 60;
    t -= min * 60;
    tm->tm_min = min;
    tm->tm_isdst = 0;
    tm->tm_sec = t;
    return tm;
}

int lbl_8059F598 = 1;

void Util_RandSeed(int seed) {
    int value = 1;

    if (seed != 0) {
        value = seed & 0x7FFFFFFF;
    }
    lbl_8059F598 = value;
}

s32 Util_RandInt(s32 arg0, s32 arg1) {
    u32 value, product;
    u16 high;
    u32 range;
    range = arg1 - arg0;
    if (range != 0) {
        value = lbl_8059F598;
        high = value >> 16;
        value &= 0xffff;
        product = high * 0x41A7;
        value *= 0x41A7;
        value += (product << 16) & 0x7FFF0000;
        if (value > 0x7FFFFFFF) {
            value &= 0x7FFFFFFF;
            value++;
        }
        value += product >> 15;
        if (value > 0x7FFFFFFF) {
            value &= 0x7FFFFFFF;
            value++;
        }
        lbl_8059F598 = value;
        product = value % range;
        return product + arg0;
    }
    return arg0;
}

// TODO: clean up, give variables real names
/* jj_8035DAA4 */

static const u8 s_base64[] = "+/=";
static const u8 s_brackets[] = "[]_";
static const u8 s_url[] = "-_=";
static inline void readChunk(u8 *src, u8 *buf, s32 len) {
    s32 i;
    for (i = 0; i < ((len < 3) ? len : 3); i++) {
        buf[i] = src[i];
    }
    for (; i < 3; i++) {
        buf[i] = 0;
    }
}
// TODO: clean up, give variables real names
void B64Encode(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3) {
    const u8 *table;
    u8 *start;
    u8 *lim;
    s32 len;
    u8 c;
    u8 buf[3];
    start = arg1;
    len = arg2;
    switch (arg3) {
    case 1: table = s_brackets; break;
    case 2: table = s_url; break;
    default: table = s_base64; break;
    }
    while (len > 0) {
        readChunk(arg0, buf, len);
        arg1[0] = buf[0] >> 2;
        arg1[1] = ((buf[1] >> 4) | ((buf[0] & 3) << 4)) & 0x3F;
        arg1[2] = ((buf[2] >> 6) | ((buf[1] & 0xF) << 2)) & 0x3F;
        arg1[3] = buf[2] & 0x3F;
        arg0 += 3;
        len -= 3;
        arg1 += 4;
    }
    lim = arg1;
    if (arg2 % 3 == 1) lim = arg1 - 2;
    else if (arg2 % 3 == 2) lim = arg1 - 1;
    *arg1 = 0;
    while (arg1 > start) {
        arg1--;
        if (arg1 >= lim) *arg1 = table[2];
        else {
            c = *arg1;
            if ((s8)c <= 0x19) *arg1 = c + 0x41;
            else if ((s8)c <= 0x33) *arg1 = c + 0x47;
            else if ((s8)c <= 0x3D) *arg1 = c - 4;
            else if ((s8)c == 0x3E) *arg1 = table[0];
            else if ((s8)c == 0x3F) *arg1 = table[1];
        }
    }
}

void B64InitEncodeStream(B64StreamData* stream, int data, int length, int type) {
    stream->input = (const u8*)data;
    stream->len = length;
    stream->encodingType = type;
}

static inline void b64CopyChunk(u8* dst, const u8* src, int n) {
    int j;
    for (j = 0; j < n; j++) {
        dst[j] = src[j];
    }
    for (; j < 3; j++) {
        dst[j] = 0;
    }
}

int B64EncodeStream(B64StreamData* stream, char* output) {
    const u8* table;
    u8 buf[3];
    int i;
    int len = stream->len;
    if (len <= 0) {
        return 0;
    }
    switch (stream->encodingType) {
    case 1: table = s_brackets; break;
    case 2: table = s_url; break;
    default: table = s_base64; break;
    }
    {
        int n = (len < 3) ? len : 3;
        b64CopyChunk(buf, stream->input, n);
    }
    output[0] = buf[0] >> 2;
    output[1] = ((buf[1] >> 4) | ((buf[0] & 3) << 4)) & 0x3F;
    output[2] = ((buf[2] >> 6) | ((buf[1] & 0xF) << 2)) & 0x3F;
    output[3] = buf[2] & 0x3F;
    stream->input += 3;
    stream->len -= 3;
    for (i = 0; i < 4; i++) {
        u8 c = output[i];
        if ((s8)c <= 0x19) output[i] = c + 0x41;
        else if ((s8)c <= 0x33) output[i] = c + 0x47;
        else if ((s8)c <= 0x3D) output[i] = c - 4;
        else if ((s8)c == 0x3E) output[i] = table[0];
        else if ((s8)c == 0x3F) output[i] = table[1];
    }
    if (stream->len < 0) {
        output[3] = table[2];
        if (stream->len == -2) {
            output[2] = table[2];
        }
    }
    return 1;
}

void gsiMemoryCallbacksSet(gsMallocCB p_malloc, gsFreeCB p_free, gsReallocCB p_realloc, gsMemalignCB p_memalign) {
    lbl_80534638.mallocCB = p_malloc;
    lbl_80534638.freeCB = p_free;
    lbl_80534638.reallocCB = p_realloc;
    lbl_80534638.memalignCB = p_memalign;
}

void* gsimalloc(u32 size) {
    return lbl_80534638.mallocCB(size);
}

void* gsirealloc(void* ptr, u32 size) {
    return lbl_80534638.reallocCB(ptr, size);
}

void gsifree(void* ptr) {
    if (ptr != NULL) {
        lbl_80534638.freeCB(ptr);
    }
}
