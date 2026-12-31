// MATCH-ONLY: the vectors of this unit are copied by the implicit assignment (words); see mt_vector.h.
#define MT_VEC2F_IMPLICIT_ASSIGN
#define MT_VEC2F_SET_INLINE
// MATCH-ONLY: register variables of the paired-single add and scale of prepareFigMdl.
#define MT_VEC3F_ADD_FRESH_REGS
#define MT_VEC3F_ADD_FRESH_REGS_RESULT_FIRST
#define MT_VEC3F_SCALE_FRESH_REGS
#define MT_VEC3F_SUB_FRESH_REGS_RESULT_FIRST
#define MT_VEC3F_IMPLICIT_ASSIGN
#include <gf/gf_task.h>
#include <cm/cm_camera_controller.h>
#include <cm/cm_controller_photo.h>
#include <gf/gf_application.h>
#include <gf/gf_file_io_handle.h>
#include <gm/gm_global.h>
#include <if/if_snap_save.h>
#include <memory.h>
#include <mt/mt_matrix.h>
#include <mu/mu_file_io_handle.h>
#include <mu/mu_menu_controller.h>
#include <mu/mu_msg.h>
#include <mu/mu_notice_wnd.h>
#include <mu/mu_object.h>
#include <nw4r/g3d/g3d_resfile.h>
#include <nw4r/g3d/g3d_scngroup.h>
#include <nw4r/g3d/g3d_scnmdlexpand.h>
#include <stdio.h>
#include <ty/ty_fig_listmng.h>
#include <ty/ty_fig_table.h>
#include <types.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_camera.h>
#include <nw4r/g3d/g3d_obj.h>
#include <string.h>
#include <it/it_manager.h>
#include <revolution/GX/GXTypes.h>
#include <revolution/MTX/mtx.h>
#include <gf/gf_pad_system.h>
#include <mt/mt_vector.h>
#include <gf/gf_pad_status.h>
#include <snd/snd_system.h>

// HYPOTHESIS: a pair that the figure menus keep two of in every unit (an id that is 0xFF while it is not used, and a
// state); the pairs are made when the unit starts.
struct muFigPair {
    int m_id;
    int m_state;

    muFigPair(int id, int state) : m_id(id), m_state(state) { }
};

static muFigPair s_pair0(0xFF, 0);
static muFigPair s_pair1(0xFF, 1);

// The trophy screen that shows one trophy and its stand (module sora_menu_main). The class is only described by the members
// the decompiled functions touch.
// Function names come from the sora_menu_main map.
// The scene that runs the screen (sora_scene, sc_ty_fig_disp2.cpp).
class scTyFigDisp2 {
public:
    void addMdlLayer2(nw4r::g3d::ScnMdl* mdl);
    void removeMdlLayer2(nw4r::g3d::ScnMdl* mdl);
    void addMdlLayer6(nw4r::g3d::ScnMdl* mdl);
    void removeMdlLayer6(nw4r::g3d::ScnMdl* mdl);
    void addMdlLayer8(nw4r::g3d::ScnMdl* mdl);
    void removeMdlLayer8(nw4r::g3d::ScnMdl* mdl);
    void setAnmScn(nw4r::g3d::ResAnmScn* anm);
    void removeAnmScn();
    void updateFrame();
};

class tyFigDisp2Task : public gfTask {
public:
    scTyFigDisp2* m_scene;                  // 0x40
    u8 m_bgNo;                              // 0x44
    u8 m_unk45[0x4C - 0x45];
    struct unk4C_t {
        u8 unk0 : 1;                        // HYPOTHESIS: set while the slot shows a trophy
        u8 unk0_1 : 7;
        int unk4;                           // HYPOTHESIS: the number of the trophy
        float unk8;                         // HYPOTHESIS: the place on the ground (x and z) and the turn of the trophy
        float unkC;
        float unk10;
    };
    unk4C_t unk4C[4];                             // 0x4C
    nw4r::g3d::ResFile unk9C;
    nw4r::g3d::ResFile unkA0;               // HYPOTHESIS: the file of the background
    nw4r::g3d::ResFile unkA4;
    nw4r::g3d::ResFile unkA8;
    void* unkAC;
    nw4r::g3d::ResFile m_resFile;           // 0xB0
    nw4r::g3d::ResFile unkB4[4];
    nw4r::g3d::ResFile unkC4[4];
    MuMsg* m_msg;                           // 0xD4
    tyFigListDataManager* m_list;           // 0xD8
    void* unkDC;                            // HYPOTHESIS: the messages and the file that the table gets
    void* unkE0;
    void* unkE4;                            // HYPOTHESIS: the file of the camera
    MuObject* unkE8[32];                    // 0xE8 backgrounds, trophies (4), stands (8), icons (13)
    nw4r::g3d::ScnMdlExpand* unk168[7];     // 0x168 trophies (4), 0x178, 0x17C, 0x180
    tyFigTableTask* unk184;                 // the table of the trophies
    gfTask* unk188;
    nw4r::g3d::ScnGroup* unk18C;
    muMenuController unk190;
    int unk238;                             // HYPOTHESIS: the step
    int unk23C;
    int unk240;
    int m_figSlot;                          // 0x244
    int m_figIndex;                         // 0x248
    int unk24C;                             // HYPOTHESIS: the order of the table
    u8 m_unk250[0x254 - 0x250];
    int unk254;
    u8 unk258;
    u8 unk259;
    int unk25C;
    int unk260;
    muFileIOHandle unk264[12];              // the last one reads the trophies and the backgrounds
    int unk294;
    muNoticeWndTask* m_wnd;                 // 0x298
    nw4r::g3d::ScnGroup* m_scnGroup;        // 0x29C
    void* m_figBuf[4];                      // 0x2A0
    void* m_bgBuf[2];                       // 0x2B0
    int m_bgSlot;                           // 0x2B8
    int unk2BC;                             // 0x2BC
    cmPhotoController::unk28_t unk2C0;
    u8 unk2E8;
    int unk2EC[4];
    int unk2FC;

    tyFigDisp2Task();
    virtual void processDefault();
    virtual void processAnim();
    virtual ~tyFigDisp2Task();

    static tyFigDisp2Task* create(scTyFigDisp2* scene, void* data);

    static void mainStepInitialFigLoadInit(tyFigDisp2Task* task);
    static int mainStepInitialFigLoadMain(tyFigDisp2Task* task);
    static void mainStepNoFigureInit(tyFigDisp2Task* task);
    static int mainStepNoFigureMain(tyFigDisp2Task* task);
    static void mainStepSelCommandInit(tyFigDisp2Task* task);
    static int mainStepSelCommandMain(tyFigDisp2Task* task);
    static void mainStepInFigListInit(tyFigDisp2Task* task);
    static int mainStepInFigListMain(tyFigDisp2Task* task);
    static void mainStepLoadFigureInit(tyFigDisp2Task* task);
    static int mainStepLoadFigureMain(tyFigDisp2Task* task);
    static void mainStepMoveFigInit(tyFigDisp2Task* task);
    static int mainStepMoveFigMain(tyFigDisp2Task* task);
    static void mainStepClearFigInit(tyFigDisp2Task* task);
    static int mainStepClearFigMain(tyFigDisp2Task* task);
    static void mainStepOpenBGListInit(tyFigDisp2Task* task);
    static int mainStepOpenBGListMain(tyFigDisp2Task* task);
    static void mainStepInBGListInit(tyFigDisp2Task* task);
    static int mainStepInBGListMain(tyFigDisp2Task* task);
    static void mainStepLoadBGInit(tyFigDisp2Task* task);
    static int mainStepLoadBGMain(tyFigDisp2Task* task);
    static void mainStepCloseBGListInit(tyFigDisp2Task* task);
    static int mainStepCloseBGListMain(tyFigDisp2Task* task);
    static void mainStepAimInit(tyFigDisp2Task* task);
    static int mainStepAimMain(tyFigDisp2Task* task);
    static void mainStepSnapSaveInit(tyFigDisp2Task* task);
    static int mainStepSnapSaveMain(tyFigDisp2Task* task);
    static void mainStepExitConfirmInit(tyFigDisp2Task* task);
    static int mainStepExitConfirmMain(tyFigDisp2Task* task);

    void createModel();
    bool isFig(int slot) const { return unk4C[slot].unk0; }
    int getFigId(int slot) const { return unk4C[slot].unk0 ? unk4C[slot].unk4 : -1; }
    float getFigRadius(int slot, const Vec3f& scale);
    inline void createModels(int modelCount);
    void changeBG(int bgNo, nw4r::g3d::ResFile* resFile);
    void setFigSlotIconCursorState(int slot, bool isOn);
    void dispCommandCursor(int row, int slot);
    void figureBlinkMain();
    void prepareFigMdl(int slot, int figId, nw4r::g3d::ResFile* resFile);
    void appearFig(int slot, int figId, nw4r::g3d::ResFile* resFile);
    int findFigAppearPosX(float* result, int index, float value);
    Matrix getFigStandNodeMatrix(int slot);
    void getStick(float* x, float* y);
    float getRotControl();
    int correctFig(Vec3f* outPos, int slot, float x, float z);
    s32 getCollisionArea(float* arg1, float* arg2, float* arg3, float* arg4);
    float getCorrectFigY(int slot, float x, float z);
    void setPhotoHelpVisible(int flag);
};

static tyFigDisp2Task* s_task;

void getScalingFactor(const Matrix* mtx, Vec3f* scale);

extern "C" void fn_2_BA2C(u8* self);
extern "C" int fn_2_BBC4(void* self);

typedef void (*InitFunc)(tyFigDisp2Task* task);
typedef int (*MainFunc)(tyFigDisp2Task* task);

struct lbl_2_rodata_218_t {
    InitFunc m_init;
    MainFunc m_main;
};

static const lbl_2_rodata_218_t lbl_2_rodata_218[17] = {
    { (InitFunc)fn_2_BA2C, (MainFunc)fn_2_BBC4 },
    { tyFigDisp2Task::mainStepInitialFigLoadInit, tyFigDisp2Task::mainStepInitialFigLoadMain },
    { tyFigDisp2Task::mainStepNoFigureInit, tyFigDisp2Task::mainStepNoFigureMain },
    { tyFigDisp2Task::mainStepSelCommandInit, tyFigDisp2Task::mainStepSelCommandMain },
    { tyFigDisp2Task::mainStepInFigListInit, tyFigDisp2Task::mainStepInFigListMain },
    { tyFigDisp2Task::mainStepLoadFigureInit, tyFigDisp2Task::mainStepLoadFigureMain },
    { NULL, NULL },
    { tyFigDisp2Task::mainStepMoveFigInit, tyFigDisp2Task::mainStepMoveFigMain },
    { NULL, NULL },
    { tyFigDisp2Task::mainStepOpenBGListInit, tyFigDisp2Task::mainStepOpenBGListMain },
    { tyFigDisp2Task::mainStepInBGListInit, tyFigDisp2Task::mainStepInBGListMain },
    { tyFigDisp2Task::mainStepLoadBGInit, tyFigDisp2Task::mainStepLoadBGMain },
    { tyFigDisp2Task::mainStepCloseBGListInit, tyFigDisp2Task::mainStepCloseBGListMain },
    { tyFigDisp2Task::mainStepClearFigInit, tyFigDisp2Task::mainStepClearFigMain },
    { tyFigDisp2Task::mainStepAimInit, tyFigDisp2Task::mainStepAimMain },
    { tyFigDisp2Task::mainStepSnapSaveInit, tyFigDisp2Task::mainStepSnapSaveMain },
    { tyFigDisp2Task::mainStepExitConfirmInit, tyFigDisp2Task::mainStepExitConfirmMain },
};

namespace jj_8C74 {
struct Param;
extern "C" void initProc__14tyFigDisp2TaskFv(u8* self, void* scene, Param* param);
}

tyFigDisp2Task* tyFigDisp2Task::create(scTyFigDisp2* scene, void* data) {
    s_task = new ((Heaps::HeapType)2) tyFigDisp2Task();
    jj_8C74::initProc__14tyFigDisp2TaskFv((u8*)s_task, scene, static_cast<jj_8C74::Param*>(data));
    return s_task;
}

tyFigDisp2Task::tyFigDisp2Task()
    : gfTask("FigDisp2", Category_Menu, 15, 8, true), unkAC(NULL), unkE4(NULL), unk258(0), unk259(1), unk25C(0), m_wnd(NULL),
      m_scnGroup(NULL), m_bgSlot(0), unk2BC(0), unk2E8(0), unk2FC(-1) {
    unk2C_b1 = false;
    memset(m_figBuf, 0, sizeof(m_figBuf));
    memset(m_bgBuf, 0, sizeof(m_bgBuf));
    memset(&unk2C0, 0, sizeof(unk2C0));
}

static char lbl_2_data_EFC[] = "/menu/collection/FigureDisp2.brres";
static char lbl_2_data_F20[] = "/toy/fig/Stand.brres";
static char lbl_2_data_F38[] = "/menu/collection/Figure.brres";
static char lbl_2_data_F58[] = "/info/snap_save.brres";
static char lbl_2_data_F70[] = "/menu/msg/wifi_common.msbin";
static char lbl_2_data_F8C[] = "/info/cmnwindow/wifi_notice_wnd.brres";
static char lbl_2_data_FB4[] = "/menu/defaultcamera/CharacterSelectWide.brres";
static char lbl_2_data_FE4[] = "/menu/defaultcamera/CharacterSelect.brres";
static char lbl_2_data_1010[] = "/toy/fig/ty_fig_disp2.msbin";
static char lbl_2_data_1030[] = "/toy/fig/ty_fig_name_list.msbin";
static char lbl_2_data_1050[] = "/toy/fig/ty_fig_category.msbin";

tyFigDisp2Task::~tyFigDisp2Task() {
    const int modelGroupCount = 7;
    int i;
    if (m_wnd != NULL) {
        m_wnd->exit();
    }
    if (m_scnGroup != NULL) {
        m_scnGroup->Destroy();
    }
    for (i = 0; i < modelGroupCount; i++) {
        if (unk168[i] != NULL) {
            unk168[i]->Destroy();
        }
    }
    for (i = 0; i < 32; i++) {
        if (unkE8[i] != NULL) {
            delete unkE8[i];
        }
    }
    if (unk9C.ptr() != NULL) {
        gfHeapManager::free(unk9C.ptr());
    }
    if (unkA4.ptr() != NULL) {
        gfHeapManager::free(unkA4.ptr());
    }
    if (unkA8.ptr() != NULL) {
        gfHeapManager::free(unkA8.ptr());
    }
    if (unkAC != NULL) {
        gfHeapManager::free(unkAC);
    }
    if (m_resFile.ptr() != NULL) {
        gfHeapManager::free(m_resFile.ptr());
    }
    if (unkE4 != NULL) {
        gfHeapManager::free(unkE4);
    }
    for (i = 0; i < 4; i++) {
        if (unkB4[i].ptr() != NULL) {
            gfHeapManager::free(unkB4[i].ptr());
        }
    }
    if (unkDC != NULL) {
        gfHeapManager::free(unkDC);
    }
    if (unkE0 != NULL) {
        gfHeapManager::free(unkE0);
    }
    if (unk184 != NULL) {
        unk184->exit();
    }
    if (unk188 != NULL) {
        unk188->exit();
    }
    if (unk18C != NULL) {
        unk18C->Destroy();
    }
    if (m_msg != NULL) {
        gfHeapManager::free(m_msg->getBinary());
        delete m_msg;
    }
    for (i = 0; i < 4; i++) {
        gfHeapManager::free(m_figBuf[i]);
    }
    for (i = 0; i < 2; i++) {
        gfHeapManager::free(m_bgBuf[i]);
    }
    for (i = 0; i < 12; i++) {
        unk264[i].cancelRequest();
    }
    s_task = NULL;
}

