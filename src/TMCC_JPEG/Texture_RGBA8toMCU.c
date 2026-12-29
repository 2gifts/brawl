#include <TMCC_JPEG/tmcc_jpeg_encoder.h>
#include <string.h>

// BYTES: original emits out-of-line local calls and stmw/lmw prologues
#pragma auto_inline off
#pragma use_lmw_stmw on

int fn_8026DBF8(TMCC_ImageInfo* img, TMCC_UsrParam* usr) {
    int tilesX;
    int tilesY;

    switch (usr->unk2E) {
    case 0:
        img->cvtFn = fn_8026DCEC;
        img->cvtEdgeFn = fn_8026E2B4;
        break;
    case 1:
        img->cvtFn = fn_8026DF60;
        img->cvtEdgeFn = fn_8026E4AC;
        break;
    case 2:
        img->cvtFn = fn_8026E104;
        img->cvtEdgeFn = fn_8026E6A8;
        break;
    default:
        return -0x70;
    }
    tilesX = (usr->unk30 / 4) + (usr->unk30 % 4 ? 1 : 0);
    tilesY = (usr->unk32 / 4) + (usr->unk32 % 4 ? 1 : 0);
    usr->unk48 = tilesX << 2;
    usr->unk4C = tilesY << 2;
    return 0;
}

int fn_8026DCEC(TMCC_McuBuf* mcu, TMCC_UsrParam* usr, int x, int y) {
    int rowTile;
    u16* row;
        u8* pY;
    u8* pCb;
    u8* pCr;
    u16* src;
    int i, j;
    int w, h, xEnd, yEnd;
    int ySkip, cSkip;
    int tileStride;

    pY = (u8*)mcu->data;
    pCb = (u8*)mcu->data + 0x100;
    pCr = (u8*)mcu->data + 0x140;
    w = 32 / usr->unk2C;
    h = 8 / usr->unk2C;
    ySkip = 32 - w;
    cSkip = (32 - w) >> 2;
    xEnd = x + w;
    yEnd = y + h;
    src = usr->unk64;
    tileStride = (usr->unk48 >> 2) << 1;

    for (j = y; j < yEnd; j++) {
        rowTile = (j >> 2) * tileStride;
        row = src + ((j & 3) << 2);
        for (i = x; i < xEnd; i += 4) {
            u16 ar, gb;
            int r, g, b;
            ar = row[(i & 3) + ((((i >> 2) << 1) + rowTile) << 4)];
            gb = row[(i & 3) + (((((i >> 2) << 1) + rowTile) + 1) << 4)];
            r = ar & 0xFF;
            g = gb >> 8;
            b = gb & 0xFF;
            pY[0] = (r * 0x4D + g * 0x96 + b * 0x1D + 0x80) >> 8;
            *pCb++ = ((b - pY[0]) * 0x90 + 0x80) >> 8;
            *pCr++ = ((r - pY[0]) * 0xB7 + 0x80) >> 8;

            ar = row[((i + 1) & 3) + (((((i + 1) >> 2) << 1) + rowTile) << 4)];
            gb = row[((i + 1) & 3) + ((((((i + 1) >> 2) << 1) + rowTile) + 1) << 4)];
            r = ar & 0xFF;
            g = gb >> 8;
            b = gb & 0xFF;
            pY[1] = (r * 0x4D + g * 0x96 + b * 0x1D + 0x80) >> 8;

            ar = row[((i + 2) & 3) + (((((i + 2) >> 2) << 1) + rowTile) << 4)];
            gb = row[((i + 2) & 3) + ((((((i + 2) >> 2) << 1) + rowTile) + 1) << 4)];
            r = ar & 0xFF;
            g = gb >> 8;
            b = gb & 0xFF;
            pY[2] = (r * 0x4D + g * 0x96 + b * 0x1D + 0x80) >> 8;

            ar = row[((i + 3) & 3) + (((((i + 3) >> 2) << 1) + rowTile) << 4)];
            gb = row[((i + 3) & 3) + ((((((i + 3) >> 2) << 1) + rowTile) + 1) << 4)];
            r = ar & 0xFF;
            g = gb >> 8;
            b = gb & 0xFF;
            pY[3] = (r * 0x4D + g * 0x96 + b * 0x1D + 0x80) >> 8;
            pY += 4;
        }
        pY += ySkip;
        pCb += cSkip;
        pCr += cSkip;
    }
    return 0;
}

