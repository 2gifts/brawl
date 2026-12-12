#include <revolution/GX.h>
#include <revolution/OS.h>
#include <types.h>

int RFLiGetMaxMaskRsl(int size) {
    switch (size) {
    case 0x40:
    case 0x60:
        return 0x40;
    case 0x80:
    case 0xE0:
        return 0x80;
    case 0x100:
    case 0x1E0:
        return 0x100;
    default:
        return 0x40;
    }
}

u32 RFLiGetMaskBufSize(u32 flags) {
    u32 size = 0;
    if (flags & 0x20) {
        size = 0x800;
    }
    if (flags & 0x40) {
        size += 0x2000;
    }
    if (flags & 0x80) {
        size += 0x8000;
    }
    if (flags & 0x100) {
        size += 0x20000;
    }
    return size;
}

// TODO: clean up, give variables real names
/* jj_803D3D3C */

typedef struct {
    unsigned int unk0, flags4, flags8;
    unsigned short unkC, flagsE, flags10;
} Settings;

typedef struct {
    float x, y, z, w, h;
    int mode;
    unsigned int padding[2];
    GXTexObj texture;
} DrawItem;

extern const GXColor lbl_8041AEA0[];
extern const GXColor lbl_8041AE68[];
extern const unsigned char lbl_805A4A30, lbl_805A4A31, lbl_805A4A32, lbl_805A4A33;

void RFLiSetup2DCameraAndParam(void);
void RFLiDrawQuad(float, float, float, float, float, int);
void RFLiSetTev4Mouth(unsigned int);
void RFLiSetTev4Eye(unsigned int, unsigned int);

#define SETUP() \
    GXSetNumTevStages(1); \
    GXSetTevSwapMode(0, 0, 0); \
    GXSetTevOrder(0, 0, 0, 4); \
    GXSetTevColorIn(0, 15, 15, 15, 2); \
    GXSetTevAlphaIn(0, 7, 7, 7, 4); \
    GXSetTevColorOp(0, 0, 0, 0, 1, 0); \
    GXSetTevAlphaOp(0, 0, 0, 0, 1, 0)

#define DRAW(i) \
    GXLoadTexObj(&items[i].texture, 0); \
    RFLiDrawQuad(items[i].x, items[i].y, items[i].z, \
                items[i].w, items[i].h, items[i].mode)

// TODO: clean up, give variables real names
// HYPOTHESIS: the base color comes from an inline helper; its temporary is placed below the call temporaries.
static inline GXColor RFLiMakeBaseColor(void) {
    GXColor c;
    c.r = lbl_805A4A30;
    c.g = lbl_805A4A31;
    c.b = lbl_805A4A32;
    c.a = lbl_805A4A33;
    return c;
}

