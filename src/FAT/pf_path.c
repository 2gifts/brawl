#include <types.h>
#include <FAT/pf2.h>

// Function bodies below are derived from https://github.com/jj-link/brawl.

// HYPOTHESIS: code conversion function table; only the two entries used here are typed
typedef struct PF_CODE_FUNCS {
    u8 _pad[0x38];
    u32 unk38;
    u8 _pad3C[0xC];
    s32 (*oem2unicode)(const s8* src, u16* dst);
    s32 (*unicode2oem)(const u16* src, s8* dst);
    s32 (*oem_char_width)(const s8* src);
    s32 (*is_oem_mb_char)(s8 c, u32 position);
    u8 _pad58[8];
    u32 flags;
    PF_CRITICAL critical;
} PF_CODE_FUNCS;
extern PF_CODE_FUNCS lbl_805644C0;

u32 VFiPFSTR_GetCodeMode(PF_STR* p_str);
const s8* VFiPFSTR_GetStrPos(PF_STR* p_str, u32 target);
s8* VFipf_strcpy(s8* dst, const s8* src);
u16* VFipf_w_strcpy(u16* dst, const u16* src);
s32 VFipf_w_strncmp(const u16* s1, const u16* s2, u32 length);
void PF_enterCritical(void* unk);
void PF_exitCritical(void* unk);
s32 PFSTR_StrNCmp(PF_STR* p_str, const s8* s, u32 target, s16 offset, u16 num);
u32 fn_803E72B4(const s8* file_name, PF_STR* p_pattern, u32 is_long_name);

void VFiPFSTR_SetCodeMode(PF_STR* p_str, u32 code_mode);
void PFSTR_MoveStrPos(PF_STR* p_str, s16 num_s8);
s32 fn_803E6EA0(struct PF_STR* p_str, u32 wildcard);

// HYPOTHESIS: argument layouts from register use
s32 PFPATH_CheckExtShortName(PF_STR* p_str, u32 target, u32 is_long);
s32 PFPATH_cmpNameImpl(const s8* name, const s8* pattern, u32* p_is_end);

// TODO: clean up, give variables real names
/* jj_803E855C */

PF2_VOLUME* PFVOL_GetVolumeFromDrvChar(s8 drv_char);
PF2_VOLUME* PFVOL_GetCurrentVolume(void);

// HYPOTHESIS: body adapted from the VF copy of PrFile2 in fat.c.

s32 VFipf_toupper(s32 c);
u16 VFiPF_GET_LE_U16(const u8* src);

extern const u8 lbl_8041B080[];

u32 fn_803E6480(u16 c_name, PF_FILE_NAME_ITER* p_name, u16 c_pat, PF_STR* p_pattern, u32 is_long_name);

// small data of this file, in the original order
s8 lbl_8059FEE0[] = ":";
#pragma push
#pragma explicit_zero_data on
s8 lbl_8059FEE4[4] = "";
#pragma pop
s8 lbl_8059FEE8[] = ".";
s8 lbl_8059FEEC[] = "..";
s8 lbl_8059FEF0[] = "*.";
s8 lbl_8059FEF4[] = "\\";
s8 lbl_8059FEF8[] = "/";
s8 lbl_8059FEFC[] = "*";
s8 lbl_8059FF00[] = "?";
s8 lbl_8059FF04[] = "*.*";
s8 lbl_8059FF08 = 1;
s8 lbl_8059FF09 = 2;
s8 lbl_8059FF0C[] = " ";

int fn_803E5F58(PF_STR* p_path, PF_STR* p_dir_path, PF_STR* p_filename, u32 wildcard);
int PFPATH_cmpNameUni(int a, int b);
int PFPATH_SplitPath(PF2_STR* path, PF2_STR* dir_path, PF2_STR* filename);
int PFPATH_cmpTailSFN(const char* sfn_name, const char* pattern);
int PFPATH_SplitPathPattern(PF2_STR* path, PF2_STR* dir_path, PF2_STR* filename);
void PFPATH_InitTokenOfPath(PF_STR* p_str, s8* path, u32 code_mode);
u32 PFPATH_CheckExtShortNameSignature(PF_STR* p_str);
s32 PFPATH_GetLengthFromUnicode(const u16* str);
s32 PFPATH_transformInUnicode(u16* dst, const s8* src);
s32 PFPATH_transformFromUnicodeToNormal(s8* dst, const u16* src);
void PFPATH_SetSearchPattern(s8* short_pattern, u16* long_pattern, PF_STR* p_pattern);
s32 PFPATH_cmpName(const s8* sShort, PF_STR* p_pattern, u32 is_short_search);
s32 PFPATH_putShortName(u8* pDirEntry, const s8* short_name, u8 attr);
s32 fn_803E7B4C(s8* buf);
void PFPATH_getLongNameformShortName(char *src, char *dst, int flags);
int PFPATH_parseShortNameNumeric(char *buf, u32 num);
PF2_VOLUME* PFPATH_GetVolumeFromPath(PF_STR* p_path);
s32 PFPATH_AdjustExtShortName(s8* pName, u32 position);
s32 PFPATH_getShortName(s8* short_name, const u8* pDirEntry, u8 attr);
u32 PFPATH_GetExtShortNameIndex(PF_STR* p_str, u32* p_index);
s32 PFPATH_CheckExtShortName(PF_STR* p_str, u32 target, u32 wildcard);
s32 PFPATH_cmpNameImpl(const s8* sName, const s8* sPattern, u32* p_is_end);
u16 fn_803E612C(struct PF_STR* p_pattern, u32 is_long_name);
s32 fn_803E6EA0(struct PF_STR* p_str, u32 wildcard);
u32 fn_803E72B4(const s8* file_name, PF_STR* p_pattern, u32 is_long_name);
u32 fn_803E6480(u16 c_name, PF_FILE_NAME_ITER* p_name, u16 c_pat, PF_STR* p_pattern, u32 is_long_name);
int fn_803E7E14(s8* pDest, struct PF_STR* p_pattern);

