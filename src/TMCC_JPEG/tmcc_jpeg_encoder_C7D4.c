#include <TMCC_JPEG/tmcc_jpeg_encoder.h>
#include <string.h>

// BYTES: original emits out-of-line local calls and stmw/lmw prologues
#pragma auto_inline off
#pragma use_lmw_stmw on

int TMCC_JPEGENC_CountMarker(TMCC_Encoder* enc) {
    enc->outStream.total = (((enc->outStream.total + 7) >> 3) + 2) << 3;
    return 0;
}

void TMCC_JPEGENC_PutRstMarkerRC(TMCC_Encoder* enc) {
    enc->outStream.total = (((enc->outStream.total + 7) >> 3) + 2) << 3;
    enc->restartCount++;
    enc->img.compY.dcPred = 0;
    enc->img.compCb.dcPred = 0;
    enc->img.crDcPred = 0;
}

void TMCC_JPEGENC_init_precomp_edge(TMCC_Encoder* enc, int mode) {
    switch (mode) {
    case 0:
        enc->edgeFn = TMCC_JPEGENC_counter_y411edge;
        break;
    case 2:
        enc->edgeFn = TMCC_JPEGENC_counter_y420edge;
        break;
    case 1:
        enc->edgeFn = TMCC_JPEGENC_counter_y422edge;
        break;
    }
}

void TMCC_JPEGENC_init_precomp(TMCC_Encoder* enc, int mode) {
    switch (enc->format) {
    case 0:
        enc->compFn = TMCC_JPEGENC_counter_y411;
        break;
    case 2:
        enc->compFn = TMCC_JPEGENC_counter_y420;
        break;
    case 1:
        enc->compFn = TMCC_JPEGENC_counter_y422;
        break;
    }
}

void fn_8026D514(TMCC_Bitstream* bs, int* out) {
    u32 bytes = bs->total >> 3;
    *out += bytes;
    bs->total -= bytes << 3;
}

int TMCC_JPEGENC_counter_y422(int x, int y, TMCC_ImageInfo* img) {
    int block[64];
    TMCC_McuBuf mcu;
    s8* yBuf;
    TMCC_CompInfo* comp;
    int ret;

    ret = img->cvtFn(&mcu, img->usr, x << 4, y << 3);
    if (ret < 0) {
        return ret;
    }

    yBuf = mcu.data;
    comp = &img->compY;
    fn_8026BBF0(yBuf, block, comp->stride);
    ret = fn_8026CE80(block, comp);
    if (ret < 0) {
        return ret;
    }

    fn_8026BBF0(yBuf + 8, block, comp->stride);
    ret = fn_8026CE80(block, comp);
    if (ret < 0) {
        return ret;
    }

    comp = &img->compCb;
    fn_8026BDE8(mcu.data + 0x80, block, comp->stride);
    ret = fn_8026CE80(block, comp);
    if (ret < 0) {
        return ret;
    }

    comp = (TMCC_CompInfo*)&img->crUnk0;
    fn_8026BDE8(mcu.data + 0xC0, block, comp->stride);
    ret = fn_8026CE80(block, comp);
    if (ret < 0) {
        return ret;
    }
    return 0;
}

int TMCC_JPEGENC_counter_y422edge(int x, int y, int w, TMCC_ImageInfo* img) {
    int block[64];
    TMCC_McuBuf mcu;
    TMCC_McuBuf* mcuPtr = &mcu;
    s8* yBuf;
    TMCC_CompInfo* compY;
    int ret;

    ret = img->cvtEdgeFn(mcuPtr, img->usr, x << 4, y << 3);
    if (ret < 0) {
        return ret;
    }

    yBuf = mcuPtr->data;
    compY = &img->compY;
    fn_8026BBF0(yBuf, block, 16);
    ret = fn_8026CE80(block, compY);
    if (ret < 0) {
        return ret;
    }

    fn_8026BBF0(yBuf + 8, block, 16);
    ret = fn_8026CE80(block, compY);
    if (ret < 0) {
        return ret;
    }

    fn_8026BDE8(mcuPtr->data + 0x80, block, 8);
    ret = fn_8026CE80(block, &img->compCb);
    if (ret < 0) {
        return ret;
    }

    fn_8026BDE8(mcuPtr->data + 0xC0, block, 8);
    ret = fn_8026CE80(block, (TMCC_CompInfo*)&img->crUnk0);
    if (ret < 0) {
        return ret;
    }
    return 0;
}

