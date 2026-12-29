#define MV_PLAYER_OPENED_T u8
#define MV_PLAYER_PAUSE_T s8
#define G3D_OBJ_TYPEOBJ_EQ
#include <mv/mv_THPPlayer.h>
#include <mv/mv_THPVideoDecode.h>
#include <mv/mv_THPRead.h>
#include <mv/mv_THPAudioDecode.h>
#include <nw4r/ut/ut_LockedCache.h>
#include <revolution/AX/AXAux.h>
#include <revolution/AX/AXOut.h>
#include <mv/mv_movie_player.h>
#include <revolution/DVD/dvdfs.h>
#include <revolution/OS/OSInterrupt.h>
#include <revolution/OS/OSTime.h>
#include <types.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_task.h>
#include <string.h>
#include <revolution/OS/OSError.h>
#include <nw4r/snd/snd_AxManager.h>
#include <nw4r/g3d/g3d_obj.h>
#include <nw4r/g3d/g3d_scnmdl.h>
#include <nw4r/g3d/g3d_resmdl.h>
#include <nw4r/g3d/g3d_resmat.h>
#include <GX.h>

// HYPOTHESIS: the last word of the audio record is the number of tracks.
struct MovieAudioInfo {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u32 unkC;
};

extern "C" void fn_8007C9DC();
void AttachTevToMat(nw4r::g3d::ScnMdl* model, u32 matId); // 0x8007F640 (map name)
extern "C" void GXInitTexObjData(GXTexObj* obj, void* image);

void SetCurrentFrameTexture(nw4r::g3d::ScnMdl* model, u32 matId, void* yBuffer, void* uBuffer, void* vBuffer, int width,
                            int height);

// The THP player fills these two records before opening the streams.
int sMovieVideoInfo[4] __attribute__((aligned(8))) = { 0 };
MovieAudioInfo sMovieAudioInfo __attribute__((aligned(8)));
char sMoviePath[0x20] __attribute__((aligned(8))) = { 0 };
// HYPOTHESIS: the two files that read the last frame.
DVDFileInfo sMovieLastFrameFiles[2] __attribute__((aligned(8)));
// HYPOTHESIS: the Y, U and V textures of the frame that is shown.
GXTexObj sMovieTextureY;
GXTexObj sMovieTextureU;
GXTexObj sMovieTextureV;

extern "C" void MIXUpdateSettings();

int sMovieDrawWidth = 640;
int sMovieDrawHeight = 480;

int sMoviePlayerCount;
s32 sMovieFileOpen;
void* sMoviePlayerMemory;
THPReadWork* sMovieReadWork;
THPVideoDecWork* sMovieVideoDecWork;
THPAudioDecWork* sMovieAudioDecWork;
void* sMoviePlayerWork;
u32* sMovieLastFrameBuffer;
AXOutCallback sMoviePreviousAudioCallback;
u32 sMovieAudioTrack;
s32 sMovieTotalFrames;
s32 sMovieLastDrawnFrame;
u32 sMovieRepeatedFrames;
s32 sMoviePrepareArg;
u8 sMovieAutoPlay;
u8 sMovieLoadLastFrame;
u8 sMovieReady;
u8 sMovieLastFrameFileOpen[2] __attribute__((aligned(2)));
s8 sMoviePaused;
nw4r::g3d::ScnMdl* sMovieModel;
s32 sMovieMaterialId;
s32 sMovieTexturesReady;
mvMoviePlayer* sMovieInstance;
movieOpen* sMovieOpenTask;

extern "C" void MIXInit();
extern "C" s32 fn_8007E3A4();
extern "C" void fn_8007E3C8();
void CallbackTHPAudioFrame();
extern "C" void freeMovieBuffer__9movieOpenFv();

mvMoviePlayer::mvMoviePlayer() {
    int count = sMoviePlayerCount;
    sMovieInstance = this;
    sMoviePlayerCount = count + 1;
    MIXInit();
    sMoviePreviousAudioCallback = AXRegisterCallback(CallbackTHPAudioFrame);
    AXRegisterAuxACallback(NULL, NULL);

    sMovieReadWork = static_cast<THPReadWork*>(gfHeapManager::alloc(Heaps::MenuInstance, GetSizeTHPReadWork()));
    SetTHPReadWork(sMovieReadWork);
    sMovieVideoDecWork = static_cast<THPVideoDecWork*>(gfHeapManager::alloc(Heaps::MenuInstance, fn_8007E3A4()));
    SetTHPVideoDecWork(sMovieVideoDecWork);
    sMovieAudioDecWork = static_cast<THPAudioDecWork*>(gfHeapManager::alloc(Heaps::MenuInstance, GetSizeTHPAudioDecWork()));
    SetTHPAudioDecWork(sMovieAudioDecWork);
    sMoviePlayerWork = gfHeapManager::alloc(Heaps::MenuInstance, GetSizeTHPPlayerWork());
    SetTHPPlayerWork(sMoviePlayerWork);
    nw4r::ut::LC::Disable();
    THPPlayerInit();
    sMovieLastFrameFileOpen[1] = 0;
    sMovieLastFrameFileOpen[0] = 0;
    sMoviePaused = 0;
    sMovieReady = 0;
}