static inline u32 PFPATH_UNI_ConvertFWchar(u16 src, u16* dst) {
    if (0xFF41 <= src && src <= 0xFF5A) {
        *dst = src - 0x20;
        return 1;
    } else {
        return 0;
    }
}

static inline u32 PFPATH_OEM_ConvertFWchar(const s8* src, u16* dst) {
    lbl_805644C0.oem2unicode(src, dst);
    if (PFPATH_UNI_ConvertFWchar(*dst, dst) == 1) {
        lbl_805644C0.unicode2oem(dst, (s8*)dst);
        *dst = (u16)(*dst);
        return 1;
    }
    return 0;
}

static inline u16 PFPATH_GetNextCharOfFileName(PF_FILE_NAME_ITER* p_name) {
    u16 wc;
    u16 tmp_wc;

    if (p_name->is_long_name != 0) {
        if (p_name->index > 522) {
            return 0;
        }
        wc = *(const u16*)(p_name->buf + p_name->index);
        p_name->index += 2;
        wc = (wc >= 0x61 && wc <= 0x7A) ? wc - 0x20 : wc;
        if (PFPATH_UNI_ConvertFWchar(wc, &tmp_wc) == 1) {
            wc = tmp_wc;
        }
    } else {
        s32 c;
        if (p_name->index >= 12) {
            return 0;
        }
        c = p_name->buf[p_name->index++];
        if (lbl_805644C0.is_oem_mb_char(c, 1) != 0) {
            u8 c2 = p_name->buf[p_name->index++];
            c = (u16)(((u8)c << 8) + c2);
        }
        wc = ((u16)c >= 0x61 && (u16)c <= 0x7A) ? (u16)c - 0x20 : (u16)c;
    }
    return wc;
}

static inline int update_suffix(char *buf, u32 num, int i, int j,
                                u32 ext, u32 end, u32 *count,
                                u32 *position)
{
    char digits[8];
    char *p = digits;
    char *dst, *src;

    *count = 0;
    while (num != 0) {
        *p++ = num % 10 + '0';
        num /= 10;
        (*count)++;
    }

    if (i + (*count) >= ext) {
        *position = i + (*count) + 1;
        if (*position > 8)
            *position = 8;

        *(buf + *position + 4) = buf[end];
        *(buf + *position + 3) = *(buf + ext + 2);
        *(buf + *position + 2) = *(buf + ext + 1);
        *(buf + *position + 1) = buf[ext];
        buf[*position] = buf[j];
    }

    if (i + (*count) >= 8)
        i = 7 - (*count);

    buf[i++] = 0x7E;
    src = digits + (*count);
    dst = buf + i;

    while (*count > 0) {
        *dst++ = *--src;
        (*count)--;
    }

    return 0;
}

// PFPATH_DoSplitPath: splits a path into its directory part (up to the last separator) and its last token.
// TODO(wave10): 88%, the original copies PF_STR as an lfd pair and numbers the saved parameter registers differently.
int fn_803E5F58(PF_STR* p_path, PF_STR* p_dir_path, PF_STR* p_filename, u32 wildcard) {
    s8* p;
    s8* p_tail_prev;
    u32 code_mode;
    PF_STR token;
    PF_STR token_prev;
    s32 err;

    code_mode = VFiPFSTR_GetCodeMode(p_path);
    VFiPFSTR_SetCodeMode(p_dir_path, code_mode);
    VFiPFSTR_SetCodeMode(p_filename, code_mode);

    p_dir_path->p_head = NULL;
    if (p_filename != NULL) {
        p_filename->p_head = NULL;
    }

    if (PFSTR_StrNCmp(p_path, lbl_8059FEE0, 1, 1, 1) == 0) {
        PFSTR_MoveStrPos(p_path, 2);
    }

    p = (s8*)p_path->p_head;
    token.p_head = p;
    token.p_tail = p;
    token.code_mode = code_mode;
    err = fn_803E6EA0(&token, wildcard);

    switch (err) { case 0: break; default: return err; }

    if (token.p_head == NULL || (u16)fn_803D68B8(&token) == 0) {
        return 2;
    }

    if (p_path->p_tail < token.p_tail) {
        return 2;
    }

    { f64 d1; f64 d0; d0 = ((f64*)&token)[0]; d1 = ((f64*)&token)[1]; ((f64*)&token_prev)[0] = d0; ((f64*)&token_prev)[1] = d1; }

    while (1) {
        if (PFSTR_StrNCmp(&token, lbl_8059FEE4, 2, 0, 1) == 0) {
            p = (s8*)token_prev.p_tail;
            break;
        }

        err = fn_803E6EA0(&token, wildcard);
        switch (err) { case 0: break; default: return err; }

        if ((u16)fn_803D68B8(&token) == 0) {
            return 2;
        }

        if (p_path->p_tail < token.p_tail) {
            break;
        }

        if (token.p_head == NULL) {
            break;
        }

        p_tail_prev = (s8*)token_prev.p_tail;
        p = p_tail_prev;
        { f64 d1; f64 d0; d0 = ((f64*)&token)[0]; d1 = ((f64*)&token)[1]; ((f64*)&token_prev)[0] = d0; ((f64*)&token_prev)[1] = d1; }
    }

    p_dir_path->p_head = p_path->p_head;
    p_dir_path->p_tail = p;
    if (p_filename != NULL) {
        *p_filename = token_prev;
    }

    return 0;
}

