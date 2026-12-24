#include <types.h>
// Local calls such as DWCi_NdGetProgress are called out of line in the original.
#pragma auto_inline off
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
typedef struct { char data[0x18]; } OSMutex;
extern const char* lbl_8048E108[0xb2];
u32 fn_8020FF8C(void);
void DWCi_NdSetError(int, int);
int DWCi_NdCancelAsync(void);
int DWCi_NdGetProgress(int, int);
void OSLockMutex(OSMutex*);
void OSUnlockMutex(OSMutex*);
int OSJoinThread(void*, void*);
int DWCi_IsError();
void DWC_Printf(unsigned long, const char*, ...);

// HYPOTHESIS: untyped placeholders for the zero-initialized .bss of this unit, sizes and order from the original layout.
extern OSMutex lbl_805344B0;
void* lbl_805344C8[4] __attribute__((aligned(8))) = { 0 };
OSMutex lbl_805344D8 __attribute__((aligned(8))) = { 0 };
char lbl_805344F0[0x14] = { 0 };
char lbl_80534504[0x24] = { 0 };
char lbl_80534528[0xC] = { 0 };
char lbl_80534534[0x1C] = { 0 };
char lbl_80534550[0x10] = { 0 };
char lbl_80534560[0x20] = { 0 };
OSMutex lbl_80534580 __attribute__((aligned(8))) = { 0 };
unsigned char lbl_80534598[0x80] __attribute__((aligned(8))) = { 0 };
// MATCH-ONLY: the original keeps this mutex in dwc_nd.o and the data above in dwci_nd.o. It comes last here so that the
// dwci_nd.o functions address their data from the start of the section.
OSMutex lbl_805344B0 __attribute__((aligned(8))) = { 0 };
// HYPOTHESIS: untyped placeholders for the zero-initialized .sbss of this unit, sizes and order from the original layout.
NdContext* lbl_805A0FE8;
int lbl_805A0FEC;
int lbl_805A0FF0[2];
int lbl_805A0FF8;
int lbl_805A0FFC;
void (*lbl_805A1000)(void);
int lbl_805A1004;
unsigned char lbl_805A1008[0x8] __attribute__((aligned(4))) = { 0 };
unsigned char lbl_805A1010[0x8] __attribute__((aligned(4))) = { 0 };
void* lbl_805A1018;
void* lbl_805A101C;
void (*lbl_805A1020)(int, int, int);
void (*lbl_805A1024)(void*);
void* (*lbl_805A1028[2])(int, int);
void* lbl_805A1030[2];

// Function bodies below are taken from https://github.com/jj-link/brawl.

extern void* DWC_AllocEx(int, int, int);

void* DWCi_NdAlloc(int arg0, int arg1) {
    return DWC_AllocEx(10, arg0, arg1);
}

void DWC_Free(s32 a, void* b, s32 c);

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



int DWC_SvlInit(void);
void DWC_SvlCleanup(void);
int fn_8035874C(const char*, SvlResult*);
int fn_80358764(void);
void DWCi_SetError(int, int);
int DWC_GetLastError(int*);
int DWC_Base64Encode(const char*, int, char*, int);
int DWCi_NdStartup(void* (*)(int, int), void (*)(void*), const char*, const char*,
                   const char*, const char*, void (*)(int, int, int));
unsigned long strlen(const char*);
int snprintf(char*, unsigned long, const char*, ...);
char* strncpy(char*, const char*, unsigned long);
void* memset(void*, int, unsigned long);
void OSInitMutex(OSMutex*);
int OSCreateThread(void*, void* (*)(void*), void*, void*, unsigned long, int, unsigned short);
int OSResumeThread(void*);
void OSSleepTicks(long long);
extern unsigned long OS_BUS_CLOCK_SPEED : 0x800000F8;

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



void nhttpCleanupCallback(void) {
    int i;
    void** slot;
    for (i = 0, slot = lbl_805344C8; i < 3; i++, slot++) {
        if (*slot != 0) {
            lbl_805A1024(*slot);
            *slot = 0;
        }
    }
    lbl_805A1024(lbl_805A1018);
    lbl_805A1024(lbl_805A101C);
    lbl_805A1000();
}


int DWC_SvlInit(void) {
    lbl_805A1030[0] = 0;
    return 1;
}



void DWC_SvlCleanup(void) {
    lbl_805A1030[0] = 0;
}

// HYPOTHESIS: layout of the Nd HTTP parameter block from the offsets the code shows.
typedef struct { char a[0x22]; char b[0x64]; short end; char c[11], d[11], e[11]; char pad; int number; } Entry;
typedef struct NdHttpParam {
    int type;
    void (*callback)(int, int, int);
    void* queue;
    union {
        void* unkC;
        int* number;
        Entry* entries;
    };
    int unk10;
    void* unk14;
    void* unk18;
    void* unk1C;
} NdHttpParam;

void freeHttpParam(NdHttpParam* param) {
    if (param != 0) {
        switch (param->type) {
        case 0:
        case 1:
            break;
        case 2:
            if (param->unk1C != 0) {
                lbl_805A1024(param->unk1C);
                param->unk1C = 0;
            }
            if (param->unk18 != 0) {
                lbl_805A1024(param->unk18);
                param->unk18 = 0;
            }
            lbl_805A1024(param->unk14);
            param->unk14 = 0;
            break;
        case 3:
            lbl_805A1024(param->unkC);
            param->unkC = 0;
            break;
        }
        lbl_805A1024(param);
    }
}

