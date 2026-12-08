#include <types.h>
#include <stdio.h>
#include <stdarg.h>
#include <GameSpy/platform/rvl/dwc/dwci_error.h>
#include <GameSpy/platform/rvl/dwc/dwc_report_fwd.h>
#include <GameSpy/platform/rvl/dwc/dwc_encsession.h>
#include <GameSpy/common/gsCore.h>

// The original calls the DWCi_Tbl helpers out of line.
#pragma auto_inline off

// HYPOTHESIS: untyped placeholders for the zero-initialized .bss of this unit, sizes and order from the original layout.
// HYPOTHESIS: a field description passed to the sake table request.
typedef struct SBSTableField {
    const char* name;
    int type;
    int value;
} SBSTableField;

// HYPOTHESIS: a table request holding a name and its field list.
typedef struct SBSTableRequest {
    const char* name;
    SBSTableField* fields;
    int fieldCount;
} SBSTableRequest;

SBSTableField lbl_80534618 __attribute__((aligned(8))) = { 0 };
SBSTableRequest lbl_80534628 __attribute__((aligned(8))) = { 0 };

// HYPOTHESIS: layout of the SBS client state in .data, only the first two words are used here.
typedef struct SBSClientState {
    int state;
    int result;
    void* sake;
    int requestHandle;
    // HYPOTHESIS: the server time offset (OSGetTime() minus the server's time), split in its two words.
    unsigned int serverTimeHi;
    unsigned int serverTimeLo;
    int postHandle;
    int postType;
    void* postData;
    int postSize;
    int postFileId;
    void* postResult;
    void* buffer;
    unsigned int watchArg1;
    unsigned int dataSize;
    // HYPOTHESIS: two five-word records the watching data response fills (the last two words are cleared).
    int* watchArg2;
    int* watchArg3;
    int fileId;
    void* encKey;
    int userParam;
    void* winCountResult;
} SBSClientState;

extern SBSClientState lbl_8048E680;
extern const char lbl_80415790[0x578];

// HYPOTHESIS: dwc_auth_interface.h is not reachable from this unit's include path, so the auth server query is declared locally.
int DWCi_Auth_GetServer(void);

void HandleEncResponse(void);
int DWC_ProcessGHTTP(void);
int DWC_ShutdownGHTTP(void);
void EncSessionProcess(void);
void PostData(void);
void RegisterFileIdToSake(void);
void RegisterFileIdToIndexedTable(void);
void GetData(void);
int DWC_GetLastError(int* errorCode);
void* memcpy(void* dest, const void* src, unsigned long count);
void DWC_CancelGHTTPRequest(int req);
void gsCoreShutdown(void);
void fn_8038D41C(void* sake);
void fn_8035E390(void);
int fn_8038D394(void* sakePtr);
int DWCi_GetLoginTicket(char* loginTicket);
void sakeSetGame(void* sake, const char* gameName, int gameId, const char* secretKey);
void fn_8038D480(void* sake, int profileId, const char* loginTicket);

// HYPOTHESIS: only the profile id of the login data is read, at offset 0x1c.
typedef struct SBSLoginView {
    unsigned char _00[0x1c];
    int profileId;
} SBSLoginView;

int SBS_Process(void) {
    switch (lbl_8048E680.state) {
    case 6:
        PostData();
        break;
    case 2:
        DWC_ProcessGHTTP();
        break;
    case 3:
        EncSessionProcess();
        break;
    case 4:
        gsCoreThink(0);
        break;
    case 7:
        DWC_ShutdownGHTTP();
        RegisterFileIdToSake();
        break;
    case 8:
        RegisterFileIdToIndexedTable();
        break;
    case 9:
        GetData();
        break;
    case 10:
        gsCoreThink(0);
        if (fn_8035E848() != 0) {
            lbl_8048E680.state = 1;
            lbl_8048E680.result = 4;
        }
        break;
    }
    return lbl_8048E680.result;
}

void EncSessionProcess(void) {
    switch (DWCi_EncSessionProcess()) {
    case 8:
        HandleEncResponse();
        DWCi_EncSessionShutdown();
        break;
    case 0:
        lbl_8048E680.state = 0;
        lbl_8048E680.result = 1;
        DWCi_EncSessionShutdown();
        break;
    case 1:
        DWC_Printf(8, lbl_80415790 + 0x164);
        if (DWC_GetLastError(0) == 0) {
            lbl_8048E680.state = 0;
            lbl_8048E680.result = 0xB;
        } else {
            lbl_8048E680.state = 5;
            lbl_8048E680.result = 3;
        }
        DWCi_EncSessionShutdown();
        break;
    }
}