int TMCC_JPEGENC_counter_y411(int x, int y, TMCC_ImageInfo* img) {
    int block[64];
    TMCC_McuBuf mcu;
    s8* yBuf;
    TMCC_CompInfo* comp;
    int ret;

    ret = img->cvtFn(&mcu, img->usr, x << 5, y << 3);
    if (ret < 0) {
        return ret;
    }

    yBuf = mcu.data;
    comp = &img->compY;
    fn_8026BBF0(yBuf, block, comp->stride);
    ret = fn_8026CE80(block, comp);
    if (ret < 0) {
        return ret;
    }

    fn_8026BBF0(yBuf + 8, block, comp->stride);
    ret = fn_8026CE80(block, comp);
    if (ret < 0) {
        return ret;
    }

    fn_8026BBF0(yBuf + 0x10, block, comp->stride);
    ret = fn_8026CE80(block, comp);
    if (ret < 0) {
        return ret;
    }

    fn_8026BBF0(yBuf + 0x18, block, comp->stride);
    ret = fn_8026CE80(block, comp);
    if (ret < 0) {
        return ret;
    }

    comp = &img->compCb;
    fn_8026BDE8(mcu.data + 0x100, block, comp->stride);
    ret = fn_8026CE80(block, comp);
    if (ret < 0) {
        return ret;
    }

    comp = (TMCC_CompInfo*)&img->crUnk0;
    fn_8026BDE8(mcu.data + 0x140, block, comp->stride);
    ret = fn_8026CE80(block, comp);
    if (ret < 0) {
        return ret;
    }
    return 0;
}

int TMCC_JPEGENC_counter_y420(int x, int y, TMCC_ImageInfo* img) {
    int block[64];
    TMCC_McuBuf mcu;
    s8* yBuf;
    TMCC_CompInfo* comp;
    int ret;

    ret = img->cvtFn(&mcu, img->usr, x << 4, y << 4);
    if (ret < 0) {
        return ret;
    }

    yBuf = mcu.data;
    comp = &img->compY;
    fn_8026BBF0(yBuf, block, comp->stride);
    ret = fn_8026CE80(block, comp);
    if (ret < 0) {
        return ret;
    }

    fn_8026BBF0(yBuf + 8, block, comp->stride);
    ret = fn_8026CE80(block, comp);
    if (ret < 0) {
        return ret;
    }

    fn_8026BBF0(yBuf + 0x80, block, comp->stride);
    ret = fn_8026CE80(block, comp);
    if (ret < 0) {
        return ret;
    }

    fn_8026BBF0(yBuf + 0x88, block, comp->stride);
    ret = fn_8026CE80(block, comp);
    if (ret < 0) {
        return ret;
    }

    comp = &img->compCb;
    fn_8026BDE8(mcu.data + 0x100, block, comp->stride);
    ret = fn_8026CE80(block, comp);
    if (ret < 0) {
        return ret;
    }

    comp = (TMCC_CompInfo*)&img->crUnk0;
    fn_8026BDE8(mcu.data + 0x140, block, comp->stride);
    ret = fn_8026CE80(block, comp);
    if (ret < 0) {
        return ret;
    }
    return 0;
}

int TMCC_JPEGENC_counter_y411edge(int x, int y, int w, TMCC_ImageInfo* img) {
    int block[64];
    TMCC_McuBuf mcu;
    TMCC_McuBuf* mcuPtr = &mcu;
    s8* yBuf;
    TMCC_CompInfo* compY;
    int ret;

    ret = img->cvtEdgeFn(mcuPtr, img->usr, x << 5, y << 3);
    if (ret < 0) {
        return ret;
    }

    yBuf = mcuPtr->data;
    compY = &img->compY;
    fn_8026BBF0(yBuf, block, 32);
    ret = fn_8026CE80(block, compY);
    if (ret < 0) {
        return ret;
    }

    fn_8026BBF0(yBuf + 8, block, 32);
    ret = fn_8026CE80(block, compY);
    if (ret < 0) {
        return ret;
    }

    fn_8026BBF0(yBuf + 0x10, block, 32);
    ret = fn_8026CE80(block, compY);
    if (ret < 0) {
        return ret;
    }

    fn_8026BBF0(yBuf + 0x18, block, 32);
    ret = fn_8026CE80(block, compY);
    if (ret < 0) {
        return ret;
    }

    fn_8026BDE8(mcuPtr->data + 0x100, block, 8);
    ret = fn_8026CE80(block, &img->compCb);
    if (ret < 0) {
        return ret;
    }

    fn_8026BDE8(mcuPtr->data + 0x140, block, 8);
    ret = fn_8026CE80(block, (TMCC_CompInfo*)&img->crUnk0);
    if (ret < 0) {
        return ret;
    }
    return 0;
}

