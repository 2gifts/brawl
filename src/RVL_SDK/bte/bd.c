#include "revolution.h"

// TODO: clean up, give variables real names
/* jj_80232034 */
typedef unsigned char u8;

void bdcpy(u8 *dst, const u8 *src) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    dst[4] = src[4];
    dst[5] = src[5];
}


int bdcmp(const u8 *a, const u8 *b) {
    int i;
    for (i = 0; i < 6; i++) {
        if (*a++ != *b++) {
            return -1;
        }
    }
    return 0;
}