int EncSessionRequest(const char* request, void* data, int size) {
    int status;
    switch (DWCi_Auth_GetServer()) {
    case 0:
        DWCi_EncSessionInitialize(1, lbl_80415790 + 0x102);
        break;
    case 1:
        DWCi_EncSessionInitialize(0, lbl_80415790 + 0x102);
        break;
    }
    status = DWCi_EncSessionGetAsync(request, lbl_8048E680.encKey, data, size, 0);
    switch (status) {
    case 0:
        lbl_8048E680.state = 3;
        status = 1;
        break;
    case 1:
        DWCi_SetError(9, -99009);
        status = 0;
        break;
    case 2:
        DWC_Printf(8, lbl_80415790 + 0x144);
        DWCi_SetError(9, -99001);
        lbl_8048E680.state = 5;
        lbl_8048E680.result = 3;
        status = 0;
        break;
    case 3:
        DWCi_SetError(9, -99009);
        status = 0;
        break;
    }
    return status;
}

// Function bodies below are taken from https://github.com/jj-link/brawl.

int NumCmp(int *arg0, int *arg1) {
    return *arg0 - *arg1;
}

void cbGetCompleted(const void* data, int size, int result) {
    DWC_Printf(4, lbl_80415790 + 0x535);
    if (result != 0) {
        DWC_Printf(8, lbl_80415790 + 0x54A, result);
        lbl_8048E680.state = 5;
        lbl_8048E680.result = 3;
    } else {
        memcpy(lbl_8048E680.buffer, data, size);
        lbl_8048E680.state = 0;
        lbl_8048E680.result = 0;
    }
}

// HYPOTHESIS: label for the unit rodata strings used by the table error reporting.
extern const char lbl_80415D08[0x38];

int DWCi_TblStartRequestResultToError(int result, int* error);
int DWCi_TblRequestResultToAsyncResult(int result, int* error);
void DWCi_TblPrintf(int line, const char* format, ...);

int DWCi_TblHandleStartupResult(int result) {
    int code;
    int error;
    switch (result) {
    case 0:
        error = 0;
        code = 0;
        break;
    case 1:
        error = 8;
        code = 2;
        break;
    case 2:
        error = 8;
        code = 3;
        break;
    case 3:
        error = 9;
        code = 1;
        break;
    default:
        code = 17;
        break;
    }
    if (code != 0) {
        DWCi_TblPrintf(0x35, "DWCTblError[%d]\n", code);
        DWCi_SetError(error, -40000 - (code + 100));
    }
    return code;
}

int DWCi_TblHandleStartRequestResult(int id, int result) {
    int error;
    int code = DWCi_TblStartRequestResultToError(result, &error);
    if (code != 0) {
        DWCi_TblPrintf(0x45, "DWCTblError[%d]\n", code);
        DWCi_SetError(error, -40000 - (code + id * 100));
    }
    return code;
}

int DWCi_TblHandleRequestResult(int id, int result) {
    int error;
    int code = DWCi_TblRequestResultToAsyncResult(result, &error);
    if (code != 1) {
        DWCi_TblPrintf(0x55, lbl_80415D08 + 0x11, code);
        DWCi_SetError(error, -40000 - (code + id * 100 + 50));
    }
    return code;
}

int DWCi_TblHandleFileResult(int id, int result) {
    int code;
    int error = 20;
    switch (result) {
    case 0:
        error = 0;
        code = 1;
        break;
    case 1:
        code = 23;
        break;
    case 2:
        code = 24;
        break;
    case 3:
        code = 25;
        break;
    case 4:
        code = 26;
        break;
    case 5:
        code = 27;
        break;
    case 6:
        code = 28;
        break;
    default:
        code = 28;
        break;
    }
    if (code != 1) {
        DWCi_TblPrintf(0x65, lbl_80415D08 + 0x11, code);
        DWCi_SetError(error, -40000 - (code + id * 100 + 50));
    }
    return code;
}

