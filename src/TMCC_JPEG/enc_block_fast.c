#include <TMCC_JPEG/tmcc_jpeg_encoder.h>
#include <string.h>

// BYTES: original emits out-of-line local calls and stmw/lmw prologues
#pragma auto_inline off
#pragma use_lmw_stmw on

int fn_802698AC(int* block, TMCC_CompInfo* comp) {
    TMCC_CompHuff* huff;
    int val, nbits, i, run;
    int* qtbl;
    TMCC_Bitstream* bs;
    int* zz;
    TMCC_PutFn putFn;
    u16 masks[17] = {
        0x0000, 0x0001, 0x0003, 0x0007, 0x000F, 0x001F, 0x003F, 0x007F,
        0x00FF, 0x01FF, 0x03FF, 0x07FF, 0x0FFF, 0x1FFF, 0x3FFF, 0x7FFF,
        0xFFFF
    };
    int dcVal, diff, temp, dcBits;
    int freeBits, buf;

    zz = comp->unk18 + 1;
    bs = comp->unk1C;
    TMCC_JPEGENC_CheckPutStream((TMCC_Encoder*)comp);
    putFn = comp->putFn;
    qtbl = comp->unk14;
    huff = comp->unk10;

    dcVal = block[0];
    if (dcVal < 0) {
        dcVal = -dcVal;
        dcVal = -((qtbl[0] * dcVal + 0x8000) >> 16);
    } else {
        dcVal = (qtbl[0] * dcVal + 0x8000) >> 16;
    }

    diff = dcVal - comp->dcPred;
    comp->dcPred = dcVal;
    temp = diff;
    if (diff < 0) {
        temp = -diff;
        diff--;
    }
    dcBits = 0;
    while (temp > 0) {
        temp >>= 1;
        dcBits++;
    }
    if (dcBits >= huff->dcMax) {
        return -2;
    }
    freeBits = 32;
    buf = huff->dcCode[dcBits];
    freeBits -= huff->dcBits[dcBits];
    buf <<= dcBits;
    freeBits -= dcBits;
    buf |= diff & masks[dcBits];
    if (freeBits < 16) {
        putFn(bs, buf, 32 - freeBits);
        buf = 0;
        freeBits = 32;
    }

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
                run -= 16;
                freeBits -= huff->acBits[0xF0];
                buf <<= huff->acBits[0xF0];
                buf += huff->acCode[0xF0];
                if (freeBits < 16) {
                    putFn(bs, buf, 32 - freeBits);
                    buf = 0;
                    freeBits = 32;
                }
            }
            temp = val;
            if (val < 0) {
                temp = -val;
                val--;
            }
            nbits = 0;
            do {
                nbits++;
            } while ((temp >> nbits) != 0);
            if (nbits >= huff->acMax) {
                return -2;
            }
            {
                int codeIdx = (run << 4) + nbits;
                run = 0;
                freeBits -= huff->acBits[codeIdx];
                buf <<= huff->acBits[codeIdx];
                buf += huff->acCode[codeIdx];
                if (freeBits < 16) {
                    putFn(bs, buf, 32 - freeBits);
                    buf = 0;
                    freeBits = 32;
                }
            }
            freeBits -= nbits;
            buf = (buf << nbits) | (val & masks[nbits]);
            if (freeBits < 16) {
                putFn(bs, buf, 32 - freeBits);
                buf = 0;
                freeBits = 32;
            }
        }
    }

    if (run > 0) {
        buf <<= huff->acBits[0];
        buf += huff->acCode[0];
        freeBits -= huff->acBits[0];
        putFn(bs, buf, 32 - freeBits);
    } else if (freeBits != 32) {
        putFn(bs, buf, 32 - freeBits);
    }
    return 0;
}