void fn_803D3D3C(void *arg0, Settings *settings, DrawItem *items, int size)
{
    float viewport[6];
    GXColor base;
    unsigned int index0, index1, index2, index3;

    GXInvalidateTexAll();
    GXGetViewportv(viewport);
    RFLiSetup2DCameraAndParam();
    GXSetTevDirect(0);
    GXSetTevDirect(1);
    GXSetTevDirect(2);
    GXSetBlendMode(1, 7, 6, 15);
    GXSetColorUpdate(1);
    index0 = (settings->flags10 >> 9) & 7;
    SETUP();
    GXSetTevColor(GX_TEVREG0, lbl_8041AEA0[index0]);
    DRAW(5);
    DRAW(6);
    RFLiSetTev4Mouth((settings->flagsE >> 9) & 3);
    DRAW(4);
    index1 = (settings->flags8 >> 24) & 7;
    SETUP();
    GXSetTevColor(GX_TEVREG0, lbl_8041AE68[index1]);
    DRAW(2);
    DRAW(3);
    RFLiSetTev4Eye((settings->flags4 >> 23) & 7, settings->flags4 >> 26);
    DRAW(0);
    DRAW(1);
    SETUP();
    base = RFLiMakeBaseColor();
    GXSetTevColor(GX_TEVREG0, base);
    DRAW(7);
    GXSetColorUpdate(0);
    GXCopyTex(arg0, 1);
    GXPixModeSync();
    GXSetBlendMode(1, 7, 1, 15);
    index2 = (settings->flags10 >> 9) & 7;
    SETUP();
    GXSetTevColor(GX_TEVREG0, lbl_8041AEA0[index2]);
    DRAW(5);
    DRAW(6);
    RFLiSetTev4Mouth((settings->flagsE >> 9) & 3);
    DRAW(4);
    index3 = (settings->flags8 >> 24) & 7;
    SETUP();
    GXSetTevColor(GX_TEVREG0, lbl_8041AE68[index3]);
    DRAW(2);
    DRAW(3);
    RFLiSetTev4Eye((settings->flags4 >> 23) & 7, settings->flags4 >> 26);
    DRAW(0);
    DRAW(1);
    SETUP();
    GXSetTevColor(GX_TEVREG0, base);
    DRAW(7);
    GXSetColorUpdate(1);
    GXDrawDone();
    DCInvalidateRange(arg0, size * size * 2);
    GXCopyTex(arg0, 1);
    GXPixModeSync();
    GXSetViewport(viewport[0], viewport[1], viewport[2], viewport[3], viewport[4], viewport[5]);
}

#include <RVLFaceLib/RFL_MiddleDatabase.h>
#include <RVLFaceLib/RFLi_Model.h>
#include <RVLFaceLib/RFLi_NANDLoader.h>
#include <RVLFaceLib/RFLi_System.h>
#include <RVLFaceLib/RFLi_Texture.h>
extern void* memcpy(void*, const void*, unsigned long);

void RFLiInitTexRes(GXTexObj* texObj, RFLiPartsShpTex part, u16 file, void* buffer) {
    u32 texSize;
    RFLiTexture* tex;

    tex = (RFLiTexture*)RFLiAlloc32(RFLiGetShpTexSize(part, file));
    RFLiLoadShpTexture(part, file, tex);

    switch (part) {
    case RFLiPartsShpTex_Face:
        texSize = tex->height * tex->width * 2;
        break;
    case RFLiPartsShpTex_Cap:
    case RFLiPartsShpTex_Noseline:
        texSize = tex->height * tex->width / 2;
        break;
    case RFLiPartsShpTex_Glass:
        texSize = tex->height * tex->width;
        break;
    }

    memcpy(buffer, RFLiGetTexImage(tex), texSize);
    GXInitTexObj(texObj, buffer, tex->width, tex->height, tex->format, tex->wrapS, tex->wrapT, 0);
    GXInitTexObjLOD(texObj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, 0, 0, GX_ANISO_1);
    RFLiFree(tex);
}

// HYPOTHESIS: parameter names; the first argument is the texture-copy format.
void RFLiSetupCopyTex(GXTexFmt fmt, u16 width, u16 height, void* buffer, const GXColor* clearColor) {
    GXColor fogColor = {0, 0, 0, 0};
    GXColor clear;

    GXSetFog(GX_FOG_NONE, fogColor, 1.0f, 1.0f, 0.0f, 0.0f);
    GXSetColorUpdate(1);
    GXSetAlphaUpdate(1);
    GXSetDstAlpha(0, 0);
    GXSetZMode(1, GX_LEQUAL, 1);
    GXSetPixelFmt(GX_PF_RGBA6_Z24, GX_ZC_LINEAR);
    GXSetCopyFilter(0, NULL, 0, NULL);
    GXSetCopyClamp(3);
    GXSetTexCopySrc(0, 0, width, height);
    GXSetTexCopyDst(width, height, fmt, 0);
    clear = *clearColor;
    GXSetCopyClear(clear, 0xFFFFFF);
    DCInvalidateRange(buffer, height * (width * 2));
    GXCopyTex(buffer, 1);
    GXPixModeSync();
}