// TODO: clean up, give variables real names
namespace jj_8C74 {
struct Data { u32 first; u32 rest[20]; };
struct Param { u8 kind; Data data; };
extern "C" void initWork__14tyFigDisp2TaskFv(void*);
extern "C" void setObjs__12scTyFigDisp2FPP8MuObjecti(void*, void*, int);
extern "C" void* fn_801AB6CC(MEMAllocator*, void*, int);
extern "C" void initProc__14tyFigDisp2TaskFv(u8* self, void* scene, Param* param) {
    int i;
    u8* p;
    MEMAllocator* allocator = gfHeapManager::getMEMAllocator((Heaps::HeapType)0x2b);
    initWork__14tyFigDisp2TaskFv(self);
    *(void**)(self + 0x40) = scene;
    *(u32*)(self + 0x25c) = *(u32*)(self + 0x48) = param->data.first;
    setObjs__12scTyFigDisp2FPP8MuObjecti(scene, self + 0x108, 4);
    p = self;
    for (i = 0; i < 4; i++, p += 4)
        *(void**)(p + 0x2a0) = gfHeapManager::alloc((Heaps::HeapType)0x2b, 0x400000);
    p = self;
    for (i = 0; i < 2; i++, p += 4)
        *(void**)(p + 0x2b0) = gfHeapManager::alloc((Heaps::HeapType)0x2b, 0x132000);
    void* figure = itManager::getInstance()->m_figureManager;
    if (figure)
        *(u32*)(self + 0xd8) = *(u32*)((u8*)figure + 4);
    else
        *(u32*)(self + 0xd8) = 0;
    *(u8*)(self + 0x44) = param->kind;
    *(Data*)(self + 0x48) = param->data;
    *(u8*)(self + 0x44) = param->kind;
    *(u32*)(self + 0x254) = param->kind;
    *(void**)(self + 0x29c) = fn_801AB6CC(allocator, 0, 1);
    *(u32*)(self + 0x238) = 0;
}
}

// TODO: clean up, give variables real names
namespace jj_8DB8 {
extern "C" void fn_800B96E8(void*, int);
struct Flags { unsigned char flag : 1; unsigned char rest : 7; };
extern "C" void initWork__14tyFigDisp2TaskFv(u8* p) {
    *(u32*)(p + 0x40) = 0;
    *(u32*)(p + 0x9c) = 0;
    *(u32*)(p + 0xa0) = 0;
    *(u32*)(p + 0xa4) = 0;
    *(u32*)(p + 0xa8) = 0;
    *(u32*)(p + 0xe4) = 0;
    *(u32*)(p + 0xb0) = 0;
    *(u32*)(p + 0xe8) = 0;
    *(u32*)(p + 0xec) = 0;
    *(u32*)(p + 0xf0) = 0;
    *(u32*)(p + 0xf4) = 0;
    *(u32*)(p + 0xf8) = 0;
    *(u32*)(p + 0xfc) = 0;
    *(u32*)(p + 0x100) = 0;
    *(u32*)(p + 0x104) = 0;
    *(u32*)(p + 0x108) = 0;
    *(u32*)(p + 0x10c) = 0;
    *(u32*)(p + 0x110) = 0;
    *(u32*)(p + 0x114) = 0;
    *(u32*)(p + 0x118) = 0;
    *(u32*)(p + 0x11c) = 0;
    *(u32*)(p + 0x120) = 0;
    *(u32*)(p + 0x124) = 0;
    *(u32*)(p + 0x128) = 0;
    *(u32*)(p + 0x12c) = 0;
    *(u32*)(p + 0x130) = 0;
    *(u32*)(p + 0x134) = 0;
    *(u32*)(p + 0x138) = 0;
    *(u32*)(p + 0x13c) = 0;
    *(u32*)(p + 0x140) = 0;
    *(u32*)(p + 0x144) = 0;
    *(u32*)(p + 0x148) = 0;
    *(u32*)(p + 0x14c) = 0;
    *(u32*)(p + 0x150) = 0;
    *(u32*)(p + 0x154) = 0;
    *(u32*)(p + 0x158) = 0;
    *(u32*)(p + 0x15c) = 0;
    *(u32*)(p + 0x160) = 0;
    *(u32*)(p + 0x164) = 0;
    *(u32*)(p + 0x168) = 0;
    *(u32*)(p + 0x16c) = 0;
    *(u32*)(p + 0x170) = 0;
    *(u32*)(p + 0x174) = 0;
    *(u32*)(p + 0x178) = 0;
    *(u32*)(p + 0x17c) = 0;
    *(u32*)(p + 0x180) = 0;
    *(u32*)(p + 0x184) = 0;
    *(u32*)(p + 0xd4) = 0;
    *(u32*)(p + 0xd8) = 0;
    fn_800B96E8(p + 0x190, 0xf0);
    float zero = 0.0f;
    *(u32*)(p + 0x238) = 2;
    *(u32*)(p + 0x23c) = 0x11;
    p[0x44] = 0;
    ((Flags*)(p + 0x4c))->flag = 0;
    *(u32*)(p + 0x50) = 0;
    *(float*)(p + 0x54) = zero;
    *(float*)(p + 0x58) = zero;
    *(float*)(p + 0x5c) = zero;
    ((Flags*)(p + 0x60))->flag = 0;
    *(u32*)(p + 0x64) = 0;
    *(float*)(p + 0x68) = zero;
    *(float*)(p + 0x6c) = zero;
    *(float*)(p + 0x70) = zero;
    ((Flags*)(p + 0x74))->flag = 0;
    *(u32*)(p + 0x78) = 0;
    *(float*)(p + 0x7c) = zero;
    *(float*)(p + 0x80) = zero;
    *(float*)(p + 0x84) = zero;
    ((Flags*)(p + 0x88))->flag = 0;
    *(u32*)(p + 0x8c) = 0;
    *(float*)(p + 0x90) = zero;
    *(float*)(p + 0x94) = zero;
    *(float*)(p + 0x98) = zero;
    *(u32*)(p + 0x240) = 0;
    *(u32*)(p + 0x244) = 0;
    *(u32*)(p + 0x248) = -1;
    *(u32*)(p + 0x24c) = 0;
    p[0x250] = 0;
    *(u32*)(p + 0x188) = 0;
    *(u32*)(p + 0x18c) = 0;
    *(u32*)(p + 0x254) = 0;
    *(u32*)(p + 0x2ec) = 0;
    *(u32*)(p + 0x2f0) = 0;
    *(u32*)(p + 0x2f4) = 0;
    *(u32*)(p + 0x2f8) = 0;
}
}

// HYPOTHESIS: the camera of the screen follows the figure of a slot; both are cmPhotoController members.
extern "C" void fn_800A8C18(cmPhotoController* controller, int mode);
extern "C" nw4r::g3d::ScnGroup* fn_801AB6CC(MEMAllocator* allocator, u32* size, int capacity);

// HYPOTHESIS: a row of the table of the menu models: the model name, the slots of unkE8 it fills and its create argument.
struct lbl_2_rodata_2A8_t {
    const char* m_name;
    u16 m_first;
    u16 m_end;
    u8 unk8;
};

// Takes the buffer that a handle has read (null when the read failed); as in ty_fig_disp1.
static inline void* takeBuffer(muFileIOHandle* handle) {
    void* buffer;
    if (handle->getReturnStatus() == 0x15) {
        buffer = NULL;
    } else {
        buffer = handle->getBuffer();
        handle->release();
    }
    return buffer;
}

// Takes the model file that a handle has read and prepares it for use.
static inline nw4r::g3d::ResFile loadResFile(muFileIOHandle* handle) {
    nw4r::g3d::ResFile file(static_cast<void*>(NULL));
    void* buffer = takeBuffer(handle);
    if (buffer != NULL) {
        file = nw4r::g3d::ResFile(buffer);
        nw4r::g3d::ResFile::Init(&file);
    }
    return file;
}

void setDefaultAnim(MuObject* object, const char* name);

static const lbl_2_rodata_2A8_t s_models[14] = {
    { "MenDisplay2If0000_TopN", 12, 12, 0x14 },
    { "MenDisplay2If0001_TopN", 13, 17, 0x14 },
    { "MenDisplay2If0010_TopN", 17, 17, 0x12 },
    { "MenDisplay2Mv0000_TopN", 18, 18, 0x13 },
    { "MenDisplay2Mv0001_TopN", 19, 23, 0x13 },
    { "MenDisplay2Sc0000_TopN", 23, 23, 0x15 },
    { "MenDisplay2Sc0001_TopN", 24, 24, 0x16 },
    { "InfPause0000_TopN", 25, 25, 0x14 },
    { "InfPause0010_TopN", 26, 26, 0x14 },
    { "InfPause0011_TopN", 27, 27, 0x14 },
    { "InfPause0013_TopN", 28, 28, 0x14 },
    { "InfPause0012_TopN", 29, 29, 0x14 },
    { "InfPause0019_TopN", 30, 30, 0x14 },
    { "InfPause0001_TopN", 31, 31, 0x14 },
};

// Creates the menu objects and the four figure stands.
// HYPOTHESIS: an inline part of createModel (the registers are those of an inlined function's locals).
inline void tyFigDisp2Task::createModels(int modelCount) {
    int i; // shared by both loops
    int j;
    const lbl_2_rodata_2A8_t* model;
    u32 size;
    void* standBuffer;
    const char* name;
    void* copy;
    MuObject* object;
    unk9C = loadResFile(&unk264[0]);
    model = s_models;
    for (i = 0; i < modelCount; i++, model++) {
        int count = model->m_first < model->m_end ? model->m_end - model->m_first : 1;
        name = model->m_name;
        int first = model->m_first;
        for (j = 0; j < count; j++) {
            object = MuObject::create(&unk9C, name, model->unk8, NULL, Heaps::MenuInstance);
            setDefaultAnim(object, name);
            unkE8[model->m_first + j] = object;
        }
    }
    size = unk264[1].getSize();
    standBuffer = takeBuffer(&unk264[1]);
    for (i = 0; i < 4; i++) {
        if (i == 0) {
            copy = standBuffer;
        } else {
            copy = gfHeapManager::alloc(Heaps::MenuResource, size);
            memcpy(copy, standBuffer, size);
        }
        unkB4[i] = nw4r::g3d::ResFile(copy);
        nw4r::g3d::ResFile::Init(&unkB4[i]);
        unkE8[i + 8] = MuObject::create(&unkB4[i], 0x11, NULL, 0, Heaps::MenuInstance);
    }
}

void tyFigDisp2Task::createModel() {
    const int modelCount = 14;
    MEMAllocator* allocator;
    allocator = gfHeapManager::getMEMAllocator(Heaps::MenuResource);
    createModels(modelCount);
    char nodeName[8];
    unk168[4] = nw4r::g3d::ScnMdlExpand::Construct(allocator, NULL, 4, unkE8[12]->m_sceneModel);
    for (int i = 0; i < 4; i++) {
        sprintf(nodeName, "pos%02d", i);
        unk168[4]->PushBack(unkE8[i + 13]->m_sceneModel, nodeName);
    }
    unk168[5] = nw4r::g3d::ScnMdlExpand::Construct(allocator, NULL, 4, unkE8[18]->m_sceneModel);
    for (int i = 0; i < 4; i++) {
        sprintf(nodeName, "pos%02d", i);
        unk168[5]->PushBack(unkE8[i + 19]->m_sceneModel, nodeName);
    }
    unk168[6] = nw4r::g3d::ScnMdlExpand::Construct(allocator, NULL, 1, unkE8[23]->m_sceneModel);
    unk168[6]->PushBack(unkE8[24]->m_sceneModel, "pos00");
    unkE8[12]->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(1.0f);
    for (int i = 0; i < 4; i++) {
        unkE8[i + 13]->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(1.0f);
    }
    unkE8[17]->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(1.0f);
    unkE8[17]->m_modelAnim->m_anmObjChrRes->SetUpdateRate(1.0f);
    for (int i = 0; i < 4; i++) {
        unkE8[i + 19]->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(1.0f);
    }
    unkA4 = loadResFile(&unk264[2]);
    unkA8 = loadResFile(&unk264[3]);
    void* soundBuffer;
    soundBuffer = takeBuffer(&unk264[4]);
    unkAC = soundBuffer;
    m_resFile = loadResFile(&unk264[5]);
    unk18C = fn_801AB6CC(gfHeapManager::getMEMAllocator(Heaps::MenuResource), NULL, 6);
}

// Gives an object its "__0" animation, standing still.
void setDefaultAnim(MuObject* object, const char* name) {
    const int maxLength = 0x3F;
    char animName[maxLength + 1];
    strcpy(animName, name);
    strcat(animName, "__0");
    object->changeAnimN(animName);
    if (object->m_modelAnim != NULL) {
        object->m_modelAnim->setUpdateRate(0.0f);
    }
}

static char lbl_2_data_11B8[] = "/menu/collection/FigureDisp2_bg%d.brres";

void tyFigDisp2Task::changeBG(int bgNo, nw4r::g3d::ResFile* resFile) {
    const int maxLength = 0x3F;
    char name[maxLength + 1];
    nw4r::g3d::ResAnmScn scn(NULL);
    if (unkE8[unk2BC] != NULL) {
        m_scene->removeMdlLayer2(unkE8[unk2BC]->m_sceneModel);
    }
    if (unkE8[unk2BC + 2] != NULL) {
        m_scene->removeMdlLayer2(unkE8[unk2BC + 2]->m_sceneModel);
    }
    m_scene->removeAnmScn();
    unkA0 = *resFile;
    unk2BC++;
    if (unk2BC >= 2) {
        unk2BC = 0;
    }
    if (unkE8[unk2BC] != NULL) {
        delete unkE8[unk2BC];
    }
    if (unkE8[unk2BC + 2] != NULL) {
        delete unkE8[unk2BC + 2];
    }
    MuObject* object;
    sprintf(name, "MenDisplay2Bg%04d_TopN", bgNo);
    object = MuObject::create(&unkA0, name, 0x10, NULL, Heaps::MenuInstance);
    {
        char animName[0x40];
        strcpy(animName, name);
        strcat(animName, "__0");
        object->changeAnimN(animName);
        if (object->m_modelAnim != NULL) {
            object->m_modelAnim->setUpdateRate(0.0f);
        }
    }
    unkE8[unk2BC] = object;
    m_scene->addMdlLayer2(object->m_sceneModel);
    object->changeAnimN(name);
    sprintf(name, "MenDisplay2Coll%04d_TopN", bgNo);
    object = MuObject::create(&unkA0, name, 0x18, NULL, Heaps::MenuInstance);
    {
        char animName[0x40];
        strcpy(animName, name);
        strcat(animName, "__0");
        object->changeAnimN(animName);
        if (object->m_modelAnim != NULL) {
            object->m_modelAnim->setUpdateRate(0.0f);
        }
    }
    unkE8[unk2BC + 2] = object;
    u32 isWidescreen = g_GameGlobal->getGlobalRecordMenuDatap()->m_isWidescreen;
    sprintf(name, "FigureDisplay2_%02d%s", bgNo, isWidescreen ? "_wide" : "");
    scn = unkA0.GetResAnmScn(name);
    scn.Bind(scn);
    m_scene->setAnmScn(&scn);
}

