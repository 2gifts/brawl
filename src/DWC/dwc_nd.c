#include <types.h>

// Local calls such as DWCi_NdCleanupCallback are called out of line in the original.
#pragma auto_inline off

typedef struct { char data[0x18]; } OSMutex;

// HYPOTHESIS: layout from the offsets DWCi_SVLTokenWaitThread and DWC_SvlProcess use.
typedef struct SvlResult {
    int unk0;
    char host[0x41];
    char token[0x174 - 0x45];
} SvlResult;

// HYPOTHESIS: context layout from DWC_NdInitAsync and the token worker.
typedef struct NdContext {
    void (*callback)(int, int, int);
    void (*cleanupCallback)(void);
    char gameCode[32];
    char password[32];
    int unk48;
    SvlResult result;
    char stack[0x5000];
    char thread[0x318];
} NdContext;

// HYPOTHESIS: layout of a file list entry from the offsets the code shows.
typedef struct { char a[0x22]; char b[0x64]; short end; char c[11], d[11], e[11]; char pad; int number; } Entry;

// Same layouts as DWCDate and DWCTime in dwc_nastime.h.
typedef struct { int mday; int month; int year; int wday; int yday; } NdDate;
typedef struct { int sec; int min; int hour; int msec; int usec; } NdTime;
// HYPOTHESIS: fn_8034F5C4 converts seconds to a broken-down time with this layout.
typedef struct { int sec; int min; int hour; int mday; int mon; int year; int wday; int yday; } NdTm;

void* memset(void*, int, unsigned long);
unsigned long strlen(const char*);
char* strncpy(char*, const char*, unsigned long);
int snprintf(char*, unsigned long, const char*, ...);

extern unsigned long OS_BUS_CLOCK_SPEED : 0x800000F8;
void OSInitMutex(OSMutex*);
void OSLockMutex(OSMutex*);
void OSUnlockMutex(OSMutex*);
int OSCreateThread(void*, void* (*)(void*), void*, void*, unsigned long, int, unsigned short);
int OSResumeThread(void*);
int OSJoinThread(void*, void*);
void OSSleepTicks(long long);
u32 fn_8020FF8C(void);

void* DWC_AllocEx(int, int, int);
void DWC_Free(s32, void*, s32);
void DWC_Printf(unsigned long, const char*, ...);
int DWC_Base64Encode(const char*, int, char*, int);
int DWC_GetLastError(int*);
int DWCi_IsError();
void DWCi_SetError(int, int);
unsigned long long fn_8034F57C(void);
NdTm* fn_8034F5C4(unsigned long long*);
int DWCi_Auth_GetServerTimeOffsetInSeconds(long long*);

// dwci_nd.c
int DWCi_NdSetAttr(const char*, const char*, const char*);
int DWCi_NdStartup(void* (*)(int, int), void (*)(void*), const char*, const char*,
                   const char*, const char*, void (*)(int, int, int));
void DWCi_NdCleanupAsync(void (*)(void));
void DWCi_NdSetError(int, int);
int DWCi_NdCancelAsync(void);
int DWCi_NdGetFileListNumAsync(int);
int DWCi_NdGetFileListAsync(void*, int, int);
int DWCi_NdGetFileAsync(Entry*, void*, int);
int DWCi_NdGetProgress(int, int);
int DWC_SvlInit(void);
void DWC_SvlCleanup(void);
int fn_8035874C(const char*, SvlResult*);
int fn_80358764(void);

int DWC_NdCleanupAsync(void);

extern const char* lbl_8048E108[0xb2];

// HYPOTHESIS: untyped placeholders for the zero-initialized .bss and .sbss of this unit, sizes and order from the
// original layout.
OSMutex lbl_805344B0 __attribute__((aligned(8))) = { 0 };
NdContext* lbl_805A0FE8;
int lbl_805A0FEC;
int lbl_805A0FF0[2];

// Function bodies below are taken from https://github.com/jj-link/brawl.

int DWC_GetDateTime(NdDate* date, NdTime* time) {
    long long offset;
    unsigned long long t;
    int ok;
    NdTm* tm;
    t = fn_8034F57C();
    ok = DWCi_Auth_GetServerTimeOffsetInSeconds(&offset);
    if (ok) {
        t += offset;
    }
    tm = fn_8034F5C4(&t);
    date->year = tm->year + 1900;
    date->month = tm->mon;
    date->mday = tm->mday;
    date->yday = tm->yday;
    date->wday = tm->wday;
    time->hour = tm->hour;
    time->min = tm->min;
    time->sec = tm->sec;
    time->msec = 0;
    time->usec = 0;
    return ok;
}

