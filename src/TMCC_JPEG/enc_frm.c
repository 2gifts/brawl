#include <TMCC_JPEG/tmcc_jpeg_encoder.h>
#include <string.h>

// BYTES: original emits out-of-line local calls and stmw/lmw prologues
#pragma auto_inline off
#pragma use_lmw_stmw on

int fn_8026A28C(TMCC_Encoder* enc) {
    TMCC_Bitstream* bs = &enc->outStream;
    u16 h = enc->unk4;
    u16 w = enc->unk2;
    int v = 1 << enc->unkF;
    int u = 1 << enc->unkE;

    TMCC_JPEGENC_PutWord(bs, 0xFFC0);
    TMCC_JPEGENC_PutWord(bs, 17);
    fn_802692BC(bs, 8);
    TMCC_JPEGENC_PutWord(bs, h);
    TMCC_JPEGENC_PutWord(bs, w);
    fn_802692BC(bs, 3);
    fn_802692BC(bs, 0);
    TMCC_JPEGENC_PutStreamWithCheck(bs, u, 4);
    TMCC_JPEGENC_PutStreamWithCheck(bs, v, 4);
    fn_802692BC(bs, 0);
    fn_802692BC(bs, 1);
    fn_802692BC(bs, 0x11);
    fn_802692BC(bs, 1);
    fn_802692BC(bs, 2);
    fn_802692BC(bs, 0x11);
    fn_802692BC(bs, 1);
    if (fn_8026BB2C(enc) < 0) {
        return -2;
    }
    return 0;
}