// TODO: clean up, give variables real names
namespace jj_9708 {
extern "C" {
void* create__5MuMsgFUlQ25Heaps8HeapTypeUl(u32, u32, u32);
void allocMsgBuf__5MuMsgFUlUl(void*, u32, u32);
void setMsgData__5MuMsgFPv(void*, void*);
void attachScnMdlSimple__5MuMsgFUlPQ34nw4r3g3d12ScnMdlSimpleUlf(void*, u32, void*, u32, float);
void getHScale__5MuMsgFUlf(void*, u32, float);
void setBufField34__7MessageFii(void*, u32, u32);
int getReturnStatus__14gfFileIOHandleCFv(const void*);
void* getBuffer__14gfFileIOHandleCFv(const void*);
void release__14gfFileIOHandleFv(void*);
}

extern "C" void initMsg__14tyFigDisp2TaskFv(u8* s) {
    void* data;
    void** holder;
    u8* p;
    int i;
    void* msg;
    msg = create__5MuMsgFUlQ25Heaps8HeapTypeUl(1, 0x2a, 0x2b);
    *reinterpret_cast<void**>(s + 0xd4) = msg;
    allocMsgBuf__5MuMsgFUlUl(msg, 0x100, 7);
    if (getReturnStatus__14gfFileIOHandleCFv(s + 0x284) == 0x15) {
        data = 0;
    } else {
        data = getBuffer__14gfFileIOHandleCFv(s + 0x284);
        release__14gfFileIOHandleFv(s + 0x284);
    }
    setMsgData__5MuMsgFPv(msg, data);

    holder = *reinterpret_cast<void***>(s + 0x118);
    attachScnMdlSimple__5MuMsgFUlPQ34nw4r3g3d12ScnMdlSimpleUlf(msg, 0, holder[4], 0, 0.0625f);
    getHScale__5MuMsgFUlf(msg, 0, 0.75f);
    setBufField34__7MessageFii(*reinterpret_cast<void**>(reinterpret_cast<u8*>(msg) + 8), 0, 7);
    attachScnMdlSimple__5MuMsgFUlPQ34nw4r3g3d12ScnMdlSimpleUlf(msg, 6, holder[4], 1, 0.0625f);
    setBufField34__7MessageFii(*reinterpret_cast<void**>(reinterpret_cast<u8*>(msg) + 8), 6, 7);

    p = s;
    for (i = 0; i < 4; i++) {
        void** h = *reinterpret_cast<void***>(p + 0x11c);
        attachScnMdlSimple__5MuMsgFUlPQ34nw4r3g3d12ScnMdlSimpleUlf(msg, i + 1, h[4], 0, 0.0625f);
        getHScale__5MuMsgFUlf(msg, i + 1, 0.75f);
        setBufField34__7MessageFii(*reinterpret_cast<void**>(reinterpret_cast<u8*>(msg) + 8), i + 1, 7);
        p += 4;
    }

    if (getReturnStatus__14gfFileIOHandleCFv(s + 0x288) == 0x15) {
        data = 0;
    } else {
        data = getBuffer__14gfFileIOHandleCFv(s + 0x288);
        release__14gfFileIOHandleFv(s + 0x288);
    }
    *reinterpret_cast<void**>(s + 0xdc) = data;
    if (getReturnStatus__14gfFileIOHandleCFv(s + 0x28c) == 0x15) {
        data = 0;
    } else {
        data = getBuffer__14gfFileIOHandleCFv(s + 0x28c);
        release__14gfFileIOHandleFv(s + 0x28c);
    }
    *reinterpret_cast<void**>(s + 0xe0) = data;
}
}

void tyFigDisp2Task::setFigSlotIconCursorState(int slot, bool isOn) {
    float frame = unk4C[slot].unk0 ? 2.0f : 0.0f;
    if (isOn) {
        frame += 1.0f;
    }
    unkE8[slot + 13]->setFrameVisible(frame);
    struct { MuObject* cursor; } work;
    work.cursor = unkE8[17];
    m_scene->removeMdlLayer2(work.cursor->m_sceneModel);
    if (isOn && unk4C[slot].unk0) {
        m_scene->addMdlLayer2(work.cursor->m_sceneModel);
        float x;
        float z;
        Vec3f pos;
        Vec3f objScale;
        Vec3f trans;
        x = unk4C[slot].unk8;
        trans.m_x = unkE8[slot + 4]->m_trans.m_x;
        trans.m_y = unkE8[slot + 4]->m_trans.m_y;
        trans.m_z = unkE8[slot + 4]->m_trans.m_z;
        z = unk4C[slot].unkC;
        float y = trans.m_y;
        pos.m_x = x;
        pos.m_y = y;
        pos.m_z = z;
        work.cursor->setTrans(&pos);
        const Matrix& node = getFigStandNodeMatrix(slot);
        Matrix mtx(true);
        mtx = node;
        Vec3f scale;
        getScalingFactor(&mtx, &scale);
        tyFigListData* data = &m_list->m_data[unk4C[slot].unk0 ? unk4C[slot].unk4 : -1];
        float size = data->unk38 * scale.m_x;
        objScale.m_x = size;
        objScale.m_y = 1.0f;
        objScale.m_z = size;
        work.cursor->setObjScale(&objScale);
    }
}

static char lbl_2_data_1238[] = "/toy/fig/%s.brres";

void tyFigDisp2Task::dispCommandCursor(int row, int slot) {
    for (int i = 0; i < 4; i++) {
        setFigSlotIconCursorState(i, false);
    }
    if (row == 0) {
        setFigSlotIconCursorState(slot, true);
    }
    static float frames[4] = { 0.0f, 1.0f, 2.0f, 3.0f };
    float frame = frames[row];
    MuObject* object = unkE8[12];
    object->setFrameVisible(frame);
    object->setFrameNode(frame);
    for (int i = 0; i < 4; i++) {
        m_msg->printf(i + 1, "");
    }
    if (row == 0) {
        m_msg->printIndex(slot + 1, unk4C[slot].unk0 != 0 ? 4 : 3);
        m_msg->printf(0, "");
    } else {
        static u8 messages[4] = { 0, 0, 1, 2 };
        m_msg->printIndex(0, messages[row]);
    }
}

static const float lbl_2_rodata_360[] = { 4.0f };

void tyFigDisp2Task::processDefault() {
    fn_800B9984(&unk190);
    if (unk23C != unk238) {
        InitFunc init = lbl_2_rodata_218[unk238].m_init;
        if (init != NULL) {
            init(this);
        }
        unk23C = unk238;
    }
    MainFunc main = lbl_2_rodata_218[unk238].m_main;
    if (main != NULL) {
        unk238 = main(this);
    }
    figureBlinkMain();
}