void* DWCi_NdAlloc(int arg0, int arg1) {
    return DWC_AllocEx(10, arg0, arg1);
}

void DWCi_NdFree(void* arg0) {
    DWC_Free(0xA, arg0, 0);
}

void DWCi_NdCallback(int a, int b, int c) {
    lbl_805A0FE8->callback(a, b, c);
}

void DWCi_NdCleanupCallback(void) {
    void (*cleanup)(void);
    OSJoinThread(lbl_805A0FE8->thread, 0);
    cleanup = lbl_805A0FE8->cleanupCallback;
    DWC_Free(10, lbl_805A0FE8, 0);
    lbl_805A0FE8 = 0;
    if (cleanup != 0) {
        cleanup();
    }
}

void* DWCi_SVLTokenWaitThread(void* arg) {
    char encoded[400];
    char url[256];
    int error;
    NdContext* context;
    const char* token;

    DWC_Printf(1, "DWCi_SVLTokenWaitThread()\n");
    for (;;) {
        switch (fn_80358764()) {
        case 3:
            DWC_Printf(1, "DWC_SVL_STATE_SUCCESS\n");
            context = lbl_805A0FE8;
            if (strlen(context->result.host) + strlen("https:///download") > 255) {
                DWC_Printf(1, "DWCi_SVLTokenWaitThread: DWCi_NdStartup too long svlhost.\n");
                lbl_805A0FE8->callback(0, 8, -1);
                return 0;
            }
            snprintf(url, sizeof(url), "https://%s/download", context->result.host);
            token = lbl_805A0FE8->result.token;
            if (DWC_Base64Encode(token, strlen(token), encoded, sizeof(encoded)) < 0) {
                DWC_Printf(1, "DWCi_SVLTokenWaitThread: Can't encode SVL token.\n");
                lbl_805A0FE8->callback(0, 8, -1);
                return 0;
            }
            if (!DWCi_NdStartup(DWCi_NdAlloc, DWCi_NdFree, url, encoded,
                                lbl_805A0FE8->gameCode, lbl_805A0FE8->password, DWCi_NdCallback)) {
                DWC_Printf(2, "DWCi_SVLTokenWaitThread: DWCi_NdStartup failed.\n");
                lbl_805A0FE8->callback(0, 8, -1);
                return 0;
            }
            DWC_Printf(1, "DWCi_SVLTokenWaitThread: DWCi_NdStartup successed.\n");
            lbl_805A0FE8->unk48 = 1;
            lbl_805A0FE8->callback(0, 0, -1);
            DWC_SvlCleanup();
            return 0;
        case 4:
            DWC_Printf(1, "DWC_SVL_STATE_ERROR\n");
            DWC_Printf(2, "DWCi_SVLTokenWaitThread: Can't get SVL token.\n");
            DWC_GetLastError(&error);
            DWCi_SetError(14, error);
            lbl_805A0FE8->callback(0, 3, -1);
            DWC_SvlCleanup();
            return 0;
        case 5:
            DWC_Printf(1, "DWC_SVL_STATE_CANCELED\n");
            lbl_805A0FE8->callback(0, 6, -1);
            DWC_SvlCleanup();
            return 0;
        default:
            OSSleepTicks(16LL * (OS_BUS_CLOCK_SPEED / 4 / 1000));
            break;
        }
    }
}

