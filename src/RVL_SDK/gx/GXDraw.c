// gx draw helpers: the stock sdk cylinder and sphere. Nothing in the game calls the cylinder, so the linker strips
// it, but it is compiled first: its constants come first in the unit's .sdata2 pool, which is what puts the
// int-to-float magic doubles ahead of 2*pi there. The sphere grabs the current vertex layout, swaps in a
// pos+nrm(+tex0) one, emits triangle strips per stack, then puts the layout back.
#include "revolution/gx.h"
#include "revolution/gx/GXRegs.h"

extern double sin(double);
extern double cos(double);
static inline f32 sinf(f32 x) { return (f32)sin(x); }
static inline f32 cosf(f32 x) { return (f32)cos(x); }

extern void GXGetVtxDesc(GXAttr attr, GXAttrType* type);
extern void GXGetVtxDescv(GXVtxDescList* list);
extern void GXGetVtxAttrFmtv(GXVtxFmt fmt, GXVtxAttrFmtList* list);
extern void GXSetVtxDescv(const GXVtxDescList* list);

// +1 for the terminator entry
static GXVtxDescList vcd[27];
static GXVtxAttrFmtList vat[27];

#define PI_F 3.1415927f

// GXDrawCylinder: the stock sdk cylinder, dead-stripped from the game (nothing calls it).
// BYTES: compiled ahead of GXDrawSphere, its constants (1.0f, pi, the int-to-float magics) are created first, which
// puts the magics ahead of 2*pi in .sdata2 as in the original; its own code and constants are stripped at link.
// HYPOTHESIS: body follows the sdk's GXDrawCylinder as the Melee decomp has it; no game bytes check it. The vertex
// state save/restore is written out as in GXDrawSphere below.
void GXDrawCylinder(u8 numEdges) {
    s32 i;
    f32 top;
    f32 bottom;
    f32 x[100];
    f32 y[100];
    f32 angle;

    top = 1.0f;
    bottom = -top;

    GXGetVtxDescv(vcd);
    GXGetVtxAttrFmtv(GX_VTXFMT3, vat);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_NRM, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT3, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT3, GX_VA_NRM, GX_NRM_XYZ, GX_F32, 0);

    for (i = 0; i <= numEdges; i++) {
        angle = (PI_F * (2.0f * i)) / numEdges;
        x[i] = cosf(angle);
        y[i] = sinf(angle);
    }

    // side
    GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT3, (numEdges + 1) * 2);
    for (i = 0; i <= numEdges; i++) {
        GX_WRITE_F32(x[i]);
        GX_WRITE_F32(y[i]);
        GX_WRITE_F32(bottom);
        GX_WRITE_F32(x[i]);
        GX_WRITE_F32(y[i]);
        GX_WRITE_F32(0.0f);
        GX_WRITE_F32(x[i]);
        GX_WRITE_F32(y[i]);
        GX_WRITE_F32(top);
        GX_WRITE_F32(x[i]);
        GX_WRITE_F32(y[i]);
        GX_WRITE_F32(0.0f);
    }

    // top cap
    GXBegin(GX_TRIANGLEFAN, GX_VTXFMT3, numEdges + 2);
    GX_WRITE_F32(0.0f);
    GX_WRITE_F32(0.0f);
    GX_WRITE_F32(top);
    GX_WRITE_F32(0.0f);
    GX_WRITE_F32(0.0f);
    GX_WRITE_F32(1.0f);
    for (i = 0; i <= numEdges; i++) {
        GX_WRITE_F32(x[i]);
        GX_WRITE_F32(-y[i]);
        GX_WRITE_F32(top);
        GX_WRITE_F32(0.0f);
        GX_WRITE_F32(0.0f);
        GX_WRITE_F32(1.0f);
    }

    // bottom cap
    GXBegin(GX_TRIANGLEFAN, GX_VTXFMT3, numEdges + 2);
    GX_WRITE_F32(0.0f);
    GX_WRITE_F32(0.0f);
    GX_WRITE_F32(bottom);
    GX_WRITE_F32(0.0f);
    GX_WRITE_F32(0.0f);
    GX_WRITE_F32(-1.0f);
    for (i = 0; i <= numEdges; i++) {
        GX_WRITE_F32(x[i]);
        GX_WRITE_F32(y[i]);
        GX_WRITE_F32(bottom);
        GX_WRITE_F32(0.0f);
        GX_WRITE_F32(0.0f);
        GX_WRITE_F32(-1.0f);
    }

    GXSetVtxDescv(vcd);
    GXSetVtxAttrFmtv(GX_VTXFMT3, vat);
}

void GXDrawSphere(u32 stacks, u32 sectors) {
    GXAttrType tex0, tex0_copy;
    f32 radius;
    f32 stackStep, sectorStep;
    f32 stackAngle, stackAngleNext;
    f32 now_xy, next_xy;
    f32 now_z, next_z;
    f32 sectorAngle;
    f32 cosv, sinv;
    int i, j;

    radius = 1.0f;
    stackStep = PI_F / stacks;
    sectorStep = 2 * PI_F / sectors;

    // texcoord on or off decides if we emit st
    GXGetVtxDesc(GX_VA_TEX0, &tex0);

    GXGetVtxDescv(vcd);
    GXGetVtxAttrFmtv(GX_VTXFMT3, vat);

    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_NRM, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT3, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT3, GX_VA_NRM, GX_NRM_XYZ, GX_F32, 0);

    if (tex0 != GX_NONE) {
        GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT3, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    }

    for (i = 0; i < (int)stacks; i++) {
        stackAngle = i * stackStep;
        stackAngleNext = stackAngle + stackStep;

        now_xy = radius * sinf(stackAngle);
        next_xy = radius * sinf(stackAngleNext);
        now_z = radius * cosf(stackAngle);
        next_z = radius * cosf(stackAngleNext);

        GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT3, (sectors + 1) * 2);
        {
            tex0_copy = tex0;

            for (j = 0; j <= (int)sectors; j++) {
                sectorAngle = j * sectorStep;
                cosv = cosf(sectorAngle);
                sinv = sinf(sectorAngle);

                // far ring vertex: position, normal, st
                GX_WRITE_F32(cosv * next_xy);
                GX_WRITE_F32(sinv * next_xy);
                GX_WRITE_F32(next_z);
                GX_WRITE_F32(cosv * next_xy / radius);
                GX_WRITE_F32(sinv * next_xy / radius);
                GX_WRITE_F32(next_z / radius);

                if (tex0_copy != GX_NONE) {
                    GX_WRITE_F32((f32)j / sectors);
                    GX_WRITE_F32((f32)(i + 1) / stacks);
                }

                // near ring vertex
                GX_WRITE_F32(cosv * now_xy);
                GX_WRITE_F32(sinv * now_xy);
                GX_WRITE_F32(now_z);
                GX_WRITE_F32(cosv * now_xy / radius);
                GX_WRITE_F32(sinv * now_xy / radius);
                GX_WRITE_F32(now_z / radius);

                if (tex0_copy != GX_NONE) {
                    GX_WRITE_F32((f32)j / sectors);
                    GX_WRITE_F32((f32)i / stacks);
                }
            }
        }
    }

    GXSetVtxDescv(vcd);
    GXSetVtxAttrFmtv(GX_VTXFMT3, vat);
}
