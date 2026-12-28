#include <TMCC_JPEG/tmcc_jpeg_encoder.h>
#include <string.h>

// BYTES: original emits out-of-line local calls and stmw/lmw prologues
#pragma auto_inline off
#pragma use_lmw_stmw on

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
