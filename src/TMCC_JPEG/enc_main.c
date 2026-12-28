#include <TMCC_JPEG/tmcc_jpeg_encoder.h>
#include <string.h>

// BYTES: original emits out-of-line local calls and stmw/lmw prologues
#pragma auto_inline off
#pragma use_lmw_stmw on

int fn_8026A62C(TMCC_InitParam* param, TMCC_Encoder* enc) {
    if (param->unk8 == 0) return -1;
    if (param->unkA == 0) return -1;
    enc->unk2 = param->unk8;
    enc->unk4 = param->unkA;
    enc->unk10 = param->unkE;
    enc->u1C.unk1C = param->unk10;
    switch (enc->u1C.unk1C) {
    case 1:
        if (param->unk14 == 0 || (u32)param->unk14 > 500) return -1;
        enc->u20.unk20 = param->unk14;
        break;
    default:
        return -1;
    }
    switch (param->unkC) {
    case 0:
        enc->format = 0;
        enc->unkE = 2;
        enc->unkF = 0;
        enc->unk6 = (enc->unk2 + 3) / 4;
        enc->unk8 = enc->unk4;
        enc->unkA = (enc->unk2 + 3) / 4;
        enc->unkC = enc->unk4;
        break;
    case 1:
        enc->format = 1;
        enc->unkE = 1;
        enc->unkF = 0;
        enc->unk6 = (enc->unk2 + 1) / 2;
        enc->unk8 = enc->unk4;
        enc->unkA = (enc->unk2 + 1) / 2;
        enc->unkC = enc->unk4;
        break;
    case 2:
        enc->format = 2;
        enc->unkE = 1;
        enc->unkF = 1;
        enc->unk6 = (enc->unk2 + 1) / 2;
        enc->unk8 = (enc->unk4 + 1) / 2;
        enc->unkA = (enc->unk2 + 1) / 2;
        enc->unkC = (enc->unk4 + 1) / 2;
        break;
    default:
        return -1;
    }
    if (param->unk4 != 4 && param->unk4 != 6) return -4;
    // BYTES: the input format is copied as an unsigned word after validation.
    enc->img.usr->unk8 = *(u32*)&param->unk4;
    return 0;
}