u16 fn_803E612C(struct PF_STR* p_pattern, u32 is_long_name) {
    u16 twc;
    u16 wc;
    u16 tmp_wc;
    s8 pattern[3];

    if (p_pattern->code_mode == 1) {
        pattern[0] = *p_pattern->p_head++;
        pattern[1] = 0;

        if (pattern[0] == 0 || p_pattern->p_tail < p_pattern->p_head) {
            return 0;
        }

        if (lbl_805644C0.is_oem_mb_char(pattern[0], 1) != 0) {
            pattern[1] = *p_pattern->p_head++;
            twc = ((u8)pattern[0] << 8) + (u8)pattern[1];
        } else {
            if ((lbl_805644C0.unk38 & 0x10000) || (u8)pattern[0] >= 0x80 || ((u8)pattern[0] >= 0x20 && (lbl_8041B080[(u8)pattern[0] - 0x20] & 2))) {
                twc = pattern[0];
            } else {
                twc = '_';
            }
        }

        if (is_long_name != 0) {
            lbl_805644C0.oem2unicode(pattern, &twc);
        }
    } else {
        pattern[0] = *(u16*)p_pattern->p_head;
        pattern[1] = (s8)((*(u16*)p_pattern->p_head) >> 8);
        p_pattern->p_head += 2;
        pattern[2] = 0;

        if ((pattern[0] == 0 && pattern[1] == 0) || p_pattern->p_tail < p_pattern->p_head) {
            return 0;
        }

        twc = ((u8)pattern[1] << 8) + (u8)pattern[0];

        if (is_long_name == 0) {
            lbl_805644C0.unicode2oem(&twc, (s8*)&wc);
            if (lbl_805644C0.is_oem_mb_char(wc >> 8, 1) != 0) {
                twc = wc;
            } else {
                if ((lbl_805644C0.unk38 & 0x10000) || (u8)pattern[0] >= 0x80 || ((u8)pattern[0] >= 0x20 && (lbl_8041B080[(u8)pattern[0] - 0x20] & 2))) {
                twc = pattern[0];
            } else {
                twc = '_';
            }
            }
        }
    }

    twc = (twc >= 0x61 && twc <= 0x7A) ? twc - 0x20 : twc;

    if (is_long_name != 0) {
        if (PFPATH_UNI_ConvertFWchar(twc, &tmp_wc) == 1) {
            twc = tmp_wc;
        }
    } else {
        if (PFPATH_OEM_ConvertFWchar((const s8*)&twc, &tmp_wc) == 1) {
            twc = tmp_wc;
        }
    }

    return twc;
}

u32 fn_803E6480(u16 c_name, PF_FILE_NAME_ITER* p_name, u16 c_pat, PF_STR* p_pattern, u32 is_long_name) {
    PF_FILE_NAME_ITER tmp_name;
    PF_STR tmp_pat;

    while (c_pat != 0) {
        switch (c_pat) {
        case '?':
            if (c_name == 0) {
                return 0;
            }
            break;
        case '*':
            c_pat = fn_803E612C(p_pattern, is_long_name);
            while (c_pat == '*' || c_pat == '?') {
                c_pat = fn_803E612C(p_pattern, is_long_name);
            }
            if (c_pat == 0) {
                return 1;
            }
            while (c_name != 0) {
                if (c_name == c_pat) {
                    tmp_name = *p_name;
                    tmp_pat = *p_pattern;
                    c_name = PFPATH_GetNextCharOfFileName(&tmp_name);
                    c_pat = fn_803E612C(&tmp_pat, is_long_name);
                    if (fn_803E6480(c_name, &tmp_name, c_pat, &tmp_pat, is_long_name) != 0) {
                        return 1;
                    }
                }
                c_name = PFPATH_GetNextCharOfFileName(p_name);
            }
            return 0;
        default:
            if (c_name != c_pat) {
                return 0;
            }
            break;
        }
        c_name = PFPATH_GetNextCharOfFileName(p_name);
        c_pat = fn_803E612C(p_pattern, is_long_name);
    }
    return c_name == 0;
}

s32 PFPATH_cmpNameImpl(const s8* sName, const s8* sPattern, u32* p_is_end) {
    s32 pw;
    s32 nw;
    s32 ret;
    u16 p;
    u16 n;
    u16 tp;
    u16 tn;

    while (*sPattern != '\0') {
        pw = lbl_805644C0.oem_char_width(sPattern);
        nw = lbl_805644C0.oem_char_width(sName);

        p = (pw == 1) ? (VFipf_toupper(*sPattern)) : ((u16)VFiPF_GET_LE_U16((const u8*)sPattern));
        n = (nw == 1) ? (VFipf_toupper(*sName)) : ((u16)VFiPF_GET_LE_U16((const u8*)sName));

        if (pw == 2 && PFPATH_OEM_ConvertFWchar(sPattern, &tp) == 1) {
            p = tp;
        }

        if (nw == 2 && PFPATH_OEM_ConvertFWchar(sName, &tn) == 1) {
            n = tn;
        }

        sPattern += pw;

        switch (p) {
            case '?': {
                if (n == 0) {
                    return 1;
                }
                break;
            }
            case '*': {
                do {
                    pw = lbl_805644C0.oem_char_width(sPattern);
                    p = (pw == 1) ? (VFipf_toupper(*sPattern)) : ((u16)VFiPF_GET_LE_U16((const u8*)sPattern));

                    sPattern += pw;

                    if (p == '?') {
                        if (n == 0) {
                            return 1;
                        }
                        sName += nw;
                        nw = lbl_805644C0.oem_char_width(sName);
                        n = (nw == 1) ? (VFipf_toupper(*sName)) : ((u16)VFiPF_GET_LE_U16((const u8*)sName));
                    }
                } while (p == '?' || p == '*');

                if (p == 0) {
                    return 0;
                }

                while (n != 0) {
                    sName += nw;
                    if (n == p) {
                        ret = PFPATH_cmpNameImpl(sName, sPattern, p_is_end);
                        if (ret == 0) {
                            return 0;
                        }
                        if (*p_is_end != 0) {
                            return ret;
                        }
                    }

                    nw = lbl_805644C0.oem_char_width(sName);
                    n = (nw == 1) ? (VFipf_toupper(*sName)) : ((u16)VFiPF_GET_LE_U16((const u8*)sName));
                }

                if (*sName == '\0' || *sPattern == '\0') {
                    *p_is_end = 1;
                }
            }

            default: {
                if (n != p) {
                    return 1;
                }
                break;
            }
        }

        sName += nw;
    }

    return *sName != '\0';
}

