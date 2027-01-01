#include <revolution/NHTTP/nhttp_internal.h>

// NHTTPi_findNextLineHdrRecvBuf
int fn_80390B20(NHTTPHdrRecvBuf* buf, int pos, int end, int* colon, int* kind) {
    int c;
    NHTTPHdrBlock* blk;
    int off;
    int i;
    int ret;
    int cr;
    if (colon != 0) {
        *colon = -1;
    }
    if (pos < end) {
        ret = -1;
        cr = 0;
        if (pos < 0x400) {
            off = pos;
            blk = 0;
        } else {
            int n = (pos - 0x400) >> 9;
            blk = buf->blocks;
            while (n != 0) {
                blk = blk->next;
                n--;
            }
            off = (pos - 0x400) & 0x1ff;
        }
        for (i = pos; i < end; i++) {
            if (blk == 0) {
                if (off < 0x400) {
                    c = (s8)(u8)buf->inl[off++];
                    goto check;
                }
                blk = buf->blocks;
                off = 0;
            } else if (off == 0x200) {
                off = 0;
                blk = blk->next;
            }
            c = (u8)blk->data[off++];
check:
            if ((s8)c == ':') {
                if (colon != 0 && *colon < 0) {
                    *colon = i;
                }
            }
            if (cr) {
                if ((s8)c == '\n') {
                    ret = (i == end - 1) ? 0 : i + 1;
                    if (kind != 0) {
                        *kind = 2;
                    }
                }
                return ret;
            }
            if ((s8)c == '\r') {
                ret = (i == end - 1) ? 0 : i + 1;
                cr = 1;
                if (kind != 0) {
                    *kind = 1;
                }
            }
            if ((s8)c == '\n') {
                ret = (i == end - 1) ? 0 : i + 1;
                if (kind != 0) {
                    *kind = 1;
                }
                return ret;
            }
        }
    }
    return -1;
}

// NHTTPi_skipSpaceHdrRecvBuf
int fn_80390D18(NHTTPHdrRecvBuf* buf, int pos, int end) {
    int off;
    NHTTPHdrBlock* blk;
    int i;
    int c;
    if (pos < end) {
        if (pos < 0x400) {
            off = pos;
            blk = 0;
        } else {
            int n = (pos - 0x400) >> 9;
            blk = buf->blocks;
            while (n != 0) {
                blk = blk->next;
                n--;
            }
            off = (pos - 0x400) & 0x1ff;
        }
        for (i = pos; i < end; i++) {
            if (blk == 0) {
                if (off < 0x400) {
                    c = buf->inl[off++];
                    goto check;
                }
                blk = buf->blocks;
                off = 0;
            } else if (off == 0x200) {
                off = 0;
                blk = blk->next;
            }
            c = (u8)blk->data[off++];
check:
            if ((s8)c != 0x20) {
                return i;
            }
        }
    }
    return -1;
}

int fn_80390E10(NHTTPHdrRecvBuf* buf, int pos, int end, const char* token, int delimiter) {
    NHTTPHdrBlock* blk;
    int off;
    int c;
    if (pos < end) {
        if (pos < 0x400) {
            off = pos;
            blk = 0;
        } else {
            int n = (pos - 0x400) >> 9;
            blk = buf->blocks;
            while (n != 0) {
                blk = blk->next;
                n--;
            }
            off = (pos - 0x400) & 0x1ff;
        }
        if (blk == 0) {
            if (off < 0x400) {
                c = (s8)(u8)buf->inl[off++];
                goto compare;
            }
            blk = buf->blocks;
            off = 0;
        } else if (off == 0x200) {
            off = 0;
            blk = blk->next;
        }
        c = (u8)blk->data[off++];
compare:
        while ((((s8)c >= 'A') & ((s8)c <= 'Z') ? (s8)c + 0x20 : (s8)c) ==
               ((*token >= 'A') & (*token <= 'Z') ? *token + 0x20 : *token)) {
            if (*token == 0 || *token == 0x20 || *token == (s8)delimiter || pos == end - 1) return 0;
            if (blk == 0) {
                if (off < 0x400) {
                    c = (s8)(u8)buf->inl[off++];
                    goto advance;
                }
                blk = buf->blocks;
                off = 0;
            } else if (off == 0x200) {
                off = 0;
                blk = blk->next;
            }
            c = (u8)blk->data[off++];
advance:
            pos++;
            token++;
        }
    }
    return -1;
}

// HYPOTHESIS: first word of the header receive buffer is the number of valid bytes.
int NHTTPi_loadFromHdrRecvBuf(void* bufv, void* dstv, int pos, int len) {
    NHTTPHdrBlock* blk = (NHTTPHdrBlock*)bufv;
    int n;
    if (pos + len <= *(int*)blk) {
        if (len != 0) {
            if (pos < 0x400) {
                n = len > 0x400 - pos ? 0x400 - pos : len;
                NHTTPi_memcpy(dstv, ((NHTTPHdrRecvBuf*)blk)->inl + pos, n);
                pos += n;
                len -= n;
                dstv = (u8*)dstv + n;
            }
            if (len != 0) {
                int k;
                pos -= 0x400;
                blk = ((NHTTPHdrRecvBuf*)blk)->blocks;
                k = pos >> 9;
                pos &= 0x1ff;
                while (k != 0) {
                    blk = blk->next;
                    k--;
                }
                while (len != 0) {
                    n = len > 0x200 - pos ? 0x200 - pos : len;
                    NHTTPi_memcpy(dstv, blk->data + pos, n);
                    pos += n;
                    blk = blk->next;
                    pos &= 0x1ff;
                    len -= n;
                    dstv = (u8*)dstv + n;
                }
            }
        }
        return 1;
    }
    return 0;
}

// NHTTPi_isRecvBufFull
int fn_80391144(void* buf, unsigned int n) {
    return n >= *(unsigned int*)((u8*)buf + 0x1c);
}

// NHTTPi_RecvBuf
int fn_80391160(void* a, void* req, void* c, unsigned int offset, int extra) {
    u8* inner = *(u8**)((u8*)req + 0x2c);
    unsigned int pos = *(unsigned int*)(inner + 0x28);
    unsigned int cap = *(unsigned int*)(inner + 0x1c);
    return NHTTPi_SocRecv(a, req, c, pos + offset, cap - offset, extra);
}

// NHTTPi_RecvBufN
int fn_80391180(void* a, void* req, void* c, unsigned int offset, int len, int flags) {
    u8* inner = *(u8**)((u8*)req + 0x2c);
    unsigned int cap = *(volatile unsigned int*)(inner + 0x1c);
    unsigned int pos;
    unsigned int at;
    int remain;
    if (cap <= offset) {
        return -0x3eb;
    }
    cap = *(volatile unsigned int*)(inner + 0x1c);
    pos = *(unsigned int*)(inner + 0x28);
    remain = (int)(cap - offset);
    at = pos + offset;
    if (len > remain) {
        len = remain;
    }
    return NHTTPi_SocRecv(a, req, c, at, len, flags);
}
