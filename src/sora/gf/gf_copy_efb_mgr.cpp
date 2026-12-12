#include <gf/gf_copyefb.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_display.h>
#include <gf/gf_draw.h>
#include <gf/gf_thumbnail.h>
#include <mt/mt_matrix.h>
#include <nw4r/ut/ut_Color.h>
#include <revolution/GX.h>
#include <revolution/OS.h>
#include <sr/sr_common.h>
#include <types.h>

namespace nw4r {
namespace g3d {
namespace G3DState {
const GXRenderModeObj* GetRenderModeObj();
}
} // namespace g3d
} // namespace nw4r

void gfThumbnail::drawSetup() {
    Matrix posMtx;
    nw4r::ut::Color white(255, 255, 255, 255);
    u16 width = gfFrameBuffer::getInstance()->m_efbWidth;
    u16 height = gfFrameBuffer::getInstance()->m_efbHeight;
    u16 halfWidth = width >> 1;
    int left = -halfWidth;
    u16 halfHeight = height >> 1;
    Mtx44 projMtx;
    C_MTXOrtho(projMtx, halfHeight, -halfHeight, left, halfWidth, 1.0f, 30000.0f);
    GXSetViewport(0.0f, 0.0f, width, height, 0.0f, 0.99999f);
    GXSetProjection(projMtx, GX_ORTHOGRAPHIC);
    GXSetScissor(0, 0, width, height);
    GXSetScissorBoxOffset(0, 0);
    posMtx._03 = left;
    posMtx._11 = -1.0f;
    posMtx._13 = halfHeight;
    GXLoadPosMtxImm(posMtx.mtx, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXSetZMode(TRUE, GX_ALWAYS, FALSE);
    gfDrawSetVtxPosColorTexPrimEnvironment();
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT1, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT1, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetClipMode(GX_CLIP_DISABLE);
    GXSetCullMode(GX_CULL_NONE);
    GXSetChanCtrl(GX_COLOR0A0, FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetChanMatColor(GX_COLOR0A0, white);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXInvalidateVtxCache();
    GXSetCoPlanar(FALSE);
    GXInvalidateTexAll();
    GXSetZTexture(GX_ZT_DISABLE, GX_TF_Z8, 0);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GXSetTevSwapModeTable(GX_TEV_SWAP0, GX_CH_RED, GX_CH_GREEN, GX_CH_BLUE, GX_CH_ALPHA);
    GXSetFogRangeAdj(FALSE, 0, NULL);
    GXSetColorUpdate(TRUE);
    GXSetAlphaUpdate(TRUE);
    GXSetZCompLoc(TRUE);
}

static gfCopyEFBMgr* lbl_805A0070;

extern "C" void fn_8002FDF4() {
    gfCopyEFBMgr* mgr = new (Heaps::SystemFW) gfCopyEFBMgr;
    if (mgr != NULL) {
        mgr->m_104 = false;
        mgr->m_108 = 200;
        mgr->m_copyEFBs[0].m_texBuffer = NULL;
        mgr->m_copyEFBs[0].m_isValid = false;
        mgr->m_copyEFBs[1].m_texBuffer = NULL;
        mgr->m_copyEFBs[1].m_isValid = false;
    }
    lbl_805A0070 = mgr;
}

gfCopyEFBMgr* gfCopyEFBMgr::getInstance() {
    return lbl_805A0070;
}

bool gfCopyEFBMgr::isValid(int index) {
    return m_copyEFBs[index].m_isValid;
}

GXTexObj* gfCopyEFBMgr::getCopyEFBTex(int index) {
    return &m_copyEFBs[index].m_gxTexObj;
}

void gfCopyEFBMgr::getEFB(int index) {
    gfCopyEFB* efb = &m_copyEFBs[index];
    if (efb->m_texBuffer != NULL) {
        GXSetTexCopySrc(0, 0, efb->m_width, efb->m_height);
        GXSetTexCopyDst(efb->m_width, efb->m_height, efb->m_format, FALSE);
        GXCopyTex(efb->m_texBuffer, FALSE);
        efb->m_isValid = true;
    }
}

void gfCopyEFBMgr::createCopyEFB(int index, HeapType heapType) {
    gfCopyEFB* efb = &m_copyEFBs[index];
    if (efb->m_texBuffer == NULL) {
        const GXRenderModeObj* mode = nw4r::g3d::G3DState::GetRenderModeObj();
        efb->m_width = mode->fbWidth;
        efb->m_height = mode->efbHeight;
        efb->m_format = GX_TF_RGB565;
        efb->m_texBufferSize = GXGetTexBufferSize(efb->m_width, efb->m_height, efb->m_format, FALSE, 0);
        efb->m_texBuffer = gfHeapManager::alloc(heapType, efb->m_texBufferSize);
        DCInvalidateRange(efb->m_texBuffer, efb->m_texBufferSize);
        GXInitTexObj(&efb->m_gxTexObj, efb->m_texBuffer, efb->m_width, efb->m_height, efb->m_format, GX_CLAMP, GX_CLAMP, FALSE);
        GXInitTexObjLOD(&efb->m_gxTexObj, GX_NEAR, GX_NEAR, 0.0f, 0.0f, 0.0f, FALSE, FALSE, GX_ANISO_1);
        efb->m_isValid = false;
    }
}
