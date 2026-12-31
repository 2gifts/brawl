#include <string.h>
#include <types.h>

// HYPOTHESIS: layout of the encrypted-session state, from the offsets the original code uses.
typedef struct DWCiEncSession {
    int state;
    int flag;
    int handle;
    int valid;
    char name[0x20];
    char key[0x14];
    int a;
    int b;
    unsigned int c;
    int d;
    char* buf;
    char* hashPos;
    char* dataEnd;
    char* resp;
    int respLen;
    char* result;
    int resultLen;
    int (*callback)(char*, int);
} DWCiEncSession;

DWCiEncSession lbl_8048DC08 = { 2 };

extern void DWC_Printf(int, const char*, ...);
extern void B64Encode(const char* input, char* output, int inlen, int encodingType);
extern void MATH_CalcSHA1(void* digest, const void* data, u32 dataLength);
extern int strncmp(const char*, const char*, unsigned long);
extern int DWCi_EncSessionEncrypt(char* dst, const u8* hdr, u32 hdrLen, const u8* data, u32 size);
extern int DWC_GetGHTTPDataEx(const char* url, int bufferlen, int buffer_clear, void* progress, void* completed, void* param);
extern int DWC_ProcessGHTTP(void);
extern int DWC_InitGHTTP(const char*);
extern void DWC_ShutdownGHTTP(void);
extern void DWC_CancelGHTTPRequest(int);
extern void* DWC_Alloc(int, unsigned long);
extern void DWC_Free(int a, void* b, int c);
extern void DWCi_GsFree(void* p);
extern char* itoa(int, char*, int);
extern int sprintf(char*, const char*, ...);
extern unsigned long strtoul(const char*, char**, int);
extern char* strncpy(char*, const char*, unsigned long);

#define ZERO_HASH "0000000000000000000000000000000000000000"
// Length of the base64 text of len bytes, and the size of the buffer that holds it (with the terminator).
static u32 B64LEN(u32 len) {
    u32 i;

    i = (len % 3 != 0) ? 1 : 0;
    return ((len / 3) + i) * 4;
}

static u32 B64BUFSIZE(u32 len) {
    return B64LEN(len) + 1;
}

int DWCi_EncSessionValidateResponse(char* resp, int len);

void DWCi_EncSessionProgressCallback(void);
void DWCi_EncSessionCompleteCallback(char* buf, int len, int result, void* param);

// HYPOTHESIS: unused sbss placeholder from the original layout.
const char* lbl_805A0FE0 = 0;
// Scrambler state of DWCi_EncSessionEncrypt (linear congruential, constants a/b/c of the session).
u32 lbl_805A0FE4 = 0;

s32 DWCi_EncValidateKey(void* arg0, void* arg1, s32 arg2, s32 arg3, u32 arg4, s32 arg5) {
    s32 i;
    s32 count;

    lbl_8048DC08.valid = 0;
    if (strlen((char*)arg0) >= 0x20) {
        return 0;
    }
    if (strlen((char*)arg1) != 0x14) {
        return 0;
    }
    if ((arg2 - 5) & 7) {
        return 0;
    }
    if (!(arg3 & 1)) {
        return 0;
    }
    count = 0;
    for (i = 0; i < 32; i++) {
        if (((arg4 >> i) & 1) == 1) {
            count++;
        }
    }
    if (count != 1) {
        return 0;
    }
    memcpy(lbl_8048DC08.name, arg0, 0x20);
    memcpy(lbl_8048DC08.key, arg1, 0x14);
    lbl_8048DC08.a = arg2;
    lbl_8048DC08.b = arg3;
    lbl_8048DC08.c = arg4;
    lbl_8048DC08.d = arg5;
    lbl_8048DC08.valid = 1;
    return 1;
}

int DWCi_EncSessionValidateResponse(char* resp, int len) {
    char* buf;
    int i;
    char out[0x29];
    u8 digest[0x14];
    char hex[] = "0123456789abcdef";

    if (len <= 0x28) {
        DWC_Printf(8, "response too short\n");
        return 0;
    }
    buf = DWC_Alloc(8, B64BUFSIZE(len - strlen(ZERO_HASH)) + 0x28);
    if (buf == 0) {
        DWC_Printf(8, "no enough memory\n");
        return 0;
    }
    memcpy(buf, lbl_8048DC08.key, 0x14);
    B64Encode(resp, buf + 0x14, len - strlen(ZERO_HASH), 2);
    memcpy(buf + 0x14 + B64LEN(len - strlen(ZERO_HASH)), lbl_8048DC08.key, 0x14);
    MATH_CalcSHA1(digest, buf, B64LEN(len - strlen(ZERO_HASH)) + 0x28);
    DWC_Free(8, buf, 0);
    for (i = 0; i < 0x14; i++) {
        out[i * 2] = hex[digest[i] >> 4];
        out[i * 2 + 1] = hex[digest[i] & 0xf];
    }
    out[0x28] = 0;
    if (strncmp(&resp[len - 0x28], out, 0x28) != 0) {
        DWC_Printf(8, "invalid HMAC\n");
        return 0;
    }
    lbl_8048DC08.result = resp;
    lbl_8048DC08.resultLen = len - 0x28;
    return 1;
}