void fn_8026A7D0(TMCC_Encoder* enc) {
    TMCC_Bitstream* bs;
    u16 wY, hY, wCb, hCb, wCr, hCr;
    int* qLum;
    int* qChr;
    const int* zz;
    int minQ, i, q;
    int remW, remH;

    bs = &enc->outStream;
    qLum = enc->qLumRecip;
    qChr = enc->qChrRecip;
    enc->restartCount = 0;
    zz = enc->zigzag;
    enc->unk14 = enc->unk10;
    wY = enc->unk2;
    hY = enc->unk4;
    wCb = enc->unk6;
    hCb = enc->unk8;
    wCr = enc->unkA;
    hCr = enc->unkC;

    switch (enc->format) {
    case 0:
        enc->img.width = (wY + 31) >> 5;
        enc->img.height = (hY + 7) >> 3;
        enc->img.unk4 = 0;
        enc->img.unk6 = 0;
        remW = wY % 32;
        remH = hY % 8;
        enc->img.unk8 = remW;
        enc->img.unk9 = remH;
        enc->img.yW = wY;
        enc->img.yH = hY;
        enc->img.yEdgeW = remW ? remW : 32;
        enc->img.yEdgeH = remH ? remH : 8;
        enc->img.unk14 = 32;
        enc->img.unk15 = 8;
        enc->img.yBlocks = 4;
        enc->img.yFmt = 0;
        enc->img.compY.stride = 32;
        enc->img.compY.dcPred = 0;
        {
            int* p;
        minQ = 0x10000;
        p = qLum;
        for (i = 0; i < 64; i++) {
            q = 0x10000 / *p;
            if (minQ > q) minQ = q;
            p++;
        }
        enc->img.compY.unkC = minQ;
        }
        enc->img.compY.unk10 = (TMCC_CompHuff*)&enc->huffTbl[0];
        enc->img.compY.unk14 = qLum;
        enc->img.compY.unk18 = (int*)zz;
        enc->img.compY.unk1C = bs;

        enc->img.compY.nextW = wCb;
        enc->img.compY.nextH = hCb;
        enc->img.compY.nextEdgeW = (wCb % 8) ? (wCb % 8) : 8;
        enc->img.compY.nextEdgeH = (hCb % 8) ? (hCb % 8) : 8;
        enc->img.compY.unk2C = 8;
        enc->img.compY.unk2D = 8;
        enc->img.compY.nextBlocks = 1;
        enc->img.compY.nextFmt = 0;
        enc->img.compCb.stride = 8;
        enc->img.compCb.dcPred = 0;
        {
            int* p;
        minQ = 0x10000;
        p = qChr;
        for (i = 0; i < 64; i++) {
            q = 0x10000 / *p;
            if (minQ > q) minQ = q;
            p++;
        }
        enc->img.compCb.unkC = minQ;
        }
        enc->img.compCb.unk10 = (TMCC_CompHuff*)&enc->huffTbl[2];
        enc->img.compCb.unk14 = qChr;
        enc->img.compCb.unk18 = (int*)zz;
        enc->img.compCb.unk1C = bs;

        enc->img.compCb.nextW = wCr;
        enc->img.compCb.nextH = hCr;
        enc->img.compCb.nextEdgeW = (wCr % 8) ? (wCr % 8) : 8;
        enc->img.compCb.nextEdgeH = (hCr % 8) ? (hCr % 8) : 8;
        enc->img.compCb.unk2C = 8;
        enc->img.compCb.unk2D = 8;
        enc->img.compCb.nextBlocks = 1;
        enc->img.compCb.nextFmt = 0;
        enc->img.crStride = 8;
        enc->img.crDcPred = 0;
        enc->img.crUnkC = enc->img.compCb.unkC;
        enc->img.crUnk10 = (TMCC_CompHuff*)&enc->huffTbl[2];
        enc->img.crUnk14 = qChr;
        enc->img.crUnk18 = zz;
        enc->img.crUnk1C = bs;
        break;
    case 2:
        enc->img.width = (wY + 15) >> 4;
        enc->img.height = (hY + 15) >> 4;
        enc->img.unk4 = 0;
        enc->img.unk6 = 0;
        remW = wY % 16;
        remH = hY % 16;
        enc->img.unk8 = remW;
        enc->img.unk9 = remH;
        enc->img.yW = wY;
        enc->img.yH = hY;
        enc->img.yEdgeW = remW ? remW : 16;
        enc->img.yEdgeH = remH ? remH : 16;
        enc->img.unk14 = 16;
        enc->img.unk15 = 16;
        enc->img.yBlocks = 4;
        enc->img.yFmt = 2;
        enc->img.compY.stride = 16;
        enc->img.compY.dcPred = 0;
        {
            int* p;
        minQ = 0x10000;
        p = qLum;
        for (i = 0; i < 64; i++) {
            q = 0x10000 / *p;
            if (minQ > q) minQ = q;
            p++;
        }
        enc->img.compY.unkC = minQ;
        }
        enc->img.compY.unk10 = (TMCC_CompHuff*)&enc->huffTbl[0];
        enc->img.compY.unk14 = qLum;
        enc->img.compY.unk18 = (int*)zz;
        enc->img.compY.unk1C = bs;

        enc->img.compY.nextW = wCb;
        enc->img.compY.nextH = hCb;
        enc->img.compY.nextEdgeW = (wCb % 8) ? (wCb % 8) : 8;
        enc->img.compY.nextEdgeH = (hCb % 8) ? (hCb % 8) : 8;
        enc->img.compY.unk2C = 8;
        enc->img.compY.unk2D = 8;
        enc->img.compY.nextBlocks = 1;
        enc->img.compY.nextFmt = 2;
        enc->img.compCb.stride = 8;
        enc->img.compCb.dcPred = 0;
        {
            int* p;
        minQ = 0x10000;
        p = qChr;
        for (i = 0; i < 64; i++) {
            q = 0x10000 / *p;
            if (minQ > q) minQ = q;
            p++;
        }
        enc->img.compCb.unkC = minQ;
        }
        enc->img.compCb.unk10 = (TMCC_CompHuff*)&enc->huffTbl[2];
        enc->img.compCb.unk14 = qChr;
        enc->img.compCb.unk18 = (int*)zz;
        enc->img.compCb.unk1C = bs;

        enc->img.compCb.nextW = wCr;
        enc->img.compCb.nextH = hCr;
        enc->img.compCb.nextEdgeW = (wCr % 8) ? (wCr % 8) : 8;
        enc->img.compCb.nextEdgeH = (hCr % 8) ? (hCr % 8) : 8;
        enc->img.compCb.unk2C = 8;
        enc->img.compCb.unk2D = 8;
        enc->img.compCb.nextBlocks = 1;
        enc->img.compCb.nextFmt = 2;
        enc->img.crStride = 8;
        enc->img.crDcPred = 0;
        enc->img.crUnkC = enc->img.compCb.unkC;
        enc->img.crUnk10 = (TMCC_CompHuff*)&enc->huffTbl[2];
        enc->img.crUnk14 = qChr;
        enc->img.crUnk18 = zz;
        enc->img.crUnk1C = bs;
        break;
    case 1:
        enc->img.width = (wY + 15) >> 4;
        enc->img.height = (hY + 7) >> 3;
        enc->img.unk4 = 0;
        enc->img.unk6 = 0;
        remW = wY % 16;
        remH = hY % 8;
        enc->img.unk8 = remW;
        enc->img.unk9 = remH;
        enc->img.yW = wY;
        enc->img.yH = hY;
        enc->img.yEdgeW = remW ? remW : 16;
        enc->img.yEdgeH = remH ? remH : 8;
        enc->img.unk14 = 16;
        enc->img.unk15 = 8;
        enc->img.yBlocks = 2;
        enc->img.yFmt = 1;
        enc->img.compY.stride = 16;
        enc->img.compY.dcPred = 0;
        {
            int* p;
        minQ = 0x10000;
        p = qLum;
        for (i = 0; i < 64; i++) {
            q = 0x10000 / *p;
            if (minQ > q) minQ = q;
            p++;
        }
        enc->img.compY.unkC = minQ;
        }
        enc->img.compY.unk10 = (TMCC_CompHuff*)&enc->huffTbl[0];
        enc->img.compY.unk14 = qLum;
        enc->img.compY.unk18 = (int*)zz;
        enc->img.compY.unk1C = bs;

        enc->img.compY.nextW = wCb;
        enc->img.compY.nextH = hCb;
        enc->img.compY.nextEdgeW = (wCb % 8) ? (wCb % 8) : 8;
        enc->img.compY.nextEdgeH = (hCb % 8) ? (hCb % 8) : 8;
        enc->img.compY.unk2C = 8;
        enc->img.compY.unk2D = 8;
        enc->img.compY.nextBlocks = 1;
        enc->img.compY.nextFmt = 1;
        enc->img.compCb.stride = 8;
        enc->img.compCb.dcPred = 0;
        {
            int* p;
        minQ = 0x10000;
        p = qChr;
        for (i = 0; i < 64; i++) {
            q = 0x10000 / *p;
            if (minQ > q) minQ = q;
            p++;
        }
        enc->img.compCb.unkC = minQ;
        }
        enc->img.compCb.unk10 = (TMCC_CompHuff*)&enc->huffTbl[2];
        enc->img.compCb.unk14 = qChr;
        enc->img.compCb.unk18 = (int*)zz;
        enc->img.compCb.unk1C = bs;

        enc->img.compCb.nextW = wCr;
        enc->img.compCb.nextH = hCr;
        enc->img.compCb.nextEdgeW = (wCr % 8) ? (wCr % 8) : 8;
        enc->img.compCb.nextEdgeH = (hCr % 8) ? (hCr % 8) : 8;
        enc->img.compCb.unk2C = 8;
        enc->img.compCb.unk2D = 8;
        enc->img.compCb.nextBlocks = 1;
        enc->img.compCb.nextFmt = 1;
        enc->img.crStride = 8;
        enc->img.crDcPred = 0;
        enc->img.crUnkC = enc->img.compCb.unkC;
        enc->img.crUnk10 = (TMCC_CompHuff*)&enc->huffTbl[2];
        enc->img.crUnk14 = qChr;
        enc->img.crUnk18 = zz;
        enc->img.crUnk1C = bs;
        break;
    }
}

