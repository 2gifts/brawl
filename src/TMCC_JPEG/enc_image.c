#include <TMCC_JPEG/tmcc_jpeg_encoder.h>
#include <string.h>

// BYTES: original emits out-of-line local calls and stmw/lmw prologues
#pragma auto_inline off
#pragma use_lmw_stmw on

int fn_8026A3B8(TMCC_Encoder* enc) {
    TMCC_Bitstream* bs;
    int i;
    int* qChr;
    const int* zz;
    int* qLum;

    bs = &enc->outStream;
    qChr = enc->qChr;
    zz = enc->zigzag;
    TMCC_JPEGENC_PutWord(bs, 0xFFD8);
    TMCC_JPEGENC_PutWord(bs, 0xFFDB);
    TMCC_JPEGENC_PutWord(bs, 0x43);
    fn_802692BC(bs, 0);
    qLum = enc->qLum;
    for (i = 0; i < 64; i++) {
        fn_802692BC(bs, qLum[zz[i]]);
    }

    TMCC_JPEGENC_PutWord(bs, 0xFFDB);
    TMCC_JPEGENC_PutWord(bs, 0x43);
    fn_802692BC(bs, 1);
    for (i = 0; i < 64; i++) {
        fn_802692BC(bs, qChr[zz[i]]);
    }

    TMCC_JPEGENC_PutWord(bs, 0xFFC4);
    TMCC_JPEGENC_PutWord(bs, 0x1F);
    fn_802692BC(bs, 0);
    TMCC_JPEGENC_PutString(bs, enc->huffSrc[0], 16);
    TMCC_JPEGENC_PutString(bs, enc->huffSrc[1], 12);

    TMCC_JPEGENC_PutWord(bs, 0xFFC4);
    TMCC_JPEGENC_PutWord(bs, 0x1F);
    fn_802692BC(bs, 1);
    TMCC_JPEGENC_PutString(bs, enc->huffSrc[2], 16);
    TMCC_JPEGENC_PutString(bs, enc->huffSrc[3], 12);

    TMCC_JPEGENC_PutWord(bs, 0xFFC4);
    TMCC_JPEGENC_PutWord(bs, 0xB5);
    fn_802692BC(bs, 0x10);
    TMCC_JPEGENC_PutString(bs, enc->huffSrc[4], 16);
    TMCC_JPEGENC_PutString(bs, enc->huffSrc[5], 0xA2);

    TMCC_JPEGENC_PutWord(bs, 0xFFC4);
    TMCC_JPEGENC_PutWord(bs, 0xB5);
    fn_802692BC(bs, 0x11);
    TMCC_JPEGENC_PutString(bs, enc->huffSrc[6], 16);
    TMCC_JPEGENC_PutString(bs, enc->huffSrc[7], 0xA2);

    if (enc->unk10 != 0) {
        TMCC_JPEGENC_PutWord(bs, 0xFFDD);
        TMCC_JPEGENC_PutWord(bs, 4);
        TMCC_JPEGENC_PutWord(bs, enc->unk10);
    }

    if (fn_8026A28C(enc) < 0) {
        return -2;
    }
    return 0;
}