mvMoviePlayer::~mvMoviePlayer() {
    if (sMovieOpenTask) {
        sMovieOpenTask->exit();
        sMovieOpenTask = NULL;
    }
    if (sMovieFileOpen) {
        fn_8007C9DC();
        THPPlayerClose();
        sMovieFileOpen = 0;
    }
    FreeTHPReadWork();
    fn_8007E3C8();
    FreeTHPAudioDecWork();
    FreeTHPPlayerWork();
    if (sMoviePlayerMemory) {
        gfHeapManager::free(sMoviePlayerMemory);
        sMoviePlayerMemory = NULL;
    }
    if (sMovieReadWork) {
        gfHeapManager::free(sMovieReadWork);
        sMovieReadWork = NULL;
    }
    if (sMovieVideoDecWork) {
        gfHeapManager::free(sMovieVideoDecWork);
        sMovieVideoDecWork = NULL;
    }
    if (sMovieAudioDecWork) {
        gfHeapManager::free(sMovieAudioDecWork);
        sMovieAudioDecWork = NULL;
    }
    if (sMoviePlayerWork) {
        gfHeapManager::free(sMoviePlayerWork);
        sMoviePlayerWork = NULL;
    }
    if (sMovieLastFrameBuffer) {
        gfHeapManager::free(sMovieLastFrameBuffer);
        sMovieLastFrameBuffer = NULL;
    }
    freeMovieBuffer__9movieOpenFv();

    u8* open;
    DVDFileInfo* file;
    int i = 0;
    open = sMovieLastFrameFileOpen;
    file = sMovieLastFrameFiles;
    for (; i < 2; ++i, ++file, ++open) {
        if (*open) {
            DVDClose(file);
            *open = 0;
        }
    }

    nw4r::ut::LC::Enable();
    sMoviePlayerCount--;
    AXRegisterCallback(sMoviePreviousAudioCallback);
    sMoviePreviousAudioCallback = NULL;
    sMovieModel = NULL;
    sMovieInstance = NULL;
}

// HYPOTHESIS: the meaning of the three numbers.
void mvMoviePlayer::openMovie(const char* path, int prepareArg, int loadLast, int autoPlay) {
    strcpy(sMoviePath, path);
    if (sMovieFileOpen != 0) {
        fn_8007C9DC();
        THPPlayerClose();
        gfHeapManager::free(sMoviePlayerMemory);
        sMoviePlayerMemory = NULL;
        sMovieFileOpen = 0;
    }
    sMoviePaused = 0;
    if (!THPPlayerOpen(path, 0)) {
        OSPanic("mv_movie_player.cpp", 0xD6, "Failed to open the THP file\n");
    }
    sMoviePrepareArg = prepareArg;
    sMovieAutoPlay = autoPlay;
    sMovieLoadLastFrame = loadLast;
    sMovieReady = 0;
    sMovieFileOpen = 1;
    sMovieLastDrawnFrame = 0;
    sMovieRepeatedFrames = 0;
    sMovieOpenTask = new (Heaps::MenuInstance) movieOpen("movieOpen");
}

u8 mvMoviePlayer::isOpened() {
    return sMovieFileOpen ? sMovieReady : 0;
}

void mvMoviePlayer::loadLastFrameInfo() {
    if (sMovieFileOpen != 0) {
        DVDOpen(sMoviePath, &sMovieLastFrameFiles[0]);
        DVDReadAsyncPrio(&sMovieLastFrameFiles[0], sMovieLastFrameBuffer, 0x20, g_thpObject.unk64, 0, 2);
        sMovieLastFrameFileOpen[0] = 1;
    }
}

bool mvMoviePlayer::isLoadedLastFrameInfo() {
    if (sMovieLastFrameFileOpen[0] != 0 && DVDGetCommandBlockStatus((DVDCommandBlock*)&sMovieLastFrameFiles[0]) == 0) {
        return true;
    }
    return false;
}