void* memset(void*, int, unsigned long);
int setupHttp(NdHttpParam**, int*, const char*, void*, int);
int NHTTPStartConnection(int);
int DWCi_NdGetFileListAsync(void*, int, int);
int DWCi_NdGetFileAsync(Entry*, void*, int);

int DWCi_NdGetFileListNumAsync(int arg) {
    NdHttpParam* param;
    int request;
    int connection;
    int started;
    if (!setupHttp(&param, &request, "Y291bnQ*", lbl_80534598, 0x80)) {
        return 0;
    }
    param->type = 1;
    param->unkC = (void*)arg;
    connection = request;
    OSLockMutex(&lbl_805344D8);
    if (NHTTPStartConnection(connection)) {
        DWCi_NdSetError(3, 0);
        OSUnlockMutex(&lbl_805344D8);
        started = 0;
    } else {
        lbl_805A1004 = connection;
        OSUnlockMutex(&lbl_805344D8);
        started = 1;
    }
    if (!started) {
        return 0;
    }
    return 1;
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

int setAttr(int, const char*);

int DWCi_NdSetAttr(const char* attr0, const char* attr1, const char* attr2) {
    int i;
    void** slot;
    OSLockMutex(&lbl_805344D8);
    for (i = 0, slot = lbl_805344C8; i < 3; i++, slot++) {
        if (*slot != 0) {
            lbl_805A1024(*slot);
            *slot = 0;
        }
    }
    if (setAttr(0, attr0) && setAttr(1, attr1) && setAttr(2, attr2)) {
        OSUnlockMutex(&lbl_805344D8);
        return 1;
    }
    for (i = 0, slot = lbl_805344C8; i < 3; i++, slot++) {
        if (*slot != 0) {
            lbl_805A1024(*slot);
            *slot = 0;
        }
    }
    OSUnlockMutex(&lbl_805344D8);
    return 0;
}

// TODO: clean up, give variables real names
// HYPOTHESIS: the target is the three-argument wrapper of DWCi_Auth_StartAuthentication at this address.
extern int fn_80352260(const char*, void*, void*);
void* DWC_Alloc(int, unsigned long);

// TODO: clean up, give variables real names
int fn_8035874C(const char* service, SvlResult* result) {
    lbl_805A1030[0] = result;
    return fn_80352260(service, (void*)DWC_Alloc, (void*)DWC_Free);
}

// TODO: clean up, give variables real names
/* jj_80356738 */
extern const char lbl_80415720[];

static inline int getblock(u8 *out, const char *in, int size) {
    int n = 0;
    int i;
    for (i = 0; i < size; i++) {
        if (*in) {
            *out++ = *in++;
            n++;
        } else {
            *out++ = 0;
        }
    }
    return n;
}

// TODO: clean up, give variables real names
int fn_80356738(s8 *out, const char *in, int size) {
    u8 buf[3];
    int len = 0;
    int n = getblock(buf, in, size > 3 ? 3 : size);
    while (n > 0) {
        int a, b, c, d;
        if (size < 3) buf[2] = 0;
        if (size < 2) buf[1] = 0;
        a = buf[0] >> 2;
        b = ((buf[0] << 4) | (buf[1] >> 4)) & 0x3F;
        c = ((buf[1] << 2) | (buf[2] >> 6)) & 0x3F;
        d = buf[2] & 0x3F;
        out[0] = lbl_80415720[a];
        out[1] = lbl_80415720[b];
        out[2] = n > 1 ? lbl_80415720[c] : 42;
        out[3] = n > 2 ? lbl_80415720[d] : 42;
        size -= n;
        in += n;
        out += 4;
        len += 4;
        if (size == 0) break;
        n = getblock(buf, in, size > 3 ? 3 : size);
    }
    *out = 0;
    return len;
}

/* jj_80358490 */
extern char lbl_8048E650[];
extern void *memset(void *, int, unsigned long);
extern int fn_803968E4(void *, const char *, char **);
extern int NHTTPGetBodyBuffer(void *, char **, int *);
extern void DWCi_Np_CPUCopyFast(void *, const void *, unsigned int);
extern unsigned int DWCi_Ndi_decodeBASE64(u8*, const char *, int);
extern int NHTTPi_strToInt(const char *, int);
// TODO: clean up, give variables real names
int fn_80358490(void *arg0, NdHttpParam *ctx) {
 char *body;
 int ignored;
 char *value;
 double buffer[13];
 int size, i, pos, field, start, cr, n;
 int result = 0;
 unsigned int len;
 Entry *entry;
 memset(ctx->entries, 0, ctx->unk10 * 0xb0);
 if (fn_803968E4(arg0, lbl_8048E650, &value) > 0 && value[0] == '0' && value[1] == 0) return 1;
 size = NHTTPGetBodyBuffer(arg0, &body, &ignored);
 if (size > 0) {
  pos = 0;
  for (i = 0; i < ctx->unk10; i++) {
   if (pos >= size) { result = 1; break; }
   entry = &ctx->entries[i];
   start = pos;
   field = 0;
   cr = 0;
   result = 0;
   while (pos < size) {
    if (body[pos] == '\r') { cr = 1; }
    else if (cr) {
     if (body[pos] == '\n') {
      if (field == 5) {
       if (pos - 1 - start > 8) goto done;
       n = NHTTPi_strToInt(body + start, pos - 1 - start);
       if (n < 0) goto done;
       entry->number = n;
      }
      pos++;
      result = field >= 5;
      break;
     }
     goto reset;
    } else {
     if (body[pos] == '\t') {
      switch (field) {
       case 0:
        if ((unsigned int)(pos-start) > 0x20) goto done;
        DWCi_Np_CPUCopyFast(entry->a, body+start, pos-start); break;
       case 1:
        n = pos-start;
        if ((unsigned int)((n & ~3) - (n >> 2)) > 0x66) goto done;
        len = DWCi_Ndi_decodeBASE64((u8*)buffer, body+start, n);
        DWCi_Np_CPUCopyFast(entry->b, buffer, len > 0x66 ? 0x66 : len);
        entry->end = 0; break;
       case 2:
        if ((unsigned int)(pos-start) > 10) goto done;
        DWCi_Np_CPUCopyFast(entry->c, body+start, pos-start); break;
       case 3:
        if ((unsigned int)(pos-start) > 10) goto done;
        DWCi_Np_CPUCopyFast(entry->d, body+start, pos-start); break;
       case 4:
        if ((unsigned int)(pos-start) > 10) goto done;
        DWCi_Np_CPUCopyFast(entry->e, body+start, pos-start); break;
       case 5:
        if (pos-start > 8) goto done;
        n = NHTTPi_strToInt(body+start, pos-start);
        if (n < 0) goto done;
        entry->number = n; break;
      }
      field++;
      start = pos+1;
     }
reset:
     cr = 0;
    }
    pos++;
   }
  }
 }
done:
 return result;
}

// TODO: clean up, give variables real names
/* jj_803560A4 */
extern int DWCi_NdSetAttr(const char *arg0, const char *arg1, const char *arg2);

int DWC_NdSetAttr(const char *arg0, const char *arg1, const char *arg2) {
    if (DWCi_IsError() != 0) {
        return 0;
    }
    return DWCi_NdSetAttr(arg0, arg1, arg2);
}


int NHTTPGetProgress(int, int);
int fn_8039602C(int);

int DWCi_NdGetProgress(int a, int b) {
    if (lbl_805A0FF8 == 0) {
        return 0;
    }
    return NHTTPGetProgress(a, b) == 0;
}

// HYPOTHESIS: lbl_805A0FFC is the cancel-requested flag.
int DWCi_NdCancelAsync(void) {
    int flag;
    int conn;

    if (lbl_805A0FF8 == 0) {
        return 0;
    }
    OSLockMutex(&lbl_80534580);
    flag = lbl_805A0FFC == 0;
    if (flag) {
        lbl_805A0FFC = 1;
    }
    OSUnlockMutex(&lbl_80534580);
    if (!flag) {
        OSLockMutex(&lbl_805344D8);
        conn = lbl_805A1004;
        OSUnlockMutex(&lbl_805344D8);
        return fn_8039602C(conn) == 0;
    }
    OSLockMutex(&lbl_80534580);
    lbl_805A0FFC = 0;
    OSUnlockMutex(&lbl_80534580);
    return 0;
}

int NHTTPGetConnectionStatus(int);
int fn_80395E04(int);
void fn_803962D4(void (*)(void));

int DWC_NdCleanupAsync(void);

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

// Same layouts as DWCDate and DWCTime in dwc_nastime.h.
typedef struct { int mday; int month; int year; int wday; int yday; } NdDate;
typedef struct { int sec; int min; int hour; int msec; int usec; } NdTime;
// HYPOTHESIS: fn_8034F5C4 converts seconds to a broken-down time with this layout.
typedef struct { int sec; int min; int hour; int mday; int mon; int year; int wday; int yday; } NdTm;
unsigned long long fn_8034F57C(void);
int DWCi_Auth_GetServerTimeOffsetInSeconds(long long*);
NdTm* fn_8034F5C4(unsigned long long*);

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

void DWCi_NdCleanupAsync(void (*)(void));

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

unsigned long strlen(const char*);



int DWCi_Auth_IsFinished(void);
int DWCi_Auth_IsSucceeded(void);
int DWCi_Auth_GetErrorCode(void);
void DWCi_Auth_ProcessAuthentication(void);
SvlResult* fn_80352BE0(void);
void DWCi_SetError(int, int);

// HYPOTHESIS: the original keeps this message as its own data object rather than a pooled literal.
char lbl_8048E660[] = "[svl] Unknown Error Code:%d\n";

int fn_80358764(void) {
    SvlResult* result;
    int error;
    if (DWCi_Auth_IsFinished()) {
        if (DWCi_Auth_IsSucceeded()) {
            result = (SvlResult*)lbl_805A1030[0];
            if (result != 0) {
                *result = *fn_80352BE0();
            }
            if (strlen(result->token) == 0) {
                DWCi_SetError(16, -24101);
                return 4;
            }
            return 3;
        }
        error = DWCi_Auth_GetErrorCode();
        switch (error) {
        case -20100:
        case -20101:
        case -20102:
        case -20103:
        case -20104:
        case -20105:
        case -20106:
        case -20107:
        case -20108:
        case -20109:
        case -20110:
            error -= 4000;
            break;
        default:
            if (error <= -20111 && error >= -20999) {
                error -= 4000;
            } else if (error <= -23000 && error >= -23999) {
                error -= 2000;
            } else {
                DWC_Printf(0x1000000, lbl_8048E660, error);
            }
            break;
        }
        DWCi_SetError(16, error);
        return 4;
    }
    DWCi_Auth_ProcessAuthentication();
    return 2;
}

int setAttr(int index, const char* attr) {
    if (*attr) {
        int length;
        int encoded;
        void** slot;
        char* value;
        if ((int)strlen(attr) > 10) {
            DWCi_NdSetError(5, 0);
            return 0;
        }
        length = strlen(attr);
        if (length > 10) {
            DWCi_NdSetError(5, 0);
            return 0;
        }
        slot = &lbl_805344C8[index];
        value = lbl_805A1028[0](((length + 2) / 3) * 4 + 1, 4);
        *slot = value;
        if (!value) {
            DWCi_NdSetError(1, 0);
            return 0;
        }
        encoded = fn_80356738((s8*)value, attr, length);
        ((char*)*slot)[encoded] = 0;
    }
    return 1;
}

void DWCi_NdCleanupAsync(void (*callback)(void)) {
    // MATCH-ONLY: each connection access goes through a stack slot.
    volatile int connection;
    lbl_805A0FF8 = 0;
    lbl_805A1000 = callback;
    connection = lbl_805A1004;
    OSLockMutex(&lbl_805344D8);
    if (connection) {
        NHTTPGetConnectionStatus(connection);
        if (fn_80395E04(connection) == 0) {
            connection = 0;
        }
    }
    OSUnlockMutex(&lbl_805344D8);
    fn_803962D4(nhttpCleanupCallback);
}

void OSPanic(const char*, int, const char*, ...);

// MATCH-ONLY: these diagnostic strings share the SDK version's data label.
extern const char lbl_8048E3D0[0x198];

void DWCi_NdSetError(int error, int code) {
    const char* messages = lbl_8048E3D0;
    switch (error) {
    case 1:
        DWC_Printf(2, messages + 0xC);
        DWCi_SetError(9, -31001);
        break;
    case 3:
        DWC_Printf(2, messages + 0x28);
        DWCi_SetError(15, -31020);
        break;
    case 4:
        DWC_Printf(2, messages + 0x40);
        DWCi_SetError(9, -31009);
        OSPanic(messages + 0x7C, 582, messages + 0x88);
        break;
    case 7:
        DWC_Printf(2, messages + 0xB4, code);
        DWCi_SetError(14, -31000 - code);
        break;
    case 6:
        DWC_Printf(2, messages + 0xD8);
        DWCi_SetError(14, -31040);
        break;
    case 5:
        DWC_Printf(2, messages + 0x104);
        DWCi_SetError(14, -31030);
        break;
    case 8:
        DWC_Printf(2, messages + 0x144);
        DWCi_SetError(9, -31009);
        break;
    case 2:
        DWC_Printf(2, messages + 0x160);
        DWCi_SetError(14, -31010);
        break;
    default:
        OSPanic(messages + 0x7C, 605, messages + 0x170);
        break;
    }
}

int NHTTPi_intToStr(char*, int);
int NHTTPAddPostDataAscii(int, const char*, const char*);

int DWCi_NdGetFileListAsync(void* entries, int offset, int count) {
    char digits[12];
    NdHttpParam* param;
    int request;
    // MATCH-ONLY: each connection access goes through a stack slot.
    volatile int connection;
    NdHttpParam* pending;
    int active;
    int size;
    int started;
    void* buffer;
    char* offsetText;
    int written;
    int length;
    int countLength;
    char* countText;
    int capacity;
    size = count << 8;
    if (size < 128) {
        size = 128;
    }
    buffer = lbl_805A1028[0](size, 4);
    if (!buffer) {
        DWCi_NdSetError(1, 0);
        return 0;
    }
    length = NHTTPi_intToStr(digits, offset);
    capacity = ((length + 2) / 3) * 4;
    offsetText = lbl_805A1028[0](capacity + 1, 4);
    if (!offsetText) {
        lbl_805A1024(buffer);
        DWCi_NdSetError(1, 0);
        return 0;
    }
    written = fn_80356738((s8*)offsetText, digits, length);
    offsetText[written] = 0;
    countLength = NHTTPi_intToStr(digits, count);
    capacity = ((countLength + 2) / 3) * 4;
    countText = lbl_805A1028[0](capacity + 1, 4);
    if (!countText) {
        lbl_805A1024(offsetText);
        lbl_805A1024(buffer);
        DWCi_NdSetError(1, 0);
        return 0;
    }
    written = fn_80356738((s8*)countText, digits, countLength);
    countText[written] = 0;
    if (!setupHttp(&param, &request, "bGlzdA**", buffer, size)) {
        lbl_805A1024(countText);
        lbl_805A1024(offsetText);
        lbl_805A1024(buffer);
        return 0;
    }
    if (NHTTPAddPostDataAscii(request, "offset", offsetText) != -1 &&
        NHTTPAddPostDataAscii(request, "num", countText) != -1) {
        param->type = 2;
        param->entries = entries;
        param->unk18 = offsetText;
        param->unk1C = countText;
        param->unk10 = count;
        param->unk14 = buffer;
        active = request;
        OSLockMutex(&lbl_805344D8);
        if (NHTTPStartConnection(active)) {
            DWCi_NdSetError(3, 0);
            OSUnlockMutex(&lbl_805344D8);
            started = 0;
        } else {
            lbl_805A1004 = active;
            OSUnlockMutex(&lbl_805344D8);
            started = 1;
        }
        if (!started) {
            lbl_805A1024(countText);
            lbl_805A1024(offsetText);
            lbl_805A1024(buffer);
            return 0;
        }
        return 1;
    }
    lbl_805A1024(countText);
    lbl_805A1024(offsetText);
    lbl_805A1024(buffer);
    connection = request;
    pending = param;
    OSLockMutex(&lbl_805344D8);
    if (connection) {
        NHTTPGetConnectionStatus(connection);
        if (!fn_80395E04(connection)) {
            connection = 0;
        }
    }
    OSUnlockMutex(&lbl_805344D8);
    OSLockMutex(&lbl_80534580);
    lbl_805A0FFC = 0;
    OSUnlockMutex(&lbl_80534580);
    freeHttpParam(pending);
    DWCi_NdSetError(1, 0);
    return 0;
}

// MATCH-ONLY: the action and diagnostics reside in separate original pools.
extern const char lbl_8041577C[13];
extern const char lbl_8048E624[31];
extern const char lbl_8048E644[9];

int DWCi_NdGetFileAsync(Entry* entry, void* output, int capacity) {
    NdHttpParam* param;
    int request;
    // MATCH-ONLY: each connection access goes through a stack slot.
    volatile int connection;
    NdHttpParam* pending;
    int size;
    int written;
    int length;
    char* encoded;
    if ((unsigned int)capacity < (unsigned int)entry->number) {
        DWCi_NdSetError(5, 0);
        return 0;
    }
    length = strlen(entry->a);
    if (length > 32) {
        DWC_Printf(2, lbl_8048E624);
        DWCi_NdSetError(5, 0);
        return 0;
    }
    if (length > 0) {
        size = ((length + 2) / 3) * 4;
    } else {
        size = 0;
    }
    encoded = lbl_805A1028[0](size + 1, 4);
    if (!encoded) {
        DWCi_NdSetError(1, 0);
        return 0;
    }
    if (!setupHttp(&param, &request, lbl_8041577C, output, entry->number)) {
        lbl_805A1024(encoded);
        return 0;
    }
    if (size > 0) {
        written = fn_80356738((s8*)encoded, entry->a, length);
        encoded[written] = 0;
        if (NHTTPAddPostDataAscii(request, lbl_8048E644, encoded) == -1) {
            goto failed;
        }
    }
    param->type = 3;
    param->unkC = encoded;
    param->unk10 = entry->number;
    {
        int active = request;
        int started;
        OSLockMutex(&lbl_805344D8);
        if (NHTTPStartConnection(active)) {
            DWCi_NdSetError(3, 0);
            OSUnlockMutex(&lbl_805344D8);
            started = 0;
        } else {
            lbl_805A1004 = active;
            OSUnlockMutex(&lbl_805344D8);
            started = 1;
        }
        if (!started) {
            lbl_805A1024(encoded);
            return 0;
        }
    }
    return 1;

failed:
    connection = request;
    pending = param;
    OSLockMutex(&lbl_805344D8);
    if (connection) {
        NHTTPGetConnectionStatus(connection);
        if (!fn_80395E04(connection)) {
            connection = 0;
        }
    }
    OSUnlockMutex(&lbl_805344D8);
    OSLockMutex(&lbl_80534580);
    lbl_805A0FFC = 0;
    OSUnlockMutex(&lbl_80534580);
    freeHttpParam(pending);
    lbl_805A1024(encoded);
    DWCi_NdSetError(1, 0);
    return 0;
}

unsigned int DWCi_Ndi_decodeBASE64(u8* out, const char* input, int size) {
    u8 block[4];
    s8 decoded[3];
    int length = 0;
    int count = getblock(block, input, 4);
    int value = 0;
    while (count > 0 && value >= 0) {
        int i;
        u8 ch;
        decoded[0] = 0;
        decoded[1] = 0;
        decoded[2] = 0;
        ch = block[0];
        if (ch >= 'A' && ch <= 'Z') {
            value = ch - 'A';
        } else if (ch >= 'a' && ch <= 'z') {
            value = ch - 'a' + 26;
        } else if (ch >= '0' && ch <= '9') {
            value = ch - '0' + 52;
        } else if (ch == '.') {
            value = 62;
        } else if (ch == '-') {
            value = 63;
        } else {
            value = -1;
        }
        if (value < 0) {
            goto copy;
        }
        decoded[0] = value << 2;
        ch = block[1];
        if (ch >= 'A' && ch <= 'Z') {
            value = ch - 'A';
        } else if (ch >= 'a' && ch <= 'z') {
            value = ch - 'a' + 26;
        } else if (ch >= '0' && ch <= '9') {
            value = ch - '0' + 52;
        } else if (ch == '.') {
            value = 62;
        } else if (ch == '-') {
            value = 63;
        } else {
            value = -1;
        }
        if (value < 0) {
            goto copy;
        }
        decoded[0] |= value >> 4;
        decoded[1] = value << 4;
        ch = block[2];
        if (ch >= 'A' && ch <= 'Z') {
            value = ch - 'A';
        } else if (ch >= 'a' && ch <= 'z') {
            value = ch - 'a' + 26;
        } else if (ch >= '0' && ch <= '9') {
            value = ch - '0' + 52;
        } else if (ch == '.') {
            value = 62;
        } else if (ch == '-') {
            value = 63;
        } else {
            value = -1;
        }
        if (value < 0) {
            goto copy;
        }
        decoded[1] |= value >> 2;
        decoded[2] = value << 6;
        ch = block[3];
        if (ch >= 'A' && ch <= 'Z') {
            value = ch - 'A';
        } else if (ch >= 'a' && ch <= 'z') {
            value = ch - 'a' + 26;
        } else if (ch >= '0' && ch <= '9') {
            value = ch - '0' + 52;
        } else if (ch == '.') {
            value = 62;
        } else if (ch == '-') {
            value = 63;
        } else {
            value = -1;
        }
        if (value < 0) {
            goto copy;
        }
        decoded[2] |= value;
copy:
        for (i = 0; i < count - 1; ++i) {
            *out++ = decoded[i];
        }
        size -= 4;
        length += count - 1;
        input += count;
        if (size <= 0) {
            break;
        }
        count = getblock(block, input, 4);
    }
    *out = 0;
    return length;
}

void NETGetWirelessMacAddress(u8*);
char* strcpy(char*, const char*);
int sprintf(char*, const char*, ...);
const char* OSGetAppGamename(void);
long long DWCi_Np_GetConsoleId(void);
int NHTTPStartup(void* (*)(int, int), void (*)(void*), int);
int SCGetProductArea(void);
extern const char lbl_8059F518[4];

int DWCi_NdStartup(void* (*alloc)(int, int), void (*release)(void*),
                   const char* url, const char* token, const char* gameCode,
                   const char* password, void (*callback)(int, int, int)) {
    char console[20];
    char game[12];
    char app[12];
    char address[12];
    u8 mac[6];
    char area[4];
    char* out;
    int i;
    u8 nibble;
    unsigned long value;
    int j;
    const u8* bytes;
    int at;
    const char* country;

    lbl_805A1028[0] = alloc;
    lbl_805A1024 = release;
    lbl_805A1020 = callback;
    lbl_805344C8[0] = 0;
    lbl_805344C8[1] = 0;
    lbl_805344C8[2] = 0;
    lbl_805A1004 = 0;
    lbl_805A1018 = 0;
    lbl_805A101C = 0;
    NETGetWirelessMacAddress(mac);
    bytes = mac;
    at = 0;
    for (i = 0; i < 6; ++i, at += 2, ++bytes) {
        char* digit;
        value = *bytes;
        digit = address + at;
        for (j = 1; j <= 2; ++j) {
            out = digit;
            nibble = (value >> (4 * (2 - j))) & 15;
            if (nibble < 10) {
                *out = nibble + '0';
                out++;
            } else {
                *out = 'a' + nibble - 10;
                out++;
            }
            digit = out;
        }
    }
    fn_80356738((s8*)lbl_805344F0, address, 12);
    snprintf(lbl_80534504, 33, lbl_8048E3D0);
    {
        const char* text = url;
        char* copy;
        int length;
        length = strlen(text);
        copy = lbl_805A1028[0](length + 1, 4);
        if (copy) {
            DWCi_Np_CPUCopyFast(copy, text, length);
            copy[length] = 0;
        }
        lbl_805A101C = copy;
    }
    if (!lbl_805A101C) {
        goto failed;
    }
    {
        const char* text = token;
        char* copy;
        int length;
        length = strlen(text);
        copy = lbl_805A1028[0](length + 1, 4);
        if (copy) {
            DWCi_Np_CPUCopyFast(copy, text, length);
            copy[length] = 0;
        }
        lbl_805A1018 = copy;
    }
    if (!lbl_805A1018) {
        goto failed;
    }
    strcpy(app, OSGetAppGamename());
    fn_80356738((s8*)lbl_80534528, app, 4);
    sprintf(console, "%016lld", DWCi_Np_GetConsoleId());
    fn_80356738((s8*)lbl_80534534, console, 16);
    sprintf(game, "%s%s", "RVL-", gameCode);
    lbl_80534550[fn_80356738((s8*)lbl_80534550, game, 8)] = 0;
    lbl_80534560[fn_80356738((s8*)lbl_80534560, password, 16)] = 0;
    OSInitMutex(&lbl_80534580);
    lbl_805A0FFC = 0;
    OSInitMutex(&lbl_805344D8);
    if (NHTTPStartup(alloc, release, 17) != -1) {
        sprintf(area, "%02d", (s8)SCGetProductArea());
        fn_80356738((s8*)lbl_805A1010, area, 2);
        country = DWCi_SCUTILGetISOCountryCodeA2();
        if (country) {
            fn_80356738((s8*)lbl_805A1008, country, 2);
        } else {
            fn_80356738((s8*)lbl_805A1008, lbl_8059F518, 2);
        }
        lbl_805A0FF8 = 1;
        return 1;
    }
    lbl_805A1024(lbl_805A1018);
    lbl_805A1024(lbl_805A101C);
    DWCi_NdSetError(8, 0);
    return 0;

failed:
    if (lbl_805A1018) {
        lbl_805A1024(lbl_805A1018);
    }
    if (lbl_805A101C) {
        lbl_805A1024(lbl_805A101C);
    }
    DWCi_NdSetError(1, 0);
    return 0;
}

// HYPOTHESIS: a buffer-full event supplies the response buffer and its length.
typedef struct {
    int unk00;
    int unk04;
    int unk08;
} NdHttpEvent;

NdHttpParam* fn_80396188(void*);
int NHTTPGetConnectionError(void*);
int strncmp(const char*, const char*, unsigned long);
int OSSendMessage(void*, void*, int);
extern const char lbl_8048E58C[15];
extern const char lbl_8048E59C[0x88];

int req_callback(void* connection, int event, NdHttpEvent* data) {
    NdHttpParam* param;
    int operation;
    void (*callback)(int, int, int);
    void* queue;
    int code;
    char* response;
    int keyLength;
    int length;
    int value;
    int pos;
    int n;
    int start;
    int size;
    int found;
    int error;

    code = -1;
    param = fn_80396188(connection);
    operation = param->type;
    callback = param->callback;
    queue = param->queue;
    switch (event) {
    case 3:
        break;
    case 4: {
        int capacity;
        char* status;
        char* body;
        int httpStatus;
        if (NHTTPGetConnectionError(connection) == 8) {
            error = 6;
        } else if (fn_803968E4(connection, lbl_8048E58C, &status) != 3) {
            error = 3;
        } else {
            httpStatus = NHTTPi_strToInt(status, 3);
            if (httpStatus == 302) {
                found = 0;
                size = NHTTPGetBodyBuffer(connection, &body, &capacity);
                if (size < 0) {
                    error = 3;
                } else {
                    pos = 0;
                    response = body;
                    while (pos < size) {
                        start = pos;
                        while (response[pos] != '=' && pos < size) {
                            ++pos;
                        }
                        keyLength = pos++ - start;
                        if (keyLength == 8) {
                            const char* key = lbl_8048E59C;
                            n = strncmp(response + start, key, 8);
                            found = n == 0;
                        }
                        value = pos;
                        while (response[pos] != '&' && response[pos] != '\r' && response[pos] != 0 && pos < size) {
                            ++pos;
                        }
                        length = pos - value;
                        ++pos;
                        if (found) {
                            if (length == 4) {
                                u8 decoded[4];
                                n = DWCi_Ndi_decodeBASE64(decoded, response + value, length);
                                decoded[n] = 0;
                                code = NHTTPi_strToInt((char*)decoded, n);
                            }
                            break;
                        }
                    }
                    error = code < 0 ? 3 : 7;
                }
            } else if (httpStatus <= 0 || httpStatus != 200) {
                error = 3;
            } else {
                switch (operation) {
                case 1: {
                    int maxLength;
                    char* text;
                    int size = NHTTPGetBodyBuffer(connection, &text, &maxLength);
                    int ok;
                    if (size >= 0) {
                        *param->number = NHTTPi_strToInt(text, size);
                        if (*param->number < 0) {
                            ok = 0;
                            goto parsed;
                        }
                    } else {
                        ok = 0;
                        goto parsed;
                    }
                    ok = 1;
parsed:
                    error = 3;
                    if (ok) {
                        error = 0;
                    }
                    break;
                }
                case 2: {
                    int ok = fn_80358490(connection, param);
                    error = 3;
                    if (ok) {
                        error = 0;
                    }
                    break;
                }
                case 3: {
                    int maxLength;
                    char* content;
                    unsigned int received = NHTTPGetBodyBuffer(connection, &content, &maxLength);
                    error = 3;
                    if (received == (unsigned int)param->unk10) {
                        error = 0;
                    }
                    break;
                }
                }
            }
        }
        if (callback) {
            callback(operation, error, code);
        }
        if (queue) {
            OSSendMessage(queue, 0, 0);
        }
        freeHttpParam(param);
        OSLockMutex(&lbl_80534580);
        lbl_805A0FFC = 0;
        OSUnlockMutex(&lbl_80534580);
        break;
    }
    case 2:
        data->unk08 = 0;
        DWCi_NdSetError(4, -1);
        if (callback) {
            callback(operation, 4, -1);
        }
        break;
    }
    return 0;
}

int NHTTPCreateConnection(const char*, int, void*, int,
                          int (*)(void*, int, NdHttpEvent*), NdHttpParam*);
int fn_80396D18(int);
int fn_80396D78(int);
int fn_80396A18(int, int);
int NHTTPAddHeaderField(int, const char*, const char*);

int setupHttp(NdHttpParam** outParam, int* outRequest, const char* action, void* buffer, int size) {
    u8 decoded[256];
    // MATCH-ONLY: the previous and failed connections occupy separate stack slots.
    volatile int previous;
    volatile int failed;
    int available;
    int request;
    NdHttpParam* param = lbl_805A1028[0](sizeof(NdHttpParam), 4);
    if (!param) {
        DWCi_NdSetError(1, 0);
        return 0;
    }
    param->callback = lbl_805A1020;
    param->queue = 0;
    OSLockMutex(&lbl_80534580);
    available = lbl_805A0FFC == 0;
    if (available) {
        lbl_805A0FFC = 1;
    }
    OSUnlockMutex(&lbl_80534580);
    if (!available) {
        freeHttpParam(param);
        DWCi_NdSetError(2, 0);
        return 0;
    }

    previous = lbl_805A1004;
    available = 1;
    OSLockMutex(&lbl_805344D8);
    if (previous) {
        int busy;
        NHTTPGetConnectionStatus(previous);
        busy = fn_80395E04(previous) != 0;
        if (busy) {
            available = 0;
        }
        if (!busy) {
            previous = 0;
        }
    }
    OSUnlockMutex(&lbl_805344D8);
    if (!available) {
        return 0;
    }
    request = NHTTPCreateConnection(lbl_805A101C, 1, buffer, size, req_callback, param);
    if (!request) {
        OSLockMutex(&lbl_80534580);
        lbl_805A0FFC = 0;
        OSUnlockMutex(&lbl_80534580);
        freeHttpParam(param);
        DWCi_NdSetError(3, 0);
        return 0;
    }
    *outParam = param;
    *outRequest = request;
    if (fn_80396D18(request) != -1 && fn_80396D78(request) != -1 &&
        fn_80396A18(request, 2) != -1 &&
        NHTTPAddHeaderField(request, "User-Agent", lbl_80534504) != -1 &&
        NHTTPAddPostDataAscii(request, "gamecd", lbl_80534550) != -1 &&
        NHTTPAddPostDataAscii(request, "rhgamecd", lbl_80534528) != -1 &&
        NHTTPAddPostDataAscii(request, "passwd", lbl_80534560) != -1 &&
        NHTTPAddPostDataAscii(request, "token", lbl_805A1018) != -1 &&
        NHTTPAddPostDataAscii(request, "cfc", lbl_80534534) != -1 &&
        NHTTPAddPostDataAscii(request, "macadr", lbl_805344F0) != -1 &&
        NHTTPAddPostDataAscii(request, "region", (char*)lbl_805A1010) != -1 &&
        NHTTPAddPostDataAscii(request, "country", (char*)lbl_805A1008) != -1 &&
        NHTTPAddPostDataAscii(request, "action", action) != -1 &&
        (!lbl_805344C8[0] || NHTTPAddPostDataAscii(request, "attr1", lbl_805344C8[0]) != -1) &&
        (!lbl_805344C8[1] || NHTTPAddPostDataAscii(request, "attr2", lbl_805344C8[1]) != -1) &&
        (!lbl_805344C8[2] || NHTTPAddPostDataAscii(request, "attr3", lbl_805344C8[2]) != -1)) {
        DWCi_Ndi_decodeBASE64(decoded, lbl_80534550, 128);
        DWC_Printf(1, "gamecd:%s\n", decoded);
        DWCi_Ndi_decodeBASE64(decoded, lbl_80534528, 128);
        DWC_Printf(1, "rhgamecd:%s\n", decoded);
        DWCi_Ndi_decodeBASE64(decoded, lbl_80534560, 128);
        DWC_Printf(1, "passwd:%s\n", decoded);
        DWCi_Ndi_decodeBASE64(decoded, lbl_805A1018, 128);
        DWC_Printf(1, "token:%s\n", decoded);
        DWCi_Ndi_decodeBASE64(decoded, lbl_80534534, 128);
        DWC_Printf(1, "cfc:%s\n", decoded);
        DWCi_Ndi_decodeBASE64(decoded, lbl_805344F0, 128);
        DWC_Printf(1, "macaddr:%s\n", decoded);
        DWCi_Ndi_decodeBASE64(decoded, (char*)lbl_805A1010, 128);
        DWC_Printf(1, "region:%s\n", decoded);
        DWCi_Ndi_decodeBASE64(decoded, (char*)lbl_805A1008, 128);
        DWC_Printf(1, "country:%s\n", decoded);
        DWCi_Ndi_decodeBASE64(decoded, action, 128);
        DWC_Printf(1, "action:%s\n", decoded);
        return 1;
    }
    failed = request;
    OSLockMutex(&lbl_805344D8);
    if (failed) {
        NHTTPGetConnectionStatus(failed);
        if (!fn_80395E04(failed)) {
            failed = 0;
        }
    }
    OSUnlockMutex(&lbl_805344D8);
    OSLockMutex(&lbl_80534580);
    lbl_805A0FFC = 0;
    OSUnlockMutex(&lbl_80534580);
    freeHttpParam(param);
    DWCi_NdSetError(1, 0);
    return 0;
}