int PFPATH_cmpNameUni(int a, int b) {
    return fn_803E72B4((const s8*)a, (PF_STR*)b, 1) == 0;
}

s32 PFPATH_cmpName(const s8* sShort, PF_STR* p_pattern, u32 is_short_search) {
    u32 is_end = 0;
    char buf[13];
    char* cur = buf;
    const s8* pattern = VFiPFSTR_GetStrPos(p_pattern, 3);
    VFipf_strcpy((s8*)buf, sShort);
    if ((lbl_805644C0.flags & 2) == 2 && VFiPFSTR_GetCodeMode(p_pattern) == 2) {
        if (VFipf_strcmp(buf, (const char*)lbl_8059FEE8) != 0 && VFipf_strcmp(buf, (const char*)lbl_8059FEEC) != 0
            && PFPATH_CheckExtShortName(p_pattern, 3, 1) == 0 && is_short_search == 0) {
            return 1;
        }
    }
    if (VFipf_strcmp((const char*)pattern, (const char*)lbl_8059FEF0) == 0) {
        while (*cur != 0 && *cur != '.') {
            cur++;
        }
        if (*cur == 0) {
            cur[0] = '.';
            cur[1] = 0;
        }
    } else if (*pattern == 0) {
        return 1;
    } else if (buf[0] == 0) {
        return 1;
    }
    return PFPATH_cmpNameImpl((const s8*)buf, pattern, &is_end);
}

int PFPATH_cmpTailSFN(const char* sfn_name, const char* pattern) {
    return VFipf_strcmp(sfn_name, pattern) != 0;
}

void PFPATH_InitTokenOfPath(PF_STR* p_str, s8* path, u32 code_mode) {
    p_str->p_head = path;
    p_str->p_tail = path;
    p_str->code_mode = code_mode;
}

s32 fn_803E6EA0(struct PF_STR* p_str, u32 wildcard) {
    u32 extsfn_len;
    u32 code_mode;

    p_str->p_head = p_str->p_tail;
    extsfn_len = 0;

    if (PFSTR_StrNCmp(p_str, lbl_8059FEE4, 1, 0, 1) == 0) {
        p_str->p_tail = 0;
        p_str->p_head = 0;
        return 0;
    }

    if (PFSTR_StrNCmp(p_str, lbl_8059FEF4, 1, 0, 1) == 0 || PFSTR_StrNCmp(p_str, lbl_8059FEF8, 1, 0, 1) == 0) {
        PFSTR_MoveStrPos(p_str, 1);
    }

    if (PFSTR_StrNCmp(p_str, lbl_8059FEF4, 1, 0, 1) == 0 || PFSTR_StrNCmp(p_str, lbl_8059FEF8, 1, 0, 1) == 0) {
        return 2;
    }

    code_mode = VFiPFSTR_GetCodeMode(p_str);
    p_str->p_tail = p_str->p_head;

    if ((lbl_805644C0.flags & 2) == 2) {
        extsfn_len = PFPATH_CheckExtShortName(p_str, 2, wildcard);
        if (extsfn_len != 0) {
            if (code_mode == 1) {
                p_str->p_tail += extsfn_len;
            } else {
                p_str->p_tail += extsfn_len * 2;
            }
        }
    }

    if (extsfn_len == 0) {
        while (PFSTR_StrNCmp(p_str, lbl_8059FEE4, 2, 0, 1) != 0) {
            if (code_mode == 1 && lbl_805644C0.is_oem_mb_char(*p_str->p_tail, 1) != 0) {
                p_str->p_tail++;
                if (lbl_805644C0.is_oem_mb_char(*p_str->p_tail, 2) == 0 || *p_str->p_tail == '\0') {
                    return 2;
                }
            } else {
                if (PFSTR_StrNCmp(p_str, lbl_8059FEF4, 2, 0, 1) == 0 || PFSTR_StrNCmp(p_str, lbl_8059FEF8, 2, 0, 1) == 0) {
                    break;
                }

                if ((lbl_805644C0.unk38 & 0x10000) == 0) {
                    if (code_mode == 1 && (u8)*p_str->p_tail < 0x80 && ((u8)*p_str->p_tail < 0x20 || (lbl_8041B080[(u8)*p_str->p_tail - 0x20] & 1) == 0)) {
                        goto check_wildcard;
                    } else if (code_mode == 2) {
                        u16 bVar1 = (u64)(((u8)p_str->p_tail[0] << 8) + (u8)p_str->p_tail[1]);
                        u32 bVar3 = 1;

                        if (bVar1 < 0x80) {
                            s32 bVar2 = 0;

                            if ((u8)bVar1 >= 0x20 && ((u8)bVar1 & 0xFF00) == 0) {
                                if ((lbl_8041B080[(u8)((u8)bVar1 - 0x20)] & 1) != 0) {
                                    bVar2 = 1;
                                }
                            }
                            if (bVar2 == 0) {
                                bVar3 = 0;
                            }
                        }

                        if (bVar3 == 0) {
                        check_wildcard:
                            if (wildcard == 0 || (PFSTR_StrNCmp(p_str, lbl_8059FEFC, 2, 0, 1) != 0 && PFSTR_StrNCmp(p_str, lbl_8059FF00, 2, 0, 1) != 0)) {
                                return 2;
                            }
                        }
                    }
                }
            }

            if (code_mode == 1) {
                p_str->p_tail += 1;
            } else {
                p_str->p_tail += 2;
            }
        }
    }
    return 0;
}