void DWCi_TblPrintf(int line, const char* format, ...) {
    char buffer[256];
    va_list arguments;
    int length = snprintf(buffer, sizeof(buffer), lbl_80415D08 + 0x28, line);
    va_start(arguments, format);
    vsnprintf(buffer + length, sizeof(buffer) - length, format, arguments);
    va_end(arguments);
    DWC_Printf(0x8000000, buffer);
}

int DWCi_TblStartRequestResultToError(int result, int* error) {
    *error = 20;
    switch (result) {
    case 0:
        *error = 0;
        return 0;
    case 1:
        return 5;
    case 2:
        *error = 9;
        return 1;
    case 3:
        return 6;
    case 4:
        return 7;
    case 5:
        return 8;
    case 6:
        return 9;
    case 7:
        return 10;
    case 8:
        return 11;
    case 9:
        return 12;
    case 10:
        return 13;
    case 11:
        return 14;
    case 12:
        return 15;
    case 13:
        return 16;
    case 14:
        return 17;
    default:
        return 17;
    }
}

int DWCi_TblRequestResultToAsyncResult(int result, int* error) {
    *error = 20;
    switch (result) {
    case 0:
        *error = 0;
        return 1;
    case 1:
        return 2;
    case 2:
        return 3;
    case 3:
        return 4;
    case 4:
        return 5;
    case 5:
        return 6;
    case 6:
        *error = 9;
        return 7;
    case 7:
        return 8;
    case 8:
        return 9;
    case 9:
        return 10;
    case 10:
        return 11;
    case 11:
        return 12;
    case 12:
        return 13;
    case 13:
        return 14;
    case 14:
        return 15;
    case 15:
        return 16;
    case 16:
        return 17;
    case 17:
        return 18;
    case 18:
        return 19;
    case 19:
        return 20;
    case 20:
        return 21;
    case 21:
        return 22;
    default:
        return 22;
    }
}

// TODO: clean up, give variables real names
/* jj_80358D94 */
typedef unsigned long long u64;
typedef struct { int v[10]; } Cal;
typedef struct { char pad[0x10]; u64 t; } St;
#define lbl_8048E680 (*(St*)&lbl_8048E680)
extern u64 OSGetTime(void);
extern void OSTicksToCalendarTime(u64, Cal*);

// TODO: clean up, give variables real names
void SBS_GetServerTime(int* a, int* b) {
    Cal c;
    OSTicksToCalendarTime(OSGetTime() - lbl_8048E680.t, &c);
    a[0] = c.v[3];
    a[1] = c.v[4];
    a[2] = c.v[5];
    a[3] = c.v[6];
    a[4] = c.v[7];
    b[0] = c.v[0];
    b[1] = c.v[1];
    b[2] = c.v[2];
    b[3] = c.v[8];
    b[4] = c.v[9];
}
#undef lbl_8048E680


void SBS_CancelRequest(void) {
    DWC_Printf(4, lbl_80415790 + 0x22);
    if (lbl_8048E680.state == 2) {
        DWC_CancelGHTTPRequest(lbl_8048E680.requestHandle);
    }
    if (lbl_8048E680.state == 3) {
        DWCi_EncSessionCancel();
        DWCi_EncSessionShutdown();
    }
    lbl_8048E680.state = 0;
    lbl_8048E680.result = 1;
}

void SBS_ShutdownAsync(void) {
    DWC_Printf(4, lbl_80415790 + 0x22);
    if (lbl_8048E680.state == 2) {
        DWC_CancelGHTTPRequest(lbl_8048E680.requestHandle);
    }
    if (lbl_8048E680.state == 3) {
        DWCi_EncSessionCancel();
        DWCi_EncSessionShutdown();
    }
    lbl_8048E680.state = 0;
    lbl_8048E680.result = 1;
    fn_8038D41C(lbl_8048E680.sake);
    gsCoreShutdown();
    lbl_8048E680.state = 10;
    lbl_8048E680.result = 2;
}

int DWCi_TblHandleStartupResult(int result);

static inline int SBSIsIdle(void) {
    switch (lbl_8048E680.state) {
    case 0:
    case 5:
        return 1;
    default:
        return 0;
    }
}

