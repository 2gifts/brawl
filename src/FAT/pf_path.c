#include <types.h>
#include <FAT/pf2.h>

// Function bodies below are derived from https://github.com/jj-link/brawl.

// HYPOTHESIS: code conversion function table; only the two entries used here are typed
typedef struct PF_CODE_FUNCS {
    u8 _pad[0x48];
    s32 (*oem2unicode)(const s8* src, u16* dst);
    s32 (*unicode2oem)(const u16* src, s8* dst);
    u8 _pad50[0x10];
    u32 flags;
    PF_CRITICAL critical;
} PF_CODE_FUNCS;
extern PF_CODE_FUNCS lbl_805644C0;
extern s8 lbl_8059FF08;
extern s8 lbl_8059FF09;

u32 VFiPFSTR_GetCodeMode(PF_STR* p_str);
const s8* VFiPFSTR_GetStrPos(PF_STR* p_str, u32 target);
s8* VFipf_strcpy(s8* dst, const s8* src);
u16* VFipf_w_strcpy(u16* dst, const u16* src);
s32 VFipf_w_strncmp(const u16* s1, const u16* s2, u32 length);
void PF_enterCritical(void* unk);
void PF_exitCritical(void* unk);
int PFSTR_StrNCmp(PF_STR* p_str, const s8* s, u32 a, u32 b, u32 c);
int fn_803E72B4(int a, int b, int c);

int PFPATH_cmpNameUni(int a, int b) {
    return fn_803E72B4(a, b, 1) == 0;
}

int PFPATH_SplitPath(PF2_STR* path, PF2_STR* dir_path, PF2_STR* filename) {
    return fn_803E5F58(path, dir_path, filename, 0);
}

int PFPATH_cmpTailSFN(const char* sfn_name, const char* pattern) {
    return VFipf_strcmp(sfn_name, pattern) != 0;
}

int PFPATH_SplitPathPattern(PF2_STR* path, PF2_STR* dir_path, PF2_STR* filename) {
    return fn_803E5F58(path, dir_path, filename, 1);
}

void PFPATH_InitTokenOfPath(PF_STR* p_str, s8* path, u32 code_mode) {
    p_str->p_head = path;
    p_str->p_tail = path;
    p_str->code_mode = code_mode;
}

