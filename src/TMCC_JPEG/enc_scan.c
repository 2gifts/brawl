#include <TMCC_JPEG/tmcc_jpeg_encoder.h>
#include <string.h>

// BYTES: original emits out-of-line local calls and stmw/lmw prologues
#pragma auto_inline off
#pragma use_lmw_stmw on

int fn_8026BB2C(TMCC_Encoder* enc) {
    TMCC_Bitstream* bs = &enc->outStream;
    TMCC_JPEGENC_PutWord(bs, 0xFFDA);
    TMCC_JPEGENC_PutWord(bs, 12);
    fn_802692BC(bs, 3);
    fn_802692BC(bs, 0);
    fn_802692BC(bs, 0);
    fn_802692BC(bs, 1);
    fn_802692BC(bs, 0x11);
    fn_802692BC(bs, 2);
    fn_802692BC(bs, 0x11);
    fn_802692BC(bs, 0);
    fn_802692BC(bs, 0x3F);
    fn_802692BC(bs, 0);
    return 0;
}