// HYPOTHESIS: the original saves these registers with stmw/lmw.
#pragma use_lmw_stmw on
int SBS_Init(const char* gameName, int gameId, const char* secretKey, SBSLoginView* login, int userParam) {
    char loginTicket[0x20];
    fn_8035E390();
    if (DWCi_TblHandleStartupResult(fn_8038D394(&lbl_8048E680.sake)) != 0) {
        return 2;
    }
    if (DWCi_GetLoginTicket(loginTicket) == 0) {
        DWC_Printf(8, lbl_80415790);
        return 1;
    }
    lbl_8048E680.encKey = (void*)login->profileId;
    sakeSetGame(lbl_8048E680.sake, gameName, gameId, secretKey);
    fn_8038D480(lbl_8048E680.sake, (int)lbl_8048E680.encKey, loginTicket);
    lbl_8048E680.state = 0;
    lbl_8048E680.result = 1;
    lbl_8048E680.userParam = userParam;
    return 0;
}

int SBS_PostDataAsync(int type, void* data, int size, void* result) {
    int header;
    DWC_Printf(4, lbl_80415790 + 0x3D);
    if (!SBSIsIdle()) {
        return 1;
    }
    lbl_8048E680.postType = type;
    lbl_8048E680.postData = data;
    lbl_8048E680.postSize = size;
    lbl_8048E680.postResult = result;
    lbl_8048E680.result = 2;
    DWC_Printf(4, lbl_80415790 + 0x54);
    switch (lbl_8048E680.postType) {
    case 0:
        header = 0x1000000;
        break;
    case 1:
    case 2:
    case 3:
        header = 0x2000000;
        break;
    case 4:
        header = 0x3000000;
        break;
    }
    if (EncSessionRequest(lbl_80415790 + 0x6B, &header, 4) == 0) {
        lbl_8048E680.state = 5;
        lbl_8048E680.result = 3;
    } else {
        lbl_8048E680.state = 3;
    }
    return 0;
}

#pragma use_lmw_stmw reset
int SBS_GetWatchingDataAsync(void* out, int arg1, int* arg2, int* arg3) {
    int request = 0;
    DWC_Printf(4, lbl_80415790 + 0x88);
    if (!SBSIsIdle()) {
        return 1;
    }
    if (EncSessionRequest(lbl_80415790 + 0xA7, &request, 4) == 0) {
        return 2;
    }
    lbl_8048E680.buffer = out;
    lbl_8048E680.watchArg1 = arg1;
    lbl_8048E680.watchArg2 = arg2;
    lbl_8048E680.watchArg3 = arg3;
    lbl_8048E680.state = 3;
    lbl_8048E680.result = 2;
    return 0;
}

int SBS_GetWinCountAsync(void* out) {
    int request = 0;
    DWC_Printf(4, lbl_80415790 + 0xC7);
    if (!SBSIsIdle()) {
        return 1;
    }
    if (EncSessionRequest(lbl_80415790 + 0xE2, &request, 4) == 0) {
        return 2;
    }
    lbl_8048E680.winCountResult = out;
    lbl_8048E680.state = 3;
    lbl_8048E680.result = 2;
    return 0;
}

int fn_8038D54C(void* sake, int fileId, char* url);
int DWC_GetGHTTPDataEx(char* url, int bufferSize, int blocking, int param, void (*callback)(const void*, int, int), int userParam);
int DWCi_TblHandleStartRequestResult(int id, int result);
int DWCi_TblHandleRequestResult(int id, int result);

void cbRegisterFileId(const void* data, int size, int result) {
    DWC_Printf(4, lbl_80415790 + 0x497);
    if (result != 0) {
        DWC_Printf(8, lbl_80415790 + 0x4AE, result);
        DWCi_TblHandleRequestResult(2, result);
        lbl_8048E680.state = 5;
        lbl_8048E680.result = 3;
    } else {
        lbl_8048E680.state = 8;
    }
}

void GetData(void) {
    char url[0x80];
    DWC_Printf(4, lbl_80415790 + 0x527);
    if (lbl_8048E680.dataSize > lbl_8048E680.watchArg1) {
        DWCi_TblHandleStartRequestResult(5, 2);
        lbl_8048E680.state = 5;
        lbl_8048E680.result = 3;
    } else if (fn_8038D54C(lbl_8048E680.sake, lbl_8048E680.fileId, url) == 0) {
        DWCi_TblHandleStartRequestResult(5, 14);
        lbl_8048E680.state = 5;
        lbl_8048E680.result = 3;
    } else {
        lbl_8048E680.requestHandle = DWC_GetGHTTPDataEx(url, lbl_8048E680.dataSize + 0x800, 1, 0, cbGetCompleted, 0);
        if (lbl_8048E680.requestHandle < 0) {
            lbl_8048E680.state = 5;
            lbl_8048E680.result = 3;
        } else {
            lbl_8048E680.state = 2;
        }
    }
}