int PFPATH_CheckExtShortNameSignature(PF_STR* p_str) {
    int result = 0;
    s8 signature[2];
    signature[0] = lbl_8059FF08;
    signature[1] = lbl_8059FF09;
    if (PFSTR_StrNCmp(p_str, signature, 1, 0, 2) == 0) {
        result = 1;
    }
    return result;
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

// HYPOTHESIS: argument layouts from register use
s32 PFPATH_CheckExtShortName(PF_STR* p_str, u32 target, u32 is_long);
s32 PFPATH_cmpNameImpl(const s8* name, const s8* pattern, u32* p_is_end);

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

void PFPATH_SetSearchPattern(s8* short_pattern, u16* long_pattern, PF_STR* p_pattern) {
    u16 star[2];
    if (VFiPFSTR_GetCodeMode(p_pattern) == 1) {
        if (VFipf_strcmp((const char*)p_pattern->p_head, "*.*") == 0) {
            VFipf_strcpy(short_pattern, (const s8*)"*");
        } else {
            VFipf_strcpy(short_pattern, (const s8*)p_pattern->p_head);
        }
    } else {
        if (PFSTR_StrCmp(p_pattern, (const s8*)"*.*") == 0) {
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

s32 PFPATH_cmpName(const s8* sShort, PF_STR* p_pattern, u32 is_short_search) {
    u32 is_end = 0;
    char buf[13];
    char* cur = buf;
    const s8* pattern = VFiPFSTR_GetStrPos(p_pattern, 3);
    VFipf_strcpy((s8*)buf, sShort);
    if ((lbl_805644C0.flags & 2) == 2 && VFiPFSTR_GetCodeMode(p_pattern) == 2) {
        if (VFipf_strcmp(buf, ".") != 0 && VFipf_strcmp(buf, "..") != 0
            && PFPATH_CheckExtShortName(p_pattern, 3, 1) == 0 && is_short_search == 0) {
            return 1;
        }
    }
    if (VFipf_strcmp((const char*)pattern, "*.") == 0) {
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

// TODO: clean up, give variables real names
/* jj_803E799C */
void fn_803E799C(char *src, char *dst, int flags)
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
/* jj_803E855C */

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

// TODO: clean up, give variables real names
int fn_803E855C(char *buf, u32 num)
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


extern s8 lbl_8059FEE0;
PF2_VOLUME* PFVOL_GetVolumeFromDrvChar(s8 drv_char);
PF2_VOLUME* PFVOL_GetCurrentVolume(void);

PF2_VOLUME* PFPATH_GetVolumeFromPath(PF_STR* p_path) {
    s8 drv_char;

    if ((u16)PFSTR_StrNumChar(p_path, 1) >= 2 && PFSTR_StrNCmp(p_path, &lbl_8059FEE0, 1, 1, 1) == 0) {
        PFSTR_ToUpperNStr(p_path, 1, &drv_char);
        return PFVOL_GetVolumeFromDrvChar(drv_char);
    }
    return PFVOL_GetCurrentVolume();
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

extern s8 lbl_805A4AFC;
extern s8 lbl_805A4AFD;
extern s8 lbl_8059FEE4;
extern s8 lbl_8059FEF4;
extern s8 lbl_8059FEF8;

// HYPOTHESIS: body adapted from the VF copy of PrFile2 in fat.c.
u32 PFPATH_GetExtShortNameIndex(PF_STR* p_str, u32* p_index) {
    s8 signature[2];
    s32 wide_off;
    u32 result;
    s16 pos;
    s32 value;
    s32 found;

    signature[0] = lbl_805A4AFC;
    signature[1] = lbl_805A4AFD;
    result = 0;
    if (PFSTR_StrNCmp(p_str, signature, 1, 0, 2) == 0) {
        value = 0;
        pos = 2;
        wide_off = 4;
        while (pos < 8 || PFSTR_StrNCmp(p_str, &lbl_8059FEE4, 1, pos, 1) != 0) {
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
            if (PFSTR_StrNCmp(p_str, &lbl_8059FEF4, 1, pos, 1) == 0
                || PFSTR_StrNCmp(p_str, &lbl_8059FEF8, 1, pos, 1) == 0) {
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
extern s8 lbl_805A4AF8;
extern s8 lbl_805A4AF9;
extern s8 lbl_8059FF00;
extern s8 lbl_8059FEFC;
extern s8 lbl_8059FF0C;
extern s8 lbl_8059FEF4;
extern s8 lbl_8059FEF8;
s32 PFPATH_CheckExtShortName(PF_STR* p_str, u32 target, u32 wildcard) {
    u32 result;
    s16 i;
    s16 num;
    u32 is_wildcard;
    s8 sig[2];
    s8* p_c;
    u16* p_wc;

    result = 0;
    is_wildcard = 0;
    sig[0] = lbl_805A4AF8;
    sig[1] = lbl_805A4AF9;

    if (PFSTR_StrNCmp(p_str, sig, target, 0, 2) == 0 || (PFSTR_StrNCmp(p_str, &lbl_8059FF00, target, 0, 1) == 0 && (PFSTR_StrNCmp(p_str, &lbl_8059FF00, target, 1, 1) == 0 || PFSTR_StrNCmp(p_str, &lbl_8059FEFC, target, 0, 1) == 0)) || PFSTR_StrNCmp(p_str, &lbl_8059FEFC, target, 0, 1) == 0) {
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

                if (PFSTR_StrNCmp(p_str, &lbl_8059FEFC, target, i, 1) == 0 || PFSTR_StrNCmp(p_str, &lbl_8059FF00, target, i, 1) == 0) {
                    if (wildcard == 1 && PFSTR_StrNCmp(p_str, &lbl_8059FEFC, target, i, 1) == 0) {
                        is_wildcard = 1;
                    }
                } else {
                    break;
                }
            }

            i++;
        jump:;
            if (i < 8) {
                if ((PFSTR_StrNCmp(p_str, &lbl_8059FEF4, target, i, 1) == 0 || PFSTR_StrNCmp(p_str, &lbl_8059FEF8, target, i, 1) == 0) == 0 && (PFSTR_StrNCmp(p_str, &lbl_8059FF0C, target, i, 1) != 0 && PFSTR_StrNCmp(p_str, &lbl_8059FEE4, target, i, 1) != 0)) {
                    continue;
                }
            }
            break;
        }

        if (i == 8 || is_wildcard == 1) {
            if (((PFSTR_StrNCmp(p_str, &lbl_8059FF0C, target, i, 1) == 0) || (PFSTR_StrNCmp(p_str, &lbl_8059FEF4, target, i, 1) == 0 || PFSTR_StrNCmp(p_str, &lbl_8059FEF8, target, i, 1) == 0) == 0) || (PFSTR_StrNCmp(p_str, &lbl_8059FEE4, target, i, 1) == 0)) {
                result = i;
            }
        }
    }
    return result;
}

