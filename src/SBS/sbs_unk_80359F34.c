// The DWCi_Tbl* result helpers. The original keeps them in their own translation unit after sbs_client: its
// strings are a separate pool and its switch tables a separate .data block.
// HYPOTHESIS: the file name is not known.
#include <types.h>
#include <stdio.h>
#include <stdarg.h>
#include <GameSpy/platform/rvl/dwc/dwci_error.h>
#include <GameSpy/platform/rvl/dwc/dwc_report_fwd.h>

// The original calls these helpers out of line.
#pragma auto_inline off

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
        DWCi_TblPrintf(0x55, "DWCTblAsyncResult[%d]\n", code);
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
        DWCi_TblPrintf(0x65, "DWCTblAsyncResult[%d]\n", code);
        DWCi_SetError(error, -40000 - (code + id * 100 + 50));
    }
    return code;
}

void DWCi_TblPrintf(int line, const char* format, ...) {
    char buffer[256];
    va_list arguments;
    int length = snprintf(buffer, sizeof(buffer), "SBS[%d]> ", line);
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