void mvMoviePlayer::closeLastFrameInfo() {
    if (sMovieLastFrameFileOpen[0] != 0) {
        DVDClose(&sMovieLastFrameFiles[0]);
        sMovieLastFrameFileOpen[0] = 0;
    }
}

void mvMoviePlayer::loadLastFrame() {
    if (sMovieFileOpen != 0) {
        DVDFileInfo* work = sMovieLastFrameFiles;
        int size = sMovieLastFrameBuffer[1];
        DVDOpen(sMoviePath, &work[1]);
        DVDReadAsyncPrio(&work[1], sMovieLastFrameBuffer, size, g_thpObject.unk68, 0, 2);
        sMovieLastFrameFileOpen[1] = 1;
    }
}

bool mvMoviePlayer::isLoadedLastFrame() {
    if (sMovieLastFrameFileOpen[1] != 0) {
        if (DVDGetCommandBlockStatus((DVDCommandBlock*)&sMovieLastFrameFiles[1]) == 0) {
            return true;
        }
    }
    return false;
}

void mvMoviePlayer::closeLastFrame() {
    if (sMovieLastFrameFileOpen[1] != 0) {
        DVDClose(&sMovieLastFrameFiles[1]);
        sMovieLastFrameFileOpen[1] = 0;
    }
}

void mvMoviePlayer::getVideoSize(int* width, int* height) {
    *width = sMovieVideoInfo[0];
    *height = sMovieVideoInfo[1];
}

int mvMoviePlayer::getVideoState() {
    return THPPlayerGetState();
}

int mvMoviePlayer::getTotalFrame() {
    return sMovieTotalFrames;
}

int mvMoviePlayer::drawFrame(int x, int y, int width, int height) {
    int result = -1;
    int state;
    unsigned int sum;
    THPTextureSet* frame;

    if (sMovieFileOpen != 0) {
        state = THPPlayerGetState();
        if (state == 5) {
            fn_8007C9DC();
            THPPlayerClose();
            sMovieFileOpen = 0;
            return sMovieTotalFrames - 1;
        }
        if (state == 3) {
            return sMovieTotalFrames - 1;
        }
        if (static_cast<u8>(sMoviePaused) != 0) {
            if (state == 2) {
                THPPlayerPause();
            }
        } else if (state == 4) {
            THPPlayerPlay();
        }
        if (width < 0) {
            width = sMovieVideoInfo[0];
        }
        if (height < 0) {
            height = sMovieVideoInfo[1];
        }
        if (sMovieModel == 0) {
            result = THPPlayerDrawCurrentFrame(sMovieDrawWidth, sMovieDrawHeight, x, y, width, height);
            THPPlayerDrawDone();
        } else if (g_thpObject.unkA0 != 0 &&
                   g_thpObject.unkA4 != 0 &&
                   g_thpObject.unkE8 != 0) {
            frame = g_thpObject.unkE8;
            SetCurrentFrameTexture(sMovieModel, sMovieMaterialId, frame->ytexture, frame->utexture, frame->vtexture,
                                   width, height);
            frame = g_thpObject.unkE8;
            sum = frame->frameNumber + g_thpObject.unkC0;
            result = sum % g_thpObject.unk50;
            THPPlayerDrawDone();
            int previous = sMovieLastDrawnFrame;
            if (previous != result) {
                sMovieLastDrawnFrame = result;
                sMovieRepeatedFrames = 0;
            } else if (static_cast<u8>(sMoviePaused) == 0) {
                int frames = sMovieTotalFrames;
                int lastFrames = frames - 30;
                sMovieRepeatedFrames++;
                if (lastFrames < 0) {
                    lastFrames = 0;
                }
                if (previous >= lastFrames &&
                    (unsigned int)((frames - previous) * 6) < sMovieRepeatedFrames) {
                    result = frames - 1;
                }
            }
        }
    }
    return result;
}

void mvMoviePlayer::play() {
    if (sMovieFileOpen) {
        THPPlayerPlay();
    }
}

void mvMoviePlayer::prepare(int unk) {
    if (sMovieFileOpen != 0) {
        MovieAudioInfo* timing = &sMovieAudioInfo;
        u32 divisor = timing->unkC;
        u32 remainder;
        if (divisor != 1) {
            remainder = OSGetTick() % timing->unkC;
        } else {
            remainder = 0;
        }
        THPPlayerPrepare(0, unk, remainder);
    }
}

void mvMoviePlayer::setPause() {
    s32 result;

    if (sMovieFileOpen != 0) {
        result = THPPlayerGetState();
        if (result == 2) {
            THPPlayerPause();
        }
        if (result == 5) {
            fn_8007C9DC();
            THPPlayerClose();
            sMovieFileOpen = 0;
        }
    }
    sMoviePaused = 1;
}