int PFPATH_SplitPath(PF2_STR* path, PF2_STR* dir_path, PF2_STR* filename) {
    return fn_803E5F58((PF_STR*)path, (PF_STR*)dir_path, (PF_STR*)filename, 0);
}

int PFPATH_SplitPathPattern(PF2_STR* path, PF2_STR* dir_path, PF2_STR* filename) {
    return fn_803E5F58((PF_STR*)path, (PF_STR*)dir_path, (PF_STR*)filename, 1);
}

PF2_VOLUME* PFPATH_GetVolumeFromPath(PF_STR* p_path) {
    s8 drv_char;

    if ((u16)PFSTR_StrNumChar(p_path, 1) >= 2 && PFSTR_StrNCmp(p_path, lbl_8059FEE0, 1, 1, 1) == 0) {
        PFSTR_ToUpperNStr(p_path, 1, &drv_char);
        return PFVOL_GetVolumeFromDrvChar(drv_char);
    }
    return PFVOL_GetCurrentVolume();
}

u32 fn_803E72B4(const s8* file_name, PF_STR* p_pattern, u32 is_long_name) {
    PF_FILE_NAME_ITER name_iter;
    PF_STR pat;
    u32 is_match = 1;
    u16 c_name;
    u16 c_pat;

    name_iter.buf = file_name;
    name_iter.dot_inserted = 0;
    name_iter.is_long_name = is_long_name;
    name_iter.index = 0;
    pat = *p_pattern;

    if (VFiPFSTR_GetCodeMode(p_pattern) == 1) {
        if (is_long_name == 0 && (lbl_805644C0.flags & 2) == 2 &&
            PFPATH_CheckExtShortNameSignature(&pat) == 1 &&
            (is_match = PFPATH_CheckExtShortNameSignature(&pat)) == 1) {
            name_iter.index += 2;
            pat.p_head += 2;
        }
    } else {
        if ((lbl_805644C0.flags & 2) == 2 && is_long_name == 0 &&
            PFSTR_StrNCmp(p_pattern, lbl_8059FEE8, 1, 0, 1) != 0 &&
            PFSTR_StrNCmp(p_pattern, lbl_8059FEEC, 1, 0, 2) != 0 &&
            PFPATH_CheckExtShortName(p_pattern, 1, 0) == 0) {
            is_match = 0;
        }
    }

    if (is_match == 1) {
        c_name = PFPATH_GetNextCharOfFileName(&name_iter);
        c_pat = fn_803E612C(&pat, is_long_name);
        is_match = fn_803E6480(c_name, &name_iter, c_pat, &pat, is_long_name);
    }

    return is_match;
}

s32 PFPATH_putShortName(u8* pDirEntry, const s8* short_name, u8 attr) {
    s32 i = 0;
    while (i < 8 && *short_name != 0 && *short_name != '.') {
        *pDirEntry++ = *short_name++;
        i++;
    }
    if (i == 0) {
        i = 0;
        while (i < 2 && *short_name != 0) {
            *pDirEntry++ = *short_name++;
            i++;
        }
    }
    if ((attr & 8) == 0) {
        while (i < 8) {
            *pDirEntry++ = ' ';
            i++;
        }
    }
    if (*short_name != 0) {
        if ((attr & 8) == 0) {
            short_name++;
        }
        while (*short_name != 0) {
            *pDirEntry++ = *short_name++;
            i++;
        }
    }
    while (i < 11) {
        *pDirEntry++ = ' ';
        i++;
    }
    return 0;
}

// HYPOTHESIS: body adapted from the VF copy of PrFile2 in fat.c.
s32 PFPATH_getShortName(s8* short_name, const u8* pDirEntry, u8 attr) {
    s32 i;
    s32 nLen;

    i = 0;
    nLen = -1;
    for (i = 0; i < 8; i++) {
        short_name[i] = pDirEntry[i];
        if ((s32)short_name[i] != ' ') {
            nLen = i;
        }
    }

    short_name += (nLen += 1);
    nLen = 7;
    for (i = 8; i < 11; i++) {
        if (pDirEntry[i] != ' ') {
            nLen = i;
        }
    }

    if (nLen > 7) {
        if ((attr & 8) == 0) {
            *short_name++ = '.';
        }
        for (i = 8; i <= nLen; i++) {
            *short_name++ = pDirEntry[i];
        }
    }
    *short_name = '\0';
    return 0;
}

// TODO: clean up, give variables real names
/* jj_803E799C */
void PFPATH_getLongNameformShortName(char *src, char *dst, int flags)
{
    int lower = flags & 8;
    char c;
    int i;
    int end;
    for (i = 0; i < 8; i++) {
        c = src[i];
        if (!c || c == '.') break;
        if (lower && c >= 'A' && c <= 'Z')
            dst[i] = c + 0x20;
        else
            dst[i] = c;
    }
    if (src[i] == '.') dst[i++] = '.';
    end = i + 3;
    for (; i < end; i++) {
        c = src[i];
        if (!c) break;
        if ((flags & 16) && c >= 'A' && c <= 'Z')
            dst[i] = c + 0x20;
        else
            dst[i] = c;
    }
    dst[i] = 0;
}

