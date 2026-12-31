#include <revolution/NHTTP/nhttp_internal.h>

void* NHTTPi_memcpy(void* dst, const void* src, int n) {
    return memcpy(dst, src, n);
}

unsigned long NHTTPi_strlen(const char* s) {
    return strlen(s);
}

int NHTTPi_strcmp(const char* a, const char* b) {
    return strcmp(a, b);
}

void* NHTTPi_memclr(void* dst, int n) {
    return memset(dst, 0, n);
}

// NHTTPi_strnicmp
int fn_80392744(const char* a, const char* b, int n) {
    char c1;
    char c2;
    for (; n > 0; n--) {
        c1 = (s8)*a++;
        c2 = (s8)*b++;
        if (c1 == 0 || c2 == 0) {
            if (c1 == 0 && c2 == 0) {
                n = 0;
                break;
            }
        }
        if (((c1 >= 'A') & (c1 <= 'Z') ? c1 + 0x20 : c1) !=
            ((c2 >= 'A') & (c2 <= 'Z') ? c2 + 0x20 : c2)) {
            break;
        }
    }
    return n;
}

// NHTTPi_getUrlEncodedSize
int fn_80392810(const char* s) {
    s8 c = (s8)*s++;
    int n = 0;
    while (c != 0) {
        if ((c >= 0x30 && c <= 0x39) || (c >= 0x41 && c <= 0x5a) || (c >= 0x61 && c <= 0x7a) || c == 0x20) {
            n += 1;
        } else {
            n += 3;
        }
        c = (s8)*s++;
    }
    return n;
}

// NHTTPi_getUrlEncodedSize2
int fn_80392880(const char* s, int len) {
    s8 c = (s8)*s++;
    int n = 0;
    for (; len > 0; len--) {
        if ((c >= 0x30 && c <= 0x39) || (c >= 0x41 && c <= 0x5a) || (c >= 0x61 && c <= 0x7a) || c == 0x20) {
            n += 1;
        } else {
            n += 3;
        }
        c = (s8)*s++;
    }
    return n;
}

int NHTTPi_encodeUrlChar(unsigned char *out, s8 in)
{
    s32 hi, lo;
    if (in == 0x20) {
        *out = 0x2B;
        return 1;
    }
    if ((in >= 0x30 && in <= 0x39) || (in >= 0x41 && in <= 0x5A) || (in >= 0x61 && in <= 0x7A)) {
        *out = (unsigned char)in;
        return 1;
    }
    hi = ((u32)in >> 4) & 0xF;
    *out = '%';
    lo = in & 0xF;
    out[1] = (hi < 0x0A) ? (hi + 0x30) : (hi + 0x37);
    out[2] = (lo < 0x0A) ? (lo + 0x30) : (lo + 0x37);
    return 3;
}

// NHTTPi_strToHex
s32 fn_80392994(u8* s, s32 len) {
    s8 raw;
    int t;
    s32 val;
    s32 seen;
    s32 i;
    s8 c;
    if (len > 8) {
        return -1;
    }
    if ((len == 8) & ((s8)*s > 0x37)) {
        return -1;
    }
    val = 0;
    seen = 0;
    for (i = len; i > 0; i--, s++) {
        raw = (s8)*s;
        t = raw;
        if ((raw >= 0x41) & (raw <= 0x5a)) {
            t += 0x20;
        }
        c = (s8)t;
        if (c >= 0x30 && c <= 0x39) {
            val = (c + val * 0x10) - 0x30;
            seen = 1;
        } else if (c >= 0x61 && c <= 0x66) {
            val = (c + val * 0x10) - 0x57;
            seen = 1;
        } else {
            if (seen != 0) {
                if (c == 0x20 || c == 0) {
                    break;
                }
            }
            if (seen != 0 || c != 0x20) {
                return -1;
            }
        }
    }
    return val;
}

s32 NHTTPi_strToInt(u8 *arg0, s32 arg1) {
    s32 val;
    s32 seen;
    s32 prev;
    s32 i;
    u8 *p;
    s8 c;

    if (arg1 > 0xA) {
        return -1;
    }
    val = 0;
    seen = 0;
    p = arg0;
    for (i = arg1; i > 0; i--, p++) {
        c = (s8)*p;
        if (seen != 0) {
            if (c == 0x20 || c == 0) {
                break;
            }
        }
        if (seen == 0 && c == 0x20) {
            continue;
        }
        if (c < 0x30 || c > 0x39) {
            return -1;
        }
        prev = val;
        seen = 1;
        val = (c + val * 0xA) - 0x30;
        if (prev > val) {
            return -1;
        }
    }
    return val;
}

int NHTTPi_intToStr(char* out, u32 value) {
    u32 powers[9] = {1000000000, 100000000, 10000000, 1000000, 100000, 10000, 1000, 100, 10};
    u32* power = powers;
    int i;
    int started;
    int count;
    count = 0;
    started = 0;
    for (i = 0; i < 9; power++, i++) {
        if (value >= *power) {
            u32 digit = value / *power;
            value %= *power;
            started = 1;
            out[count++] = digit + '0';
        } else if (started != 0) {
            out[count++] = '0';
        }
    }
    out[count] = value + '0';
    return count + 1;
}

// NHTTPi_compareToken
int fn_80392CD4(const char* s, const char* token) {
    while ((((*s >= 'A') & (*s <= 'Z')) ? *s + 0x20 : *s) ==
           (((*token >= 'A') & (*token <= 'Z')) ? *token + 0x20 : *token)) {
        if (*s == 0 || *s == 0x20) return 0;
        s++;
        token++;
    }
    return -1;
}

int NHTTPi_strtonum(unsigned char *arg0, int arg1) {
    int value;
    int count = 0;
    value = 0;
    for (; arg1; arg1--) {
        if ((char)*arg0 != ' ' && ((char)*arg0 >= '0') & ((char)*arg0 <= '9')) {
            count++;
            value = (char)*arg0 + value * 10 - '0';
            if (count > 9) return -1;
        }
        arg0++;
    }
    if (count != 0) return value;
    return -1;
}

// NHTTPi_memfind. 0 when needle occurs in the first hayLen bytes, else -1.
int fn_80392E18(const char* hay, int hayLen, const char* needle, int needleLen) {
    int last;
    int i;
    int j;
    const char* a;
    if (hayLen < needleLen) return -1;
    last = hayLen - needleLen + 1;
    for (i = 0; i < last; i++) {
        if (needle[0] == hay[i]) {
            a = &hay[i];
            for (j = 1; j < needleLen; j++) {
                if (a[j] != needle[j]) break;
            }
            if (j == needleLen) return 0;
        }
    }
    return -1;
}

int fn_80392EC4(char* out, const char* input) {
    const char* table = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    char* dest = out;
    int length = strlen(input);
    int i;
    for (i = 0; i < length; i += 3) {
        dest[0] = table[input[0] >> 2];
        dest[1] = table[((input[0] & 3) << 4) + (input[1] >> 4)];
        dest[2] = table[((input[1] & 15) << 2) + (input[2] >> 6)];
        dest[3] = table[input[2] & 63];
        input += 3;
        dest += 4;
    }
    if (i == length + 1) dest[-1] = '=';
    else if (i == length + 2) {
        dest[-2] = '=';
        dest[-1] = '=';
    }
    *dest = 0;
    return strlen(out);
}