#include <revolution/MTX.h>

void RFLiSetup2DCameraAndParam(void) {
    Mtx44 proj;
    C_MTXOrtho(proj, 0.0f, 448.0f, 0.0f, 608.0f, 0.0f, 1.0f);
    GXSetProjection(proj, GX_ORTHOGRAPHIC);
    GXSetViewport(0.0f, 0.0f, 608.0f, 448.0f, 0.0f, 1.0f);
    GXSetZScaleOffset(1.0f, 0.0f);
    GXSetCullMode(GX_CULL_BACK);
    GXSetZMode(0, GX_LEQUAL, 0);
    GXSetZCompLoc(0);
    GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_OR, GX_NEVER, 0);
    GXSetAlphaUpdate(1);
    GXSetDither(0);
    GXClearVtxDesc();
    GXInvalidateVtxCache();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XY, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_S16, 8);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, 0, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, 60, 0, 125);
    GXSetTevSwapModeTable(GX_TEV_SWAP0, GX_CH_RED, GX_CH_GREEN, GX_CH_BLUE, GX_CH_ALPHA);
    GXSetTevSwapModeTable(GX_TEV_SWAP1, GX_CH_RED, GX_CH_RED, GX_CH_RED, GX_CH_ALPHA);
    GXSetTevSwapModeTable(GX_TEV_SWAP2, GX_CH_GREEN, GX_CH_GREEN, GX_CH_GREEN, GX_CH_ALPHA);
    GXSetTevSwapModeTable(GX_TEV_SWAP3, GX_CH_BLUE, GX_CH_BLUE, GX_CH_BLUE, GX_CH_ALPHA);
}

// HYPOTHESIS: 0.88961464f is shared with an earlier function of this unit that is not decompiled yet,
// so it is referenced by its label to keep the literal pool in the original order.
extern const f32 lbl_805A4A5C;

// HYPOTHESIS: parameter names; flip selects which half of the quad the texture covers.
void RFLiDrawQuad(f32 x, f32 y, f32 width, f32 height, f32 rotZ, int flip) {
    Mtx rot;
    Mtx m;
    f32 left;
    s16 s0;
    s16 s1;

    PSMTXIdentity(m);
    PSMTXScaleApply(m, m, width, height, 1.0f);
    PSMTXRotRad(rot, 0.01745329238474369f * rotZ, 'z');
    PSMTXConcat(rot, m, m);
    PSMTXScaleApply(m, m, lbl_805A4A5C, 0.927667498588562f, 1.0f);
    PSMTXTransApply(m, m, x, y, 0.0f);
    GXLoadPosMtxImm(m, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);

    switch (flip) {
    case 0:
        left = -0.5f;
        s0 = 0x100;
        s1 = 0;
        break;
    case 2:
        left = -1.0f;
        s0 = 0x100;
        s1 = 0;
        break;
    case 1:
        left = 0.0f;
        s0 = 0;
        s1 = 0x100;
        break;
    }

    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition2f32(1.0 + left, -0.5f);
    GXColor1u32(0xFF);
    GXTexCoord2s16(s0, 0);
    GXPosition2f32(1.0 + left, 0.5f);
    GXColor1u32(0xFF);
    GXTexCoord2s16(s0, 0x100);
    GXPosition2f32(left, 0.5f);
    GXColor1u32(0xFF);
    GXTexCoord2s16(s1, 0x100);
    GXPosition2f32(left, -0.5f);
    GXColor1u32(0xFF);
    GXTexCoord2s16(s1, 0);
    GXEnd();
}

// HYPOTHESIS: mouth color tables, one GXColor per mouth color index.
extern const GXColor lbl_8041AE88[];
extern const GXColor lbl_8041AE94[];