void NdCallback(int operation, int error, int code) {
    if (error) {
        DWCi_NdSetError(error, code);
    }
    switch (operation) {
    case 1:
        DWC_Printf(1, "Get file list num done.\n");
        break;
    case 2:
        DWC_Printf(1, "Get file list done.\n");
        break;
    case 3:
        DWC_Printf(1, "Get file done.\n");
        break;
    case 0:
        DWC_Printf(1, "Initialize done.\n");
        break;
    }
    switch (error) {
    case 0:
        DWC_Printf(1, "DWC_ND_NOERR\n");
        break;
    case 1:
        DWC_Printf(1, "DWC_ND_MEMERR\n");
        break;
    case 3:
        DWC_Printf(1, "DWC_ND_HTTPERR\n");
        break;
    case 4:
        DWC_Printf(1, "DWC_ND_BUFFULLERR\n");
        break;
    case 7:
        DWC_Printf(1, "DWC_ND_SERVERERR\n");
        break;
    case 6:
        DWC_Printf(1, "DWC_ND_CANCELERR\n");
        break;
    }
    OSLockMutex(&lbl_805344B0);
    lbl_805A0FEC = 3;
    lbl_805A0FF0[0] = operation;
    if (error) {
        DWC_Printf(1, "errorcode = %d\n", code);
        lbl_805A0FEC = 4;
    }
    OSUnlockMutex(&lbl_805344B0);
}

void NdCleanupCallback(void) {
    OSLockMutex(&lbl_805344B0);
    lbl_805A0FEC = 3;
    lbl_805A0FF0[0] = 4;
    OSUnlockMutex(&lbl_805344B0);
    DWC_Printf(1, "Cleanup Complete\n");
}

int DWC_NdInitAsync(const char* gameCode, const char* password) {
    if (DWCi_IsError()) {
        return 0;
    }
    OSInitMutex(&lbl_805344B0);
    OSLockMutex(&lbl_805344B0);
    if (lbl_805A0FEC != 0) {
        DWCi_NdSetError(2, 0);
        OSUnlockMutex(&lbl_805344B0);
        return 0;
    }
    lbl_805A0FEC = 2;
    OSUnlockMutex(&lbl_805344B0);
    lbl_805A0FE8 = DWC_AllocEx(10, sizeof(NdContext), 32);
    if (!lbl_805A0FE8) {
        DWCi_NdSetError(1, 0);
        return 0;
    }
    lbl_805A0FE8->unk48 = 0;
    memset(lbl_805A0FE8, 0, sizeof(NdContext));
    lbl_805A0FE8->callback = NdCallback;
    strncpy(lbl_805A0FE8->gameCode, gameCode, 31);
    strncpy(lbl_805A0FE8->password, password, 31);
    if (!DWC_SvlInit()) {
        DWC_Printf(1, "DWC_NdInitAsync: DWC_SvlInit failed.\n");
        DWC_Free(10, lbl_805A0FE8, 0);
        lbl_805A0FE8 = 0;
        return 0;
    }
    if (!fn_8035874C("9001", &lbl_805A0FE8->result)) {
        DWC_Printf(1, "DWC_NdInitAsync: DWC_SVLGetTokenAsync failed.\n");
        DWC_Free(10, lbl_805A0FE8, 0);
        lbl_805A0FE8 = 0;
        return 0;
    }
    DWC_Printf(1, "DWC_NdInitAsync: DWC_SVLGetTokenAsync started.\n");
    {
        NdContext* context = lbl_805A0FE8;
        void* thread = context->thread;
        OSCreateThread(thread, DWCi_SVLTokenWaitThread, 0,
                       thread, 0x5000, 17, 0);
    }
    OSResumeThread(lbl_805A0FE8->thread);
    return 1;
}

int fn_80355EFC(void) {
    int state;
    int doCleanup = 0;
    int error;
    OSLockMutex(&lbl_805344B0);
    error = lbl_805A0FF0[0];
    state = lbl_805A0FEC;
    if (error == 0 && state == 4) {
        doCleanup = 1;
    } else {
        if ((unsigned int)(lbl_805A0FEC - 3) <= 1) {
            lbl_805A0FEC = 1;
        }
    }
    if (error == 4) {
        lbl_805A0FEC = 0;
        lbl_805A0FF0[0] = 0;
    }
    OSUnlockMutex(&lbl_805344B0);
    if (doCleanup) {
        DWC_NdCleanupAsync();
        lbl_805A0FEC = 0;
        lbl_805A0FF0[0] = 0;
    }
    return state;
}

