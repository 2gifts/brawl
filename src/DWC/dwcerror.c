#include <types.h>

// HYPOTHESIS: the names follow the DWC "st" prefix for file-scope statics (stpFriendCnt, stpLoginCnt); no DWC source or map names them.
// BYTES: declared code first so the linker places the error value first in .sbss (the original order).
static s32 stLastErrorCode;
static s32 stLastError;

s32 DWC_GetLastError(s32* code) {
    if (code != NULL) *code = stLastErrorCode;
    return stLastError;
}

s32 DWC_GetLastErrorEx(s32* code, s32* type) {
    if (code != NULL) *code = stLastErrorCode;
    if (type != NULL) {
        switch (stLastError) {
        case 2: case 3: case 4: case 5: case 8: *type = 6; break;
        case 6: *type = 3; break;
        case 7: *type = 4; break;
        case 10: case 11: case 12: case 13: *type = 1; break;
        case 1: case 9: *type = 7; break;
        case 14: *type = 5; break;
        case 15: case 17: case 20: *type = 6; break;
        case 16: case 18: case 21: *type = 2; break;
        case 19: *type = 1; break;
        default: *type = 0; break;
        }
    }
    return stLastError;
}

void DWC_ClearError(void) {
    if (stLastError == 9) return;
    stLastError = 0;
    stLastErrorCode = 0;
}

BOOL DWCi_IsError(void) { return stLastError != 0; }

void DWCi_SetError(s32 error, s32 code) {
    if (stLastError == 9) return;
    stLastError = error;
    stLastErrorCode = code;
}