void DWCi_EncSessionProgressCallback(void) {}

void DWCi_EncSessionCompleteCallback(char* buf, int len, int result, void* param) {
    lbl_8048DC08.handle = -1;
    if (lbl_8048DC08.state != 1) {
        if (result == 0) {
            switch (lbl_8048DC08.state) {
            case 5:
                if (len == 0x20) {
                    int i;
                    char data[0x20];
                    char keyCopy[0x14];
                    char hex[] = "0123456789abcdef";
                    u8* digest;

                    digest = (u8*)lbl_8048DC08.hashPos + 0x14;
                    memcpy(keyCopy, lbl_8048DC08.key, 0x14);
                    memcpy(data, buf, 0x20);
                    MATH_CalcSHA1(digest, keyCopy, 0x34);
                    for (i = 0; i < 0x14; i++) {
                        lbl_8048DC08.hashPos[i * 2] = hex[digest[i] >> 4];
                        lbl_8048DC08.hashPos[i * 2 + 1] = hex[digest[i] & 0xf];
                    }
                    *(lbl_8048DC08.hashPos - strlen("&hash=")) = '&';
                    lbl_8048DC08.state = 6;
                } else {
                    DWC_Printf(8, "invalid response length : %d\n", len);
                    lbl_8048DC08.state = 1;
                }
                DWCi_GsFree(buf);
                break;
            case 6:
                break;
            case 7:
                if (strncmp(buf, "error:", strlen("error:")) == 0) {
                    DWC_Printf(8, "invalid response : (%s)\n", buf);
                    DWCi_GsFree(buf);
                    lbl_8048DC08.state = 1;
                    break;
                }
                if (lbl_8048DC08.resp) {
                    DWCi_GsFree(lbl_8048DC08.resp);
                    lbl_8048DC08.resp = 0;
                }
                if (!DWCi_EncSessionValidateResponse(buf, len)) {
                    DWCi_GsFree(buf);
                    lbl_8048DC08.state = 1;
                    break;
                }
                if (lbl_8048DC08.callback != 0 && lbl_8048DC08.callback(buf, len) == 0) {
                    DWCi_GsFree(buf);
                    lbl_8048DC08.state = 1;
                } else {
                    lbl_8048DC08.resp = buf;
                    lbl_8048DC08.respLen = len;
                    lbl_8048DC08.state = 8;
                }
                break;
            }
        } else {
            lbl_8048DC08.state = 1;
        }
    }
}

static inline u8 Rand(void) {
    lbl_805A0FE4 = (lbl_8048DC08.a * lbl_805A0FE4 + lbl_8048DC08.b) % lbl_8048DC08.c;
    return lbl_805A0FE4 >> 16;
}
// Builds "checksum ^ d" + header + data, scrambles everything after the checksum with the session's
// linear congruential generator (seeded from the checksum) and writes it base64-encoded to dst.
int DWCi_EncSessionEncrypt(char* dst, const u8* hdr, u32 hdrLen, const u8* data, u32 size) {
    u8* buf;
    u32 sum = 0;
    int i;

    buf = (u8*)DWC_Alloc(8, size + hdrLen + 4);
    if (buf == NULL) {
        return 2;
    }
    for (i = 0; i < (int)hdrLen; i++) {
        buf[i + 4] = hdr[i];
    }
    for (i = 0; i < (int)size; i++) {
        buf[i + hdrLen + 4] = data[i];
    }
    for (i = 0; i < (int)(size + hdrLen); i++) {
        sum += buf[i + 4];
    }
    lbl_805A0FE4 = sum | (sum << 16);
    for (i = 0; i < (int)(size + hdrLen); i++) {
        buf[i + 4] ^= Rand();
    }
    sum ^= lbl_8048DC08.d;
    buf[0] = sum >> 24;
    buf[1] = sum >> 16;
    buf[2] = sum >> 8;
    buf[3] = sum;
    B64Encode((char*)buf, dst, size + hdrLen + 4, 2);
    DWC_Free(8, buf, 0);
    dst[B64BUFSIZE(size + hdrLen + 4) - 1] = 0;
    return 0;
}

static const char* sUrl;

void DWCi_EncSessionInitialize(int mode, const char* name) {
    char tmp[9] = { 0 };
    char gameName[0x15];
    unsigned long v0, v1, v2, v3;

    lbl_8048DC08.handle = -1;
    lbl_8048DC08.buf = 0;
    lbl_8048DC08.hashPos = 0;
    lbl_8048DC08.dataEnd = 0;
    lbl_8048DC08.resp = 0;
    lbl_8048DC08.respLen = 0;
    switch (mode) {
    case 0:
        lbl_805A0FE0 = "http://gamestats2.gs.nintendowifi.net/";
        break;
    case 1:
        lbl_805A0FE0 = "http://sdkdev.gamespy.com/games/";
        break;
    case 2:
        lbl_805A0FE0 = "http://ishikawa.servebeer.com/games/";
        break;
    }
    strncpy(gameName, name, 0x14);
    gameName[0x14] = 0;
    v0 = strtoul(strncpy(tmp, name + 0x14, 8), 0, 16);
    v1 = strtoul(strncpy(tmp, name + 0x1c, 8), 0, 16);
    v2 = strtoul(strncpy(tmp, name + 0x24, 8), 0, 16);
    v3 = strtoul(strncpy(tmp, name + 0x2c, 8), 0, 16);
    DWCi_EncValidateKey((void*)(name + 0x34), gameName, v0, v1, v2, v3);
    DWC_InitGHTTP(0);
    lbl_8048DC08.state = 3;
    lbl_8048DC08.flag = 1;
}