char* ghttpGetHeaders(int request);
int fn_8038D64C(char* headers, int* fileResult);
int fn_8038D6F8(char* headers, int* fileId);
int DWCi_TblHandleFileResult(int id, int result);
int DWC_InitGHTTP(int param);
void DWC_GHTTPNewPost(int* post);
int fn_8038D5D0(void* sake, char* url);
int ghttpPostAddFileFromMemoryA(int post, const char* name, const void* data, int size, const char* fileName, const char* contentType);
int DWC_PostGHTTPData(char* url, int* post, void (*callback)(const void*, int, int), int param);

void cbPostCompleted(const void* data, int size, int result) {
    int fileResult;
    DWC_Printf(4, lbl_80415790 + 0x3BC);
    if (result != 0) {
        lbl_8048E680.state = 5;
        lbl_8048E680.result = 3;
    } else if (fn_8038D64C(ghttpGetHeaders(lbl_8048E680.requestHandle), &fileResult) == 0) {
        DWC_Printf(8, lbl_80415790 + 0x3D2);
        DWCi_TblHandleRequestResult(6, 0x15);
        lbl_8048E680.state = 5;
        lbl_8048E680.result = 3;
    } else if (fileResult != 0) {
        DWC_Printf(8, lbl_80415790 + 0x400, fileResult);
        DWCi_TblHandleFileResult(6, fileResult);
        lbl_8048E680.state = 5;
        lbl_8048E680.result = 3;
    } else if (fn_8038D6F8(ghttpGetHeaders(lbl_8048E680.requestHandle), &lbl_8048E680.postFileId) == 0) {
        DWC_Printf(8, lbl_80415790 + 0x431);
        DWCi_TblHandleRequestResult(6, 0x15);
        lbl_8048E680.state = 5;
        lbl_8048E680.result = 3;
    } else {
        lbl_8048E680.state = 7;
    }
}

void PostData(void) {
    char url[0x80];
    DWC_Printf(4, lbl_80415790 + 0x368);
    DWC_InitGHTTP(0);
    DWC_GHTTPNewPost(&lbl_8048E680.postHandle);
    if (lbl_8048E680.postHandle == 0) {
        DWC_Printf(8, lbl_80415790 + 0x377);
        DWCi_SetError(9, -99001);
        lbl_8048E680.state = 5;
        lbl_8048E680.result = 3;
    } else if (fn_8038D5D0(lbl_8048E680.sake, url) == 0) {
        DWCi_TblHandleStartRequestResult(6, 0xE);
        lbl_8048E680.state = 5;
        lbl_8048E680.result = 3;
    } else if (ghttpPostAddFileFromMemoryA(lbl_8048E680.postHandle, lbl_80415790 + 0x390, lbl_8048E680.postData, lbl_8048E680.postSize, lbl_80415790 + 0x390, 0) == 0) {
        DWCi_TblHandleStartRequestResult(6, 2);
        lbl_8048E680.state = 5;
        lbl_8048E680.result = 3;
    } else {
        lbl_8048E680.requestHandle = DWC_PostGHTTPData(url, &lbl_8048E680.postHandle, cbPostCompleted, 0);
        if (lbl_8048E680.requestHandle < 0) {
            DWC_Printf(8, lbl_80415790 + 0x398, lbl_8048E680.requestHandle);
            lbl_8048E680.state = 5;
            lbl_8048E680.result = 3;
        } else {
            lbl_8048E680.state = 2;
        }
    }
}

int fn_8038D4D0(void* sake, SBSTableRequest* request, void (*callback)(const void*, int, int), int param);
int sakeGetStartRequestResult(void* sake);

