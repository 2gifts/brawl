#include <TMCC_JPEG/tmcc_jpeg_encoder.h>
#include <string.h>

// BYTES: original emits out-of-line local calls and stmw/lmw prologues
#pragma auto_inline off
#pragma use_lmw_stmw on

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
