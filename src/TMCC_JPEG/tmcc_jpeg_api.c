#include <types.h>

const char lbl_8040DB88[] = "<< RVL_SDK - MWM_TMC_JPEG070302 \trelease build: Mar  2 2007 20:52:19 (0x4199_60831) >>";
const char* lbl_8059EE50 = lbl_8040DB88;

// TODO: clean up, give variables real names
/* jj_80260730 */
typedef struct {
    void *obj;
    unsigned char type;
    char pad[3];
    unsigned int size;
    char pad2[16];
    unsigned char mode;
    unsigned char depth;
    char pad3[2];
} Config;
typedef struct {
    char pad[8];
    int type;
    char pad2[0x24];
    unsigned short width, height;
    char pad3[0x14];
    int a, b;
    char rest[0x6ac];
} State;
typedef struct { unsigned int width, height, size; } Result;
extern int fn_80264074(unsigned int *, unsigned int *, void *, Config *);
extern int fn_802642F0(State *, void *, Config *);
extern int fn_80262218(State *, void *, Config *);


// HYPOTHESIS: encoder config and state layouts as the code touches them.
typedef struct {
    void* obj;                // 0x0
    int type;                 // 0x4
    unsigned short width;     // 0x8
    unsigned short height;    // 0xA
    unsigned char fmt;        // 0xC
    unsigned char pad0D;
    unsigned short pad0E;
    unsigned char flag;       // 0x10
    char pad11[3];
    int arg;                  // 0x14
    int arg2;                 // 0x18
    char pad1C[0x80];
    unsigned int quality;     // 0x9C
} EncConfig;
typedef struct {
    char pad[0x10];
    unsigned int outSize;     // 0x10
    unsigned int outExtra;    // 0x14
    char rest[0x6e4];
} EncState;
extern void OSRegisterVersion(const char* version);
extern int fn_8026B3D8(EncState*, void*, void*, EncConfig*);
extern int fn_8026B544(EncState*, int, void*);
extern int fn_8026CAE0(EncState*, void*, EncConfig*);

extern int fn_80262444(State*, int, void*);
extern void TMCC_JPEGDEC_fillerBlankTileRGB565(State*);
extern void fn_80267874(State*);


#pragma use_lmw_stmw on
int TMCCJPEGEncGetQFactor(void* obj, void* data, int width, int height, int type, int arg2, unsigned int* outSize, unsigned int* outExtra) {
    EncConfig cfg;
    EncState state;
    int r;
    int v;

    *outSize = 0;
    *outExtra = 0;
    if (width > 0xFFFF || width <= 0 || height > 0xFFFF || height <= 0) {
        v = -1;
    } else if (type != 4 && type != 6) {
        v = -4;
    } else {
        v = 0;
    }
    if (v < 0) {
        return v;
    }
    cfg.width = width;
    cfg.height = height;
    cfg.fmt = 2;
    cfg.flag = 1;
    cfg.arg = 0;
    cfg.pad0E = 0;
    cfg.type = type;
    cfg.obj = obj;
    cfg.quality = 0;
    cfg.arg2 = arg2;
    r = fn_8026CAE0(&state, data, &cfg);
    if (r < 0) {
        return r;
    }
    cfg.arg = r;
    cfg.obj = obj;
    cfg.quality = 0x400;
    if (cfg.quality >= 0x5B4) {
        return -0x90;
    }
    r = fn_8026B3D8(&state, (char*)obj + 0x164C, data, &cfg);
    if (r < 0) {
        return r;
    }
    do {
        v = fn_8026B544(&state, r, data);
        if (v < 0) {
            if (v != -3) {
                return v;
            }
            break;
        }
    } while (v > 0);
    *outExtra = state.outExtra;
    *outSize = state.outSize;
    return 0;
}