void RegisterFileIdToSake(void) {
    DWC_Printf(4, lbl_80415790 + 0x45C);
    lbl_80534618.name = lbl_80415790 + 0x477;
    lbl_80534618.type = 2;
    lbl_80534618.value = lbl_8048E680.postFileId;
    lbl_80534628.fields = &lbl_80534618;
    lbl_80534628.fieldCount = 1;
    switch (lbl_8048E680.postType) {
    case 0:
        lbl_80534628.name = lbl_80415790 + 0x47C;
        break;
    case 1:
    case 2:
    case 3:
        lbl_80534628.name = lbl_80415790 + 0x485;
        break;
    case 4:
        lbl_80534628.name = lbl_80415790 + 0x48C;
        break;
    }
    if (fn_8038D4D0(lbl_8048E680.sake, &lbl_80534628, cbRegisterFileId, 0) == 0) {
        DWCi_TblHandleStartRequestResult(2, sakeGetStartRequestResult(lbl_8048E680.sake));
        lbl_8048E680.state = 5;
        lbl_8048E680.result = 3;
    } else {
        lbl_8048E680.state = 4;
    }
}

// HYPOTHESIS: id list passed by the caller of the indexed post, ids sorted before hashing.
typedef struct SBSIdList {
    unsigned int base;
    int ids[4];
    int count;
} SBSIdList;

// HYPOTHESIS: indexed table request, big endian header words are byte swapped on the wire.
typedef struct SBSIndexedRequest {
    int header;
    unsigned int fileId;
    unsigned int size;
    unsigned int first;
    unsigned int index;
} SBSIndexedRequest;

#define SBS_SWAP32(x) ((unsigned int)(((x) << 24) | (((x) << 8) & 0xFF0000) | (((x) >> 8) & 0xFF00) | ((x) >> 24)))

double pow(double x, double y);
void qsort(void* base, unsigned long count, unsigned long size, int (*compare)(const void*, const void*));

// HYPOTHESIS: the original uses stmw/lmw and fused multiply-add here.
#pragma use_lmw_stmw on
#pragma fp_contract on
void RegisterFileIdToIndexedTable(void) {
    int sorted[4];
    SBSIndexedRequest request;
    int previous = -1;
    int exponent = 0;
    int accumulated = 0;
    int base;
    int count;
    int value;
    int i;
    unsigned int fileId;
    unsigned int size;

    DWC_Printf(4, lbl_80415790 + 0x4E6);
    fileId = lbl_8048E680.postFileId;
    size = lbl_8048E680.postSize;
    request.fileId = SBS_SWAP32(fileId);
    request.size = SBS_SWAP32(size);
    switch (lbl_8048E680.postType) {
    case 0: {
        SBSIdList* list = (SBSIdList*)lbl_8048E680.postResult;
        unsigned int first;
        request.header = 0x1000000;
        first = list->base;
        request.first = SBS_SWAP32(first);
        memcpy(sorted, list->ids, list->count * 4);
        qsort(sorted, (unsigned short)((SBSIdList*)lbl_8048E680.postResult)->count, 4, (int (*)(const void*, const void*))NumCmp);
        count = ((SBSIdList*)lbl_8048E680.postResult)->count;
        base = lbl_8048E680.userParam;
        for (i = 0; i < count; i++) {
            value = sorted[i];
            if (previous != value) {
                accumulated = (int)((double)value * pow((double)base, (double)exponent) + (double)accumulated);
                previous = value;
                exponent++;
            }
        }
        request.index = SBS_SWAP32((unsigned int)accumulated);
        break;
    }
    case 1:
    case 2:
    case 3:
        request.header = 0x2000000;
        request.first = 0;
        request.index = 0;
        break;
    case 4:
        request.header = 0x3000000;
        request.first = 0;
        request.index = 0;
        break;
    }
    if (EncSessionRequest(lbl_80415790 + 0x509, &request, 0x14) == 0) {
        lbl_8048E680.state = 5;
        lbl_8048E680.result = 3;
    } else {
        lbl_8048E680.state = 3;
    }
}
#pragma fp_contract reset
#pragma use_lmw_stmw reset

extern u64 OSCalendarTimeToTicks(Cal* calendar);
void* DWCi_EncSessionGetResponse(int* size);

