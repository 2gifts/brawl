#include <types.h>

// TODO: clean up, give variables real names
/* jj_80205474 */
typedef unsigned short u16;
typedef unsigned char u8;
typedef short s16;
typedef struct {
    u16 a;
    u16 b;
    s16* c;
    s16* d;
    s16* e;
} Q;

void fn_80205474(Q* p, u8* q) __attribute__((never_inline));

static inline u32 CXiConvertEndian_(u32 x) {
    return ((x & 0xFF000000) >> 24) | ((x & 0x00FF0000) >> 8) | ((x & 0x0000FF00) << 8) | ((x & 0x000000FF) << 24);
}

static u32 SearchLZ(Q* info, const u8* nextp, u32 remainSize, u16* offset, u32 maxLength);

static inline void LZSlide(Q* info, const u8* srcp, u32 n) {
    u32 i;

    for (i = 0; i < n; i++) {
        fn_80205474(info, (u8*)srcp++);
    }
}

static inline void LZInitTable(Q* info, void* work) {
    u16 i;

    info->c = (s16*)work;
    info->d = (s16*)((u32)work + 0x2000);
    info->e = (s16*)((u32)work + 0x2200);

    for (i = 0; i < 256; i++) {
        info->d[i] = -1;
        info->e[i] = -1;
    }
    info->a = 0;
    info->b = 0;
}

u32 CXCompressLZImpl(const u8* srcp, u32 size, u8* dstp, void* work, int exFormat) {
    u32 LZDstCount;
    u8 LZCompFlags;
    u8* LZCompFlagsp;
    u16 lastOffset;
    u32 lastLength;
    u8 i;
    u32 dstMax;
    Q info;
    const u32 MAX_LENGTH = exFormat ? (0xFFFF + 0xFF + 0xF + 3U) : (0xF + 3U);

    if (size < 0x1000000) {
        *(u32*)dstp = CXiConvertEndian_(size << 8 | 0x10 | (exFormat ? 1 : 0));
        dstp += 4;
        LZDstCount = 4;
    } else {
        *(u32*)dstp = CXiConvertEndian_(0x10 | (exFormat ? 1 : 0));
        *(u32*)(dstp + 4) = CXiConvertEndian_(size);
        dstp += 8;
        LZDstCount = 8;
    }
    dstMax = size;
    LZInitTable(&info, work);

    while (size > 0) {
        LZCompFlags = 0;
        LZCompFlagsp = dstp++;
        LZDstCount++;

        for (i = 0; i < 8; i++) {
            LZCompFlags <<= 1;
            if (size <= 0) {
                continue;
            }

            if ((lastLength = SearchLZ(&info, srcp, size, &lastOffset, MAX_LENGTH)) != 0) {
                u32 length;
                LZCompFlags |= 0x1;

                if (LZDstCount + 2 >= dstMax) {
                    return 0;
                }

                if (exFormat) {
                    if (lastLength >= 0xFF + 0xF + 3) {
                        length = (u32)(lastLength - 0xFF - 0xF - 3);
                        *dstp++ = (u8)(0x10 | (length >> 12));
                        *dstp++ = (u8)(length >> 4);
                        LZDstCount += 2;
                    } else if (lastLength >= 0xF + 2) {
                        length = (u32)(lastLength - 0xF - 2);
                        *dstp++ = (u8)(length >> 4);
                        LZDstCount += 1;
                    } else {
                        length = (u32)(lastLength - 1);
                    }
                } else {
                    length = (u32)(lastLength - 3);
                }

                *dstp++ = (u8)(length << 4 | (lastOffset - 1) >> 8);
                *dstp++ = (u8)((lastOffset - 1) & 0xff);
                LZDstCount += 2;
                LZSlide(&info, srcp, lastLength);
                srcp += lastLength;
                size -= lastLength;
            } else {
                if (LZDstCount + 1 >= dstMax) {
                    return 0;
                }
                LZSlide(&info, srcp, 1);
                *dstp++ = *srcp++;
                size--;
                LZDstCount++;
            }
        }
        *LZCompFlagsp = LZCompFlags;
    }

    i = 0;
    while ((LZDstCount + i) & 0x3) {
        *dstp++ = 0;
        i++;
    }

    return LZDstCount;
}

// HYPOTHESIS: SearchLZ of the CX SDK; Q is its LZCompInfo (a = windowPos, b = windowLen, c = offset table,
// d = byte table, e = end table).
static u32 SearchLZ(Q* info, const u8* nextp, u32 remainSize, u16* offset, u32 maxLength) {
    const u8* searchp;
    const u8* headp;
    const u8* searchHeadp;
    u16 maxOffset;
    u32 currLength = 2;
    u32 tmpLength;
    s32 w_offset;
    s16* const LZOffsetTable = info->c;
    const u16 windowPos = info->a;
    const u16 windowLen = info->b;

    if (remainSize < 3) {
        return 0;
    }

    w_offset = info->d[*nextp];

    while (w_offset != -1) {
        if (w_offset < windowPos) {
            searchp = nextp - windowPos + w_offset;
        } else {
            searchp = nextp - windowLen - windowPos + w_offset;
        }

        if (*(searchp + 1) != *(nextp + 1) || *(searchp + 2) != *(nextp + 2)) {
            w_offset = LZOffsetTable[w_offset];
            continue;
        }

        if (nextp - searchp < 2) {
            break;
        }
        tmpLength = 3;
        searchHeadp = searchp + 3;
        headp = nextp + 3;

        while (((u32)(headp - nextp) < remainSize) && (*headp == *searchHeadp)) {
            headp++;
            searchHeadp++;
            tmpLength++;

            if (tmpLength == maxLength) {
                break;
            }
        }

        if (tmpLength > currLength) {
            currLength = tmpLength;
            maxOffset = (u16)(nextp - searchp);
            if (currLength == maxLength) {
                break;
            }
        }
        w_offset = LZOffsetTable[w_offset];
    }

    if (currLength < 3) {
        return 0;
    }
    *offset = maxOffset;
    return currLength;
}

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
void fn_80205474(Q* p, u8* q) {
    u16 b;
    u16 a;
    u8 x;
    u16 v;
    s16* c;
    s16* t;
    s16* e;
    int i;
    s16 r;
    b = p->b;
    x = q[0];
    c = p->d;
    t = p->c;
    e = p->e;
    a = p->a;
    if (b == 0x1000) {
        i = q[-0x1000] * 2;
        r = t[*(s16*)((char*)c + i)];
        *(s16*)((char*)c + i) = r;
        if (r == -1) *(s16*)((char*)e + i) = -1;
        v = a;
    } else {
        v = b;
    }
    i = x * 2;
    r = *(s16*)((char*)e + i);
    if (r == -1) *(s16*)((char*)c + i) = v;
    else t[r] = v;
    *(s16*)((char*)e + i) = v;
    t[v] = -1;
    if (b == 0x1000) {
        p->a = (a + 1) % 0x1000;
    } else {
        p->b = p->b + 1;
    }
}