void tyFigDisp2Task::figureBlinkMain() {
    cmPhotoController* controller =
        dynamic_cast<cmPhotoController*>(CameraController::getInstance()->m_currentController);
    gfCamera* camera = &controller->getCameraManager()->m_cameras[0];
    bool isShown[4];
    int i;
    if ((u32)unk238 <= 1) {
        return;
    }
    for (i = 0; i < 4; i++) {
        isShown[i] = false;
        if (unk4C[i].unk0) {
            if (unk2EC[i] <= 0) {
                isShown[i] = true;
            } else {
                unk2EC[i]--;
                if (unk2EC[i] % 16 >= 8 || unk2EC[i] <= 0) {
                    isShown[i] = true;
                }
            }
        }
    }
    Vec3f center;
    center.m_x = camera->m_centerPos.m_x;
    center.m_y = camera->m_centerPos.m_y;
    center.m_z = camera->m_centerPos.m_z;
    Vec2f posXZ;
    Vec2f centerXZ;
    centerXZ.m_x = center.m_x;
    centerXZ.m_y = center.m_z;
    for (i = 0; i < 4; i++) {
        if (isShown[i]) {
            Vec3f pos;
            Vec3f trans;
            pos.m_x = unk4C[i].unk8;
            pos.m_z = unk4C[i].unkC;
            trans.m_x = unkE8[i + 4]->m_trans.m_x;
            trans.m_y = unkE8[i + 4]->m_trans.m_y;
            trans.m_z = unkE8[i + 4]->m_trans.m_z;
            pos.m_y = trans.m_y;
            if (pos.m_y <= center.m_y && 20.0f + pos.m_y >= center.m_y) {
                posXZ.m_x = pos.m_x;
                posXZ.m_y = pos.m_z;
                Vec2f diff;
                diff.m_x = posXZ.m_x - centerXZ.m_x;
                diff.m_y = posXZ.m_y - centerXZ.m_y;
                float square = diff.lengthSq();
                float distance;
                if ((float)__fabs(square) <= 1.17549435e-38f) {
                    distance = 0.0f;
                } else {
                    distance = square * rsqrtf(square);
                }
                if (distance < 20.0f) {
                    isShown[i] = false;
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        struct { nw4r::g3d::ScnMdlExpand* group; } work;
        work.group = unk168[i];
        m_scene->removeMdlLayer2((nw4r::g3d::ScnMdl*)work.group);
        if (isShown[i]) {
            m_scene->addMdlLayer2((nw4r::g3d::ScnMdl*)work.group);
        }
    }
}

void tyFigDisp2Task::processAnim() {
    m_scene->updateFrame();
}

void tyFigDisp2Task::prepareFigMdl(int slot, int figId, nw4r::g3d::ResFile* resFile) {
    MuObject* figure = MuObject::create(resFile, 0x12, NULL, 0, Heaps::MenuResource);
    unkE8[slot + 4] = figure;
        MuObject* stand;
    tyFigListData* data;
    nw4r::g3d::ScnMdlExpand* group = nw4r::g3d::ScnMdlExpand::Construct(gfHeapManager::getMEMAllocator(Heaps::MenuResource), NULL, 1, figure->m_sceneModel);
    unk168[slot] = group;
    stand = unkE8[slot + 8];
    group->PushBack(stand->m_sceneModel, "pos00");
    data = &m_list->m_data[figId];
    Vec3f pos;
    Vec3f rot;
    Vec3f scale;
    figure->getPos(&pos, "transN");
    const Vec3f& offset = Vec3f(data->unk28.m_x, data->unk28.m_y, data->unk28.m_z);
    Vec3fAdd(&pos, &pos, &offset);
    figure->setPos(&pos, "transN");
    figure->getRotate(&rot, "transN");
    rot.m_y += data->unk3C;
    figure->setScale("transN", &rot);
    figure->getAnimScale(&scale, "transN");
    Vec3fScale(&scale, &scale, data->unk34);
    figure->setObjScale(&scale);
    Vec3f standScale(data->unk38, 1.0f, data->unk38);
    stand->setRotate("TopN", &standScale);
    unk4C[slot].unk0 = 1;
    unk4C[slot].unk4 = figId;
    m_scene->addMdlLayer2((nw4r::g3d::ScnMdl*)group);
}

// The radius of the stand of the figure in a slot.
float tyFigDisp2Task::getFigRadius(int slot, const Vec3f& scale) {
    const float standRadius = 6.965f;
    tyFigListData* data = &m_list->m_data[getFigId(slot)];
    return standRadius * (data->unk38 * scale.m_x);
}

void tyFigDisp2Task::appearFig(int slot, int figId, nw4r::g3d::ResFile* resFile) {
    prepareFigMdl(slot, figId, resFile);
    float x;
    float y;
    float step;
    float posX;
    float z;
    Vec3f pos;
    Vec3f scale;
    Matrix mtx(true);
    const Matrix& stand = getFigStandNodeMatrix(slot);
    mtx = stand;
    getScalingFactor(&mtx, &scale);
    step = getFigRadius(slot, scale);
    float left, top, right, bottom;
    getCollisionArea(&left, &top, &right, &bottom);
    for (z = 0.0f; z < bottom - step; z += step) {
        if (findFigAppearPosX(&x, slot, z)) {
            break;
        }
        if (z > 0.0f && findFigAppearPosX(&x, slot, -z)) {
            break;
        }
    }
    y = getCorrectFigY(slot, x, z);
    // MATCH-ONLY: the two locals live in a struct, which gives them the registers of an inlined function's locals.
    struct {
        MuObject* figure;
        unk4C_t* figPos;
    } work;
    {
        posX = x;
        work.figure = unkE8[slot + 4];
        const Matrix& stand = getFigStandNodeMatrix(slot);
        Matrix node(true);
        node = stand;
        const Vec3f& origin = Vec3f(0.0f, 0.0f, 0.0f);
        Vec3f trans;
        Vec3f offset;
        node.mulPos(&origin, &offset);
        trans.m_z = z + offset.m_z;
        trans.m_y = 1.5f + (y + offset.m_y);
        trans.m_x = posX + offset.m_x;
        work.figure->setTrans(&trans);
        work.figPos = &unk4C[slot];
        work.figPos->unk8 = posX;
        work.figPos->unkC = z;
    }
    {
        Vec3f rot(0.0f, 0.0f, 0.0f);
        unkE8[(u32)(slot + 4)]->setObjRotate(&rot);
        work.figPos->unk10 = 0.0f;
    }
    pos.m_x = x;
    pos.m_y = y;
    pos.m_z = z;
    dynamic_cast<cmPhotoController*>(CameraController::getInstance()->m_currentController)->setFigPosList(slot, &pos);
}

int tyFigDisp2Task::findFigAppearPosX(float* result, int index, float value) {
    Vec3f position;
    Matrix matrix(true);
    matrix = getFigStandNodeMatrix(index);
    Vec3f scale;
    getScalingFactor(&matrix, &scale);

    float step = getFigRadius(index, scale);

    float left, top, right, bottom;
    if (getCollisionArea(&left, &top, &right, &bottom) == 0) {
        left = -10000.0f;
        right = 10000.0f;
    }

    float distance = 0.0f;
    for (; distance < right - step; distance += step) {
        if (correctFig(&position, index, distance, value) == 0) {
            *result = distance;
            return 1;
        }
        if (distance > 0.0f) {
            if (correctFig(&position, index, -distance, value) == 0) {
                *result = -distance;
                return 1;
            }
        }
    }
    return 0;
}

Matrix tyFigDisp2Task::getFigStandNodeMatrix(int slot) {
    Matrix mtx(true);
    MuObject* figure = unkE8[slot + 4];
    Vec3f rot;
    Vec3f scale;
    rot.m_x = figure->unk48.m_x;
    rot.m_y = figure->unk48.m_y;
    rot.m_z = figure->unk48.m_z;
    const Vec3f& objScale = figure->getObjScale();
    scale.m_x = objScale.m_x;
    scale.m_y = objScale.m_y;
    scale.m_z = objScale.m_z;
    mtx.setSRT(scale, rot, Vec3f(0.0f, 0.0f, 0.0f));
    Matrix node(true);
    node = figure->getNodeMatrix("TopN");
    mtx.mul(&node, &mtx);
    node = figure->getNodeMatrix("rotN");
    mtx.mul(&node, &mtx);
    node = figure->getNodeMatrix("pos00");
    mtx.mul(&node, &mtx);
    Matrix& result = mtx;
    return result;
}


// The tilt of a stick axis without its dead zone, -1 to 1.
float getStickRatio(char value) {
    const int deadZone = 30;
    float ratio;
    s8 tilt = value < 0 ? -value : value;
    if (tilt > deadZone) {
        ratio = (float)(tilt - deadZone) / 98.0f;
        if (value < 0) ratio = -ratio;
    } else {
        ratio = 0.0f;
    }
    return ratio;
}

void tyFigDisp2Task::getStick(float* x, float* y) {
    float stickX = 0.0f;
    float stickY = 0.0f;
    for (int i = 0; i < 8 && 0.0f == stickX && 0.0f == stickY; i++) {
        gfPadStatus status;
        g_gfPadSystem->getSysPadStatus(i, &status);
        if (status.m_error == gfPadError::NONE) {
            if (status.m_buttonsCurrentFrame2.bits & 0xF) {
                if (status.m_buttonsCurrentFrame2.bits & 8) stickY = 1.0f;
                if (status.m_buttonsCurrentFrame2.bits & 4) stickY = -1.0f;
                if (status.m_buttonsCurrentFrame2.bits & 8) stickY = 1.0f;
                if (status.m_buttonsCurrentFrame2.bits & 2) stickX = 1.0f;
                if (status.m_buttonsCurrentFrame2.bits & 1) stickX = -1.0f;
            } else if (status.m_controllerType != gfPadType::WIIMOTE) {
                stickX = getStickRatio(status.m_stickX);
                stickY = getStickRatio(status.m_stickY);
            }
        }
    }
    *x = stickX;
    *y = stickY;
}

float tyFigDisp2Task::getRotControl() {
    float rot = 0.0f;
    for (int i = 0; i < 8 && 0.0f == rot; i++) {
        gfPadStatus status;
        g_gfPadSystem->getSysPadStatus(i, &status);
        if (status.m_error == gfPadError::NONE) {
            switch (status.m_controllerType) {
            case gfPadType::GCC:
            case gfPadType::WII_CLASSIC: {
                rot = getStickRatio(status.m_subStickX);
                break;
            }
            case gfPadType::NUNCHUK:
                if (status.m_buttonsCurrentFrame2.bits & 0x400) rot = 1.0f;
                if (status.m_buttonsCurrentFrame2.bits & 0x10) rot = -1.0f;
                break;
            case gfPadType::WIIMOTE:
                if (status.m_buttonsCurrentFrame2.bits & 0x200000) rot = 1.0f;
                if (status.m_buttonsCurrentFrame2.bits & 0x400000) rot = -1.0f;
                break;
            }
        }
    }
    return rot;
}

int tyFigDisp2Task::correctFig(Vec3f* outPos, int slot, float x, float z) {
    int isCorrected = 0;
    Vec3f pos(x, 0.0f, z);
    Vec3f other;
    Vec3f push;
    Vec3f diff;
    Vec3f scale;
    Vec3f otherScale;
    Vec3f disp;
    Matrix mtx(true);
    const Matrix& node = getFigStandNodeMatrix(slot);
    mtx = node;
    getScalingFactor(&mtx, &scale);
    float size = getFigRadius(slot, scale);
    other.m_z = 0.0f;
    other.m_y = 0.0f;
    other.m_x = 0.0f;
    for (int i = 0; i < 4; i++) {
        if (i != slot && isFig(i)) {
            other.m_x = unk4C[i].unk8;
            other.m_z = unk4C[i].unkC;
            Matrix otherMtx(true);
            otherMtx = getFigStandNodeMatrix(i);
            getScalingFactor(&otherMtx, &otherScale);
            float otherSize = getFigRadius(i, otherScale);
            Vec3fSub(&disp, &pos, &other);
            float square = disp.m_z * disp.m_z + (disp.m_x * disp.m_x + disp.m_y * disp.m_y);
            float distance;
            if ((float)__fabs(square) <= 1.17549435e-38f) {
                distance = 0.0f;
            } else {
                distance = square * rsqrtf(square);
            }
            float minDistance = size + otherSize;
            if (distance >= minDistance) {
                continue;
            }
            if (distance > 0.0f) {
                const float& rate = (minDistance - distance) / distance;
                Vec3fSub(&diff, &pos, &other);
                float diffY, diffX, diffZ, pushZ;
                diffX = diff.m_x;
                diffY = diff.m_y;
                diffZ = diff.m_z;
                diffX *= rate;
                diffY *= rate;
                pushZ = diffZ * rate;
                push.m_x = diffX;
                push.m_y = diffY;
                push.m_z = pushZ;
            } else {
                push.m_x = minDistance;
                push.m_y = 0.0f;
                push.m_z = 0.0f;
            }
            Vec3fAdd(&pos, &pos, &push);
            isCorrected = 1;
        }
    }
    float left, top, right, bottom;
    if (!getCollisionArea(&left, &top, &right, &bottom)) {
        return isCorrected;
    }
    if (pos.m_x < left + size) {
        pos.m_x = left + size;
        isCorrected = 1;
    }
    if (pos.m_x > right - size) {
        pos.m_x = right - size;
        isCorrected = 1;
    }
    if (pos.m_z < top + size) {
        pos.m_z = top + size;
        isCorrected = 1;
    }
    if (pos.m_z > bottom - size) {
        pos.m_z = bottom - size;
        isCorrected = 1;
    }
    if (isCorrected) {
        outPos->m_x = pos.m_x;
        outPos->m_y = pos.m_y;
        outPos->m_z = pos.m_z;
    }
    return isCorrected;
}

static const u8 lbl_2_rodata_38C[4] = { 0x13, 0x16, 0x15, 0x14 };

namespace nw4r {
namespace g3d {
struct ResVtxPosData {
    u8 unk0[0x1E];
    u16 numPos; // 0x1E
};

class ResVtxPos {
public:
    ResVtxPosData* m_data;
    ResVtxPos(void* data) : m_data((ResVtxPosData*)data) { }
    void GetVtxAttrFmt(GXCompCnt* count, GXCompType* type, u8* frac) const;
    void GetArray(const void** base, u8* stride) const;
};
}
}

// TODO: clean up, give variables real names
namespace jj_B048 {

extern "C" void* GetResVtxPos__Q34nw4r3g3d6ResMdlCFi(void* handle, int index);
extern "C" s32 GetResVtxPosNumEntries__Q34nw4r3g3d6ResMdlCFv(void* handle);
}

s32 tyFigDisp2Task::getCollisionArea(f32* arg1, f32* arg2, f32* arg3, f32* arg4) {
    char* self = (char*)this;
    void* sp8;
    Vec a;
    Vec b;
    char* base;
    char* p;
    char* obj;
    s32 count;
    s32 i;
    char* q;

    sp8 = 0;
    base = self + (*(s32*)(self + 0x2BC) + 2) * 4;
    p = *(char**)(base + 0xE8);
    obj = *(char**)(p + 0x10);
    sp8 = *(void**)(obj + 0xE8);
    count = jj_B048::GetResVtxPosNumEntries__Q34nw4r3g3d6ResMdlCFv(&sp8);
    if (count == 0) {
        return 0;
    }
    for (i = 0; (u32)i < (u32)count; i++) {
        q = (char*)jj_B048::GetResVtxPos__Q34nw4r3g3d6ResMdlCFi(&sp8, i);
        a = *(Vec*)(q + 0x20);
        b = *(Vec*)(q + 0x2C);
        if (i <= 0) {
            *arg1 = a.x;
            *arg2 = a.z;
            *arg3 = b.x;
            *arg4 = b.z;
        } else {
            if (a.x < *arg1) {
                *arg1 = a.x;
            }
            if (b.x > *arg3) {
                *arg3 = b.x;
            }
            if (a.z < *arg2) {
                *arg2 = a.z;
            }
            if (b.z > *arg4) {
                *arg4 = b.z;
            }
        }
    }
    return 1;
}

float tyFigDisp2Task::getCorrectFigY(int slot, float x, float z) {
    const float unitLength = 1.0f;
    const float lowestHeight = -10000.0f;
    float squareSize;
    Vec2f edge;
    Vec2f normal;
    Vec2f target(x, z);
    nw4r::g3d::ResMdl mdl(NULL);
    nw4r::g3d::ResVtxPos vtx(NULL);
    GXCompCnt compCnt;
    GXCompType compType;
    const Vec3f* positions;
    u8 frac = 0;
    u8 stride;
    float height = lowestHeight;
    mdl = unkE8[unk2BC + 2]->m_sceneModel->m_resMdl;
    u32 count = jj_B048::GetResVtxPosNumEntries__Q34nw4r3g3d6ResMdlCFv(&mdl);
    if (count == 0) {
        return 0.0f;
    }
    for (u32 i = 0; i < count; i++) {
        vtx.m_data = (nw4r::g3d::ResVtxPosData*)jj_B048::GetResVtxPos__Q34nw4r3g3d6ResMdlCFi(&mdl, i);
        vtx.GetVtxAttrFmt(&compCnt, &compType, &frac);
        vtx.GetArray((const void**)&positions, &stride);
        const Vec3f* first = positions;
        if (height >= first->m_y) {
            continue;
        }
        positions++;
        int j;
        for (j = 1; j < vtx.m_data->numPos - 1; j++) {
            const Vec3f* next = positions + 1;
            edge.set(positions->m_x - first->m_x, positions->m_z - first->m_z);
            normal.set(-(target.m_y - first->m_z), target.m_x - first->m_x);
            if (!(edge.m_x * normal.m_x + edge.m_y * normal.m_y > 0.0f)) {
                edge.set(next->m_x - positions->m_x, next->m_z - positions->m_z);
                normal.set(-(target.m_y - positions->m_z), target.m_x - positions->m_x);
                if (!(edge.m_x * normal.m_x + edge.m_y * normal.m_y > 0.0f)) {
                    edge.set(first->m_x - next->m_x, first->m_z - next->m_z);
                    normal.set(-(target.m_y - next->m_z), target.m_x - next->m_x);
                    if (!(edge.m_x * normal.m_x + edge.m_y * normal.m_y > 0.0f)) {
                        break;
                    }
                }
            }
            positions = next;
        }
        if (j < vtx.m_data->numPos - 1) {
            height = positions->m_y;
        }
    }
    Matrix mtx(true);
    mtx = getFigStandNodeMatrix(slot);
    Vec3f scale;
    getScalingFactor(&mtx, &scale);
    float size = getFigRadius(slot, scale);
    squareSize = size * size;
    for (u32 i = 0; i < count; i++) {
        vtx.m_data = (nw4r::g3d::ResVtxPosData*)jj_B048::GetResVtxPos__Q34nw4r3g3d6ResMdlCFi(&mdl, i);
        vtx.GetArray((const void**)&positions, &stride);
        if (height >= positions->m_y) {
            continue;
        }
        int j;
        for (j = 0; j < vtx.m_data->numPos; j++) {
            Vec2f position(positions->m_x, positions->m_z);
            Vec2f diff;
            diff.m_x = target.m_x - position.m_x;
            diff.m_y = target.m_y - position.m_y;
            if (diff.lengthSq() < squareSize) {
                break;
            }
            positions++;
        }
        if (j < vtx.m_data->numPos) {
            height = positions->m_y;
        }
    }
    for (u32 i = 0; i < count; i++) {
        vtx.m_data = (nw4r::g3d::ResVtxPosData*)jj_B048::GetResVtxPos__Q34nw4r3g3d6ResMdlCFi(&mdl, i);
        vtx.GetArray((const void**)&positions, &stride);
        const Vec3f* first = positions;
        if (height >= first->m_y) {
            continue;
        }
        positions++;
        int j;
        for (j = 1; j < vtx.m_data->numPos - 1; j++) {
            const Vec3f* next = positions + 1;
            float length;
            float distance;
            edge.m_y = positions->m_z - first->m_z;
            edge.m_x = positions->m_x - first->m_x;
            length = edge.length();
            if (length > 0.0f) {
                edge.scale(unitLength / length, &edge);
                normal.set(target.m_x - first->m_x, target.m_y - first->m_z);
                distance = edge.m_x * normal.m_x + edge.m_y * normal.m_y;
                if (distance >= 0.0f && distance <= length) {
                    edge.scale(distance, &edge);
                    Vec2f diff;
                    diff.m_x = normal.m_x - edge.m_x;
                    diff.m_y = normal.m_y - edge.m_y;
                    if (diff.lengthSq() < squareSize) {
                        break;
                    }
                }
            }
            edge.m_y = next->m_z - positions->m_z;
            edge.m_x = next->m_x - positions->m_x;
            length = edge.length();
            if (length > 0.0f) {
                edge.scale(unitLength / length, &edge);
                normal.set(target.m_x - positions->m_x, target.m_y - positions->m_z);
                distance = edge.m_x * normal.m_x + edge.m_y * normal.m_y;
                if (distance >= 0.0f && distance <= length) {
                    edge.scale(distance, &edge);
                    Vec2f diff;
                    diff.m_x = normal.m_x - edge.m_x;
                    diff.m_y = normal.m_y - edge.m_y;
                    if (diff.lengthSq() < squareSize) {
                        break;
                    }
                }
            }
            edge.m_y = first->m_z - next->m_z;
            edge.m_x = first->m_x - next->m_x;
            length = edge.length();
            if (length > 0.0f) {
                edge.scale(unitLength / length, &edge);
                normal.set(target.m_x - next->m_x, target.m_y - next->m_z);
                distance = edge.m_x * normal.m_x + edge.m_y * normal.m_y;
                if (distance >= 0.0f && distance <= length) {
                    edge.scale(distance, &edge);
                    Vec2f diff;
                    diff.m_x = normal.m_x - edge.m_x;
                    diff.m_y = normal.m_y - edge.m_y;
                    if (diff.lengthSq() < squareSize) {
                        break;
                    }
                }
            }
            positions = next;
        }
        if (j < vtx.m_data->numPos - 1) {
            height = positions->m_y;
        }
    }
    if (lowestHeight == height) {
        height = 0.0f;
    }
    if (!unk259) {
        height -= 1.48f;
    }
    return height;
}

// TODO: clean up, give variables real names
namespace jj_B918 {

static inline unsigned char readControllerMap(const unsigned char* map, int index)
{
    return index[map];
}

extern "C" {
void removeMdlLayer8__12scTyFigDisp2FPQ34nw4r3g3d6ScnMdl(void*, void*);
void addMdlLayer8__12scTyFigDisp2FPQ34nw4r3g3d6ScnMdl(void*, void*);
void setTrans__8MuObjectFP5Vec3f(void*, const float*);
}

}

static const u8 lbl_2_rodata_394[4] = { 0x1A, 0x1B, 0x1C, 0x1D };

void tyFigDisp2Task::setPhotoHelpVisible(int flag)
{
    using namespace jj_B918;
    char* self = (char*)this;
    gfPadStatus status;
    unsigned int index;

    removeMdlLayer8__12scTyFigDisp2FPQ34nw4r3g3d6ScnMdl(*(void**)(self + 0x40),
              *(void**)(*(char**)(self + 0x14c) + 0x10));

    const unsigned char* table = lbl_2_rodata_394;
    for (unsigned int i = 0; i < 4; ++i, ++table) {
        removeMdlLayer8__12scTyFigDisp2FPQ34nw4r3g3d6ScnMdl(*(void**)(self + 0x40),
                  *(void**)(*(char**)(self + 0xe8 + *table * 4) + 0x10));
    }

    addMdlLayer8__12scTyFigDisp2FPQ34nw4r3g3d6ScnMdl(*(void**)(self + 0x40),
              *(void**)(*(char**)(self + 0x14c) + 0x10));

    g_gfPadSystem->getSysPadStatus(*(int*)(self + 0x25c), &status);

    void* context = *(void**)(self + 0x40);
    table = lbl_2_rodata_394;
    unsigned int padType = status.m_controllerType;
    table += padType;
    index = *table;

    addMdlLayer8__12scTyFigDisp2FPQ34nw4r3g3d6ScnMdl(context,
              *(void**)(*(char**)(self + 0xe8 + index * 4) + 0x10));

    void* object = *(void**)(self + 0xe8 + (unsigned char)index * 4);
    if (flag) {
        float pos[3];
        pos[0] = 0.0f;
        pos[1] = 0.0f;
        pos[2] = 0.0f;
        setTrans__8MuObjectFP5Vec3f(object, pos);
    } else {
        float pos[3];
        pos[0] = 0.0f;
        pos[1] = 50.0f;
        pos[2] = 0.0f;
        setTrans__8MuObjectFP5Vec3f(object, pos);
    }
}

static const u32 lbl_2_rodata_3A0[4] = { 0x200, 0x200, 0x40, 0x400 };
static const u32 lbl_2_rodata_3B0[4] = { 0x10, 0xC000, 0x200000, 0x200000 };

// TODO: clean up, give variables real names
namespace jj_BA2C {
extern "C" {
void readRequest__14gfFileIOHandleFPCcQ25Heaps8HeapTypeii(void* self, const char* name, int heap, int a, int b);
void readRequest__14gfFileIOHandleFPCcPvii(void* self, const char* name, void* buf, int a, int b);
void* getGlobalRecordMenuDatap__10GameGlobalFv(void* global);
extern void* g_GameGlobal;

void fn_2_BA2C(u8* self) {
    const int bgBufferCount = 2;
    char buf[64];
    readRequest__14gfFileIOHandleFPCcQ25Heaps8HeapTypeii(self + 0x264, lbl_2_data_EFC, 0x2b, 0, 0);
    readRequest__14gfFileIOHandleFPCcQ25Heaps8HeapTypeii(self + 0x268, lbl_2_data_F20, 0x2b, 0, 0);
    readRequest__14gfFileIOHandleFPCcQ25Heaps8HeapTypeii(self + 0x26c, lbl_2_data_F38, 0x2b, 0, 0);
    readRequest__14gfFileIOHandleFPCcQ25Heaps8HeapTypeii(self + 0x270, lbl_2_data_F58, 0x2b, 0, 0);
    readRequest__14gfFileIOHandleFPCcQ25Heaps8HeapTypeii(self + 0x274, lbl_2_data_F70, 0x2b, 0, 0);
    readRequest__14gfFileIOHandleFPCcQ25Heaps8HeapTypeii(self + 0x278, lbl_2_data_F8C, 0x2b, 0, 0);
    u8* rec = (u8*)getGlobalRecordMenuDatap__10GameGlobalFv(g_GameGlobal);
    u8* handle = self + 0x280;
    char* name = lbl_2_data_FE4;
    if ((rec[0x28] >> 7) & 1) {
        name = lbl_2_data_FB4;
    }
    readRequest__14gfFileIOHandleFPCcQ25Heaps8HeapTypeii(handle, name, 0x2b, 0, 0);
    readRequest__14gfFileIOHandleFPCcQ25Heaps8HeapTypeii(self + 0x284, lbl_2_data_1010, 0x2b, 0, 0);
    readRequest__14gfFileIOHandleFPCcQ25Heaps8HeapTypeii(self + 0x288, lbl_2_data_1030, 0x2b, 0, 0);
    readRequest__14gfFileIOHandleFPCcQ25Heaps8HeapTypeii(self + 0x28c, lbl_2_data_1050, 0x2b, 0, 0);
    sprintf(buf, lbl_2_data_11B8, self[0x44]);
    readRequest__14gfFileIOHandleFPCcPvii(self + 0x290, buf, *(void**)(self + *(int*)(self + 0x2b8) * 4 + 0x2b0), 0, 0);
    int n = *(int*)(self + 0x2b8) + 1;
    *(int*)(self + 0x2b8) = n;
    if (n >= bgBufferCount) {
        *(int*)(self + 0x2b8) = 0;
    }
}
}
}

static MuAnimIdxData lbl_2_data_127C[3] = {
    { 0.0f, 0.0f, 0, 0, 0x12 },
    { 0.0f, 19.0f, 0, 0, 0x12 },
    { 20.0f, 38.0f, 0, 0, 0x12 },
};

// TODO: clean up, give variables real names
namespace jj_BBC4 {
extern "C" {
int isReady__14gfFileIOHandleCFv(const void*);
int isLoadFinish__20tyFigListDataManagerFv(void*);
int getReturnStatus__14gfFileIOHandleCFv(const void*);
void* getBuffer__14gfFileIOHandleCFv(const void*);
void release__14gfFileIOHandleFv(void*);
void Init__Q34nw4r3g3d7ResFileFPv(void*);
void* GetResAnmScn__Q34nw4r3g3d7ResFileCFi(void*, int);
void Bind__Q34nw4r3g3d9ResAnmScnFQ34nw4r3g3d9ResAnmScn(void*, void*);
void setInfoCamAnm__12scTyFigDisp2FPQ34nw4r3g3d9ResAnmScn(int, void*);
void setCameraFromScene__12scTyFigDisp2Fv(int);
void addMdlLayer8__12scTyFigDisp2FPQ34nw4r3g3d6ScnMdl(int, int);
void initMsg__14tyFigDisp2TaskFv(void*);
void setAnimIdx__8MuObjectFP13MuAnimIdxDatab(int, void*, int);
void endKeepScreen__17gfKeepFrameBufferFv(void*);
extern char* g_gfApplication;
}

extern "C" int fn_2_BBC4(void* arg0) {
    char* self = (char*)arg0;
    void* buf;
    int i = 0;
    char* h = self + 0x264;
    do {
        if (!isReady__14gfFileIOHandleCFv(h)) {
            return 0;
        }
        i++;
        h += 4;
    } while (i < 11);

    if (!isLoadFinish__20tyFigListDataManagerFv(*(void**)(self + 0xD8))) {
        return 0;
    }
    if (!isReady__14gfFileIOHandleCFv(self + 0x290)) {
        return 0;
    }

    void* sp10;
    void* spC;
    int sp8;
    ((tyFigDisp2Task*)self)->createModel();
    sp8 = 0;
    buf = 0;
    setCameraFromScene__12scTyFigDisp2Fv(*(int*)(self + 0x40));
    spC = buf;
    if (getReturnStatus__14gfFileIOHandleCFv(self + 0x280) == 0x15) {
        buf = 0;
    } else {
        buf = getBuffer__14gfFileIOHandleCFv(self + 0x280);
        release__14gfFileIOHandleFv(self + 0x280);
    }
    if (buf != 0) {
        spC = buf;
        Init__Q34nw4r3g3d7ResFileFPv(&spC);
    }
    *(void**)(self + 0xE4) = spC;

    void* r = GetResAnmScn__Q34nw4r3g3d7ResFileCFi(self + 0xE4, 0);
    sp8 = (int)r;
    sp10 = r;
    Bind__Q34nw4r3g3d9ResAnmScnFQ34nw4r3g3d9ResAnmScn(&sp8, &sp10);
    setInfoCamAnm__12scTyFigDisp2FPQ34nw4r3g3d9ResAnmScn(*(int*)(self + 0x40), &sp8);
    initMsg__14tyFigDisp2TaskFv(self);

    int n = *(int*)(self + 0x2B8) - 1;
    if (n < 0) {
        n = 1;
    }
    *(void**)(self + 0xA0) = *(void**)(self + 0x2B0 + n * 4);
    Init__Q34nw4r3g3d7ResFileFPv(self + 0xA0);
    release__14gfFileIOHandleFv(self + 0x290);

    unsigned char* u = (unsigned char*)self;
    int cnt = 0;
    if (((u[0x4C]) >> 7) & 1) {
        cnt = 1;
    }
    if (((u[0x60]) >> 7) & 1) {
        cnt += 1;
    }
    if (((u[0x74]) >> 7) & 1) {
        cnt += 1;
    }
    if (((u[0x88]) >> 7) & 1) {
        cnt += 1;
    }
    if (cnt > 0) {
        return 1;
    }

    endKeepScreen__17gfKeepFrameBufferFv(*(char**)&g_gfApplication + 0xD0);
    addMdlLayer8__12scTyFigDisp2FPQ34nw4r3g3d6ScnMdl(*(int*)(self + 0x40), *(int*)(self + 0x178));
    ((tyFigDisp2Task*)self)->changeBG(*(int*)(self + 0x254), (nw4r::g3d::ResFile*)(self + 0xA0));
    addMdlLayer8__12scTyFigDisp2FPQ34nw4r3g3d6ScnMdl(*(int*)(self + 0x40), *(int*)(self + 0x29C));

    char* p = self;
    for (int j = 0; j < 4; j++) {
        setAnimIdx__8MuObjectFP13MuAnimIdxDatab(*(int*)(p + 0x108), (char*)lbl_2_data_127C, 0);
        p += 4;
    }
    return 2;
}
}

// TODO: clean up, give variables real names

void tyFigDisp2Task::mainStepInitialFigLoadInit(tyFigDisp2Task* task) {
    char path[0x40];
    for (int i = 0; i < 4; i++) {
        if (task->unk4C[i].unk0) {
            sprintf(path, lbl_2_data_1238, task->m_list->m_data[task->unk4C[i].unk0 ? task->unk4C[i].unk4 : -1].name);
            task->unk264[11].readRequest(path, task->m_figBuf[i], 0, 0);
            task->unk294 = i;
            return;
        }
    }
}

int tyFigDisp2Task::mainStepInitialFigLoadMain(tyFigDisp2Task* task) {
    char path[0x40];
    if (!task->unk264[11].isReady()) {
        return 1;
    }
    nw4r::g3d::ResFile* resFile = &task->unkC4[task->unk294];
    *resFile = nw4r::g3d::ResFile(task->m_figBuf[task->unk294]);
    nw4r::g3d::ResFile::Init(resFile);
    task->unk264[11].release();
    for (task->unk294++; task->unk294 < 4; task->unk294++) {
        int slot = task->unk294;
        if (task->unk4C[slot].unk0) {
            sprintf(path, lbl_2_data_1238, task->m_list->m_data[task->unk4C[slot].unk0 ? task->unk4C[slot].unk4 : -1].name);
            task->unk264[11].readRequest(path, task->m_figBuf[slot], 0, 0);
            return 1;
        }
    }
    g_gfApplication->unkD0.endKeepScreen();
    task->m_scene->addMdlLayer8((nw4r::g3d::ScnMdl*)task->unk168[4]);
    task->changeBG(task->unk254, &task->unkA0);
    task->m_scene->addMdlLayer8((nw4r::g3d::ScnMdl*)task->m_scnGroup);
    struct { int i; } count;
    for (count.i = 0; count.i < 4; count.i++) {
        task->unkE8[count.i + 8]->setAnimIdx(lbl_2_data_127C, false);
    }
    for (int i = 0; i < 4; i++) {
        if (task->unk4C[i].unk0) {
            task->prepareFigMdl(i, task->unk4C[i].unk0 ? task->unk4C[i].unk4 : -1, &task->unkC4[i]);
            float angle;
            float x = task->unk4C[i].unk8;
            float z = task->unk4C[i].unkC;
            float y = task->getCorrectFigY(i, x, z);
            MuObject* const& figure = (MuObject*)task->unkE8[i + 4];
            const Matrix& node = task->getFigStandNodeMatrix(i);
            Matrix mtx(true);
            mtx = node;
            const Vec3f& origin = Vec3f(0.0f, 0.0f, 0.0f);
            Vec3f trans;
            Vec3f offset;
            mtx.mulPos(&origin, &offset);
            float transZ = z + offset.m_z;
            float transY = 1.5f + (y + offset.m_y);
            float transX = x + offset.m_x;
            trans.m_z = transZ;
            trans.m_x = transX;
            trans.m_y = transY;
            figure->setTrans(&trans);
            unk4C_t* figPos = &task->unk4C[i];
            figPos->unk8 = x;
            figPos->unkC = z;
            angle = task->unk4C[i].unk10;
            Vec3f rot(0.0f, angle, 0.0f);
            task->unkE8[(u32)(i + 4)]->setObjRotate(&rot);
            task->unk4C[i].unk10 = angle;
        }
    }
    return 3;
}

void tyFigDisp2Task::mainStepNoFigureInit(tyFigDisp2Task* task) {
    task->m_msg->printIndex(6, 5, NULL);
}

// TODO: clean up, give variables real names
namespace jj_C1F8 {

struct Vec2 {
    float x, y;
    Vec2() {}
    Vec2(const Vec2& other) { x = other.x; y = other.y; }
};
struct PadCopy {
    int words[6];
    Vec2 vectors[3];
    unsigned char b0, b1, b2, b3, b4, b5, b6, b7, b8;
    int last;
};

static inline gfPadStatus getSysPad() {
    gfPadStatus status;
    g_gfPadSystem->getSysPadStatus(0xf0, &status);
    return status;
}
}

int tyFigDisp2Task::mainStepNoFigureMain(tyFigDisp2Task* task) {
    using namespace jj_C1F8;
    char* self = (char*)task;
    PadCopy status(*(PadCopy*)&getSysPad());
    if ((status.words[3] != 0) || (*(int*)(self + 0x19c) != 0)) {
        MuMsg* msg = *(MuMsg**)(self + 0xd4);
        msg->printf(6, "");
        if (status.words[3] & 0x1100) {
            return 4;
        }
        return 3;
    }
    return *(int*)(self + 0x238);
}

void tyFigDisp2Task::mainStepSelCommandInit(tyFigDisp2Task* task) {
    u8* self = (u8*)task;
    cmPhotoController* controller = dynamic_cast<cmPhotoController*>(CameraController::getInstance()->m_currentController);
    ((tyFigDisp2Task*)self)->dispCommandCursor(*(u32*)(self + 0x240), *(u32*)(self + 0x244));
    self[0x230] = 1;
    task->unk2FC = controller->unk28_0.unk18;
}

namespace jj_DC58 {
static inline gfPadStatus getSysPad() {
    gfPadStatus status;
    g_gfPadSystem->getSysPadStatus(0xF0, &status);
    return status;
}

static inline void copyPadStatus(gfPadStatus& destination, const gfPadStatus& source) {
    destination.m_buttonsCurrentFrame = source.m_buttonsCurrentFrame;
    destination.m_buttonsCurrentFrame2 = source.m_buttonsCurrentFrame2;
    destination.m_buttonsHeld = source.m_buttonsHeld;
    destination.m_buttonsPressedThisFrame = source.m_buttonsPressedThisFrame;
    destination.m_buttonsReleasedThisFrame = source.m_buttonsReleasedThisFrame;
    destination.m_buttonsPressedThisFrame2 = source.m_buttonsPressedThisFrame2;
    destination._0x18 = source._0x18;
    destination._0x1c = source._0x1c;
    destination._0x20 = source._0x20;
    destination._0x24 = source._0x24;
    destination._0x28 = source._0x28;
    destination._0x2c = source._0x2c;
    destination.m_stickX = source.m_stickX;
    destination.m_stickY = source.m_stickY;
    destination.m_subStickX = source.m_subStickX;
    destination.m_subStickY = source.m_subStickY;
    destination.m_lTriggerAnalog = source.m_lTriggerAnalog;
    destination.m_rTriggerAnalog = source.m_rTriggerAnalog;
    destination._0x36 = source._0x36;
    destination._0x37 = source._0x37;
    destination.m_error = source.m_error;
    destination.m_controllerType = source.m_controllerType;
}
}

int tyFigDisp2Task::mainStepSelCommandMain(tyFigDisp2Task* task) {
    cmPhotoController* controller =
        dynamic_cast<cmPhotoController*>(CameraController::getInstance()->m_currentController);
    int buttons = task->unk190.m_trigger;
    gfPadStatus status;
    jj_DC58::copyPadStatus(status, jj_DC58::getSysPad());
    int row = task->unk240;
    int slot = task->m_figSlot;
    fn_800A8C18(controller, 1);
    int figNo = controller->unk28_0.unk18;
    if (task->unk2FC != figNo) {
        if (figNo >= 0) {
            task->unk2EC[figNo] = 30;
        }
        task->unk2FC = figNo;
    }
    if (buttons & 8) {
        if (row >= 1) {
            int next = row - 1;
            next = next > 0 ? next : 0;
            slot = next < 3 ? next : 3;
            row = 0;
        }
        task->unk190.initRepeatCounter(8);
    }
    if (buttons & 4) {
        if (row == 0) {
            int next = slot + 1 > 1 ? slot + 1 : 1;
            row = next < 3 ? next : 3;
        }
        task->unk190.initRepeatCounter(4);
    }
    if (buttons & 2) {
        if (row == 0) {
            slot++;
            if (slot >= 4) {
                slot = 0;
            }
            if (slot >= 3) {
                task->unk190.initRepeatCounter(2);
            }
        } else {
            row++;
            if (row >= 4) {
                row = 1;
            }
            if (row >= 3) {
                task->unk190.initRepeatCounter(2);
            }
        }
    }
    if (buttons & 1) {
        if (row == 0) {
            slot--;
            if (slot < 0) {
                slot = 3;
            }
            if (slot <= 0) {
                task->unk190.initRepeatCounter(1);
            }
        } else {
            row--;
            if (row < 1) {
                row = 3;
            }
            if (row <= 1) {
                task->unk190.initRepeatCounter(1);
            }
        }
    }
    if (row != task->unk240 || slot != task->m_figSlot) {
        g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
        task->dispCommandCursor(row, slot);
        task->unk240 = row;
        task->m_figSlot = slot;
        if (row == 0 && task->unk4C[slot].unk0 && slot != controller->unk28_0.unk18) {
            controller->unk28_0.unk18 = slot;
            controller->initCameraParam(slot);
            if (slot >= 0) {
                task->unk2EC[slot] = 30;
            }
            task->unk2FC = slot;
        }
    }
    u32 pressed = status.m_buttonsPressedThisFrame.bits;
    int step = task->unk238;
    if (pressed & 0x1100) {
        switch (row) {
        case 1: {
            int count = 0;
            for (int i = 0; i < 4; i++) {
                if (task->unk4C[i].unk0) {
                    count++;
                }
            }
            if (count > 0) {
                step = 13;
            }
            break;
        }
        case 0:
            if (task->unk4C[slot].unk0) {
                step = 7;
            } else {
                step = 4;
            }
            break;
        case 2:
            step = 9;
            break;
        case 3:
            step = 14;
            break;
        }
        if (step != task->unk238) {
            g_sndSystem->playSE((SndID)1, -1, 0, 0, -1);
            task->m_scene->removeMdlLayer2(task->unkE8[17]->m_sceneModel);
            task->unk190.unkA0_0 = 0;
        }
    }
    if (pressed & 0x200) {
        step = 16;
    }
    return step;
}

// Opens the table of the trophies; the ones that already stand on the screen are not offered again.
void tyFigDisp2Task::mainStepInFigListInit(tyFigDisp2Task* task) {
    task->unk184 = tyFigTableTask::create(&task->unkA4, task->unkDC, task->unkE0, task->m_list);
    for (int i = 0; i < 4; i++) {
        u32 id = task->unk4C[i].unk0 ? task->unk4C[i].unk4 : 0xFFFFFFFF;
        if (id != 0xFFFFFFFF) {
            tyFigTableTask* shown = task->unk184;
            if (shown->unk20C[id] != 0) {
                shown->unk20C[id]--;
                shown->drawListPage();
            }
        }
    }
    if (task->m_figIndex != 0xFFFFFFFF) {
        task->unk184->setFigureData(task->m_figIndex, task->unk24C);
    }
    task->m_scene->removeMdlLayer8((nw4r::g3d::ScnMdl*)task->unk168[4]);
}

// TODO: clean up, give variables real names
namespace jj_C9D4 {
extern "C" {
void addMdlLayer8__12scTyFigDisp2FPQ34nw4r3g3d6ScnMdl(void*, void*);
void exit__6gfTaskFv(void*);
}
}

int tyFigDisp2Task::mainStepInFigListMain(tyFigDisp2Task* task) {
    using namespace jj_C9D4;
    void* self = (void*)task;
    char* s = (char*)self;
    char* obj = *(char**)(s + 0x184);
    int state = *(int*)(obj + 0x44);
    switch (state)
    {
    case 3:
        exit__6gfTaskFv(obj);
        *(char**)(s + 0x184) = 0;
        addMdlLayer8__12scTyFigDisp2FPQ34nw4r3g3d6ScnMdl(*(char**)(s + 0x40), *(char**)(s + 0x178));
        return *(unsigned char*)(s + 0x250) ? 5 : 3;
    case 0:
        break;
    case 1:
    {
        int idx = *(int*)(obj + 0x140);
        *(int*)(s + 0x248) = *(int*)(obj + idx * 4 + 0x50);
        *(int*)(s + 0x24c) = *(int*)(obj + 0x12c);
        *(unsigned char*)(s + 0x250) = 1;
        break;
    }
    case 2:
        *(unsigned char*)(s + 0x250) = 0;
        break;
    default:
        break;
    }
    return *(int*)(s + 0x238);
}

void tyFigDisp2Task::mainStepLoadFigureInit(tyFigDisp2Task* task) {
    char path[0x40];
    int slot = task->m_figSlot;
    sprintf(path, lbl_2_data_1238, task->m_list->m_data[task->m_figIndex].name);
    task->unk264[11].readRequest(path, task->m_figBuf[slot], 0, 0);
}

// TODO: clean up, give variables real names
namespace jj_CB10 {
extern "C" bool isReady__14gfFileIOHandleCFv(const void*);
extern "C" void Init__Q34nw4r3g3d7ResFileFPv(void*);
extern "C" void playSE__9sndSystemF5SndIDiiii(void*, int, int, int, int, int);
extern "C" void release__14gfFileIOHandleFv(void*);
extern "C" void* g_sndSystem;
}

int tyFigDisp2Task::mainStepLoadFigureMain(tyFigDisp2Task* task) {
    using namespace jj_CB10;
    void* self = (void*)task;
    char* p = (char*)self;
    if (!isReady__14gfFileIOHandleCFv(p + 0x290)) return 5;

    int i = *(int*)(p + 0x244);
    char* q = p + i * 4;
    int x = *(int*)(q + 0x2A0);
    *(int*)(q + 0xC4) = x;

    i = *(int*)(p + 0x244);
    q = p + i * 4;
    Init__Q34nw4r3g3d7ResFileFPv(q + 0xC4);

    i = *(int*)(p + 0x244);
    ((tyFigDisp2Task*)self)->appearFig(i, *(int*)(p + 0x248), (nw4r::g3d::ResFile*)(p + i * 4 + 0xC4));
    playSE__9sndSystemF5SndIDiiii(jj_CB10::g_sndSystem, 0x1EE6, -1, 0, 0, -1);
    release__14gfFileIOHandleFv(p + 0x290);
    return 3;
}

// TODO: clean up, give variables real names
namespace jj_CBC0 {

extern "C" {
void addMdlLayer6__12scTyFigDisp2FPQ34nw4r3g3d6ScnMdl(void*, void*);
void setTrans__8MuObjectFP5Vec3f(MuObject*, const Vec3f*);
}
struct Entry {
    float x;
    float y;
    char pad[12];
};
inline void setPosition(Vec3f* p, float x, float z) { p->m_x = x; p->m_y = 0.0f; p->m_z = z; }
struct Menu {
    char pad0[0x40];
    void* field40;
    char pad44[0x10];
    Entry entries[1];
    char pad68[0xe8 - 0x68];
    MuObject* objects[18];
    MuObject* object130;
    char pad134[0x48];
    void* field17c;
    char pad180[0xc4];
    int index;
};
}

void tyFigDisp2Task::mainStepMoveFigInit(tyFigDisp2Task* task) {
    using namespace jj_CBC0;
    Menu* self = (Menu*)task;
    cmPhotoController* controller = dynamic_cast<cmPhotoController*>(CameraController::getInstance()->m_currentController);
    controller->unkC = 1;
    addMdlLayer6__12scTyFigDisp2FPQ34nw4r3g3d6ScnMdl(self->field40, self->field17c);
    Entry* entry = &self->entries[self->index];
    Vec3f pos;
    float x = entry->x;
    float z = entry->y;
    setPosition(&pos, x, z);
    setTrans__8MuObjectFP5Vec3f(self->object130, &pos);
    float zero = 0.0f;
    MuObject* obj;
    const unsigned char* p = lbl_2_rodata_38C;
    int i = 0;
    for (; i < 4; ++i, ++p) {
        obj = self->objects[*p];
        if (zero != obj->m_modelAnim->m_anmObjChrRes->GetUpdateRate()) {
            obj->m_modelAnim->m_anmObjChrRes->SetUpdateRate(zero);
            obj->setFrameNode(0.0f);
        }
    }
}

int tyFigDisp2Task::mainStepMoveFigMain(tyFigDisp2Task* task) {
    float speed = 0.05235988f;
    // MATCH-ONLY: the locals live in a struct, which gives them the registers of an inlined function's locals.
    struct {
        cmPhotoController* controller;
        int slot;
        MuObject* figure;
    } work;
    work.controller = dynamic_cast<cmPhotoController*>(CameraController::getInstance()->m_currentController);
    gfPadStatus status;
    // MATCH-ONLY: the struct around the pad status makes the first copy a copy of words, as a return value is.
    struct {
        gfPadStatus status;
    } pad, sysPad;
    g_gfPadSystem->getSysPadStatus(0xF0, &sysPad.status);
    pad = sysPad;
    status = pad.status;
    float stickX;
    float stickY;
    float angle;
    float x;
    float y;
    float z;
    Vec3f corrected;
    Vec3f figPos;
    Vec3f cursorPos;
    task->getStick(&stickX, &stickY);
    work.slot = task->m_figSlot;
    x = task->unk4C[work.slot].unk8;
    z = task->unk4C[work.slot].unkC;
    x += stickX;
    z -= stickY;
    if (task->correctFig(&corrected, work.slot, x, z)) {
        x = corrected.m_x;
        z = corrected.m_z;
    }
    y = task->getCorrectFigY(work.slot, x, z);
    {
        work.figure = task->unkE8[work.slot + 4];
        const Matrix& stand = task->getFigStandNodeMatrix(work.slot);
        Matrix node(true);
        node = stand;
        const Vec3f& origin = Vec3f(0.0f, 0.0f, 0.0f);
        Vec3f trans;
        Vec3f offset;
        node.mulPos(&origin, &offset);
        trans.m_z = z + offset.m_z;
        trans.m_y = 1.5f + (y + offset.m_y);
        trans.m_x = x + offset.m_x;
        work.figure->setTrans(&trans);
        unk4C_t* place = &task->unk4C[work.slot];
        place->unk8 = x;
        place->unkC = z;
    }
    work.controller->unk64_0 = x;
    work.controller->unk68 = z;
    figPos.m_x = x;
    figPos.m_y = y;
    figPos.m_z = z;
    work.controller->setFigPosList(work.slot, &figPos);
    cursorPos.m_x = x;
    cursorPos.m_y = y;
    cursorPos.m_z = z;
    task->unkE8[18]->setTrans(&cursorPos);
    {
        bool isPushed = stickX > 0.0f;
        MuObject* arrow = task->unkE8[22];
        if (isPushed) {
            if (0.0f == arrow->m_modelAnim->m_anmObjChrRes->GetUpdateRate()) {
                arrow->m_modelAnim->m_anmObjChrRes->SetUpdateRate(1.0f);
            }
        } else if (0.0f != arrow->m_modelAnim->m_anmObjChrRes->GetUpdateRate()) {
            arrow->m_modelAnim->m_anmObjChrRes->SetUpdateRate(0.0f);
            arrow->setFrameNode(0.0f);
        }
    }
    {
        bool isPushed = stickX < 0.0f;
        MuObject* arrow = task->unkE8[20];
        if (isPushed) {
            if (0.0f == arrow->m_modelAnim->m_anmObjChrRes->GetUpdateRate()) {
                arrow->m_modelAnim->m_anmObjChrRes->SetUpdateRate(1.0f);
            }
        } else if (0.0f != arrow->m_modelAnim->m_anmObjChrRes->GetUpdateRate()) {
            arrow->m_modelAnim->m_anmObjChrRes->SetUpdateRate(0.0f);
            arrow->setFrameNode(0.0f);
        }
    }
    {
        bool isPushed = stickY > 0.0f;
        MuObject* arrow = task->unkE8[21];
        if (isPushed) {
            if (0.0f == arrow->m_modelAnim->m_anmObjChrRes->GetUpdateRate()) {
                arrow->m_modelAnim->m_anmObjChrRes->SetUpdateRate(1.0f);
            }
        } else if (0.0f != arrow->m_modelAnim->m_anmObjChrRes->GetUpdateRate()) {
            arrow->m_modelAnim->m_anmObjChrRes->SetUpdateRate(0.0f);
            arrow->setFrameNode(0.0f);
        }
    }
    {
        bool isPushed = stickY < 0.0f;
        MuObject* arrow = task->unkE8[19];
        if (isPushed) {
            if (0.0f == arrow->m_modelAnim->m_anmObjChrRes->GetUpdateRate()) {
                arrow->m_modelAnim->m_anmObjChrRes->SetUpdateRate(1.0f);
            }
        } else if (0.0f != arrow->m_modelAnim->m_anmObjChrRes->GetUpdateRate()) {
            arrow->m_modelAnim->m_anmObjChrRes->SetUpdateRate(0.0f);
            arrow->setFrameNode(0.0f);
        }
    }
    angle = task->unk4C[task->m_figSlot].unk10;
    float turn = task->getRotControl();
    angle -= turn * speed;
    if (angle > 3.1415927f) {
        angle -= 6.2831855f;
    }
    if (angle <= -3.1415927f) {
        angle += 6.2831855f;
    }
    int turned = task->m_figSlot;
    Vec3f rot(0.0f, angle, 0.0f);
    task->unkE8[turned + 4]->setObjRotate(&rot);
    task->unk4C[turned].unk10 = angle;
    if (status.m_buttonsPressedThisFrame.bits & 0x1300) {
        g_sndSystem->playSE((SndID)1, -1, 0, 0, -1);
        cmPhotoController* photo = dynamic_cast<cmPhotoController*>(CameraController::getInstance()->m_currentController);
        photo->unkC = 0;
        task->m_scene->removeMdlLayer6((nw4r::g3d::ScnMdl*)task->unk168[5]);
        return 3;
    }
    return task->unk238;
}

void tyFigDisp2Task::mainStepClearFigInit(tyFigDisp2Task* task) {
    cmPhotoController* controller = dynamic_cast<cmPhotoController*>(CameraController::getInstance()->m_currentController);
    int index = -1;
loop:
    index++;
    if (index >= 4) index = 0;
    if (index == -1) {
        index = -1;
    } else if (!task->unk4C[index].unk0) {
        goto loop;
    }
    task->m_figSlot = index;
    for (int i = 0; i < 4; i++) {
        task->setFigSlotIconCursorState(i, 0);
    }
    task->setFigSlotIconCursorState(index, 1);
    MuObject* obj = task->unkE8[12];
    float frame = lbl_2_rodata_360[0];
    obj->setFrameVisible(frame);
    obj->setFrameNode(frame);
    *((char*)task + 0x230) = 1;
    task->unk2FC = controller->unk28_0.unk18;
}

int tyFigDisp2Task::mainStepClearFigMain(tyFigDisp2Task* task) {
    int figId;
    u32 pressed;
    int slot;
    cmPhotoController* controller;
    // MATCH-ONLY: the structs around single locals (menu, work) order the registers.
    struct { int buttons; } menu;
    controller =
        dynamic_cast<cmPhotoController*>(CameraController::getInstance()->m_currentController);
    fn_800A8C18(controller, 1);
    int figNo = controller->unk28_0.unk18;
    if (task->unk2FC != figNo) {
        if (figNo >= 0) {
            task->unk2EC[figNo] = 30;
        }
        task->unk2FC = figNo;
    }
    menu.buttons = task->unk190.m_trigger;
    gfPadStatus status;
    status = g_gfPadSystem->getSysPadStatus(0xF0);
    slot = task->m_figSlot;
    if (menu.buttons & 2) {
        int next = task->m_figSlot;
        do {
            next++;
            if (next >= 4) {
                next = 0;
            }
            if (next == slot) {
                next = -1;
                break;
            }
        } while (!task->unk4C[next].unk0);
        if (next >= 0) {
            slot = next;
            int last = 4;
            do {
                last--;
                if (last < 0) {
                    last = 3;
                }
                if (last == 4) {
                    last = -1;
                    break;
                }
            } while (!task->unk4C[last].unk0);
            if (next == last) {
                task->unk190.initRepeatCounter(2);
            }
        }
    }
    if (menu.buttons & 1) {
        int next = slot;
        do {
            next--;
            if (next < 0) {
                next = 3;
            }
            if (next == slot) {
                next = -1;
                break;
            }
        } while (!task->unk4C[next].unk0);
        if (next >= 0) {
            slot = next;
            int last = -1;
            do {
                last++;
                if (last >= 4) {
                    last = 0;
                }
                if (last == -1) {
                    last = -1;
                    break;
                }
            } while (!task->unk4C[last].unk0);
            if (next == last) {
                task->unk190.initRepeatCounter(1);
            }
        }
    }
    pressed = status.m_buttonsPressedThisFrame.bits;
    if (pressed & 0x1100) {
        figId = task->unk4C[slot].unk0 ? task->unk4C[slot].unk4 : -1;
        controller = dynamic_cast<cmPhotoController*>(CameraController::getInstance()->m_currentController);
        if (slot == controller->unk28_0.unk18) {
            int none = -1;
            controller->unk28_0.unk18 = none;
            controller->initCameraParam(-1);
            task->unk2FC = none;
        }
        struct { nw4r::g3d::ScnMdlExpand* group; } work;
        work.group = task->unk168[slot];
        task->m_scene->removeMdlLayer2((nw4r::g3d::ScnMdl*)work.group);
        work.group->Remove(task->unkE8[slot + 8]->m_sceneModel);
        work.group->Destroy();
        task->unk168[slot] = NULL;
        delete task->unkE8[slot + 4];
        task->unkE8[slot + 4] = NULL;
        task->unk4C[slot].unk0 = 0;
        task->unk2EC[slot] = 0;
        dynamic_cast<cmPhotoController*>(CameraController::getInstance()->m_currentController)->removeFigPosList(slot);
        g_sndSystem->playSE((SndID)0x1EE7, -1, 0, 0, -1);
        int next = slot;
        do {
            next++;
            if (next >= 4) {
                next = 0;
            }
            if (next == slot) {
                next = -1;
                break;
            }
        } while (!task->unk4C[next].unk0);
        if (next >= 0) {
            slot = next;
        } else {
            task->m_figIndex = figId;
            task->unk240 = 0;
            return 3;
        }
    }
    if (slot != task->m_figSlot) {
        g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
        for (int i = 0; i < 4; i++) {
            task->setFigSlotIconCursorState(i, false);
        }
        task->setFigSlotIconCursorState(slot, true);
        MuObject* object = task->unkE8[12];
        float frame = lbl_2_rodata_360[0];
        object->setFrameVisible(frame);
        object->setFrameNode(frame);
        task->m_figSlot = slot;
        if (slot != controller->unk28_0.unk18) {
            controller->unk28_0.unk18 = slot;
            controller->initCameraParam(slot);
            if (slot >= 0) {
                task->unk2EC[slot] = 30;
            }
            task->unk2FC = slot;
        }
    }
    if (pressed & 0x200) {
        g_sndSystem->playSE((SndID)2, -1, 0, 0, -1);
        return 3;
    }
    return task->unk238;
}

// TODO: clean up, give variables real names
namespace jj_DA98 {
extern "C" void removeMdlLayer8__12scTyFigDisp2FPQ34nw4r3g3d6ScnMdl(void*, void*);
extern "C" void addMdlLayer8__12scTyFigDisp2FPQ34nw4r3g3d6ScnMdl(void*, void*);
extern "C" void setFrameNode__8MuObjectFf(void*, float);
extern "C" void setFrameVisible__8MuObjectFf(void*, float);

class Base {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void setFrame(float);
};

struct Inner {
    char pad[0xc];
    Base* base;
};

struct MuObject {
    char pad[0x14];
    Inner* inner;
};

struct Self {
    char pad0[0x40];
    void* f40;
    unsigned char flag;
    char pad1[0x144 - 0x45];
    MuObject* obj144;
    MuObject* obj148;
    char pad2[0x178 - 0x14C];
    void* f178;
    char pad2b[0x180 - 0x17C];
    void* f180;
    char pad3[0x254 - 0x184];
    int field254;
};
}

void tyFigDisp2Task::mainStepOpenBGListInit(tyFigDisp2Task* task) {
    using namespace jj_DA98;
    Self* self = (Self*)task;
    removeMdlLayer8__12scTyFigDisp2FPQ34nw4r3g3d6ScnMdl(self->f40, self->f178);
    jj_DA98::MuObject* obj = self->obj144;
    setFrameNode__8MuObjectFf(obj, 0.0f);
    obj->inner->base->setFrame(1.0f);
    int idx = self->flag;
    self->field254 = idx;
    jj_DA98::MuObject* obj2 = self->obj148;
    float f = (float)idx;
    setFrameNode__8MuObjectFf(obj2, f);
    setFrameVisible__8MuObjectFf(obj2, f);
    addMdlLayer8__12scTyFigDisp2FPQ34nw4r3g3d6ScnMdl(self->f40, self->f180);
}

// TODO: clean up, give variables real names
namespace jj_DB68 {
extern "C" void setFrameNode__8MuObjectFf(void* obj, float frame);

class Base {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual float getFrame();
    virtual void v7();
    virtual void setFrame(float f);
};

struct Inner {
    char pad[0xc];
    Base* base;
};

struct Obj {
    char pad[0x14];
    Inner* inner;
};

struct Self {
    char pad[0x144];
    Obj* obj;
    char pad2[0x238 - 0x148];
    int field238;
};
}

int tyFigDisp2Task::mainStepOpenBGListMain(tyFigDisp2Task* task) {
    using namespace jj_DB68;
    Self* self = (Self*)task;
    Obj* obj = self->obj;
    float f = obj->inner->base->getFrame();
    int result;
    if (f >= 9.0f) {
        setFrameNode__8MuObjectFf(obj, 9.0f);
        obj->inner->base->setFrame(0.0f);
        result = 10;
    } else {
        result = self->field238;
    }
    return result;
}

// TODO: clean up, give variables real names
namespace jj_DC00 {
struct Target {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void setValue(float);
};

struct ObjectData {
    char pad[0x0C];
    Target* target;
};

struct MuObject {
    char pad[0x14];
    ObjectData* data;
};

extern "C" {
void setFrameNode__8MuObjectFf(MuObject* obj, float frame);
}
}

void tyFigDisp2Task::mainStepInBGListInit(tyFigDisp2Task* task) {
    using namespace jj_DC00;
    jj_DC00::MuObject* object = (jj_DC00::MuObject*)task;
    object = *(jj_DC00::MuObject**)((char*)object + 0x144);
    setFrameNode__8MuObjectFf(object, 9.0f);
    object->data->target->setValue(0.0f);
}

// TODO: clean up, give variables real names
namespace jj_DC58 {

extern "C" void initRepeatCounter__16muMenuControllerFi(void*, u32);
}

int tyFigDisp2Task::mainStepInBGListMain(tyFigDisp2Task* task) {
    using namespace jj_DC58;
    char* self = (char*)task;
    int flags = *(int*)(self + 0x1A0);
    gfPadStatus status;
    copyPadStatus(status, getSysPad());
    int old = *(int*)(self + 0x254);
    int col = old % 2;
    int row = old / 2;
    if (flags & 2) {
        col = col < 1 ? col + 1 : 0;
        if (col == 1) initRepeatCounter__16muMenuControllerFi(self + 0x190, 2);
    }
    if (flags & 1) {
        col = col > 0 ? col - 1 : 1;
        if (col == 0) initRepeatCounter__16muMenuControllerFi(self + 0x190, 1);
    }
    if (flags & 4) {
        row = row < 1 ? row + 1 : 0;
        if (row == 1) initRepeatCounter__16muMenuControllerFi(self + 0x190, 4);
    }
    if (flags & 8) {
        row = row > 0 ? row - 1 : 1;
        if (row == 0) initRepeatCounter__16muMenuControllerFi(self + 0x190, 8);
    }
    MuObject* object;
    int selected = col + row * 2;
    if (selected != old) {
        g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
        object = *(MuObject**)(self + 0x148);
        float frame = selected;
        object->setFrameNode(frame);
        object->setFrameVisible(frame);
        *(int*)(self + 0x254) = (u8)selected;
    }
    if (status.m_buttonsPressedThisFrame.bits & 0x1300) {
        if (status.m_buttonsPressedThisFrame.bits & 0x1100) {
            *(u8*)(self + 0x44) = selected;
            g_sndSystem->playSE((SndID)1, -1, 0, 0, -1);
            return 0xB;
        }
        g_sndSystem->playSE((SndID)2, -1, 0, 0, -1);
        return 0xC;
    }
    return *(int*)(self + 0x238);
}

void tyFigDisp2Task::mainStepLoadBGInit(tyFigDisp2Task* task) {
    const int bgBufferCount = 2;
    char path[0x40];
    sprintf(path, lbl_2_data_11B8, task->m_bgNo);
    task->unk264[11].readRequest(path, task->m_bgBuf[task->m_bgSlot], 0, 0);
    task->m_bgSlot++;
    if (task->m_bgSlot >= bgBufferCount) {
        task->m_bgSlot = 0;
    }
}

int tyFigDisp2Task::mainStepLoadBGMain(tyFigDisp2Task* task) {
    nw4r::g3d::ResFile resFile((void*)NULL);
    if (!task->unk264[11].isReady()) {
        return 11;
    }
    int bgSlot = task->m_bgSlot - 1;
    if (bgSlot < 0) {
        bgSlot = 1;
    }
    resFile = nw4r::g3d::ResFile(task->m_bgBuf[bgSlot]);
    nw4r::g3d::ResFile::Init(&resFile);
    task->changeBG(task->m_bgNo, &resFile);
    task->unk264[11].release();
    struct { int i; } loop;
    for (loop.i = 0; loop.i < 4; loop.i++) {
        if (task->unk4C[loop.i].unk0) {
            float z;
            float x;
            x = task->unk4C[loop.i].unk8;
            z = task->unk4C[loop.i].unkC;
            float y = task->getCorrectFigY(loop.i, x, z);
            struct { MuObject* figure; } work; work.figure = task->unkE8[loop.i + 4];
            Matrix mtx(true);
            mtx = task->getFigStandNodeMatrix(loop.i);
            Vec3f offset;
            mtx.mulPos(&Vec3f(0.0f, 0.0f, 0.0f), &offset);
            Vec3f trans(x + offset.m_x, 1.5f + (y + offset.m_y), z + offset.m_z);
            work.figure->setTrans(&trans);
            unk4C_t* figPos = &task->unk4C[loop.i];
            figPos->unk8 = x;
            figPos->unkC = z;
        }
    }
    return 12;
}

// TODO: clean up, give variables real names
namespace jj_E224 {
struct Target {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void setValue(float);
};

struct ObjectData {
    char pad[0x0C];
    Target* target;
};

struct MuObject {
    char pad[0x14];
    ObjectData* data;
};

extern "C" {
void setFrameNode__8MuObjectFf(MuObject* obj, float frame);
}
}

void tyFigDisp2Task::mainStepCloseBGListInit(tyFigDisp2Task* task) {
    using namespace jj_E224;
    jj_E224::MuObject* object = (jj_E224::MuObject*)task;
    object = *(jj_E224::MuObject**)((char*)object + 0x144);
    setFrameNode__8MuObjectFf(object, 10.0f);
    object->data->target->setValue(1.0f);
}

// TODO: clean up, give variables real names
namespace jj_E27C {
extern "C" void setFrameNode__8MuObjectFf(void* obj, float frame);
extern "C" void addMdlLayer8__12scTyFigDisp2FPQ34nw4r3g3d6ScnMdl(void* a, void* b);
extern "C" void removeMdlLayer8__12scTyFigDisp2FPQ34nw4r3g3d6ScnMdl(void* a, void* b);

class Base {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual float getFrame();
    virtual void v7();
    virtual void setFrame(float f);
};

struct Inner {
    char pad[0xc];
    Base* base;
};

struct Obj {
    char pad[0x14];
    Inner* inner;
};

struct Self {
    char pad0[0x40];
    void* f40;
    char pad1[0x144 - 0x44];
    Obj* obj;
    char pad2[0x178 - 0x148];
    void* f178;
    char pad2b[0x180 - 0x17C];
    void* f180;
    char pad3[0x238 - 0x184];
    int field238;
};
}

int tyFigDisp2Task::mainStepCloseBGListMain(tyFigDisp2Task* task) {
    using namespace jj_E27C;
    Self* self = (Self*)task;
    Obj* obj = self->obj;
    float f = obj->inner->base->getFrame();
    int result;
    if (f >= 19.0f) {
        setFrameNode__8MuObjectFf(obj, 19.0f);
        obj->inner->base->setFrame(0.0f);
        removeMdlLayer8__12scTyFigDisp2FPQ34nw4r3g3d6ScnMdl(self->f40, self->f180);
        addMdlLayer8__12scTyFigDisp2FPQ34nw4r3g3d6ScnMdl(self->f40, self->f178);
        result = 3;
    } else {
        result = self->field238;
    }
    return result;
}

void tyFigDisp2Task::mainStepAimInit(tyFigDisp2Task* task) {
    cmPhotoController* controller =
        dynamic_cast<cmPhotoController*>(CameraController::getInstance()->m_currentController);
    task->m_scene->removeMdlLayer8((nw4r::g3d::ScnMdl*)task->unk168[4]);
    task->unk259 = 1;
    task->setPhotoHelpVisible(1);
    struct { int i; } count;
    for (count.i = 0; count.i < 4; count.i++) {
        task->unkE8[count.i + 8]->setAnimIdx(lbl_2_data_127C, false);
    }
    struct { int i; } loop;
    for (loop.i = 0; loop.i < 4; loop.i++) {
        if (task->unk4C[loop.i].unk0) {
            float z;
            float x;
            x = task->unk4C[loop.i].unk8;
            z = task->unk4C[loop.i].unkC;
            float y = task->getCorrectFigY(loop.i, x, z);
            struct { MuObject* figure; } work;
            work.figure = task->unkE8[loop.i + 4];
            Matrix mtx(true);
            mtx = task->getFigStandNodeMatrix(loop.i);
            Vec3f offset;
            mtx.mulPos(&Vec3f(0.0f, 0.0f, 0.0f), &offset);
            Vec3f trans(x + offset.m_x, 1.5f + (y + offset.m_y), z + offset.m_z);
            work.figure->setTrans(&trans);
            unk4C_t* figPos = &task->unk4C[loop.i];
            figPos->unk8 = x;
            figPos->unkC = z;
        }
    }
    cmPhotoController* photo =
        dynamic_cast<cmPhotoController*>(CameraController::getInstance()->m_currentController);
    if (task->unk2E8) {
        photo->restore(task->unk2C0);
    }
    task->unk2FC = controller->unk28_0.unk18;
}

int tyFigDisp2Task::mainStepAimMain(tyFigDisp2Task* task) {
    // MATCH-ONLY: the structs around single locals (here and below) order the registers.
    struct { cmPhotoController* controller; } camera;
    camera.controller =
        dynamic_cast<cmPhotoController*>(CameraController::getInstance()->m_currentController);
    struct {
        gfPadStatus status;
    } pad, sysPad;
    g_gfPadSystem->getSysPadStatus(0xF0, &sysPad.status);
    pad = sysPad;
    fn_800A8C18(camera.controller, 0);
    int figNo = camera.controller->unk28_0.unk18;
    if (task->unk2FC != figNo) {
        if (figNo >= 0) {
            task->unk2EC[figNo] = 30;
        }
        task->unk2FC = figNo;
    }
    bool isHelpPressed;
    {
        for (int i = 0; i < 8; i++) {
            gfPadStatus padStatus;
            g_gfPadSystem->getSysPadStatus(i, &padStatus);
            if (padStatus.m_error == gfPadError::NONE &&
                (padStatus.m_buttonsPressedThisFrame.bits & lbl_2_rodata_3A0[padStatus.m_controllerType])) {
                isHelpPressed = true;
                goto isHelpPressed_end;
            }
        }
        isHelpPressed = false;
    }
isHelpPressed_end:
    if (isHelpPressed) {
        // MATCH-ONLY: enum constants keep the branch of the ternary below.
        // HYPOTHESIS: the names of the two animation indices.
        enum {
            Help_Anim_Hide = 1,
            Help_Anim_Show = 2
        };
        int isVisible = task->unk259 == 0;
        task->unk259 = isVisible;
        MuAnimIdxData* anim = &lbl_2_data_127C[isVisible ? Help_Anim_Show : Help_Anim_Hide];
        struct { int i; } count;
        for (count.i = 0; count.i < 4; count.i++) {
            task->unkE8[count.i + 8]->setAnimIdx(anim, false);
        }
        struct { int i; } loop;
        for (loop.i = 0; loop.i < 4; loop.i++) {
            if (task->unk4C[loop.i].unk0) {
                float z;
                float x;
                x = task->unk4C[loop.i].unk8;
                z = task->unk4C[loop.i].unkC;
                float y = task->getCorrectFigY(loop.i, x, z);
                struct { MuObject* figure; } work;
                work.figure = task->unkE8[loop.i + 4];
                Matrix mtx(true);
                const Matrix& stand = task->getFigStandNodeMatrix(loop.i);
                mtx = stand;
                Vec3f offset;
                Vec3f trans;
                const Vec3f& origin = Vec3f(0.0f, 0.0f, 0.0f);
                mtx.mulPos(&origin, &offset);
                trans.m_z = z + offset.m_z;
                float transY = 1.5f + (y + offset.m_y);
                trans.m_x = x + offset.m_x;
                trans.m_y = transY;
                work.figure->setTrans(&trans);
                unk4C_t* figPos = &task->unk4C[loop.i];
                figPos->unk8 = x;
                figPos->unkC = z;
            }
        }
    }
    task->setPhotoHelpVisible(task->unk259);
    if (pad.status.m_buttonsPressedThisFrame.bits & 0x1000) {
        memset(&pad.status, 0, sizeof(pad.status));
        camera.controller->updateControl(&pad.status, false);
        task->setPhotoHelpVisible(0);
        task->m_scene->addMdlLayer8((nw4r::g3d::ScnMdl*)task->unk168[4]);
        task->unk259 = 1;
        struct { int i; } count;
        for (count.i = 0; count.i < 4; count.i++) {
            task->unkE8[count.i + 8]->setAnimIdx(lbl_2_data_127C, false);
        }
        struct { MuObject* figure; } work;
        work.figure = NULL; // MATCH-ONLY: dead, orders the registers of the loop.
        struct { int i; } loop;
        for (loop.i = 0; loop.i < 4; loop.i++) {
            if (task->unk4C[loop.i].unk0) {
                float z;
                float x;
                x = task->unk4C[loop.i].unk8;
                z = task->unk4C[loop.i].unkC;
                float y = task->getCorrectFigY(loop.i, x, z);
                work.figure = task->unkE8[loop.i + 4];
                Matrix mtx(true);
                const Matrix& stand = task->getFigStandNodeMatrix(loop.i);
                mtx = stand;
                Vec3f offset;
                Vec3f trans;
                const Vec3f& origin = Vec3f(0.0f, 0.0f, 0.0f);
                mtx.mulPos(&origin, &offset);
                trans.m_z = z + offset.m_z;
                float transY = 1.5f + (y + offset.m_y);
                trans.m_x = x + offset.m_x;
                trans.m_y = transY;
                work.figure->setTrans(&trans);
                unk4C_t* figPos = &task->unk4C[loop.i];
                figPos->unk8 = x;
                figPos->unkC = z;
            }
        }
        g_sndSystem->playSE((SndID)2, -1, 0, 0, -1);
        const cmPhotoController::unk28_t& state = dynamic_cast<cmPhotoController*>(CameraController::getInstance()->m_currentController)->store();
        task->unk2C0 = state;
        task->unk2E8 = 1;
        return 3;
    }
    bool isShutterPressed;
    {
        for (int i = 0; i < 8; i++) {
            gfPadStatus padStatus;
            g_gfPadSystem->getSysPadStatus(i, &padStatus);
            if (padStatus.m_error == gfPadError::NONE &&
                (padStatus.m_buttonsPressedThisFrame.bits & lbl_2_rodata_3B0[padStatus.m_controllerType])) {
                isShutterPressed = true;
                goto isShutterPressed_end;
            }
        }
        isShutterPressed = false;
    }
isShutterPressed_end:
    if (isShutterPressed) {
        task->unk2EC[0] = 0;
        task->unk2EC[1] = 0;
        task->unk2EC[2] = 0;
        task->unk2EC[3] = 0;
        memset(camera.controller->unk14, 0, sizeof(camera.controller->unk14));
        task->setPhotoHelpVisible(0);
        g_sndSystem->playSE((SndID)4, -1, 0, 0, -1);
        const cmPhotoController::unk28_t& state = dynamic_cast<cmPhotoController*>(CameraController::getInstance()->m_currentController)->store();
        task->unk2C0 = state;
        task->unk2E8 = 1;
        return 15;
    }
    return task->unk238;
}

// TODO: clean up, give variables real names
namespace jj_EC88 {
extern "C" {
void* create__14IfSnapSaveTaskFPQ34nw4r3g3d7ResFilePQ34nw4r3g3d7ResFilePvPQ34nw4r3g3d8ScnGroupiQ25Heaps8HeapTypeQ25Heaps8HeapTypeQ25Heaps8HeapType(void* a, void* b, void* c, void* d, int e, int f, int g, int h);
void addMdlLayer8__12scTyFigDisp2FPQ34nw4r3g3d6ScnMdl(void*, void*);
}
}

void tyFigDisp2Task::mainStepSnapSaveInit(tyFigDisp2Task* task) {
    using namespace jj_EC88;
    char* s = (char*)task;
    *(char*)(*(char**)(*(char**)(s + 0x40) + 0x8) + 0xc) = 1;
    *(void**)(s + 0x188) = create__14IfSnapSaveTaskFPQ34nw4r3g3d7ResFilePQ34nw4r3g3d7ResFilePvPQ34nw4r3g3d8ScnGroupiQ25Heaps8HeapTypeQ25Heaps8HeapTypeQ25Heaps8HeapType(s + 0xa8, s + 0xb0, *(void**)(s + 0xac), *(void**)(s + 0x18c), 1, 0x2a, 0x2b, 0xff);
    addMdlLayer8__12scTyFigDisp2FPQ34nw4r3g3d6ScnMdl(*(void**)(s + 0x40), *(void**)(s + 0x18c));
}

// TODO: clean up, give variables real names
namespace jj_ECF4 {
extern "C" {
void exit__6gfTaskFv(void*);
void removeMdlLayer8__12scTyFigDisp2FPQ34nw4r3g3d6ScnMdl(void*, void*);
}
}

int tyFigDisp2Task::mainStepSnapSaveMain(tyFigDisp2Task* task) {
    using namespace jj_ECF4;
    void* self = (void*)task;
    void* ptr = *(void**)((unsigned char*)self + 0x188);
    if (static_cast<IfSnapSaveTask*>(ptr)->getState()) {
        exit__6gfTaskFv(ptr);
        *(void**)((unsigned char*)self + 0x188) = 0;
        removeMdlLayer8__12scTyFigDisp2FPQ34nw4r3g3d6ScnMdl(*(void**)((unsigned char*)self + 0x40), *(void**)((unsigned char*)self + 0x18c));
        void* c = *(void**)((unsigned char*)*(void**)((unsigned char*)self + 0x40) + 8);
        *(unsigned char*)((unsigned char*)c + 0xc) = 0;
        return 0xe;
    }
    return *(int*)((unsigned char*)self + 0x238);
}

void tyFigDisp2Task::mainStepExitConfirmInit(tyFigDisp2Task* task) {
    task->m_wnd = fn_800BEEB8(1, task->m_msg->getBinary(), 6, &task->m_resFile, task->m_scnGroup, 0x17, 0, 0x2A, 0x2B, 0, 1, 0xF0);
}

// TODO: clean up, give variables real names
namespace jj_EDE0 {
extern "C" {
void exit__6gfTaskFv(void* t);
void* setRuleData__12scTyFigDisp2FPCv(void* a, const void* b);
void* getInstance__14gfSceneManagerFv();
void playSE__9sndSystemF5SndIDiiii(void* s, int, int, int, int, int);
extern void* g_sndSystem;
}

struct TaskObj {
    char pad0[0x100];
    u8 flag100;
    char pad1[0x3];
    s32 status104;
};

struct Holder {
    char pad0[0x298];
    TaskObj* task298;
};
}

int tyFigDisp2Task::mainStepExitConfirmMain(tyFigDisp2Task* disp) {
    using namespace jj_EDE0;
    Holder* h = (Holder*)disp;
    TaskObj* task = h->task298;
    if (task->status104 == 3) {
        u8 b = task->flag100;
        exit__6gfTaskFv(task);
        h->task298 = NULL;
        if (b) {
            void* obj = setRuleData__12scTyFigDisp2FPCv(*(void**)((char*)disp + 0x40), (char*)disp + 0x44);
            void* mgr = getInstance__14gfSceneManagerFv();
            *(s32*)((char*)mgr + 0x284) = 0;
            *(s32*)((char*)mgr + 0x288) = 2;
        }
        playSE__9sndSystemF5SndIDiiii(jj_EDE0::g_sndSystem, 6, -1, 0, 0, -1);
        return 3;
    }
    return *(s32*)((char*)disp + 0x238);
}