void HandleEncResponse(void) {
    int size = 0;
    unsigned int* response = DWCi_EncSessionGetResponse(&size);
    unsigned int value;
    int type;
    int code;

    value = response[0];
    type = SBS_SWAP32(value);
    value = response[1];
    code = SBS_SWAP32(value);
    switch (code) {
    case -1:
        DWC_Printf(8, lbl_80415790 + 0x17D);
        lbl_8048E680.state = 0;
        lbl_8048E680.result = 5;
        break;
    case -2:
        DWC_Printf(8, lbl_80415790 + 0x1A9);
        lbl_8048E680.state = 0;
        lbl_8048E680.result = 6;
        break;
    case -3:
        DWC_Printf(8, lbl_80415790 + 0x1D9);
        lbl_8048E680.state = 0;
        lbl_8048E680.result = 7;
        break;
    case -4:
        DWC_Printf(8, lbl_80415790 + 0x20B);
        lbl_8048E680.state = 0;
        lbl_8048E680.result = 8;
        break;
    case -100:
        DWC_Printf(8, lbl_80415790 + 0x23C);
        lbl_8048E680.state = 0;
        lbl_8048E680.result = 5;
        break;
    case -200:
        DWC_Printf(8, lbl_80415790 + 0x26A);
        lbl_8048E680.state = 0;
        lbl_8048E680.result = 9;
        break;
    case -201:
        DWC_Printf(8, lbl_80415790 + 0x298);
        lbl_8048E680.state = 0;
        lbl_8048E680.result = 10;
        break;
    case -300:
        DWC_Printf(8, lbl_80415790 + 0x2C1);
        lbl_8048E680.state = 0;
        lbl_8048E680.result = 12;
        break;
    case -301:
        DWC_Printf(8, lbl_80415790 + 0x2EF);
        lbl_8048E680.state = 0;
        lbl_8048E680.result = 12;
        break;
    default:
        DWC_Printf(8, lbl_80415790 + 0x325);
        lbl_8048E680.state = 0;
        lbl_8048E680.result = 11;
        break;
    case 0:
        switch (type) {
        case 0:
            lbl_8048E680.state = 6;
            break;
        case 1:
            lbl_8048E680.state = 0;
            lbl_8048E680.result = 0;
            break;
        case 2: {
            Cal calendar;
            u64 ticks;
            u64 offset;
            lbl_8048E680.watchArg2[3] = 0;
            lbl_8048E680.watchArg2[4] = 0;
            lbl_8048E680.watchArg3[3] = 0;
            lbl_8048E680.watchArg3[4] = 0;
            calendar.v[6] = 0;
            calendar.v[7] = 0;
            calendar.v[8] = 0;
            calendar.v[9] = 0;
            value = response[2];
            lbl_8048E680.fileId = SBS_SWAP32(value);
            value = response[3];
            lbl_8048E680.dataSize = SBS_SWAP32(value);
            value = response[4];
            lbl_8048E680.watchArg2[2] = SBS_SWAP32(value);
            value = response[5];
            lbl_8048E680.watchArg2[1] = SBS_SWAP32(value);
            value = response[6];
            lbl_8048E680.watchArg2[0] = SBS_SWAP32(value);
            value = response[7];
            lbl_8048E680.watchArg3[2] = SBS_SWAP32(value);
            value = response[8];
            lbl_8048E680.watchArg3[1] = SBS_SWAP32(value);
            value = response[9];
            lbl_8048E680.watchArg3[0] = SBS_SWAP32(value);
            value = response[10];
            calendar.v[5] = SBS_SWAP32(value);
            value = response[11];
            calendar.v[4] = SBS_SWAP32(value);
            value = response[12];
            calendar.v[3] = SBS_SWAP32(value);
            value = response[13];
            calendar.v[2] = SBS_SWAP32(value);
            value = response[14];
            calendar.v[1] = SBS_SWAP32(value);
            value = response[15];
            calendar.v[0] = SBS_SWAP32(value);
            ticks = OSCalendarTimeToTicks(&calendar);
            offset = OSGetTime() - ticks;
            lbl_8048E680.serverTimeLo = (unsigned int)offset;
            lbl_8048E680.serverTimeHi = (unsigned int)(offset >> 32);
            lbl_8048E680.state = 9;
            break;
        }
        case 3: {
            unsigned int i;
            unsigned int* winCount;
            for (i = 0; i < lbl_8048E680.userParam; i++) {
                value = response[2 + i];
                winCount = lbl_8048E680.winCountResult;
                winCount[i] = SBS_SWAP32(value);
            }
            lbl_8048E680.state = 0;
            lbl_8048E680.result = 0;
            break;
        }
        default:
            DWC_Printf(8, lbl_80415790 + 0x352);
            break;
        }
        break;
    }
}