void mvMoviePlayer::resetPause() {
    if (sMovieFileOpen != 0) {
        if (THPPlayerGetState() == 4) {
            THPPlayerPlay();
        }
    }
    sMoviePaused = 0;
}

s8 mvMoviePlayer::isPause() const {
    return sMoviePaused;
}

void mvMoviePlayer::setLastFrame() {
    if (sMovieFileOpen != 0) {
        THPPlayerPause();
        THPVideoDecodeOneShot(sMovieLastFrameBuffer);
    }
}

void mvMoviePlayer::setScnMdl(nw4r::g3d::ScnMdl* model, int matId) {
    sMovieModel = model;
    sMovieMaterialId = matId;
    sMovieTexturesReady = 0;
}

extern "C" double log10(double);
extern "C" void MIXSetInput(_AXVPB*, int);
extern "C" void MIXAuxBPreFader(_AXVPB*);
extern "C" void MIXAuxBPostFader(_AXVPB*);

// HYPOTHESIS: the volume is a percentage; the mixer takes tenths of a decibel.
void mvMoviePlayer::setVolume(int volume) {
    _AXVPB* right;
    _AXVPB* left;
    THPPlayerGetStreamAXPB(&right, &left);
    if (volume > 0) {
        float amplitude = 0.01f * volume;
        double decibels = 20.0 * log10(amplitude);
        int dB = (int)(10.0 * decibels);
        if (right) {
            MIXAuxBPostFader(right);
            MIXSetInput(right, dB);
        }
        if (left) {
            MIXAuxBPostFader(left);
            MIXSetInput(left, dB);
        }
    } else {
        if (right) {
            MIXAuxBPreFader(right);
        }
        if (left) {
            MIXAuxBPreFader(left);
        }
    }
}

mvMoviePlayer* mvMoviePlayer::getInstance() {
    return sMovieInstance;
}

movieOpen::~movieOpen() {}

extern "C" int fn_8007BE4C();
extern "C" BOOL fn_8007C2E4(u8* buffer);
extern "C" void MIXSetPan(_AXVPB*, int);
extern "C" void MIXSetFader(_AXVPB*, int);
extern "C" void MIXAuxAPreFader(_AXVPB*);

// Waits for the reader of the movie, then allocates its buffers, starts the audio and ends the task.
void movieOpen::processDefault() {
    if (fn_8007BE4C() > 0) {
        THPPlayerGetVideoInfo(sMovieVideoInfo);
        THPPlayerGetAudioInfo(&sMovieAudioInfo);
        sMoviePlayerMemory = gfHeapManager::alloc(Heaps::MenuInstance, THPPlayerCalcNeedMemory());
        if (sMoviePlayerMemory == NULL) {
            OSPanic("mv_movie_player.cpp", 0x2AC, "Cannot allocate the memory");
        }
        fn_8007C2E4(static_cast<u8*>(sMoviePlayerMemory));
        u32 audioTrack = sMovieAudioTrack;
        if (audioTrack > sMovieAudioInfo.unkC) {
            audioTrack = 0;
        }
        if (sMovieLoadLastFrame) {
            sMovieLastFrameBuffer = static_cast<u32*>(
                gfHeapManager::alloc(Heaps::MenuInstance, (g_thpObject.unk44 + 0x1F) & ~0x1F));
            if (sMovieLastFrameBuffer == NULL) {
                OSPanic("mv_movie_player.cpp", 0x2C2, "Can't allocate the memory of last frame.\n");
            }
        } else if (!THPPlayerPrepare(0, sMoviePrepareArg, audioTrack)) {
            OSPanic("mv_movie_player.cpp", 0x2C8, "Failed to prepare\n");
        }
        sMovieTotalFrames = THPPlayerGetTotalFrame();
        _AXVPB* right;
        _AXVPB* left;
        THPPlayerGetStreamAXPB(&right, &left);
        if (right) {
            MIXAuxBPostFader(right);
            MIXSetInput(right, 0);
            MIXAuxAPreFader(right);
            MIXSetFader(right, 0);
        }
        if (left) {
            MIXAuxBPostFader(left);
            MIXSetInput(left, 0);
            MIXAuxAPreFader(left);
            MIXSetFader(left, 0);
        }
        if (nw4r::snd::detail::AxManager::GetInstance().GetOutputMode() == 3) {
            if (right) {
                MIXSetPan(right, 0x40);
            }
            if (left) {
                MIXSetPan(left, 0x40);
            }
        }
        if (sMovieAutoPlay) {
            THPPlayerPlay();
        }
        sMovieReady = 1;
        sMovieOpenTask->exit();
        sMovieOpenTask = NULL;
    }
}