void TMCC_JPEGENC_enc_restart_interval(TMCC_Encoder* enc) {
    TMCC_JPEGENC_PutMaker(&enc->outStream, (enc->restartCount & 7) + 0xFFD0);
    enc->restartCount++;
    enc->img.compY.dcPred = 0;
    enc->img.compCb.dcPred = 0;
    enc->img.crDcPred = 0;
}

void TMCC_JPEGENC_set_usr_parameters(TMCC_Encoder* enc, TMCC_UsrParam* usr) {
    int edge;
    usr->unkC = 0;
    usr->unkE = 0;
    usr->unk10 = 0;
    usr->unk14 = enc->u20.putFn;
    usr->unk1C = enc->img.width;
    usr->unk1E = enc->img.height;
    usr->unk18 = usr->unk1C * usr->unk1E;
    usr->unk20 = enc->img.unk14;
    usr->unk21 = enc->img.unk15;
    usr->unk22 = enc->img.unk8;
    usr->unk23 = enc->img.unk9;
    if (enc->img.unk8 == 0) {
        edge = (usr->unk1C + 1) * usr->unk20;
    } else {
        edge = (usr->unk1C - 1) * usr->unk20;
    }
    usr->unk24 = edge;
    if (enc->img.unk9 == 0) {
        edge = (usr->unk1E + 1) * usr->unk21;
    } else {
        edge = (usr->unk1E - 1) * usr->unk21;
    }
    usr->unk28 = edge;
    usr->unk2C = 1;
    usr->unk2E = enc->format;
    usr->unk30 = enc->unk2;
    usr->unk32 = enc->unk4;
    usr->unk34 = enc->unk6;
    usr->unk36 = enc->unk8;
    usr->unk38 = usr->unk20 * usr->unk1C;
    usr->unk3C = usr->unk21 * usr->unk1E;
    usr->unk40 = enc->img.compY.unk2C * usr->unk1C;
    usr->unk44 = enc->img.compY.unk2D * usr->unk1E;
}