// RGBA8 textures are stored as 4x4 tiles, each an AR block (plane 0) followed by a GB block (plane 1)
static inline u16 getTexelRGBA8(u16* src, int stride, int i, int j, int plane) {
    return src[((j & 3) << 2) + (i & 3) + ((((i >> 2) << 1) + plane + (j >> 2) * stride) << 4)];
}

int fn_8026DF60(TMCC_McuBuf* mcu, TMCC_UsrParam* usr, int x, int y) {
    int j;
    int g;
    u16* src;
    int b;
    u8* pY;
    int r;
    u8* pCb;
    u8* pCr;
    int i;
    int w;
    int h;
    int xEnd;
    int yEnd;
    int tileStride;

    pY = (u8*)mcu->data;
    pCb = (u8*)mcu->data + 0x80;
    tileStride = (usr->unk48 >> 2) << 1;
    pCr = (u8*)mcu->data + 0xC0;
    w = 16 / usr->unk2C;
    h = 8 / usr->unk2C;
    xEnd = x + w;
    yEnd = y + h;
    src = usr->unk64;

    for (j = y; j < yEnd; j++) {
        for (i = x; i < xEnd; i += 2) {
            g = getTexelRGBA8(src, tileStride, i, j, 1);
            r = getTexelRGBA8(src, tileStride, i, j, 0) & 0xFF;
            b = g & 0xFF;
            g >>= 8;
            pY[0] = (r * 0x4D + g * 0x96 + b * 0x1D + 0x80) >> 8;
            *pCb++ = ((b - pY[0]) * 0x90 + 0x80) >> 8;
            *pCr++ = ((r - pY[0]) * 0xB7 + 0x80) >> 8;

            g = getTexelRGBA8(src, tileStride, i + 1, j, 1);
            r = getTexelRGBA8(src, tileStride, i + 1, j, 0) & 0xFF;
            b = g & 0xFF;
            g >>= 8;
            pY[1] = (r * 0x4D + g * 0x96 + b * 0x1D + 0x80) >> 8;
            pY += 2;
        }
        pY += 16 - w;
        pCb += (16 - w) >> 1;
        pCr += (16 - w) >> 1;
    }
    return 0;
}

int fn_8026E104(TMCC_McuBuf* mcu, TMCC_UsrParam* usr, int x, int y) {
    u16* row;
    int rowTile;
    int yOdd;
    int j;
    int g;
    u16* src;
    int b;
    u8* pY;
    int r;
    u8* pCb;
    u8* pCr;
    int i;
    int w;
    int xEnd;
    int yEnd;
    int tileStride;

    pY = (u8*)mcu->data;
    pCb = (u8*)mcu->data + 0x100;
    tileStride = (usr->unk48 >> 2) << 1;
    pCr = (u8*)mcu->data + 0x140;
    w = 16 / usr->unk2C;
    xEnd = x + w;
    yEnd = y + w;
    src = usr->unk64;

    for (j = y; j < yEnd; j++) {
        row = src;
        row += (j & 3) << 2;
        rowTile = (j >> 2) * tileStride;
        yOdd = j & 1;
        for (i = x; i < xEnd; i += 2) {
            g = row[(i & 3) + (((((i >> 2) << 1) + rowTile) + 1) << 4)];
            r = row[(i & 3) + ((((i >> 2) << 1) + rowTile) << 4)] & 0xFF;
            b = g & 0xFF;
            g >>= 8;
            pY[0] = (r * 0x4D + g * 0x96 + b * 0x1D + 0x80) >> 8;
            if (yOdd == 0) {
                *pCb++ = ((b - pY[0]) * 0x90 + 0x80) >> 8;
                *pCr++ = ((r - pY[0]) * 0xB7 + 0x80) >> 8;
            }

            g = row[((i + 1) & 3) + ((((((i + 1) >> 2) << 1) + rowTile) + 1) << 4)];
            r = row[((i + 1) & 3) + (((((i + 1) >> 2) << 1) + rowTile) << 4)] & 0xFF;
            b = g & 0xFF;
            g >>= 8;
            pY[1] = (r * 0x4D + g * 0x96 + b * 0x1D + 0x80) >> 8;
            pY += 2;
        }
        pY += 16 - w;
        if (yOdd == 0) {
            pCb += (16 - w) >> 1;
            pCr += (16 - w) >> 1;
        }
    }
    return 0;
}

