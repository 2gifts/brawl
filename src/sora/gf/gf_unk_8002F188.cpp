#include <types.h>

// Clamps a converted colour channel to 0..255.
static inline int clampChannel(int value) {
    int low = value > 0 ? value : 0;
    return low < 255 ? low : 255;
}

// HYPOTHESIS: BT.601 limited-range conversion of one YUV pixel to RGB.
static inline void yuvToRgb(u8 y, u8 u, u8 v, u8* r, u8* g, u8* b) {
    int red = 1.164f * (y - 16.0f) + 1.596f * (v - 128.0f);
    int green = 1.164f * (y - 16.0f) - 0.391f * (u - 128.0f) - 0.813f * (v - 128.0f);
    int blue = 1.164f * (y - 16.0f) + 2.018f * (u - 128.0f);
    *r = clampChannel(red);
    *g = clampChannel(green);
    *b = clampChannel(blue);
}

// HYPOTHESIS: converts a 4x4 block of YUY2 pixels (rows `stride` bytes apart) into one 4x4 tile of an RGBA8 texture:
// the alpha and red bytes of the 16 pixels come first, the green and blue bytes 0x20 later.
extern "C" void fn_8002F188(int stride, const u8* src, u8* dst) {
    u8* greenBlue = dst + 0x20;
    int offset = 0;
    for (u32 row = 0; row < 4; row++) {
        const u8* pair = src + offset;
        for (int i = 0; i < 2; i++) {
            u8 r, g, b;
            yuvToRgb(pair[0], pair[1], pair[3], &r, &g, &b);
            dst[0] = 0xFF;
            dst[1] = r;
            greenBlue[0] = g;
            greenBlue[1] = b;
            yuvToRgb(pair[2], pair[1], pair[3], &r, &g, &b);
            dst[2] = 0xFF;
            dst[3] = r;
            greenBlue[2] = g;
            greenBlue[3] = b;
            pair += 4;
            dst += 4;
            greenBlue += 4;
        }
        offset += stride;
    }
}

// TODO: clean up, give variables real names
namespace jj_8002F4B4 {
extern "C" {
void* getInstance__13gfFrameBufferFv();
unsigned short* getCurrentDispBuffer__12gfXFBManagerFv(void*);
void* alloc__13gfHeapManagerFQ25Heaps8HeapTypeUl(int, unsigned long);
void fn_8002F188(int, const void*, void*);
void DCStoreRange(void*, unsigned int);
void GXInitTexObj(void*, void*, unsigned short, unsigned short, int, int, int, unsigned char);
void GXInitTexObjLOD(void*, int, int, int, int, int, float, float, float);
extern float lbl_805A1598;

// TODO: clean up, give variables real names
void fn_8002F4B4(int heap, void* texture, void** out) {
    unsigned short* src = getCurrentDispBuffer__12gfXFBManagerFv(getInstance__13gfFrameBufferFv());
    unsigned int* dst;
    void* buffer = alloc__13gfHeapManagerFQ25Heaps8HeapTypeUl(heap, 0x12C000);
    *out = buffer;
    dst = (unsigned int*)buffer;

    for (unsigned int y = 0; y < 120; ++y) {
        for (unsigned int x = 0; x < 160; ++x) {
            fn_8002F188(0x500, src + y * 0xA00 + x * 4, dst);
            dst += 16;
        }
    }

    DCStoreRange(buffer, 0x12C000);
    GXInitTexObj(texture, buffer, 640, 480, 6, 0, 0, 0);
    GXInitTexObjLOD(texture, 1, 1, 0, 0, 0,
                lbl_805A1598, lbl_805A1598, lbl_805A1598);
}
}
}