void CallbackTHPAudioFrame() {
    if (sMoviePreviousAudioCallback) {
        sMoviePreviousAudioCallback();
    }
    BOOL interrupts = OSEnableInterrupts();
    MIXUpdateSettings();
    THPPlayerStreamUpdate();
    OSRestoreInterrupts(interrupts);
}

extern int TYPE_NAME__Q34nw4r3g3d6ScnMdl[];

// HYPOTHESIS: the virtual of G3dObj that returns the type object of the class (vtable +0x14, the slot the original
// calls); the shared header lacks it.
struct mvG3dTypeView : public nw4r::g3d::G3dObj {
    virtual const int* GetTypeObj() const;
};

// HYPOTHESIS: the parts of a material that only this setup uses; each wraps one pointer as in NW4R.
namespace nw4r {
namespace g3d {
struct ResMatIndData {
    u8 unk0;
};
class ResGenMode : public ResCommon<ResMatIndData> {
public:
    ResGenMode(void* data) : ResCommon<ResMatIndData>(data) { }
    void GXSetNumTevStages(u8 num);
    void GXSetNumTexGens(u8 num);
    void GXSetNumChans(u8 num);
};
class ResMatMisc : public ResCommon<ResMatIndData> {
public:
    ResMatMisc(void* data) : ResCommon<ResMatIndData>(data) { }
    void SetLightSetIdx(int index);
};
class ResMatPix : public ResCommon<ResMatIndData> {
public:
    ResMatPix(void* data) : ResCommon<ResMatIndData>(data) { }
    void GXSetBlendMode(GXBlendMode type, GXBlendFactor src, GXBlendFactor dst, GXLogicOp op);
    void DCStore(bool sync);
};
class ResMatTexCoordGen : public ResCommon<ResMatIndData> {
public:
    ResMatTexCoordGen(void* data) : ResCommon<ResMatIndData>(data) { }
    void GXSetTexCoordGen2(GXTexCoordID id, GXTexGenType type, GXTexGenSrc src, u8 normalize, u32 postMtx);
    void DCStore(bool sync);
};
class ResTev : public ResCommon<ResMatIndData> {
public:
    ResTev(void* data) : ResCommon<ResMatIndData>(data) { }
    void SetNumTevStages(u8 num);
    void GXSetTevOrder(GXTevStageID stage, GXTexCoordID coord, GXTexMapID map, GXChannelID color);
    void GXSetTevColorIn(GXTevStageID stage, GXTevColorArg a, GXTevColorArg b, GXTevColorArg c, GXTevColorArg d);
    void GXSetTevColorOp(GXTevStageID stage, GXTevOp op, GXTevBias bias, GXTevScale scale, u8 clamp, GXTevRegID out);
    void GXSetTevAlphaIn(GXTevStageID stage, GXTevAlphaArg a, GXTevAlphaArg b, GXTevAlphaArg c, GXTevAlphaArg d);
    void GXSetTevAlphaOp(GXTevStageID stage, GXTevOp op, GXTevBias bias, GXTevScale scale, u8 clamp, GXTevRegID out);
    void GXSetTevKColorSel(GXTevStageID stage, GXTevKColorSel sel);
    void GXSetTevKAlphaSel(GXTevStageID stage, GXTevKAlphaSel sel);
    void GXSetTevSwapMode(GXTevStageID stage, GXTevSwapSel ras, GXTevSwapSel tex);
    void GXSetTevSwapModeTable(GXTevSwapSel table, GXTevColorChan r, GXTevColorChan g, GXTevColorChan b,
                               GXTevColorChan a);
    void DCStore(bool sync);
};
} // namespace g3d
} // namespace nw4r

// HYPOTHESIS: the display lists of a material, as ogws' ResMat accessors find them.
static inline u8* mvGetDisplayLists(const nw4r::g3d::ResMat& mat) {
    if (mat.ref().m_offToDisplayLists != 0) {
        return reinterpret_cast<u8*>(&mat.ref()) + mat.ref().m_offToDisplayLists;
    }
    return NULL;
}

// HYPOTHESIS: stands in for ScnMdl::GetTypeObjStatic, which the shared header lacks.
static inline nw4r::g3d::G3dObj::TypeObj mvGetScnMdlTypeObj() {
    return nw4r::g3d::G3dObj::TypeObj(TYPE_NAME__Q34nw4r3g3d6ScnMdl);
}

