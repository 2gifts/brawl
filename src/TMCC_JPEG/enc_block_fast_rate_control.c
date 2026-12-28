#include <TMCC_JPEG/tmcc_jpeg_encoder.h>
#include <string.h>

// BYTES: original emits out-of-line local calls and stmw/lmw prologues
#pragma auto_inline off
#pragma use_lmw_stmw on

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

void fn_8026D514(TMCC_Bitstream* bs, int* out) {
    u32 bytes = bs->total >> 3;
    *out += bytes;
    bs->total -= bytes << 3;
}