// TODO: clean up, give variables real names
s32 fn_803E7B4C(s8* buf) {
    s32 i = 0;
    s32 count = 0;

    while (buf[i] != 0) {
        if (i == 8) {
            if (buf[i] != 0x20 || buf[i+1] != 0x20 || buf[i+2] != 0x20) {
                count++;
            }
        }

        if (buf[i] != 0x20) {
            count++;
        }

        i++;
    }
    return count;
}

s32 PFPATH_GetLengthFromUnicode(const u16* str) {
    s32 index = 0;
    s32 length = 0;
    s16 oem_width;
    s16 uni_width;
    s8 buf[2];
    while (str[index] != 0) {
        s32 width = lbl_805644C0.unicode2oem(str + index, buf);
        fn_803D65A4(width, &oem_width, &uni_width);
        length += oem_width;
        index += uni_width >> 1;
    }
    return length;
}

s32 PFPATH_transformFromUnicodeToNormal(s8* dst, const u16* src) {
    const u16* cur;
    s32 index;
    s16 oem_width;
    s16 uni_width;
    u16 dot[2];
    u16 space[2];
    if ((lbl_805644C0.flags & 2) == 2) {
        dot[0] = '.';
        dot[1] = 0;
        space[0] = ' ';
        space[1] = 0;
        cur = src;
        while (*cur != 0) {
            if (VFipf_w_strncmp(src, dot, 1) == 0) {
                *dst = '.';
            } else if (VFipf_w_strncmp(src, space, 1) == 0) {
                *dst = ' ';
            } else {
                *dst = '_';
            }
            dst++;
            src++;
            cur++;
        }
    } else {
        index = 0;
        while (src[index] != 0) {
            s32 width = lbl_805644C0.unicode2oem(src + index, dst);
            fn_803D65A4(width, &oem_width, &uni_width);
            dst += oem_width;
            index += uni_width >> 1;
        }
    }
    *dst = 0;
    return 0;
}

s32 PFPATH_transformInUnicode(u16* dst, const s8* src) {
    s32 index;
    s32 count = 0;
    s16 oem_width;
    s16 uni_width;
    index = 0;
    while (src[index] != 0) {
        s32 width = lbl_805644C0.oem2unicode(src + index, dst);
        fn_803D65A4(width, &oem_width, &uni_width);
        count++;
        dst = (u16*)((u8*)dst + (uni_width & ~1));
        index += oem_width;
    }
    *dst = 0;
    return count;
}