int TMCC_JPEGENC_counter_y420edge(int x, int y, int w, TMCC_ImageInfo* img) {
    int block[64];
    TMCC_McuBuf mcu;
    TMCC_McuBuf* mcuPtr = &mcu;
    s8* yBuf;
    TMCC_CompInfo* compY;
    int ret;

    ret = img->cvtEdgeFn(mcuPtr, img->usr, x << 4, y << 4);
    if (ret < 0) {
        return ret;
    }

    yBuf = mcuPtr->data;
    compY = &img->compY;
    fn_8026BBF0(yBuf, block, 16);
    ret = fn_8026CE80(block, compY);
    if (ret < 0) {
        return ret;
    }

    fn_8026BBF0(yBuf + 8, block, 16);
    ret = fn_8026CE80(block, compY);
    if (ret < 0) {
        return ret;
    }

    fn_8026BBF0(yBuf + 0x80, block, 16);
    ret = fn_8026CE80(block, compY);
    if (ret < 0) {
        return ret;
    }

    fn_8026BBF0(yBuf + 0x88, block, 16);
    ret = fn_8026CE80(block, compY);
    if (ret < 0) {
        return ret;
    }

    fn_8026BDE8(mcuPtr->data + 0x100, block, 8);
    ret = fn_8026CE80(block, &img->compCb);
    if (ret < 0) {
        return ret;
    }

    fn_8026BDE8(mcuPtr->data + 0x140, block, 8);
    ret = fn_8026CE80(block, (TMCC_CompInfo*)&img->crUnk0);
    if (ret < 0) {
        return ret;
    }
    return 0;
}

int fn_8026C7D4(TMCC_UsrParam* usr, int unused, TMCC_InitParam* param) {
    TMCC_Encoder* enc = param->enc;
    int ret;
    if (enc == NULL) {
        return -1;
    }
    memset(usr, 0, sizeof(TMCC_UsrParam));
    memset(enc, 0, sizeof(TMCC_Encoder));
    usr->unk0 = enc;
    enc->img.usr = usr;
    ret = fn_8026A62C(param, enc);
    if (ret < 0) {
        return ret;
    }
    fn_8026BFFC(enc);
    fn_8026C0AC(enc);
    TMCC_JPEGENC_q_table_init(enc);
    fn_8026A7D0(enc);
    TMCC_JPEGENC_Init_bitstream(&enc->outStream, 0, param->bufSize);
    TMCC_JPEGENC_init_precomp(enc, enc->format);
    TMCC_JPEGENC_init_precomp_edge(enc, enc->format);
    TMCC_JPEGENC_set_usr_parameters(enc, usr);
    switch (usr->unk8) {
    case 4:
        ret = fn_8026E8C0(&enc->img, usr);
        if (ret < 0) {
            return ret;
        }
        break;
    case 6:
        ret = fn_8026DBF8(&enc->img, usr);
        if (ret < 0) {
            return ret;
        }
        break;
    }
    if (enc->unk10 != 0) {
        usr->unk10 = 0x263;
    } else {
        usr->unk10 = 0x25D;
    }
    return usr->unk18;
}

int fn_8026C930(TMCC_UsrParam* usr, int count, u8* pixels, int limit) {
    int rst, done, skip, total, w, h, x, y;
    int ret;
    TMCC_Encoder* enc = usr->unk0;
    TMCC_ImageInfo* img = &enc->img;

    usr->unk58 = pixels;
    usr->unk64 = (u16*)pixels;
    usr->unk5C = pixels + usr->unk48 * usr->unk4C;
    usr->unk60 = pixels + usr->unk50 * usr->unk54;
    if (img->unk9 != 0 || img->unk8 != 0) {
        return fn_8026D53C(enc, usr, count, limit);
    }
    skip = 0;
    done = 0;
    w = img->width;
    h = img->height;
    total = w * h;
    x = usr->unkC;
    y = usr->unkE;
    rst = enc->unk14;
    while (y < h && done < count) {
        while (x < w && done < count) {
            if (++skip >= limit) {
                ret = enc->compFn(x, y, img);
                if (ret < 0) return ret;
                skip = 0;
                fn_8026D514(&enc->outStream, &usr->unk10);
            }
            done++;
            x++;
            if (--rst == 0) {
                TMCC_JPEGENC_PutRstMarkerRC(enc);
                rst = enc->unk10;
            }
        }
        if (x >= w) {
            x = 0;
            y++;
        }
    }
    if (y == h && x == 0) {
        TMCC_JPEGENC_CountMarker(enc);
        if (enc->outStream.overflow == 1) {
            fn_8026D514(&enc->outStream, &usr->unk10);
            return -3;
        }
    }
    img->unk4 = x;
    usr->unkC = x;
    img->unk6 = y;
    usr->unkE = y;
    fn_8026D514(&enc->outStream, &usr->unk10);
    enc->unk14 = rst;
    return total - x - y * w;
}