int fn_8026B3D8(TMCC_UsrParam* usr, u8* outBuf, int unused, TMCC_InitParam* param) {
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
    TMCC_JPEGENC_Init_bitstream(&enc->outStream, outBuf, param->bufSize);
    TMCC_JPEGENC_init_comp(enc, enc->format);
    TMCC_JPEGENC_init_comp_edge(enc, enc->format);
    if (fn_8026A3B8(enc) < 0) {
        return -2;
    }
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
    TMCC_JPEGENC_Get_bitstream(&enc->outStream, &usr->unk10);
    return usr->unk18;
}

int fn_8026B544(TMCC_UsrParam* usr, int count, u8* pixels) {
    int rst, done, total, w, h, x, y;
    int ret;
    TMCC_Encoder* enc = usr->unk0;
    TMCC_ImageInfo* img = &enc->img;

    usr->unk58 = pixels;
    usr->unk64 = (u16*)pixels;
    usr->unk5C = pixels + usr->unk48 * usr->unk4C;
    usr->unk60 = pixels + usr->unk50 * usr->unk54;
    if (img->unk9 != 0 || img->unk8 != 0) {
        return fn_80269C98(enc, usr, count);
    }
    done = 0;
    w = img->width;
    h = img->height;
    total = w * h;
    x = usr->unkC;
    y = usr->unkE;
    rst = enc->unk14;
    while (y < h && done < count) {
        while (x < w && done < count) {
            ret = enc->compFn(x, y, img);
            if (ret < 0) return ret;
            done++;
            x++;
            if (--rst == 0) {
                TMCC_JPEGENC_PutMaker(&enc->outStream, (enc->restartCount & 7) + 0xFFD0);
                enc->restartCount++;
                enc->img.compY.dcPred = 0;
                enc->img.compCb.dcPred = 0;
                enc->img.crDcPred = 0;
                rst = enc->unk10;
            }
        }
        if (x >= w) {
            x = 0;
            y++;
        }
    }
    if (y == h && x == 0) {
        fn_80269508(&enc->outStream);
        if (enc->outStream.overflow == 1) {
            TMCC_JPEGENC_Get_bitstream(&enc->outStream, &usr->unk10);
            return -3;
        }
    }
    img->unk4 = x;
    usr->unkC = x;
    img->unk6 = y;
    usr->unkE = y;
    TMCC_JPEGENC_Get_bitstream(&enc->outStream, &usr->unk10);
    enc->unk14 = rst;
    return total - x - y * w;
}