int DWC_NdCleanupAsync(void) {
    if (lbl_805A0FEC == 0) {
        DWCi_NdSetError(2, 0);
        return 0;
    }
    OSLockMutex(&lbl_805344B0);
    if (lbl_805A0FEC == 0) {
        DWCi_NdSetError(2, 0);
        OSUnlockMutex(&lbl_805344B0);
        return 0;
    }
    lbl_805A0FEC = 2;
    OSUnlockMutex(&lbl_805344B0);
    lbl_805A0FE8->cleanupCallback = NdCleanupCallback;
    if (lbl_805A0FE8->unk48 == 0) {
        void (*cleanup)(void);
        OSJoinThread(lbl_805A0FE8->thread, 0);
        cleanup = lbl_805A0FE8->cleanupCallback;
        DWC_Free(10, lbl_805A0FE8, 0);
        lbl_805A0FE8 = 0;
        if (cleanup != 0) {
            cleanup();
        }
    } else {
        DWCi_NdCleanupAsync(DWCi_NdCleanupCallback);
    }
    return 1;
}

int DWC_NdSetAttr(const char *arg0, const char *arg1, const char *arg2) {
    if (DWCi_IsError() != 0) {
        return 0;
    }
    return DWCi_NdSetAttr(arg0, arg1, arg2);
}

int DWC_NdGetFileListNumAsync(int arg) {
    if (DWCi_IsError()) {
        return 0;
    }
    OSLockMutex(&lbl_805344B0);
    if (lbl_805A0FEC != 1) {
        DWCi_NdSetError(2, 0);
        OSUnlockMutex(&lbl_805344B0);
        return 0;
    }
    lbl_805A0FEC = 2;
    OSUnlockMutex(&lbl_805344B0);
    if (DWCi_NdGetFileListNumAsync(arg)) {
        return 1;
    }
    OSLockMutex(&lbl_805344B0);
    lbl_805A0FEC = 1;
    OSUnlockMutex(&lbl_805344B0);
    return 0;
}

int DWC_NdGetFileListAsync(void* list, int count, int arg) {
    if (DWCi_IsError()) {
        return 0;
    }
    OSLockMutex(&lbl_805344B0);
    if (lbl_805A0FEC != 1) {
        DWCi_NdSetError(2, 0);
        OSUnlockMutex(&lbl_805344B0);
        return 0;
    }
    lbl_805A0FEC = 2;
    OSUnlockMutex(&lbl_805344B0);
    memset(list, 0, arg * 0xb0);
    if (DWCi_NdGetFileListAsync(list, count, arg)) {
        return 1;
    }
    OSLockMutex(&lbl_805344B0);
    lbl_805A0FEC = 1;
    OSUnlockMutex(&lbl_805344B0);
    return 0;
}

int DWC_NdGetFileAsync(Entry* entry, void* buffer, int capacity) {
    if (DWCi_IsError()) {
        return 0;
    }
    OSLockMutex(&lbl_805344B0);
    if (lbl_805A0FEC != 1) {
        DWCi_NdSetError(2, 0);
        OSUnlockMutex(&lbl_805344B0);
        return 0;
    }
    lbl_805A0FEC = 2;
    OSUnlockMutex(&lbl_805344B0);
    if (DWCi_NdGetFileAsync(entry, buffer, capacity)) {
        return 1;
    }
    OSLockMutex(&lbl_805344B0);
    lbl_805A0FEC = 1;
    OSUnlockMutex(&lbl_805344B0);
    return 0;
}

int DWC_NdCancelAsync(void) {
    if (DWCi_IsError()) {
        return 0;
    }
    OSLockMutex(&lbl_805344B0);
    if (lbl_805A0FEC != 2) {
        DWCi_NdSetError(2, 0);
        OSUnlockMutex(&lbl_805344B0);
        return 0;
    }
    OSUnlockMutex(&lbl_805344B0);
    if (DWCi_NdCancelAsync()) {
        return 1;
    }
    DWCi_NdSetError(2, 0);
    return 0;
}

int DWC_NdGetProgress(int a, int b) {
    if (DWCi_IsError()) {
        return 0;
    }
    OSLockMutex(&lbl_805344B0);
    if (lbl_805A0FEC != 2) {
        OSUnlockMutex(&lbl_805344B0);
        return 0;
    }
    OSUnlockMutex(&lbl_805344B0);
    return DWCi_NdGetProgress(a, b);
}

const char* DWCi_SCUTILGetISOCountryCodeA2(void) {
    u32 addressId = fn_8020FF8C();
    u32 country;
    if (addressId == -1) {
        return 0;
    }
    country = addressId >> 24;
    if (country >= 0xb2) {
        return 0;
    }
    return lbl_8048E108[country];
}