void RFLiSetTev4Mouth(unsigned int color) {
    GXSetNumTevStages(3);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP1, GX_TEV_SWAP1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, 15, 2, 8, 15);
    GXSetTevAlphaIn(GX_TEVSTAGE0, 7, 7, 7, 4);
    GXSetTevColorOp(GX_TEVSTAGE0, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(GX_TEVSTAGE0, 0, 0, 0, 1, 0);
    GXSetTevSwapMode(GX_TEVSTAGE1, 3, 2);
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE1, 15, 4, 8, 0);
    GXSetTevAlphaIn(GX_TEVSTAGE1, 7, 7, 7, 0);
    GXSetTevColorOp(GX_TEVSTAGE1, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(GX_TEVSTAGE1, 0, 0, 0, 1, 0);
    GXSetTevSwapMode(GX_TEVSTAGE2, 2, 3);
    GXSetTevOrder(GX_TEVSTAGE2, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE2, 15, 12, 8, 0);
    GXSetTevAlphaIn(GX_TEVSTAGE2, 7, 7, 7, 0);
    GXSetTevColorOp(GX_TEVSTAGE2, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(GX_TEVSTAGE2, 0, 0, 0, 1, 0);
    GXSetTevColor(GX_TEVREG0, lbl_8041AE88[color]);
    GXSetTevColor(GX_TEVREG1, lbl_8041AE94[color]);
}

// HYPOTHESIS: eye color table and the bytes of the three fixed eye colors.
extern const GXColor lbl_8041AE50[];
extern const unsigned char lbl_805A4A50, lbl_805A4A51, lbl_805A4A52, lbl_805A4A53;
extern const unsigned char lbl_805A4A54, lbl_805A4A55, lbl_805A4A56, lbl_805A4A57;
extern const unsigned char lbl_805A4A58, lbl_805A4A59, lbl_805A4A5A, lbl_805A4A5B;

void RFLiSetTev4Eye(unsigned int color, unsigned int type) {
    GXColor col;

    GXSetNumTevStages(3);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP1, GX_TEV_SWAP1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, 15, 2, 8, 15);
    GXSetTevAlphaIn(GX_TEVSTAGE0, 7, 7, 7, 4);
    GXSetTevColorOp(GX_TEVSTAGE0, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(GX_TEVSTAGE0, 0, 0, 0, 1, 0);
    GXSetTevSwapMode(GX_TEVSTAGE1, GX_TEV_SWAP3, GX_TEV_SWAP3);
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE1, 15, 4, 8, 0);
    GXSetTevAlphaIn(GX_TEVSTAGE1, 7, 7, 7, 0);
    GXSetTevColorOp(GX_TEVSTAGE1, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(GX_TEVSTAGE1, 0, 0, 0, 1, 0);
    GXSetTevSwapMode(GX_TEVSTAGE2, GX_TEV_SWAP2, GX_TEV_SWAP2);
    GXSetTevOrder(GX_TEVSTAGE2, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE2, 15, 12, 8, 0);
    GXSetTevAlphaIn(GX_TEVSTAGE2, 7, 7, 7, 0);
    GXSetTevColorOp(GX_TEVSTAGE2, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(GX_TEVSTAGE2, 0, 0, 0, 1, 0);

    switch (type) {
    case 9:
        col.r = lbl_805A4A50;
        col.g = lbl_805A4A51;
        col.b = lbl_805A4A52;
        col.a = lbl_805A4A53;
        break;
    case 20:
        col.r = lbl_805A4A54;
        col.g = lbl_805A4A55;
        col.b = lbl_805A4A56;
        col.a = lbl_805A4A57;
        break;
    default:
        col.r = lbl_805A4A58;
        col.g = lbl_805A4A59;
        col.b = lbl_805A4A5A;
        col.a = lbl_805A4A5B;
        break;
    }
    GXSetTevColor(GX_TEVREG0, col);
    GXSetTevColor(GX_TEVREG1, lbl_8041AE50[color]);
}