int fn_8026D53C(TMCC_Encoder* enc, TMCC_UsrParam* usr, int count, int limit) {
    TMCC_ImageInfo* img = &enc->img;
    int x;
    int y;
    int w;
    int h;
    int total;
    int done = 0;
    int rst;
    int skip = 0;
    int ret;

    w = img->width - 1;
    rst = enc->unk14;
    h = img->height - 1;
    y = img->unk6;
    total = img->width * img->height;
    x = img->unk4;

    while (y < h && done < count) {
        while (x < w && done < count) {
            if (++skip >= limit) {
                ret = enc->compFn(x, y, img);
                if (ret < 0) {
                    return ret;
                }
                skip = 0;
                fn_8026D514(&enc->outStream, &usr->unk10);
            }
            done--;
            x++;
            if (--rst == 0) {
                TMCC_JPEGENC_PutRstMarkerRC(enc);
                rst = enc->unk10;
            }
        }
        if (done < count) {
            if (++skip >= limit) {
                ret = enc->edgeFn(x, y, 0, img);
                if (ret < 0) {
                    return ret;
                }
                skip = 0;
                fn_8026D514(&enc->outStream, &usr->unk10);
            }
            x = 0;
            done--;
            y++;
            if (--rst == 0) {
                TMCC_JPEGENC_PutRstMarkerRC(enc);
                rst = enc->unk10;
            }
        }
    }
    while (x < w && done < count) {
        if (++skip >= limit) {
            ret = enc->edgeFn(x, y, 1, img);
            if (ret < 0) {
                return ret;
            }
            skip = 0;
            fn_8026D514(&enc->outStream, &usr->unk10);
        }
        done--;
        x++;
        if (--rst == 0) {
            TMCC_JPEGENC_PutRstMarkerRC(enc);
            rst = enc->unk10;
        }
    }
    if (done < count) {
        if (++skip >= limit) {
            ret = enc->edgeFn(x, y, 2, img);
            if (ret < 0) {
                return ret;
            }
            skip = 0;
            fn_8026D514(&enc->outStream, &usr->unk10);
        }
        x = 0;
        y++;
        if (--rst == 0) {
            TMCC_JPEGENC_PutRstMarkerRC(enc);
            rst = enc->unk10;
        }
        TMCC_JPEGENC_CountMarker(enc);
        if (enc->outStream.overflow != 0) {
            fn_8026D514(&enc->outStream, &usr->unk10);
            return -3;
        }
    }
    img->unk4 = x;
    usr->unkC = x;
    img->unk6 = y;
    usr->unkE = y;
    enc->unk14 = rst;
    fn_8026D514(&enc->outStream, &usr->unk10);
    return total - x - y * img->width;
}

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