int fn_803E7E14(s8* pDest, struct PF_STR* p_pattern) {
    s32 width;
    const s8* p_cur_src;
    u32 is_create_long;
    u32 is_create_tail;
    u16* p_name_cnt;
    u16 num_base;
    u16 num_ext;
    u16 last_width;
    u16 prev_last_width;
    u16 src_dot;
    u16 prev_src_dot;
    u16 src_pos;
    u16 dst_pos;
    u16 ext_pos;
    u16 move_cnt;
    s16 i;
    u16 wchar;
    u16 t_wchar;

    is_create_long = 0;
    is_create_tail = 0;
    p_cur_src = VFiPFSTR_GetStrPos(p_pattern, 3);

    if ((lbl_805644C0.flags & 2) == 0) {
        while (*p_cur_src == ' ' || *p_cur_src == '.') {
            is_create_tail = 1;
            p_cur_src++;
        }

        src_dot = 0;
        prev_src_dot = 0;
        src_pos = 0;
        while (p_cur_src[src_pos] != '\0') {
            if (p_cur_src[src_pos] == '.') {
                if (src_dot != 0) {
                    prev_src_dot = src_dot;
                }
                src_dot = src_pos;
            }
            src_pos++;
        }

        if (src_dot != 0 && p_cur_src[src_dot + 1] == '\0') {
            if (prev_src_dot != 0) {
                src_dot = prev_src_dot;
            }
            is_create_tail = 1;
        }

        dst_pos = 0;
        src_pos = 0;
        num_base = 0;
        num_ext = 0;
        p_name_cnt = &num_base;
        last_width = 1;
        prev_last_width = 1;

        while (num_ext < 3 && p_cur_src[src_pos] != '\0') {
            if (num_base != 8 && (src_dot == 0 || src_pos != src_dot) || p_name_cnt == &num_ext) {
                if ((p_cur_src[src_pos] != ' ') && (p_cur_src[src_pos] != '.')) {
                    width = lbl_805644C0.oem_char_width(p_cur_src + src_pos);

                    if (width != 1) {
                        if (src_pos < src_dot || src_dot == 0) {
                            if ((num_base + width) > 8) {
                                is_create_tail = 1;
                                goto jump;
                            }
                        }

                        if (src_dot != 0 && src_pos > src_dot) {
                            if ((num_ext + width) > 3) {
                                is_create_tail = 1;
                                break;
                            }
                        }

                        if (p_name_cnt == &num_base) {
                            prev_last_width = last_width;
                            last_width = width;
                        }

                        while (width != 0) {
                            wchar = ((((u8)p_cur_src[src_pos]) << 8)) + ((u8)p_cur_src[src_pos + 1]);
                            if (PFPATH_OEM_ConvertFWchar(p_cur_src + src_pos, &t_wchar)) {
                                wchar = t_wchar;
                                is_create_long = 1;
                            }

                            pDest[dst_pos] = (s8)(wchar >> 8);
                            pDest[dst_pos + 1] = (s8)wchar;
                            dst_pos += 2;
                            width -= 2;
                            src_pos += 2;
                            *p_name_cnt += 2;
                        }
                        src_pos -= (u8)1;
                    } else {
                        if (p_name_cnt == &num_base) {
                            prev_last_width = last_width;
                            last_width = 1;
                        }

                        if ((lbl_805644C0.unk38 & 0x10000) || (u8)p_cur_src[src_pos] >= 0x80 || ((u8)p_cur_src[src_pos] >= 0x20 && (lbl_8041B080[(u8)p_cur_src[src_pos] - 0x20] & 2))) {
                            pDest[dst_pos] = VFipf_toupper(p_cur_src[src_pos]);
                            dst_pos++;
                            (*p_name_cnt)++;

                            if (p_cur_src[src_pos] >= 'a' && p_cur_src[src_pos] <= 'z') {
                                is_create_long = 1;
                            }
                        } else {
                            is_create_tail = 1;

                            pDest[dst_pos] = '_';
                            dst_pos++;
                            (*p_name_cnt)++;
                        }
                    }
                } else {
                    is_create_tail = 1;
                }
            } else {
                p_name_cnt = &num_ext;
                if (p_cur_src[src_pos] != '\0') {
                    if (p_cur_src[src_pos] != '.') {
                        is_create_tail = 1;
                    }
                }
                if ((src_dot)) {
                    pDest[dst_pos++] = '.';
                    src_pos = src_dot;
                } else {
                    break;
                }
            }
        jump:
            src_pos++;
        }

        if ((num_ext == 3) && (p_cur_src[src_pos] != '\0')) {
            is_create_tail = 1;
        }
        pDest[dst_pos] = '\0';

        if (is_create_tail != 0) {
            dst_pos = num_base;
            if (num_base == 8) {
                if (last_width != 1) {
                    dst_pos = 8 - last_width;
                } else {
                    dst_pos = 8 - ((prev_last_width == 1) ? 2 : (prev_last_width + 1));
                }
            } else if (num_base == 7) {
                dst_pos = dst_pos - prev_last_width;
            }

            ext_pos = dst_pos + 2;
            if (ext_pos < num_base) {
                move_cnt = num_base - ext_pos;
                for (i = -1; i < ((num_ext + 1)); i++) {
                    pDest[num_base + i] = pDest[(num_base + move_cnt) + i];
                }
            } else if (ext_pos > num_base) {
                move_cnt = ext_pos - num_base;
                for (i = num_ext + 1; i >= 0; i--) {
                    pDest[(num_base + move_cnt) + i] = pDest[num_base + i];
                }
            }

            if (num_base != 0) {
                if ((lbl_805644C0.flags & 2) != 2) {
                    pDest[dst_pos++] = '~';
                    pDest[dst_pos++] = '1';
                } else {
                    pDest[(dst_pos++)] = '_';
                    pDest[(dst_pos++)] = '_';
                }
            }
            is_create_long = 1;
        }

        if ((u32)VFiPFSTR_GetCodeMode(p_pattern) == 2) {
            is_create_long = 1;
        }
    } else {
        while ((*p_cur_src) != '\0' && !is_create_tail) {
            if (*p_cur_src != '.' && *p_cur_src != ' ') {
                is_create_tail = 1;
            }
            p_cur_src++;
        }

        if (is_create_tail != 0) {
            pDest[0] = 1;
            pDest[1] = 2;
            pDest[2] = '0';
            pDest[3] = '0';
            pDest[4] = '0';
            pDest[5] = '0';
            pDest[6] = '0';
            pDest[7] = '0';
            pDest[8] = '\0';
        } else {
            pDest[0] = '\0';
        }
        is_create_long = 1;
    }

    return is_create_long;
}

// TODO: clean up, give variables real names
int PFPATH_parseShortNameNumeric(char *buf, u32 num)
{
    int i, j;
    u32 count, ext, end, position;

    if (num == 0)
        return 0;

    i = 1;
    while (buf[i] != 0x7E)
        i++;

    j = i + 1;
    while (buf[j] != '.' && buf[j] != 0)
        j++;

    ext = j + 1;
    if (buf[j] == '.' && buf[ext] != 0) {
        end = ext + 1;
        while (buf[end] != 0)
            end++;
    } else {
        end = ext;
    }

    return update_suffix(buf, num, i, j, ext, end, &count, &position);
}

void PFPATH_SetSearchPattern(s8* short_pattern, u16* long_pattern, PF_STR* p_pattern) {
    u16 star[2];
    if (VFiPFSTR_GetCodeMode(p_pattern) == 1) {
        if (VFipf_strcmp((const char*)p_pattern->p_head, (const char*)lbl_8059FF04) == 0) {
            VFipf_strcpy(short_pattern, lbl_8059FEFC);
        } else {
            VFipf_strcpy(short_pattern, (const s8*)p_pattern->p_head);
        }
    } else {
        if (PFSTR_StrCmp(p_pattern, lbl_8059FF04) == 0) {
            star[0] = '*';
            star[1] = 0;
            VFipf_w_strcpy(long_pattern, star);
        } else {
            VFipf_w_strcpy(long_pattern, (const u16*)p_pattern->p_head);
        }
        if ((lbl_805644C0.flags & 2) == 2) {
            PF_enterCritical(&lbl_805644C0.critical);
            lbl_805644C0.flags = (lbl_805644C0.flags & ~3) | 1;
            PFPATH_transformFromUnicodeToNormal(short_pattern, long_pattern);
            lbl_805644C0.flags = (lbl_805644C0.flags & ~3) | 2;
            PF_exitCritical(&lbl_805644C0.critical);
        } else {
            PFPATH_transformFromUnicodeToNormal(short_pattern, long_pattern);
        }
    }
}