int fn_8026E2B4(TMCC_McuBuf* mcu, TMCC_UsrParam* usr, int x, int y) {
    u8* pY;
    u8* pCb;
    u8* pCr;
    int rowTile;
    u16* row;
    int r, g, b;
    u16* src;
    int i, j;
    int w, h, xEnd, yEnd;
    int tileStride;

    pY = (u8*)mcu->data;
    pCb = (u8*)mcu->data + 0x100;
    pCr = (u8*)mcu->data + 0x140;
    src = usr->unk64;
    tileStride = (usr->unk48 >> 2) << 1;

    if (usr->unk24 == x) {
        w = usr->unk22;
    } else {
        w = 32 / usr->unk2C;
    }
    if (usr->unk28 == y) {
        h = usr->unk23;
    } else {
        h = 8 / usr->unk2C;
    }
    xEnd = x + w;
    yEnd = y + h;

    for (j = y; j < yEnd; j++) {
        rowTile = (j >> 2) * tileStride;
        row = src + ((j & 3) << 2);
        for (i = x; i < xEnd; i++) {
            g = row[(i & 3) + (((((i >> 2) << 1) + rowTile) + 1) << 4)];
            r = row[(i & 3) + ((((i >> 2) << 1) + rowTile) << 4)] & 0xFF;
            b = g & 0xFF;
            g >>= 8;
            *pY = (r * 0x4D + g * 0x96 + b * 0x1D + 0x80) >> 8;
            if ((i & 3) == 0) {
                *pCb++ = ((b - *pY) * 0x90 + 0x80) >> 8;
                *pCr++ = ((r - *pY) * 0xB7 + 0x80) >> 8;
            }
            pY++;
        }
        for (i = w; i < 32; i++) {
            *pY = pY[-1];
            pY++;
            if ((i & 3) == 0) {
                *pCb = pCb[-1];
                pCb++;
                *pCr = pCr[-1];
                pCr++;
            }
        }
    }
    for (; h < 8; h++) {
        memcpy(pY, pY - 32, 32);
        pY += 32;
        memcpy(pCb, pCb - 8, 8);
        memcpy(pCr, pCr - 8, 8);
        pCb += 8;
        pCr += 8;
    }
    return 0;
}