int fn_8026E8C0(TMCC_ImageInfo* img, TMCC_UsrParam* usr) {
    int tilesX;
    int tilesY;

    switch (usr->unk2E) {
    case 0:
        img->cvtFn = fn_8026E9B4;
        img->cvtEdgeFn = fn_8026EEF8;
        break;
    case 1:
        img->cvtFn = fn_8026EBE4;
        img->cvtEdgeFn = fn_8026F0E0;
        break;
    case 2:
        img->cvtFn = fn_8026ED68;
        img->cvtEdgeFn = fn_8026F2CC;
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

int fn_8026EBE4(TMCC_McuBuf* mcu, TMCC_UsrParam* usr, int x, int y) {
    u16 pix;
    u16* row;
    int rowTile;
    u8 r;
    int g;
    u16* src;
    u8* pY;
    int b;
    u8* pCb;
    u8* pCr;
    int i;
    int j;
    int w;
    int h;
    int xEnd;
    int yEnd;
    int tileStride;

    pY = (u8*)mcu->data;
    tileStride = usr->unk48 >> 2;
    pCb = (u8*)mcu->data + 0x80;
    pCr = (u8*)mcu->data + 0xC0;
    w = 16 / usr->unk2C;
    h = 8 / usr->unk2C;
    xEnd = x + w;
    yEnd = y + h;
    src = usr->unk64;

    for (j = y; j < yEnd; j++) {
        row = ((j & 3) << 2) + src;
        rowTile = (j >> 2) * tileStride;
        for (i = x; i < xEnd; i += 2) {
            pix = row[(i & 3) + (((i >> 2) + rowTile) << 4)];
            r = (s8)(pix >> 8) & 0xF8;
            g = (s8)(pix >> 3) & 0xFC;
            b = (s8)(pix << 3) & 0xF8;
            pY[0] = (r * 0x4D + g * 0x96 + b * 0x1D + 0x80) >> 8;
            *pCb++ = ((b - pY[0]) * 0x90 + 0x80) >> 8;
            *pCr++ = ((r - pY[0]) * 0xB7 + 0x80) >> 8;

            pix = row[((i + 1) & 3) + ((((i + 1) >> 2) + rowTile) << 4)];
            r = (s8)(pix >> 8) & 0xF8;
            g = (s8)(pix >> 3) & 0xFC;
            b = (s8)(pix << 3) & 0xF8;
            pY[1] = (r * 0x4D + g * 0x96 + b * 0x1D + 0x80) >> 8;
            pY += 2;
        }
        pY += 16 - w;
        pCb += (16 - w) >> 1;
        pCr += (16 - w) >> 1;
    }
    return 0;
}

int fn_8026ED68(TMCC_McuBuf* mcu, TMCC_UsrParam* usr, int x, int y) {
    u16* row;
    int rowTile;
    int yOdd;
    u16* src;
    int g;
    int j;
    u8* pY;
    u16 pix;
    int r;
    int b;
    u8* pCb;
    u8* pCr;
    int i;
    int w;
    int xEnd;
    int yEnd;
    int tileStride;

    pY = (u8*)mcu->data;
    tileStride = usr->unk48 >> 2;
    pCb = (u8*)mcu->data + 0x100;
    pCr = (u8*)mcu->data + 0x140;
    w = 16 / usr->unk2C;
    xEnd = x + w;
    yEnd = y + w;
    src = usr->unk64;

    for (j = y; j < yEnd; j++) {
        row = src + ((j & 3) << 2);
        rowTile = (j >> 2) * tileStride;
        yOdd = j & 1;
        for (i = x; i < xEnd; i += 2) {
            pix = row[(i & 3) + (((i >> 2) + rowTile) << 4)];
            r = (s8)(pix >> 8) & 0xF8;
            g = (s8)(pix >> 3) & 0xFC;
            b = (s8)(pix << 3) & 0xF8;
            pY[0] = (r * 0x4D + g * 0x96 + b * 0x1D + 0x80) >> 8;
            if (yOdd == 0) {
                *pCb++ = ((b - pY[0]) * 0x90 + 0x80) >> 8;
                *pCr++ = ((r - pY[0]) * 0xB7 + 0x80) >> 8;
            }

            pix = row[((i + 1) & 3) + ((((i + 1) >> 2) + rowTile) << 4)];
            r = (s8)(pix >> 8) & 0xF8;
            g = (s8)(pix >> 3) & 0xFC;
            b = (s8)(pix << 3) & 0xF8;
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

int fn_8026E9B4(TMCC_McuBuf* mcu, TMCC_UsrParam* usr, int x, int y) {
    u16* src;
    u16 g;
    u8* pY;
    u16 pix;
    int b;
    u8 r;
    int w;
    u8* pCb;
    int h;
    u8* pCr;
    int i;
    int xEnd;
    int yEnd;
    int j;
    int tileStride;

    tileStride = usr->unk48 >> 2;
    pY = (u8*)mcu->data;
    pCb = (u8*)mcu->data + 0x100;
    pCr = (u8*)mcu->data + 0x140;
    w = 32 / usr->unk2C;
    h = 8 / usr->unk2C;
    xEnd = x + w;
    yEnd = y + h;
    src = usr->unk64;

    for (j = y; j < yEnd; j++) {
        for (i = x; i < xEnd; i += 4) {
            pix = src[(i & 3) + (((i >> 2) + ((j >> 2) * tileStride)) << 4) + ((j & 3) << 2)];
            r = (s8)(pix >> 8) & 0xF8;
            g = (s8)(pix >> 3) & 0xFC;
            b = (s8)(pix << 3) & 0xF8;
            pY[0] = (r * 0x4D + g * 0x96 + b * 0x1D + 0x80) >> 8;
            *pCb++ = ((b - pY[0]) * 0x90 + 0x80) >> 8;
            *pCr++ = ((r - pY[0]) * 0xB7 + 0x80) >> 8;

            pix = src[((i + 1) & 3) + ((((i + 1) >> 2) + ((j >> 2) * tileStride)) << 4) + ((j & 3) << 2)];
            r = (s8)(pix >> 8) & 0xF8;
            g = (s8)(pix >> 3) & 0xFC;
            b = (s8)(pix << 3) & 0xF8;
            pY[1] = (r * 0x4D + g * 0x96 + b * 0x1D + 0x80) >> 8;

            pix = src[((i + 2) & 3) + ((((i + 2) >> 2) + ((j >> 2) * tileStride)) << 4) + ((j & 3) << 2)];
            r = (s8)(pix >> 8) & 0xF8;
            g = (s8)(pix >> 3) & 0xFC;
            b = (s8)(pix << 3) & 0xF8;
            pY[2] = (r * 0x4D + g * 0x96 + b * 0x1D + 0x80) >> 8;

            pix = src[((i + 3) & 3) + ((((i + 3) >> 2) + ((j >> 2) * tileStride)) << 4) + ((j & 3) << 2)];
            r = (s8)(pix >> 8) & 0xF8;
            g = (s8)(pix >> 3) & 0xFC;
            b = (s8)(pix << 3) & 0xF8;
            pY[3] = (r * 0x4D + g * 0x96 + b * 0x1D + 0x80) >> 8;
            pY += 4;
        }
        pY += 32 - w;
        pCb += (32 - w) >> 2;
        pCr += (32 - w) >> 2;
    }
    return 0;
}

int fn_8026EEF8(TMCC_McuBuf* mcu, TMCC_UsrParam* usr, int x, int y) {
    u8* pY;
    u8* pCb;
    u8* pCr;
    int rowTile;
    u16* row;
    int r;
    int g;
    u16* src;
    u16 pix;
    int b;
    int i;
    int j;
    int w;
    int h;
    int xEnd;
    int yEnd;
    int tileStride;

    pY = (u8*)mcu->data;
    pCb = (u8*)mcu->data + 0x100;
    pCr = (u8*)mcu->data + 0x140;
    src = usr->unk64;
    tileStride = usr->unk48 >> 2;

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
            pix = row[(i & 3) + (((i >> 2) + rowTile) << 4)];
            r = (s8)(pix >> 8) & 0xF8;
            g = (s8)(pix >> 3) & 0xFC;
            b = (s8)(pix << 3) & 0xF8;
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

int fn_8026F0E0(TMCC_McuBuf* mcu, TMCC_UsrParam* usr, int x, int y) {
    u8* pY;
    u8* pCb;
    u8* pCr;
    int rowTile;
    u16* row;
    int r;
    int g;
    u16* src;
    u16 pix;
    int b;
    int i;
    int j;
    int w;
    int h;
    int xEnd;
    int yEnd;
    int tileStride;

    pY = (u8*)mcu->data;
    pCb = (u8*)mcu->data + 0x80;
    pCr = (u8*)mcu->data + 0xC0;
    src = usr->unk64;
    tileStride = usr->unk48 >> 2;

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
            pix = row[(i & 3) + (((i >> 2) + rowTile) << 4)];
            r = (s8)(pix >> 8) & 0xF8;
            g = (s8)(pix >> 3) & 0xFC;
            b = (s8)(pix << 3) & 0xF8;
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

int fn_8026F2CC(TMCC_McuBuf* mcu, TMCC_UsrParam* usr, int x, int y) {
    u8* pY;
    u8* pCb;
    u8* pCr;
    int rowTile;
    u16* row;
    int yOdd;
    u16* src;
    int r, g, b;
    u16 pix;
    int i, j;
    int w, h, xEnd, yEnd;
    int tileStride;

    pY = (u8*)mcu->data;
    pCb = (u8*)mcu->data + 0x100;
    pCr = (u8*)mcu->data + 0x140;
    src = usr->unk64;
    tileStride = usr->unk48 >> 2;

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
            pix = row[(i & 3) + (((i >> 2) + rowTile) << 4)];
            r = (s8)(pix >> 8) & 0xF8;
            g = (s8)(pix >> 3) & 0xFC;
            b = (s8)(pix << 3) & 0xF8;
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

int fn_8026DF60(TMCC_McuBuf* mcu, TMCC_UsrParam* usr, int x, int y) {
    int rowTile;
    u16* row;
    int r, g, b;
    u8* pY;
    u8* pCb;
    u8* pCr;
    u16* src;
    int i, j;
    int w, h, xEnd, yEnd;
    int ySkip, cSkip;
    int tileStride;

    pY = (u8*)mcu->data;
    pCb = (u8*)mcu->data + 0x80;
    pCr = (u8*)mcu->data + 0xC0;
    w = 16 / usr->unk2C;
    h = 8 / usr->unk2C;
    ySkip = 16 - w;
    cSkip = ySkip >> 1;
    xEnd = x + w;
    yEnd = y + h;
    src = usr->unk64;
    tileStride = (usr->unk48 >> 2) << 1;

    for (j = y; j < yEnd; j++) {
        rowTile = (j >> 2) * tileStride;
        row = src + ((j & 3) << 2);
        for (i = x; i < xEnd; i += 2) {
            g = row[(i & 3) + (((((i >> 2) << 1) + rowTile) + 1) << 4)];
            r = row[(i & 3) + ((((i >> 2) << 1) + rowTile) << 4)] & 0xFF;
            b = g & 0xFF;
            g >>= 8;
            pY[0] = (r * 0x4D + g * 0x96 + b * 0x1D + 0x80) >> 8;
            *pCb++ = ((b - pY[0]) * 0x90 + 0x80) >> 8;
            *pCr++ = ((r - pY[0]) * 0xB7 + 0x80) >> 8;

            g = row[((i + 1) & 3) + ((((((i + 1) >> 2) << 1) + rowTile) + 1) << 4)];
            r = row[((i + 1) & 3) + (((((i + 1) >> 2) << 1) + rowTile) << 4)] & 0xFF;
            b = g & 0xFF;
            g >>= 8;
            pY[1] = (r * 0x4D + g * 0x96 + b * 0x1D + 0x80) >> 8;
            pY += 2;
        }
        pY += ySkip;
        pCb += cSkip;
        pCr += cSkip;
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

int fn_8026DCEC(TMCC_McuBuf* mcu, TMCC_UsrParam* usr, int x, int y) {
    int rowTile;
    u16* row;
    int r, g, b;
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
    cSkip = ySkip >> 2;
    xEnd = x + w;
    yEnd = y + h;
    src = usr->unk64;
    tileStride = (usr->unk48 >> 2) << 1;

    for (j = y; j < yEnd; j++) {
        rowTile = (j >> 2) * tileStride;
        row = src + ((j & 3) << 2);
        for (i = x; i < xEnd; i += 4) {
            g = row[(i & 3) + (((((i >> 2) << 1) + rowTile) + 1) << 4)];
            r = row[(i & 3) + ((((i >> 2) << 1) + rowTile) << 4)] & 0xFF;
            b = g & 0xFF;
            g >>= 8;
            pY[0] = (r * 0x4D + g * 0x96 + b * 0x1D + 0x80) >> 8;
            *pCb++ = ((b - pY[0]) * 0x90 + 0x80) >> 8;
            *pCr++ = ((r - pY[0]) * 0xB7 + 0x80) >> 8;

            g = row[((i + 1) & 3) + ((((((i + 1) >> 2) << 1) + rowTile) + 1) << 4)];
            r = row[((i + 1) & 3) + (((((i + 1) >> 2) << 1) + rowTile) << 4)] & 0xFF;
            b = g & 0xFF;
            g >>= 8;
            pY[1] = (r * 0x4D + g * 0x96 + b * 0x1D + 0x80) >> 8;

            g = row[((i + 2) & 3) + ((((((i + 2) >> 2) << 1) + rowTile) + 1) << 4)];
            r = row[((i + 2) & 3) + (((((i + 2) >> 2) << 1) + rowTile) << 4)] & 0xFF;
            b = g & 0xFF;
            g >>= 8;
            pY[2] = (r * 0x4D + g * 0x96 + b * 0x1D + 0x80) >> 8;

            g = row[((i + 3) & 3) + ((((((i + 3) >> 2) << 1) + rowTile) + 1) << 4)];
            r = row[((i + 3) & 3) + (((((i + 3) >> 2) << 1) + rowTile) << 4)] & 0xFF;
            b = g & 0xFF;
            g >>= 8;
            pY[3] = (r * 0x4D + g * 0x96 + b * 0x1D + 0x80) >> 8;
            pY += 4;
        }
        pY += ySkip;
        pCb += cSkip;
        pCr += cSkip;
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

int fn_8026CE80(int* block, TMCC_CompInfo* comp) {
    TMCC_CompHuff* huff;
    int i, run;
    int* qtbl;
    int* zz;
    int dc, val, diff, temp, nbits, totalBits;

    dc = block[0];
    zz = comp->unk18 + 1;
    qtbl = comp->unk14;
    huff = comp->unk10;
    if (dc < 0) {
        dc = -dc;
        val = -((qtbl[0] * dc + 0x8000) >> 16);
    } else {
        val = (qtbl[0] * dc + 0x8000) >> 16;
    }

    diff = val - comp->dcPred;
    comp->dcPred = val;
    if (diff < 0) {
        diff = -diff;
    }
    nbits = 0;
    while (diff > 0) {
        diff >>= 1;
        nbits++;
    }
    if (nbits >= huff->dcMax) {
        return -2;
    }
    totalBits = huff->dcBits[nbits];
    totalBits += nbits;

    run = 0;
    for (i = 1; i < 64; i++) {
        int idx = *zz++;
        int ac = block[idx];
        int q = qtbl[idx];
        if (ac <= 0) {
            val = -((-ac * q + 0x8000) >> 16);
        } else {
            val = (ac * q + 0x8000) >> 16;
        }
        if (val == 0) {
            run++;
        } else {
            while (run > 15) {
                totalBits += huff->acBits[0xF0];
                run -= 16;
            }
            temp = val;
            if (val < 0) {
                temp = -val;
            }
            nbits = 0;
            do {
                nbits++;
            } while ((temp >> nbits) != 0);
            if (nbits >= huff->acMax) {
                return -2;
            }
            totalBits += huff->acBits[(run << 4) + nbits] + nbits;
            run = 0;
        }
    }

    if (run > 0) {
        totalBits += huff->acBits[0];
    }
    comp->unk1C->total += totalBits;
    return 0;
}

int fn_8026CAE0(TMCC_UsrParam* usr, u8* pixels, TMCC_InitParam* param) {
    u32 target = (u32)(0.9 * (double)param->unk18);
    u32 size200, size50, size100, size1, size500;
    int mcuCount;
    u32 q;

    param->unk14 = 100;
    mcuCount = fn_8026C7D4(usr, (int)pixels, param);
    if (mcuCount >= 0) {
        if (fn_8026C930(usr, mcuCount, pixels, 5) < 0) {
            return -2;
        }
        size100 = usr->unk10 * 5;
    } else {
        return -2;
    }

    if (size100 > target) {
        param->unk14 = 50;
        mcuCount = fn_8026C7D4(usr, (int)pixels, param);
        if (mcuCount >= 0) {
            if (fn_8026C930(usr, mcuCount, pixels, 5) < 0) {
                return -2;
            }
            size50 = usr->unk10 * 5;
        } else {
            return -2;
        }

        if (size50 > target) {
            param->unk14 = 1;
            mcuCount = fn_8026C7D4(usr, (int)pixels, param);
            if (mcuCount >= 0) {
                if (fn_8026C930(usr, mcuCount, pixels, 5) < 0) {
                    return -2;
                }
                size1 = usr->unk10 * 5;
            } else {
                return -2;
            }

            if (size1 >= target) {
                param->unk14 = 1;
            } else {
                q = (target - size1) / ((size50 - size1 + 49) / 50U);
                param->unk14 = q;
                if (q > 49) {
                    param->unk14 = 49;
                }
            }
        } else if (size50 == target) {
            param->unk14 = 50;
        } else {
            q = (target - size50) / ((size100 - size50 + 49) / 50U) + 50;
            param->unk14 = q;
            if (q > 99) {
                param->unk14 = 99;
            }
        }
    } else {
        param->unk14 = 200;
        mcuCount = fn_8026C7D4(usr, (int)pixels, param);
        if (mcuCount >= 0) {
            if (fn_8026C930(usr, mcuCount, pixels, 5) < 0) {
                return -2;
            }
            size200 = usr->unk10 * 5;
        } else {
            return -2;
        }

        if (size100 == target) {
            param->unk14 = 100;
        } else if (size200 > target) {
            q = (target - size100) / ((size200 - size100 + 99) / 100U) + 100;
            param->unk14 = q;
            if (q > 199) {
                param->unk14 = 199;
            }
        } else {
            param->unk14 = 500;
            mcuCount = fn_8026C7D4(usr, (int)pixels, param);
            if (mcuCount >= 0) {
                if (fn_8026C930(usr, mcuCount, pixels, 5) < 0) {
                    return -2;
                }
                size500 = usr->unk10 * 5;
            } else {
                return -2;
            }

            if (size200 == target) {
                param->unk14 = 200;
            } else if (size500 > target) {
                q = (target - size200) / ((size500 - size200 + 299) / 300U) + 200;
                param->unk14 = q;
                if (q > 499) {
                    param->unk14 = 499;
                }
            } else {
                param->unk14 = 500;
            }
        }
    }

    if ((u32)param->unk14 < 1) {
        param->unk14 = 1;
    } else if ((u32)param->unk14 > 500) {
        param->unk14 = 500;
    }
    return param->unk14;
}