int TMCCJPEGEncEncode(void* obj, void* data, int width, int height, int type, int arg, void* buf, unsigned int quality, int* outSize) {
    EncConfig cfg;
    EncState state;
    int r;
    int v;

    OSRegisterVersion(lbl_8059EE50);
    *outSize = 0;
    cfg.flag = 1;
    if (width > 0xFFFF || width <= 0 || height > 0xFFFF || height <= 0) {
        v = -1;
    } else if (quality < 0x25F) {
        v = -3;
    } else if (type != 4 && type != 6) {
        v = -4;
    } else {
        v = 0;
    }
    if (v < 0) {
        return v;
    }
    cfg.width = width;
    cfg.height = height;
    cfg.fmt = 2;
    cfg.flag = 1;
    cfg.arg = arg;
    cfg.pad0E = 0;
    cfg.type = type;
    cfg.obj = obj;
    cfg.quality = quality;
    r = fn_8026B3D8(&state, buf, data, &cfg);
    if (r < 0) {
        return r;
    }
    do {
        v = fn_8026B544(&state, r, data);
        if (v < 0) {
            *outSize = state.outSize;
            return v;
        }
    } while (v > 0);
    *outSize = state.outSize;
    return 0;
}

#pragma use_lmw_stmw reset
// TODO: clean up, give variables real names
int fn_80260730(void *obj, void *data, unsigned int size, unsigned char type, unsigned char depth, unsigned int mode, Result *out) {
    unsigned int offset, length;
    Config cfg;
    State state;
    int r, n;
    out->width = 0;
    out->height = 0;
    out->size = 0;
    cfg.depth = depth;
    cfg.type = type;
    cfg.obj = obj;
    cfg.size = size;
    if (mode == 1) {
        cfg.mode = 1;
        r = fn_80264074(&offset, &length, data, &cfg);
        if (r < 0) {
            if (r == -0x45 || r == -2) return -0xa0;
            return r;
        }
        if (offset + length > size) return -0xa0;
        r = fn_802642F0(&state, (char *)data + offset, &cfg);
        if (r < 0) {
            n = -0xa0;
            if (r != -0x45) n = r;
            return n;
        }
    } else if (mode == 0) {
        cfg.mode = 0;
        r = fn_80262218(&state, data, &cfg);
        if (r < 0) return r;
    } else return -1;
    out->width = state.width;
    out->height = state.height;
    switch (state.type) {
    case 4: n = state.b * (state.a * 2); break;
    case 6: n = state.b * (state.a * 4); break;
    case 5:
    default: n = 0; break;
    }
    out->size = n;
    return 0;
}

#pragma use_lmw_stmw on
// HYPOTHESIS: the decode entry (TMCCJPEGDecDecode); other files call it under this name.
int fn_802608BC(void* obj, void* data, unsigned int size, void* out, unsigned int outSize, unsigned char type, unsigned char depth, unsigned int mode) {
    unsigned int offset, length;
    Config cfg;
    State state;
    int r, n;

    OSRegisterVersion(lbl_8059EE50);
    cfg.depth = depth;
    cfg.type = type;
    cfg.obj = obj;
    cfg.size = size;
    if (mode == 1) {
        cfg.mode = 1;
        r = fn_80264074(&offset, &length, data, &cfg);
        if (r < 0) {
            if (r == -0x45 || r == -2) return -0xa0;
            return r;
        }
        if (length > size) return -0xa0;
        r = fn_802642F0(&state, (char*)data + offset, &cfg);
        if (r < 0) {
            n = -0xa0;
            if (r != -0x45) n = r;
            return n;
        }
    } else if (mode == 0) {
        cfg.mode = 0;
        r = fn_80262218(&state, data, &cfg);
        if (r < 0) return r;
    } else return -1;
    switch (state.type) {
    case 4: n = state.b * (state.a * 2); break;
    case 6: n = state.b * (state.a * 4); break;
    case 5:
    default: n = 0; break;
    }
    if (n > outSize) return -0x90;
    do {
        n = fn_80262444(&state, r, out);
        if (n < 0) return n;
    } while (n > 0);
    switch (state.type) {
    case 4: TMCC_JPEGDEC_fillerBlankTileRGB565(&state); break;
    case 6: fn_80267874(&state); break;
    case 5:
    default: break;
    }
    return 0;
}

#pragma use_lmw_stmw reset