int DWCi_EncSessionProcess(void) {
    switch (lbl_8048DC08.state) {
    case 0:
    case 8:
        break;
    case 4:
        lbl_8048DC08.handle = DWC_GetGHTTPDataEx(lbl_8048DC08.buf, 0, 0, DWCi_EncSessionProgressCallback, DWCi_EncSessionCompleteCallback, 0);
        if (lbl_8048DC08.handle >= 0) {
            lbl_8048DC08.state = 5;
        } else {
            lbl_8048DC08.state = 1;
        }
        break;
    case 5:
        if (DWC_ProcessGHTTP() == 0) {
            lbl_8048DC08.state = 1;
        }
        break;
    case 6:
        lbl_8048DC08.handle = DWC_GetGHTTPDataEx(lbl_8048DC08.buf, 0, 0, DWCi_EncSessionProgressCallback, DWCi_EncSessionCompleteCallback, 0);
        if (lbl_8048DC08.handle >= 0) {
            lbl_8048DC08.state = 7;
        } else {
            lbl_8048DC08.state = 1;
        }
        break;
    case 7:
        if (DWC_ProcessGHTTP() == 0) {
            lbl_8048DC08.state = 1;
        }
        break;
    }
    return lbl_8048DC08.state;
}

void DWCi_EncSessionCancel(void) {
    int val = lbl_8048DC08.handle;
    if (val >= 0) {
        DWC_CancelGHTTPRequest(val);
    }
    lbl_8048DC08.state = 0;
}

void DWCi_EncSessionShutdown(void) {
    int a;
    int c;
    a = (int)lbl_8048DC08.buf;
    if (a) {
        DWC_Free(8, (void*)a, 0);
        lbl_8048DC08.buf = 0;
    }
    c = (int)lbl_8048DC08.resp;
    if (c) {
        DWCi_GsFree((void*)c);
        lbl_8048DC08.respLen = 0;
        lbl_8048DC08.resp = 0;
    }
    DWC_ShutdownGHTTP();
    lbl_8048DC08.state = 2;
    lbl_8048DC08.flag = 0;
}

char* DWCi_EncSessionGetResponse(int* len) {
    *len = lbl_8048DC08.resultLen;
    return lbl_8048DC08.result;
}

int DWCi_EncSessionGetAsync(const char* url, int pid, void* data, u32 size, int (*callback)(char*, int)) {
    u32 hdr[2];
    char pidStr[12];

    if (lbl_8048DC08.valid != 1) {
        return 3;
    }
    if (lbl_8048DC08.buf) {
        DWC_Free(8, lbl_8048DC08.buf, 0);
        lbl_8048DC08.buf = 0;
    }
    lbl_8048DC08.buf = DWC_Alloc(8, strlen(lbl_805A0FE0) + strlen(lbl_8048DC08.name) + strlen(url) + strlen("?pid=") +
                                        strlen(itoa(pid, pidStr, 10)) + strlen("&hash=") + strlen(ZERO_HASH) +
                                        strlen("&data=") + (((size + 12) / 3) + (((size + 12) % 3 != 0) ? 1 : 0)) * 4 + 1);
    if (lbl_8048DC08.buf == 0) {
        return 2;
    }
    sprintf(lbl_8048DC08.buf, "%s%s%s?pid=%d&hash=%s&data=", lbl_805A0FE0, lbl_8048DC08.name, url, pid, ZERO_HASH, "");
    lbl_8048DC08.dataEnd = lbl_8048DC08.buf + strlen(lbl_8048DC08.buf);
    lbl_8048DC08.hashPos = lbl_8048DC08.dataEnd - strlen("&data=") - strlen(ZERO_HASH);
    hdr[0] = (((u32)pid << 24) | (((u32)pid << 8) & 0xff0000) | (((u32)pid >> 8) & 0xff00) | ((u32)pid >> 24));
    hdr[1] = (((u32)size << 24) | (((u32)size << 8) & 0xff0000) | (((u32)size >> 8) & 0xff00) | ((u32)size >> 24));
    if (DWCi_EncSessionEncrypt(lbl_8048DC08.dataEnd, (u8*)hdr, 8, data, size) == 2) {
        DWC_Free(8, lbl_8048DC08.buf, 0);
        lbl_8048DC08.buf = 0;
        return 2;
    }
    *(lbl_8048DC08.hashPos - strlen("&hash=")) = 0;
    lbl_8048DC08.state = 4;
    lbl_8048DC08.callback = callback;
    return 0;
}