// Builds the four TEV stages that turn the three planes of a movie frame into colour on the material.
void AttachTevToMat(nw4r::g3d::ScnMdl* model, u32 matId) {
    nw4r::g3d::ResGenMode genMode(NULL);
    nw4r::g3d::ResMatMisc misc(NULL);
    nw4r::g3d::ResMatTevColor tevColor(NULL);
    nw4r::g3d::ResMatTexCoordGen texCoordGen(NULL);
    nw4r::g3d::ResMatPix pix(NULL);
    nw4r::g3d::ResTexObj texObj(NULL);
    nw4r::g3d::ResTexSrt texSrt(NULL);
    nw4r::g3d::ResTev tev(NULL);
    if (nw4r::g3d::G3dObj::TypeObj(const_cast<int*>(
            static_cast<mvG3dTypeView*>(static_cast<nw4r::g3d::G3dObj*>(model))->GetTypeObj())) == mvGetScnMdlTypeObj()) {
        nw4r::g3d::ScnMdl::CopiedMatAccess access(model, matId);
        genMode = access.GetResGenModeEx();
        misc = access.GetResMatMiscEx();
        tevColor = access.GetResMatTevColorEx();
        texCoordGen = access.GetResMatTexCoordGenEx();
        pix = access.GetResMatPixEx();
        texObj = access.GetResTexObjEx();
        texSrt = access.GetResTexSrtEx();
        tev = access.GetResTevEx();
        access.GetResMatIndMtxAndScaleEx();
    } else {
        nw4r::g3d::ResMat mat = model->GetResMdl().GetResMat(matId);
        u8* data = reinterpret_cast<u8*>(&mat.ref());
        // HYPOTHESIS: the places of the parts inside the material data, as ogws' ResMat accessors have them.
        genMode = nw4r::g3d::ResGenMode(data + 0x14);
        misc = nw4r::g3d::ResMatMisc(data + 0x1C);
        tevColor = nw4r::g3d::ResMatTevColor(mvGetDisplayLists(mat) + 0x20);
        texCoordGen = nw4r::g3d::ResMatTexCoordGen(mvGetDisplayLists(mat) + 0xE0);
        pix = nw4r::g3d::ResMatPix(mvGetDisplayLists(mat));
        texObj = nw4r::g3d::ResTexObj(data + 0x3C);
        texSrt = nw4r::g3d::ResTexSrt(data + 0x1A4);
        tev = mat.GetResTev();
    }

    misc.SetLightSetIdx(-1);
    for (int i = 0; i < 8; i++) {
        texObj.Invalidate(static_cast<GXTexMapID>(i));
    }
    *texObj.GetTexObj(GX_TEXMAP0) = sMovieTextureY;
    texObj.Validate(GX_TEXMAP0);
    *texObj.GetTexObj(GX_TEXMAP1) = sMovieTextureU;
    texObj.Validate(GX_TEXMAP1);
    *texObj.GetTexObj(GX_TEXMAP2) = sMovieTextureV;
    texObj.Validate(GX_TEXMAP2);

    genMode.GXSetNumTevStages(4);
    genMode.GXSetNumTexGens(2);
    genMode.GXSetNumChans(0);
    pix.GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_CLEAR);
    pix.DCStore(false);
    texCoordGen.GXSetTexCoordGen2(GX_TEXCOORD0, static_cast<GXTexGenType>(1), static_cast<GXTexGenSrc>(4), 0, 0x7D);
    texCoordGen.GXSetTexCoordGen2(GX_TEXCOORD1, static_cast<GXTexGenType>(1), static_cast<GXTexGenSrc>(4), 0, 0x7D);
    texCoordGen.DCStore(false);
    texSrt.SetEffectMtx(0, NULL);
    texSrt.SetEffectMtx(1, NULL);
    texSrt.SetMapMode(0, 0, -1, -1);
    texSrt.SetMapMode(1, 0, -1, -1);
    texSrt.ref().m_flags = (texSrt.ref().m_flags & ~0xF) | 0xF;
    texSrt.ref().m_flags = (texSrt.ref().m_flags & ~0xF0) | 0xF0;

    const GXColorS10 offsetColor = {-90, 0, -114, 135};
    tevColor.GXSetTevColorS10(GX_TEVREG0, offsetColor);
    static const GXColor konst0 = {0, 0, 226, 88};
    tevColor.GXSetTevKColor(GX_KCOLOR0, konst0);
    static const GXColor konst1 = {179, 0, 0, 182};
    tevColor.GXSetTevKColor(GX_KCOLOR1, konst1);
    static const GXColor konst2 = {255, 0, 255, 128};
    tevColor.GXSetTevKColor(GX_KCOLOR2, konst2);
    tevColor.DCStore(false);

    tev.SetNumTevStages(4);
    tev.GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD1, GX_TEXMAP1, static_cast<GXChannelID>(0xFF));
    tev.GXSetTevColorIn(GX_TEVSTAGE0, static_cast<GXTevColorArg>(15), static_cast<GXTevColorArg>(8), static_cast<GXTevColorArg>(14),
                        static_cast<GXTevColorArg>(2));
    tev.GXSetTevColorOp(GX_TEVSTAGE0, static_cast<GXTevOp>(0), static_cast<GXTevBias>(0), static_cast<GXTevScale>(0), 0,
                        static_cast<GXTevRegID>(0));
    tev.GXSetTevAlphaIn(GX_TEVSTAGE0, static_cast<GXTevAlphaArg>(7), static_cast<GXTevAlphaArg>(4), static_cast<GXTevAlphaArg>(6),
                        static_cast<GXTevAlphaArg>(1));
    tev.GXSetTevAlphaOp(GX_TEVSTAGE0, static_cast<GXTevOp>(1), static_cast<GXTevBias>(0), static_cast<GXTevScale>(0), 0,
                        static_cast<GXTevRegID>(0));
    tev.GXSetTevKColorSel(GX_TEVSTAGE0, static_cast<GXTevKColorSel>(12));
    tev.GXSetTevKAlphaSel(GX_TEVSTAGE0, static_cast<GXTevKAlphaSel>(28));
    tev.GXSetTevSwapMode(GX_TEVSTAGE0, static_cast<GXTevSwapSel>(0), static_cast<GXTevSwapSel>(0));
    tev.GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD1, GX_TEXMAP2, static_cast<GXChannelID>(0xFF));
    tev.GXSetTevColorIn(GX_TEVSTAGE1, static_cast<GXTevColorArg>(15), static_cast<GXTevColorArg>(8), static_cast<GXTevColorArg>(14),
                        static_cast<GXTevColorArg>(0));
    tev.GXSetTevColorOp(GX_TEVSTAGE1, static_cast<GXTevOp>(0), static_cast<GXTevBias>(0), static_cast<GXTevScale>(1), 0,
                        static_cast<GXTevRegID>(0));
    tev.GXSetTevAlphaIn(GX_TEVSTAGE1, static_cast<GXTevAlphaArg>(7), static_cast<GXTevAlphaArg>(4), static_cast<GXTevAlphaArg>(6),
                        static_cast<GXTevAlphaArg>(0));
    tev.GXSetTevAlphaOp(GX_TEVSTAGE1, static_cast<GXTevOp>(1), static_cast<GXTevBias>(0), static_cast<GXTevScale>(0), 0,
                        static_cast<GXTevRegID>(0));
    tev.GXSetTevKColorSel(GX_TEVSTAGE1, static_cast<GXTevKColorSel>(13));
    tev.GXSetTevKAlphaSel(GX_TEVSTAGE1, static_cast<GXTevKAlphaSel>(29));
    tev.GXSetTevSwapMode(GX_TEVSTAGE1, static_cast<GXTevSwapSel>(0), static_cast<GXTevSwapSel>(0));
    tev.GXSetTevOrder(GX_TEVSTAGE2, GX_TEXCOORD0, GX_TEXMAP0, static_cast<GXChannelID>(0xFF));
    tev.GXSetTevColorIn(GX_TEVSTAGE2, static_cast<GXTevColorArg>(15), static_cast<GXTevColorArg>(8), static_cast<GXTevColorArg>(12),
                        static_cast<GXTevColorArg>(0));
    tev.GXSetTevColorOp(GX_TEVSTAGE2, static_cast<GXTevOp>(0), static_cast<GXTevBias>(0), static_cast<GXTevScale>(0), 1,
                        static_cast<GXTevRegID>(0));
    tev.GXSetTevAlphaIn(GX_TEVSTAGE2, static_cast<GXTevAlphaArg>(4), static_cast<GXTevAlphaArg>(7), static_cast<GXTevAlphaArg>(7),
                        static_cast<GXTevAlphaArg>(0));
    tev.GXSetTevAlphaOp(GX_TEVSTAGE2, static_cast<GXTevOp>(0), static_cast<GXTevBias>(0), static_cast<GXTevScale>(0), 1,
                        static_cast<GXTevRegID>(0));
    tev.GXSetTevSwapMode(GX_TEVSTAGE2, static_cast<GXTevSwapSel>(0), static_cast<GXTevSwapSel>(0));
    tev.GXSetTevOrder(GX_TEVSTAGE3, static_cast<GXTexCoordID>(0xFF), static_cast<GXTexMapID>(0xFF), static_cast<GXChannelID>(0xFF));
    tev.GXSetTevColorIn(GX_TEVSTAGE3, static_cast<GXTevColorArg>(1), static_cast<GXTevColorArg>(0), static_cast<GXTevColorArg>(14),
                        static_cast<GXTevColorArg>(15));
    tev.GXSetTevColorOp(GX_TEVSTAGE3, static_cast<GXTevOp>(0), static_cast<GXTevBias>(0), static_cast<GXTevScale>(0), 1,
                        static_cast<GXTevRegID>(0));
    tev.GXSetTevAlphaIn(GX_TEVSTAGE3, static_cast<GXTevAlphaArg>(7), static_cast<GXTevAlphaArg>(7), static_cast<GXTevAlphaArg>(7),
                        static_cast<GXTevAlphaArg>(7));
    tev.GXSetTevAlphaOp(GX_TEVSTAGE3, static_cast<GXTevOp>(0), static_cast<GXTevBias>(0), static_cast<GXTevScale>(0), 1,
                        static_cast<GXTevRegID>(0));
    tev.GXSetTevSwapMode(GX_TEVSTAGE3, static_cast<GXTevSwapSel>(0), static_cast<GXTevSwapSel>(0));
    tev.GXSetTevKColorSel(GX_TEVSTAGE3, static_cast<GXTevKColorSel>(14));
    tev.GXSetTevSwapModeTable(static_cast<GXTevSwapSel>(0), static_cast<GXTevColorChan>(0), static_cast<GXTevColorChan>(1),
                              static_cast<GXTevColorChan>(2), static_cast<GXTevColorChan>(3));
    tev.DCStore(false);
}