u32 PFPATH_CheckExtShortNameSignature(PF_STR* p_str) {
    int result = 0;
    s8 signature[2];
    signature[0] = lbl_8059FF08;
    signature[1] = lbl_8059FF09;
    if (PFSTR_StrNCmp(p_str, signature, 1, 0, 2) == 0) {
        result = 1;
    }
    return result;
}

s32 PFPATH_CheckExtShortName(PF_STR* p_str, u32 target, u32 wildcard) {
    u32 result;
    s16 i;
    s16 num;
    u32 is_wildcard;
    s8 sig[2] = { 1, 2 };
    s8* p_c;
    u16* p_wc;

    result = 0;
    is_wildcard = 0;

    if (PFSTR_StrNCmp(p_str, sig, target, 0, 2) == 0 || (PFSTR_StrNCmp(p_str, lbl_8059FF00, target, 0, 1) == 0 && (PFSTR_StrNCmp(p_str, lbl_8059FF00, target, 1, 1) == 0 || PFSTR_StrNCmp(p_str, lbl_8059FEFC, target, 0, 1) == 0)) || PFSTR_StrNCmp(p_str, lbl_8059FEFC, target, 0, 1) == 0) {
        i = 2;
        goto jump;
        while (1) {
            if ((u32)VFiPFSTR_GetCodeMode(p_str) == 1) {
                p_c = (s8*)VFiPFSTR_GetStrPos(p_str, target);
                num = p_c[i] - '0';
            } else {
                p_wc = (u16*)VFiPFSTR_GetStrPos(p_str, target);
                num = p_wc[i] - '0';
            }

            if (num < 0 || num > 9) {
                if (wildcard == 0) {
                    break;
                }

                if (PFSTR_StrNCmp(p_str, lbl_8059FEFC, target, i, 1) == 0 || PFSTR_StrNCmp(p_str, lbl_8059FF00, target, i, 1) == 0) {
                    if (wildcard == 1 && PFSTR_StrNCmp(p_str, lbl_8059FEFC, target, i, 1) == 0) {
                        is_wildcard = 1;
                    }
                } else {
                    break;
                }
            }

            i++;
        jump:;
            if (i < 8) {
                if ((PFSTR_StrNCmp(p_str, lbl_8059FEF4, target, i, 1) == 0 || PFSTR_StrNCmp(p_str, lbl_8059FEF8, target, i, 1) == 0) == 0 && (PFSTR_StrNCmp(p_str, lbl_8059FF0C, target, i, 1) != 0 && PFSTR_StrNCmp(p_str, lbl_8059FEE4, target, i, 1) != 0)) {
                    continue;
                }
            }
            break;
        }

        if (i == 8 || is_wildcard == 1) {
            if (((PFSTR_StrNCmp(p_str, lbl_8059FF0C, target, i, 1) == 0) || (PFSTR_StrNCmp(p_str, lbl_8059FEF4, target, i, 1) == 0 || PFSTR_StrNCmp(p_str, lbl_8059FEF8, target, i, 1) == 0) == 0) || (PFSTR_StrNCmp(p_str, lbl_8059FEE4, target, i, 1) == 0)) {
                result = i;
            }
        }
    }
    return result;
}

// HYPOTHESIS: body adapted from the VF copy of PrFile2 in fat.c.
u32 PFPATH_GetExtShortNameIndex(PF_STR* p_str, u32* p_index) {
    s8 signature[2] = { 1, 2 };
    s32 wide_off;
    u32 result;
    s16 pos;
    s32 value;
    s32 found;

    result = 0;
    if (PFSTR_StrNCmp(p_str, signature, 1, 0, 2) == 0) {
        value = 0;
        pos = 2;
        wide_off = 4;
        while (pos < 8 || PFSTR_StrNCmp(p_str, lbl_8059FEE4, 1, pos, 1) != 0) {
            s16 digit;
            if (VFiPFSTR_GetCodeMode(p_str) == 1) {
                digit = (s8)(VFiPFSTR_GetStrPos(p_str, 1)[pos]) - '0';
            } else {
                digit = *(const u16*)(VFiPFSTR_GetStrPos(p_str, 1) + wide_off) - '0';
            }
            if (digit < 0 || digit > 9) {
                break;
            }
            value *= 10;
            value += digit;
            wide_off += 2;
            pos++;
        }
        if (pos == 8) {
            found = 0;
            if (PFSTR_StrNCmp(p_str, lbl_8059FEF4, 1, pos, 1) == 0
                || PFSTR_StrNCmp(p_str, lbl_8059FEF8, 1, pos, 1) == 0) {
                found = 1;
            }
            if (found == 0 || PFSTR_StrNCmp(p_str, (const s8*)0, 1, pos, 1) == 0) {
                *p_index = value;
                result = 1;
            }
        }
    }
    return result;
}

// HYPOTHESIS: body adapted from the VF copy of PrFile2 in fat.c.
s32 PFPATH_AdjustExtShortName(s8* pName, u32 position) {
    u32 num;
    u32 i;
    u32 div1;
    u32 div2;

    s8** pName_copy;

    pName += 7;
    i = 7;
    div1 = 10;
    div2 = 1;

    while ((i > 1) && (position != 0)) {
        num = position / div1;
        num = position - (num * div1);
        pName_copy = &pName;

        if (num != 0) {
            position = position - num;
            num = num / div2;
            // TODO: Fakematch
            *(*pName_copy) = (s8)((*pName) + ((s8)num));
        }

        div1 *= 10;
        i -= 1;
        pName -= 1;
        div2 *= 10;
    }

    return 0;
}