int fn_8026E4AC(TMCC_McuBuf* mcu, TMCC_UsrParam* usr, int x, int y) {
    u8* pY;
    u8* pCb;
    u8* pCr;
    int rowTile;
    u16* row;
    int r, g, b;
    u16* src;
    int i, j;
    int w, h, xEnd, yEnd;
    int tileStride;

    pY = (u8*)mcu->data;
    pCb = (u8*)mcu->data + 0x80;
    pCr = (u8*)mcu->data + 0xC0;
    src = usr->unk64;
    tileStride = (usr->unk48 >> 2) << 1;

    if (usr->unk24 == x) {
        w = usr->unk22;
    } else {
        w = 16 / usr->unk2C;
    }
    if (usr->unk28 == y) {
        h = usr->unk23;
    } else {
        h = 8 / usr->unk2C;
    }
    xEnd = x + w;
    yEnd = y + h;

    for (j = y; j < yEnd; j++) {
        rowTile = (j >> 2) * tileStride;
        row = src + ((j & 3) << 2);
        for (i = x; i < xEnd; i++) {
            g = row[(i & 3) + (((((i >> 2) << 1) + rowTile) + 1) << 4)];
            r = row[(i & 3) + ((((i >> 2) << 1) + rowTile) << 4)] & 0xFF;
            b = g & 0xFF;
            g >>= 8;
            *pY = (r * 0x4D + g * 0x96 + b * 0x1D + 0x80) >> 8;
            if ((i & 1) == 0) {
                *pCb++ = ((b - *pY) * 0x90 + 0x80) >> 8;
                *pCr++ = ((r - *pY) * 0xB7 + 0x80) >> 8;
            }
            pY++;
        }
        for (i = w; i < 16; i++) {
            *pY = pY[-1];
            pY++;
            if ((i & 1) == 0) {
                *pCb = pCb[-1];
                pCb++;
                *pCr = pCr[-1];
                pCr++;
            }
        }
    }
    for (; h < 8; h++) {
        memcpy(pY, pY - 16, 16);
        pY += 16;
        memcpy(pCb, pCb - 8, 8);
        memcpy(pCr, pCr - 8, 8);
        pCb += 8;
        pCr += 8;
    }
    return 0;
}

int fn_8026E6A8(TMCC_McuBuf* mcu, TMCC_UsrParam* usr, int x, int y) {
    u8* pY;
    u8* pCb;
    u8* pCr;
    int rowTile;
    u16* row;
    int yOdd;
    u16* src;
    int r, g, b;
    int i, j;
    int w, h, xEnd, yEnd;
    int tileStride;

    pY = (u8*)mcu->data;
    pCb = (u8*)mcu->data + 0x100;
    pCr = (u8*)mcu->data + 0x140;
    src = usr->unk64;
    tileStride = (usr->unk48 >> 2) << 1;

    if (usr->unk24 == x) {
        w = usr->unk22;
    } else {
        w = 16 / usr->unk2C;
    }
    if (usr->unk28 == y) {
        h = usr->unk23;
    } else {
        h = 16 / usr->unk2C;
    }
    xEnd = x + w;
    yEnd = y + h;

    for (j = y; j < yEnd; j++) {
        rowTile = (j >> 2) * tileStride;
        row = src + ((j & 3) << 2);
        yOdd = j & 1;
        for (i = x; i < xEnd; i++) {
            g = row[(i & 3) + (((((i >> 2) << 1) + rowTile) + 1) << 4)];
            r = row[(i & 3) + ((((i >> 2) << 1) + rowTile) << 4)] & 0xFF;
            b = g & 0xFF;
            g >>= 8;
            *pY = (r * 0x4D + g * 0x96 + b * 0x1D + 0x80) >> 8;
            if ((i & 1) == 0 && yOdd == 0) {
                *pCb++ = ((b - *pY) * 0x90 + 0x80) >> 8;
                *pCr++ = ((r - *pY) * 0xB7 + 0x80) >> 8;
            }
            pY++;
        }
        for (i = w; i < 16; i++) {
            *pY = pY[-1];
            pY++;
            if ((i & 1) == 0 && yOdd == 0) {
                *pCb = pCb[-1];
                pCb++;
                *pCr = pCr[-1];
                pCr++;
            }
        }
    }
    for (; h < 16; h++) {
        memcpy(pY, pY - 16, 16);
        pY += 16;
        if ((h & 1) == 0) {
            memcpy(pCb, pCb - 8, 8);
            memcpy(pCr, pCr - 8, 8);
            pCb += 8;
            pCr += 8;
        }
    }
    return 0;
}