namespace jj_8007FDF4 {
extern "C" {

extern "C" unsigned char TYPE_NAME__Q34nw4r3g3d12ScnMdlSimple[0x18];

unsigned char *GetTypeObj__Q34nw4r3g3d12ScnMdlSimpleCFv(void) {
    return TYPE_NAME__Q34nw4r3g3d12ScnMdlSimple;
}

}
}

// Shows the frame on the material of the model: the first call builds the textures, the later ones swap their data.
void SetCurrentFrameTexture(nw4r::g3d::ScnMdl* model, u32 matId, void* yBuffer, void* uBuffer, void* vBuffer, int width,
                            int height) {
    if (sMovieTexturesReady == 0) {
        GXInitTexObj(&sMovieTextureY, yBuffer, width, height, GX_TF_I8, GX_CLAMP, GX_CLAMP, 0);
        GXInitTexObjLOD(&sMovieTextureY, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, 0, 0, GX_ANISO_1);
        GXInitTexObj(&sMovieTextureU, uBuffer, width >> 1, height >> 1, GX_TF_I8, GX_CLAMP, GX_CLAMP, 0);
        GXInitTexObjLOD(&sMovieTextureU, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, 0, 0, GX_ANISO_1);
        GXInitTexObj(&sMovieTextureV, vBuffer, width >> 1, height >> 1, GX_TF_I8, GX_CLAMP, GX_CLAMP, 0);
        GXInitTexObjLOD(&sMovieTextureV, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, 0, 0, GX_ANISO_1);
        AttachTevToMat(model, matId);
        sMovieTexturesReady = 1;
    } else {
        nw4r::g3d::ResTexObj texObj(NULL);
        if (nw4r::g3d::G3dObj::TypeObj(const_cast<int*>(
                static_cast<mvG3dTypeView*>(static_cast<nw4r::g3d::G3dObj*>(model))->GetTypeObj())) ==
            mvGetScnMdlTypeObj()) {
            nw4r::g3d::ScnMdl::CopiedMatAccess access(model, matId);
            texObj = access.GetResTexObjEx();
        } else {
            texObj = nw4r::g3d::ResTexObj(&model->GetResMdl().GetResMat(matId).ref().m_resTexObjData);
        }
        GXInitTexObjData(&sMovieTextureY, yBuffer);
        GXInitTexObjData(&sMovieTextureU, uBuffer);
        GXInitTexObjData(&sMovieTextureV, vBuffer);
        *texObj.GetTexObj(GX_TEXMAP0) = sMovieTextureY;
        *texObj.GetTexObj(GX_TEXMAP1) = sMovieTextureU;
        *texObj.GetTexObj(GX_TEXMAP2) = sMovieTextureV;
    }
}
