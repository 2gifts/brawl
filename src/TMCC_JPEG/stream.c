#include <TMCC_JPEG/tmcc_jpeg_encoder.h>
#include <string.h>

// BYTES: original emits out-of-line local calls and stmw/lmw prologues
#pragma auto_inline off
#pragma use_lmw_stmw on

static const u8 sBitMasks[] = { 0x00, 0x01, 0x03, 0x07, 0x0F, 0x1F, 0x3F, 0x7F, 0xFF };

void TMCC_JPEGENC_Init_bitstream(TMCC_Bitstream* bs, u8* buf, int size) {
    bs->start = buf;
    bs->cur = buf;
    bs->unk8 = 8;
    bs->capacity = size;
    bs->total = 0;
    bs->overflow = 0;
}

void TMCC_JPEGENC_Get_bitstream(TMCC_Bitstream* bs, int* out) {
    *out = bs->total + (bs->cur - bs->start);
}

void fn_802692BC(TMCC_Bitstream* bs, u8 byte) {
    u8* p = bs->cur;
    *p = byte;
    p++;
    bs->cur = p;
    if ((u32)(p - bs->start) >= (u32)bs->capacity) {
        bs->overflow = 1;
        bs->total += p - bs->start;
        bs->cur = bs->start;
    }
    *bs->cur = 0;
}

void TMCC_JPEGENC_PutWord(TMCC_Bitstream* bs, u16 word) {
    *bs->cur++ = word >> 8;
    if ((u32)(bs->cur - bs->start) >= (u32)bs->capacity) {
        bs->overflow = 1;
        bs->total += bs->cur - bs->start;
        bs->cur = bs->start;
    }
    *bs->cur++ = word;
    if ((u32)(bs->cur - bs->start) >= (u32)bs->capacity) {
        bs->overflow = 1;
        bs->total += bs->cur - bs->start;
        bs->cur = bs->start;
    }
    *bs->cur = 0;
}

void TMCC_JPEGENC_PutString(TMCC_Bitstream* bs, const u8* str, int len) {
    int i;
    for (i = 0; i < len; i++) {
        if ((u32)(bs->cur - bs->start) >= (u32)bs->capacity) {
            bs->overflow = 1;
            bs->total += bs->cur - bs->start;
            bs->cur = bs->start;
        }
        *bs->cur = *str++;
        bs->cur++;
    }
    *bs->cur = 0;
}

void TMCC_JPEGENC_PutMaker(TMCC_Bitstream* bs, u16 marker) {
    if (bs->unk8 != 8) {
        TMCC_JPEGENC_PutStreamWithCheck(bs, sBitMasks[bs->unk8], bs->unk8);
    }
    if ((u32)(bs->cur - bs->start) >= (u32)bs->capacity) {
        bs->overflow = 1;
        bs->total += bs->cur - bs->start;
        bs->cur = bs->start;
    }
    *bs->cur++ = marker >> 8;
    if ((u32)(bs->cur - bs->start) >= (u32)bs->capacity) {
        bs->overflow = 1;
        bs->total += bs->cur - bs->start;
        bs->cur = bs->start;
    }
    *bs->cur++ = marker;
    if ((u32)(bs->cur - bs->start) >= (u32)bs->capacity) {
        bs->overflow = 1;
        bs->total += bs->cur - bs->start;
        bs->cur = bs->start;
    }
    *bs->cur = 0;
}

void fn_80269508(TMCC_Bitstream* bs) {
    if (bs->unk8 != 8) {
        TMCC_JPEGENC_PutStreamWithCheck(bs, sBitMasks[bs->unk8], bs->unk8);
    }
    if ((u32)(bs->cur - bs->start) >= (u32)bs->capacity) {
        bs->overflow = 1;
        bs->total += bs->cur - bs->start;
        bs->cur = bs->start;
    }
    *bs->cur++ = 0xFF;
    if ((u32)(bs->cur - bs->start) >= (u32)bs->capacity) {
        bs->overflow = 1;
        bs->total += bs->cur - bs->start;
        bs->cur = bs->start;
    }
    *bs->cur++ = 0xD9;
}

void TMCC_JPEGENC_CheckPutStream(TMCC_Encoder* enc) {
    TMCC_Bitstream* bs = enc->u1C.stream;
    if ((u32)(bs->cur - bs->start) >= (u32)(bs->capacity - 0x100)) {
        enc->u20.putFn = TMCC_JPEGENC_PutStreamWithCheck;
    } else {
        enc->u20.putFn = TMCC_JPEGENC_PutStream;
    }
}

void TMCC_JPEGENC_PutStream(TMCC_Bitstream* bs, int bits, int len) {
    const u8* masks = sBitMasks;
    int val = *bs->cur;
    int rem = bs->unk8;
    while (len > rem) {
        val |= (bits >> (len - rem)) & masks[rem];
        *bs->cur++ = val;
        if (val == 0xFF) {
            *bs->cur++ = 0;
        }
        len -= rem;
        rem = 8;
        val = 0;
    }
    if (len == rem) {
        val |= bits & sBitMasks[len];
        bs->unk8 = 8;
        *bs->cur++ = val;
        if (val == 0xFF) {
            *bs->cur++ = 0;
        }
        *bs->cur = 0;
    } else {
        rem -= len;
        val |= (bits & sBitMasks[len]) << rem;
        *bs->cur = val;
        bs->unk8 = rem;
    }
}

void TMCC_JPEGENC_PutStreamWithCheck(TMCC_Bitstream* bs, int bits, int len) {
    const u8* masks = sBitMasks;
    int val = *bs->cur;
    int rem = bs->unk8;
    while (len > rem) {
        val |= (bits >> (len - rem)) & masks[rem];
        *bs->cur++ = val;
        if ((u32)(bs->cur - bs->start) >= (u32)bs->capacity) {
            bs->overflow = 1;
            bs->total += bs->cur - bs->start;
            bs->cur = bs->start;
        }
        if (val == 0xFF) {
            *bs->cur++ = 0;
            if ((u32)(bs->cur - bs->start) >= (u32)bs->capacity) {
                bs->overflow = 1;
                bs->total += bs->cur - bs->start;
                bs->cur = bs->start;
            }
        }
        len -= rem;
        rem = 8;
        val = 0;
    }
    if (len == rem) {
        val |= bits & sBitMasks[len];
        bs->unk8 = 8;
        *bs->cur++ = val;
        if ((u32)(bs->cur - bs->start) >= (u32)bs->capacity) {
            bs->overflow = 1;
            bs->total += bs->cur - bs->start;
            bs->cur = bs->start;
        }
        if (val == 0xFF) {
            *bs->cur++ = 0;
            if ((u32)(bs->cur - bs->start) >= (u32)bs->capacity) {
                bs->overflow = 1;
                bs->total += bs->cur - bs->start;
                bs->cur = bs->start;
            }
        }
        *bs->cur = 0;
    } else {
        rem -= len;
        *bs->cur = val | ((bits & sBitMasks[len]) << rem);
        bs->unk8 = rem;
    }
}
