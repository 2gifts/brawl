// BYTES: this unit copies Vec2f and Vec3f as aggregates (word moves), see mt_vector.h
#define MT_VEC2F_IMPLICIT_ASSIGN
#define MT_VEC3F_IMPLICIT_ASSIGN
#define MT_VEC2F_SET_INLINE
// BYTES: the register variables of the paired-single add and scale (prepareFigMdl) and subtract (correctFig)
#define MT_VEC3F_ADD_FRESH_REGS
#define MT_VEC3F_ADD_FRESH_REGS_RESULT_FIRST
#define MT_VEC3F_SCALE_FRESH_REGS
#define MT_VEC3F_SUB_FRESH_REGS
#include <gf/gf_task.h> // BYTES: gfTask is defined before gfCameraController (their type information is placed in reverse order)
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
#include <nw4r/g3d/g3d_scnroot.h>
#include <nw4r/g3d/g3d_anmscn.h>
#include <nw4r/g3d/g3d_camera.h>
#include <gf/gf_scene.h>
#include <it/it_figure_manager.h>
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
class tyFigDisp2Task;

// The scene that runs the screen (sora_scene, sc_ty_fig_disp2.cpp).
class scTyFigDisp2 : public gfScene {
public:
    struct Work {
        CameraController* m_camera;     // 0x00
        muObjProcessTask* m_objProcess; // 0x04
        tyFigDisp2Task* m_task;         // 0x08
        u8 m_isLayerHidden;             // 0x0C
    };

    Work* m_work;                       // 0x08

    void setObjs(MuObject** objs, int num);
    void addMdlLayer2(nw4r::g3d::ScnMdl* mdl);
    void removeMdlLayer2(nw4r::g3d::ScnMdl* mdl);
    void addMdlLayer6(nw4r::g3d::ScnMdl* mdl);
    void removeMdlLayer6(nw4r::g3d::ScnMdl* mdl);
    void addMdlLayer8(nw4r::g3d::ScnMdl* mdl);
    void removeMdlLayer8(nw4r::g3d::ScnMdl* mdl);
    void setAnmScn(nw4r::g3d::ResAnmScn* anm);
    void setCameraFromScene();
    void removeAnmScn();
    void setInfoCamAnm(nw4r::g3d::ResAnmScn* anm);
    void updateFrame();
    void setRuleData(const void* data);
};

class tyFigDisp2Task : public gfTask {
public:
    scTyFigDisp2* m_scene;                  // 0x40
    // What the scene keeps of the screen between two visits.
    struct RuleData {
        // HYPOTHESIS: a trophy that stands on the screen.
        struct Slot {
            u8 m_isUsed : 1;            // set while the slot shows a trophy
            u8 unk0_1 : 7;
            int m_figId;                // 0x04 the number of the trophy
            float m_x;                  // 0x08 the place on the ground and the turn of the trophy
            float m_z;                  // 0x0C
            float m_rot;                // 0x10
        };
        struct Figures {
            int m_pad;                  // 0x00 the controller that opened the screen
            Slot m_slots[4];            // 0x04
        };
        u8 m_bgNo;                      // 0x00
        Figures m_figures;              // 0x04
    };
    RuleData m_rule;                    // 0x44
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
    nw4r::g3d::ResFile m_cameraFile;        // 0xE4
    MuObject* unkE8[32];                    // 0xE8 backgrounds, trophies (4), stands (8), icons (13)
    enum { Group_Command = 4, Group_Cursor = 5, Group_BgList = 6, GroupNum = 7 };
    nw4r::g3d::ScnMdlExpand* unk168[GroupNum]; // 0x168 the trophies on their stands (4), the menu, the cursor, the list of grounds
    tyFigTableTask* unk184;                 // the table of the trophies
    IfSnapSaveTask* m_snapSave;             // 0x188
    nw4r::g3d::ScnGroup* unk18C;
    muMenuController unk190;
    int unk238;                             // HYPOTHESIS: the step
    int unk23C;
    int unk240;
    int m_figSlot;                          // 0x244
    int m_figIndex;                         // 0x248
    int unk24C;                             // HYPOTHESIS: the order of the table
    u8 m_isFigChosen;                       // 0x250 set when the table was left with a trophy
    int unk254;
    u8 unk258;
    u8 unk259;
    int m_pad;                              // 0x25C
    int unk260;
    enum { FileNum = 12, File_Read = 11 };
    muFileIOHandle m_files[FileNum];        // 0x264 the files of the screen, and the one of a trophy or a ground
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
    void initProc(scTyFigDisp2* scene, const RuleData* rule);
    void initWork();
    void initMsg();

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
    void setFigRot(int slot, float angle);
    void setFigPos(int slot, float x, float y, float z);
    void updateFigPos();
    int getFigSlot() { return m_figSlot; }
    nw4r::g3d::ScnMdlExpand* getFigGroup(int slot) { return unk168[slot]; }
    MuObject* getObj(u32 index) { return unkE8[index]; }
    int getFigId(int slot) const { return m_rule.m_figures.m_slots[slot].m_isUsed ? m_rule.m_figures.m_slots[slot].m_figId : -1; }
    float getFigSize(int slot);
    MuObject* getFig(int slot) { return unkE8[slot + 4]; }
};

static_assert(sizeof(tyFigDisp2Task) == 0x300, "Class is wrong size!");

static tyFigDisp2Task* s_task;

void getScalingFactor(const Matrix* mtx, Vec3f* scale);

extern "C" void fn_2_BA2C(tyFigDisp2Task* task);
extern "C" int fn_2_BBC4(tyFigDisp2Task* task);

typedef void (*InitFunc)(tyFigDisp2Task* task);
typedef int (*MainFunc)(tyFigDisp2Task* task);

struct tyFigDisp2Step {
    InitFunc m_init;
    MainFunc m_main;
};

static const tyFigDisp2Step s_steps[17] = {
    { fn_2_BA2C, fn_2_BBC4 },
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

tyFigDisp2Task* tyFigDisp2Task::create(scTyFigDisp2* scene, void* data) {
    s_task = new (Heaps::System) tyFigDisp2Task();
    s_task->initProc(scene, static_cast<RuleData*>(data));
    return s_task;
}

tyFigDisp2Task::tyFigDisp2Task()
    : gfTask("FigDisp2", Category_Menu, 15, 8, true), unkAC(NULL), unk258(0), unk259(1), m_pad(0), m_wnd(NULL), m_scnGroup(NULL),
      m_bgSlot(0), unk2BC(0), unk2E8(0), unk2FC(-1) {
    unk2C_b1 = false;
    memset(m_figBuf, 0, sizeof(m_figBuf));
    memset(m_bgBuf, 0, sizeof(m_bgBuf));
    memset(&unk2C0, 0, sizeof(unk2C0));
}

static char s_modelPath[] = "/menu/collection/FigureDisp2.brres";
static char s_standPath[] = "/toy/fig/Stand.brres";
static char s_figurePath[] = "/menu/collection/Figure.brres";
static char s_snapSavePath[] = "/info/snap_save.brres";
static char s_wifiMsgPath[] = "/menu/msg/wifi_common.msbin";
static char s_noticeWndPath[] = "/info/cmnwindow/wifi_notice_wnd.brres";
static char s_wideCameraPath[] = "/menu/defaultcamera/CharacterSelectWide.brres";
static char s_cameraPath[] = "/menu/defaultcamera/CharacterSelect.brres";
static char s_msgPath[] = "/toy/fig/ty_fig_disp2.msbin";
static char s_nameMsgPath[] = "/toy/fig/ty_fig_name_list.msbin";
static char s_categoryMsgPath[] = "/toy/fig/ty_fig_category.msbin";

tyFigDisp2Task::~tyFigDisp2Task() {
    if (m_wnd != NULL) {
        m_wnd->exit();
    }
    if (m_scnGroup != NULL) {
        m_scnGroup->Destroy();
    }
    for (int i = 0; i < GroupNum; ++i) {
        if (unk168[i] != NULL) {
            unk168[i]->Destroy();
        }
    }
    for (int i = 0; i < 32; ++i) {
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
    if (m_cameraFile.ptr() != NULL) {
        gfHeapManager::free(m_cameraFile.ptr());
    }
    for (int i = 0; i < 4; ++i) {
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
    if (m_snapSave != NULL) {
        m_snapSave->exit();
    }
    if (unk18C != NULL) {
        unk18C->Destroy();
    }
    if (m_msg != NULL) {
        gfHeapManager::free(m_msg->getBinary());
        delete m_msg;
    }
    for (int i = 0; i < 4; ++i) {
        gfHeapManager::free(m_figBuf[i]);
    }
    for (int i = 0; i < 2; ++i) {
        gfHeapManager::free(m_bgBuf[i]);
    }
    for (int i = 0; i < FileNum; ++i) {
        m_files[i].cancelRequest();
    }
    s_task = NULL;
}

extern "C" nw4r::g3d::ScnGroup* fn_801AB6CC(MEMAllocator* allocator, u32* size, int capacity);

void tyFigDisp2Task::initProc(scTyFigDisp2* scene, const RuleData* rule) {
    int i;
    MEMAllocator* allocator = gfHeapManager::getMEMAllocator(Heaps::MenuResource);
    initWork();
    m_scene = scene;
    m_pad = m_rule.m_figures.m_pad = rule->m_figures.m_pad;
    scene->setObjs(&unkE8[8], 4);
    for (i = 0; i < 4; i++) {
        m_figBuf[i] = gfHeapManager::alloc(Heaps::MenuResource, 0x400000);
    }
    for (i = 0; i < 2; i++) {
        m_bgBuf[i] = gfHeapManager::alloc(Heaps::MenuResource, 0x132000);
    }
    itFigureManager* figures = static_cast<itFigureManager*>(itManager::getInstance()->m_figureManager);
    if (figures != NULL) {
        m_list = figures->m_figList;
    } else {
        m_list = NULL;
    }
    m_rule.m_bgNo = rule->m_bgNo;
    m_rule.m_figures = rule->m_figures;
    m_rule.m_bgNo = rule->m_bgNo;
    unk254 = rule->m_bgNo;
    m_scnGroup = fn_801AB6CC(allocator, NULL, 1);
    unk238 = 0;
}

void tyFigDisp2Task::initWork() {
    const int groupNum = 7;
    m_scene = NULL;
    unk9C = nw4r::g3d::ResFile(static_cast<void*>(NULL));
    unkA0 = nw4r::g3d::ResFile(static_cast<void*>(NULL));
    unkA4 = nw4r::g3d::ResFile(static_cast<void*>(NULL));
    unkA8 = nw4r::g3d::ResFile(static_cast<void*>(NULL));
    m_cameraFile = nw4r::g3d::ResFile(static_cast<void*>(NULL));
    m_resFile = nw4r::g3d::ResFile(static_cast<void*>(NULL));
    for (int i = 0; i < 32; i++) {
        unkE8[i] = NULL;
    }
    for (int i = 0; i < groupNum; i++) {
        unk168[i] = NULL;
    }
    unk184 = NULL;
    m_msg = NULL;
    m_list = NULL;
    fn_800B96E8(&unk190, 0xF0);
    unk238 = 2;
    unk23C = 17;
    m_rule.m_bgNo = 0;
    for (int i = 0; i < 4; i++) {
        m_rule.m_figures.m_slots[i].m_isUsed = false;
        m_rule.m_figures.m_slots[i].m_figId = 0;
        m_rule.m_figures.m_slots[i].m_x = 0.0f;
        m_rule.m_figures.m_slots[i].m_z = 0.0f;
        m_rule.m_figures.m_slots[i].m_rot = 0.0f;
    }
    unk240 = 0;
    m_figSlot = 0;
    m_figIndex = -1;
    unk24C = 0;
    m_isFigChosen = false;
    m_snapSave = NULL;
    unk18C = NULL;
    unk254 = 0;
    for (int i = 0; i < 4; i++) {
        unk2EC[i] = 0;
    }
}

// HYPOTHESIS: the camera of the screen follows the figure of a slot; both are cmPhotoController members.
extern "C" void fn_800A8C18(cmPhotoController* controller, int mode);
// HYPOTHESIS: a row of the table of the menu models: the model name, the slots of unkE8 it fills and its create argument.
struct ModelInfo {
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

static const ModelInfo s_models[14] = {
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
// Makes the objects of the models.
void createObjResFile(MuObject** objs, const ModelInfo* models, int num, nw4r::g3d::ResFile* file) {
    int i;
    int j;
    const ModelInfo* model = models;
    for (i = 0; i < num; i++, model++) {
        int count = model->m_first < model->m_end ? model->m_end - model->m_first : 1;
        const char* name = model->m_name;
        for (j = 0; j < count; j++) {
            MuObject* object = MuObject::create(file, name, model->unk8, NULL, Heaps::MenuInstance);
            setDefaultAnim(object, name);
            objs[model->m_first + j] = object;
        }
    }
}

void tyFigDisp2Task::createModel() {
    const int modelNum = 14;
    MEMAllocator* allocator;
    int i;
    void* standBuffer;
    void* copy;
    u32 size;
    allocator = gfHeapManager::getMEMAllocator(Heaps::MenuResource);
    unk9C = loadResFile(&m_files[0]);
    createObjResFile(unkE8, s_models, modelNum, &unk9C);
    size = m_files[1].getSize();
    standBuffer = takeBuffer(&m_files[1]);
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
    char nodeName[8];
    unk168[Group_Command] = nw4r::g3d::ScnMdlExpand::Construct(allocator, NULL, 4, unkE8[12]->m_sceneModel);
    for (int i = 0; i < 4; i++) {
        sprintf(nodeName, "pos%02d", i);
        unk168[Group_Command]->PushBack(unkE8[i + 13]->m_sceneModel, nodeName);
    }
    unk168[Group_Cursor] = nw4r::g3d::ScnMdlExpand::Construct(allocator, NULL, 4, unkE8[18]->m_sceneModel);
    for (int i = 0; i < 4; i++) {
        sprintf(nodeName, "pos%02d", i);
        unk168[Group_Cursor]->PushBack(unkE8[i + 19]->m_sceneModel, nodeName);
    }
    unk168[Group_BgList] = nw4r::g3d::ScnMdlExpand::Construct(allocator, NULL, 1, unkE8[23]->m_sceneModel);
    unk168[Group_BgList]->PushBack(unkE8[24]->m_sceneModel, "pos00");
    unkE8[12]->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(1.0f);
    for (int i = 0; i < 4; i++) {
        unkE8[i + 13]->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(1.0f);
    }
    unkE8[17]->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(1.0f);
    unkE8[17]->m_modelAnim->m_anmObjChrRes->SetUpdateRate(1.0f);
    for (int i = 0; i < 4; i++) {
        unkE8[i + 19]->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(1.0f);
    }
    unkA4 = loadResFile(&m_files[2]);
    unkA8 = loadResFile(&m_files[3]);
    void* soundBuffer;
    soundBuffer = takeBuffer(&m_files[4]);
    unkAC = soundBuffer;
    m_resFile = loadResFile(&m_files[5]);
    unk18C = fn_801AB6CC(gfHeapManager::getMEMAllocator(Heaps::MenuResource), NULL, 6);
}

// Gives an object its "__0" animation, standing still.
void setDefaultAnim(MuObject* object, const char* name) {
    const int nameLen = 63;
    char animName[nameLen + 1];
    strcpy(animName, name);
    strcat(animName, "__0");
    object->changeAnimN(animName);
    if (object->m_modelAnim != NULL) {
        object->m_modelAnim->setUpdateRate(0.0f);
    }
}

static char s_bgPathFormat[] = "/menu/collection/FigureDisp2_bg%d.brres";

void tyFigDisp2Task::changeBG(int bgNo, nw4r::g3d::ResFile* resFile) {
    const int nameLen = 63;
    char name[nameLen + 1];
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
    setDefaultAnim(object, name);
    unkE8[unk2BC] = object;
    m_scene->addMdlLayer2(object->m_sceneModel);
    object->changeAnimN(name);
    sprintf(name, "MenDisplay2Coll%04d_TopN", bgNo);
    object = MuObject::create(&unkA0, name, 0x18, NULL, Heaps::MenuInstance);
    setDefaultAnim(object, name);
    unkE8[unk2BC + 2] = object;
    u32 isWidescreen = g_GameGlobal->getGlobalRecordMenuDatap()->m_isWidescreen;
    sprintf(name, "FigureDisplay2_%02d%s", bgNo, isWidescreen ? "_wide" : "");
    scn = unkA0.GetResAnmScn(name);
    scn.Bind(scn);
    m_scene->setAnmScn(&scn);
}

void tyFigDisp2Task::initMsg() {
    MuObject* command;
    int i;
    MuMsg* msg = MuMsg::create(1, Heaps::MenuInstance, Heaps::MenuResource);
    m_msg = msg;
    msg->allocMsgBuf(0x100, 7);
    msg->setMsgData(takeBuffer(&m_files[8]));
    command = unkE8[12];
    msg->attachScnMdlSimple(0, command->m_sceneModel, 0, 0.0625f);
    msg->getHScale(0, 0.75f);
    msg->getMessage()->setBufField34(0, 7);
    msg->attachScnMdlSimple(6, command->m_sceneModel, 1, 0.0625f);
    msg->getMessage()->setBufField34(6, 7);
    for (i = 0; i < 4; i++) {
        msg->attachScnMdlSimple(i + 1, unkE8[i + 13]->m_sceneModel, 0, 0.0625f);
        msg->getHScale(i + 1, 0.75f);
        msg->getMessage()->setBufField34(i + 1, 7);
    }
    unkDC = takeBuffer(&m_files[9]);
    unkE0 = takeBuffer(&m_files[10]);
}

void tyFigDisp2Task::setFigSlotIconCursorState(int slot, bool isOn) {
    float frame = m_rule.m_figures.m_slots[slot].m_isUsed ? 2.0f : 0.0f;
    if (isOn) {
        frame += 1.0f;
    }
    unkE8[slot + 13]->setFrameVisible(frame);
    MuObject* cursor = getObj(17);
    m_scene->removeMdlLayer2(cursor->m_sceneModel);
    if (isOn && m_rule.m_figures.m_slots[slot].m_isUsed) {
        m_scene->addMdlLayer2(cursor->m_sceneModel);
        float x;
        float z;
        Vec3f pos;
        Vec3f objScale;
        Vec3f trans;
        x = m_rule.m_figures.m_slots[slot].m_x;
        trans.m_x = unkE8[slot + 4]->m_trans.m_x;
        trans.m_y = unkE8[slot + 4]->m_trans.m_y;
        trans.m_z = unkE8[slot + 4]->m_trans.m_z;
        z = m_rule.m_figures.m_slots[slot].m_z;
        float y = trans.m_y;
        pos.m_x = x;
        pos.m_y = y;
        pos.m_z = z;
        cursor->setTrans(&pos);
        const Matrix& node = getFigStandNodeMatrix(slot);
        Matrix mtx(true);
        mtx = node;
        Vec3f scale;
        getScalingFactor(&mtx, &scale);
        tyFigListData* data = &m_list->m_data[m_rule.m_figures.m_slots[slot].m_isUsed ? m_rule.m_figures.m_slots[slot].m_figId : -1];
        float size = data->unk38 * scale.m_x;
        objScale.m_x = size;
        objScale.m_y = 1.0f;
        objScale.m_z = size;
        cursor->setObjScale(&objScale);
    }
}

static char s_figPathFormat[] = "/toy/fig/%s.brres";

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
        m_msg->printIndex(slot + 1, m_rule.m_figures.m_slots[slot].m_isUsed != 0 ? 4 : 3);
        m_msg->printf(0, "");
    } else {
        static u8 messages[4] = { 0, 0, 1, 2 };
        m_msg->printIndex(0, messages[row]);
    }
}

// The next slot with a trophy after (or before) a slot, -1 if there is no other.
int getNextFigSlot(tyFigDisp2Task* task, int start) {
    int slot = start;
    do {
        slot++;
        if (slot >= 4) {
            slot = 0;
        }
        if (slot == start) {
            return -1;
        }
    } while (!task->m_rule.m_figures.m_slots[slot].m_isUsed);
    return slot;
}

int getPrevFigSlot(tyFigDisp2Task* task, int start) {
    int slot = start;
    do {
        slot--;
        if (slot < 0) {
            slot = 3;
        }
        if (slot == start) {
            return -1;
        }
    } while (!task->m_rule.m_figures.m_slots[slot].m_isUsed);
    return slot;
}

// The cursor of the command that takes trophies away.
void dispClearCursor(tyFigDisp2Task* task, int slot) {
    MuObject* object;
    for (int i = 0; i < 4; i++) {
        task->setFigSlotIconCursorState(i, false);
    }
    task->setFigSlotIconCursorState(slot, true);
    object = task->unkE8[12];
    float frame = 4.0f;
    object->setFrameVisible(frame);
    object->setFrameNode(frame);
}

void tyFigDisp2Task::processDefault() {
    fn_800B9984(&unk190);
    if (unk23C != unk238) {
        InitFunc init = s_steps[unk238].m_init;
        if (init != NULL) {
            init(this);
        }
        unk23C = unk238;
    }
    MainFunc main = s_steps[unk238].m_main;
    if (main != NULL) {
        unk238 = main(this);
    }
    figureBlinkMain();
}

static inline cmPhotoController* getPhotoController() {
    cmPhotoController* controller = dynamic_cast<cmPhotoController*>(CameraController::getInstance()->m_currentController);
    return controller;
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
        if (m_rule.m_figures.m_slots[i].m_isUsed) {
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
            pos.m_x = m_rule.m_figures.m_slots[i].m_x;
            pos.m_z = m_rule.m_figures.m_slots[i].m_z;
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
        nw4r::g3d::ScnMdlExpand* group = getFigGroup(i);
        m_scene->removeMdlLayer2((nw4r::g3d::ScnMdl*)group);
        if (isShown[i]) {
            m_scene->addMdlLayer2((nw4r::g3d::ScnMdl*)group);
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
    m_rule.m_figures.m_slots[slot].m_isUsed = 1;
    m_rule.m_figures.m_slots[slot].m_figId = figId;
    m_scene->addMdlLayer2((nw4r::g3d::ScnMdl*)group);
}

// The room a trophy takes on the ground.
float tyFigDisp2Task::getFigSize(int slot) {
    const float figSize = 6.965f;
    Vec3f scale;
    const Matrix& stand = getFigStandNodeMatrix(slot);
    Matrix mtx(true);
    mtx = stand;
    getScalingFactor(&mtx, &scale);
    tyFigListData* data = &m_list->m_data[m_rule.m_figures.m_slots[slot].m_isUsed ? m_rule.m_figures.m_slots[slot].m_figId : -1];
    return figSize * (data->unk38 * scale.m_x);
}

void tyFigDisp2Task::appearFig(int slot, int figId, nw4r::g3d::ResFile* resFile) {
    prepareFigMdl(slot, figId, resFile);
    float x;
    float y;
    float step;
    float z;
    Vec3f pos;
    step = getFigSize(slot);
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
    setFigPos(slot, x, y, z);
    setFigRot(slot, 0.0f);
    pos.m_x = x;
    pos.m_y = y;
    pos.m_z = z;
    dynamic_cast<cmPhotoController*>(CameraController::getInstance()->m_currentController)->setFigPosList(slot, &pos);
}

// Puts a trophy on a place of the ground.
void tyFigDisp2Task::setFigPos(int slot, float x, float y, float z) {
    MuObject* figure = getFig(slot);
    Matrix mtx(true);
    mtx = getFigStandNodeMatrix(slot);
    Vec3f offset;
    mtx.mulPos(&Vec3f(0.0f, 0.0f, 0.0f), &offset);
    Vec3f trans(x + offset.m_x, 1.5f + (y + offset.m_y), z + offset.m_z);
    figure->setTrans(&trans);
    RuleData::Slot* figPos = &m_rule.m_figures.m_slots[slot];
    figPos->m_x = x;
    figPos->m_z = z;
}

// Turns a trophy.
void tyFigDisp2Task::setFigRot(int slot, float angle) {
    Vec3f rot(0.0f, angle, 0.0f);
    getObj(slot + 4)->setObjRotate(&rot);
    RuleData::Slot* figPos = &m_rule.m_figures.m_slots[slot];
    figPos->m_rot = angle;
}

int tyFigDisp2Task::findFigAppearPosX(float* result, int index, float value) {
    Vec3f position;
    float step = getFigSize(index);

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

// The tilt of a stick (0 to 1) past its dead zone.
float getStickRate(char stick) {
    const int deadZone = 30;
    s8 tilt = stick < 0 ? -stick : stick;
    float rate;
    if (tilt > deadZone) {
        rate = (float)(tilt - deadZone) / 98.0f;
        if (stick < 0) rate = -rate;
    } else {
        rate = 0.0f;
    }
    return rate;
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
                stickX = getStickRate(status.m_stickX);
                stickY = getStickRate(status.m_stickY);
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
                rot = getStickRate(status.m_subStickX);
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

static inline float getRoot(float square) {
    if ((float)__fabs(square) <= 1.17549435e-38f) {
        return 0.0f;
    }
    return square * rsqrtf(square);
}

static inline float getSquareLength(const Vec3f* v) {
    return v->m_z * v->m_z + (v->m_x * v->m_x + v->m_y * v->m_y);
}

static inline float getDistance(const Vec3f* a, const Vec3f* b) {
    Vec3f disp;
    Vec3fSub(&disp, a, b);
    return getRoot(getSquareLength(&disp));
}

static inline void subVec(Vec3f* out, const Vec3f* a, const Vec3f* b) {
    Vec3fSub(out, a, b);
}

int tyFigDisp2Task::correctFig(Vec3f* outPos, int slot, float x, float z) {
    int isCorrected = 0;
    Vec3f pos(x, 0.0f, z);
    Vec3f other;
    Vec3f push;
    Vec3f diff;
    float size = getFigSize(slot);
    other.m_z = 0.0f;
    other.m_y = 0.0f;
    other.m_x = 0.0f;
    for (int i = 0; i < 4; i++) {
        if (i != slot && m_rule.m_figures.m_slots[i].m_isUsed) {
            other.m_x = m_rule.m_figures.m_slots[i].m_x;
            other.m_z = m_rule.m_figures.m_slots[i].m_z;
            float otherSize = getFigSize(i);
            float distance = getDistance(&pos, &other);
            float minDistance = size + otherSize;
            if (distance >= minDistance) {
                continue;
            }
            if (distance > 0.0f) {
                const float& rate = (minDistance - distance) / distance;
                subVec(&diff, &pos, &other);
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

static const u8 s_arrowIndices[4] = { 0x13, 0x16, 0x15, 0x14 };

namespace nw4r {
namespace g3d {
struct ResVtxPosData {
    u8 unk0[0x1E];
    u16 numPos; // 0x1E
    Vec m_min;  // 0x20
    Vec m_max;  // 0x2C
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
extern "C" nw4r::g3d::ResVtxPosData* GetResVtxPos__Q34nw4r3g3d6ResMdlCFi(const nw4r::g3d::ResMdl* mdl, int index);
extern "C" u32 GetResVtxPosNumEntries__Q34nw4r3g3d6ResMdlCFv(const nw4r::g3d::ResMdl* mdl);

// The box around the ground that the trophies may stand on.
s32 tyFigDisp2Task::getCollisionArea(float* left, float* top, float* right, float* bottom) {
    nw4r::g3d::ResMdl mdl(NULL);
    mdl = unkE8[unk2BC + 2]->m_sceneModel->m_resMdl;
    u32 count = GetResVtxPosNumEntries__Q34nw4r3g3d6ResMdlCFv(&mdl);
    if (count == 0) {
        return 0;
    }
    for (int i = 0; i < count; i++) {
        nw4r::g3d::ResVtxPosData* data = GetResVtxPos__Q34nw4r3g3d6ResMdlCFi(&mdl, i);
        Vec min;
        Vec max;
        min = data->m_min;
        max = data->m_max;
        if (i <= 0) {
            *left = min.x;
            *top = min.z;
            *right = max.x;
            *bottom = max.z;
        } else {
            if (min.x < *left) {
                *left = min.x;
            }
            if (max.x > *right) {
                *right = max.x;
            }
            if (min.z < *top) {
                *top = min.z;
            }
            if (max.z > *bottom) {
                *bottom = max.z;
            }
        }
    }
    return 1;
}

float tyFigDisp2Task::getCorrectFigY(int slot, float x, float z) {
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
    const float noHeight = -10000.0f;
    float height = noHeight;
    mdl = unkE8[unk2BC + 2]->m_sceneModel->m_resMdl;
    u32 count = GetResVtxPosNumEntries__Q34nw4r3g3d6ResMdlCFv(&mdl);
    if (count == 0) {
        return 0.0f;
    }
    for (u32 i = 0; i < count; i++) {
        vtx.m_data = GetResVtxPos__Q34nw4r3g3d6ResMdlCFi(&mdl, i);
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
    float size = getFigSize(slot);
    squareSize = size * size;
    for (u32 i = 0; i < count; i++) {
        vtx.m_data = (nw4r::g3d::ResVtxPosData*)GetResVtxPos__Q34nw4r3g3d6ResMdlCFi(&mdl, i);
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
        vtx.m_data = (nw4r::g3d::ResVtxPosData*)GetResVtxPos__Q34nw4r3g3d6ResMdlCFi(&mdl, i);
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
                edge.scale(1.0f / length, &edge);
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
                edge.scale(1.0f / length, &edge);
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
                edge.scale(1.0f / length, &edge);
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
    if (noHeight == height) {
        height = 0.0f;
    }
    if (!unk259) {
        height -= 1.48f;
    }
    return height;
}

// The help of the photo screen for each kind of controller.
static const u8 s_photoHelp[4] = { 0x1A, 0x1B, 0x1C, 0x1D };

// Puts all trophies on the ground again after it changed.
void tyFigDisp2Task::updateFigPos() {
    for (int i = 0; i < 4; i++) {
        if (m_rule.m_figures.m_slots[i].m_isUsed) {
            float x = m_rule.m_figures.m_slots[i].m_x;
            float z = m_rule.m_figures.m_slots[i].m_z;
            float y = getCorrectFigY(i, x, z);
            setFigPos(i, x, y, z);
        }
    }
}

void tyFigDisp2Task::setPhotoHelpVisible(int flag) {
    int index;
    gfPadStatus status;
    m_scene->removeMdlLayer8(unkE8[25]->m_sceneModel);
    for (u32 i = 0; i < 4; ++i) {
        m_scene->removeMdlLayer8(unkE8[s_photoHelp[i]]->m_sceneModel);
    }
    m_scene->addMdlLayer8(unkE8[25]->m_sceneModel);
    g_gfPadSystem->getSysPadStatus(m_pad, &status);
    index = s_photoHelp[status.m_controllerType];
    m_scene->addMdlLayer8(unkE8[index]->m_sceneModel);
    MuObject* help = unkE8[(u8)index];
    if (flag) {
        Vec3f pos(0.0f, 0.0f, 0.0f);
        help->setTrans(&pos);
    } else {
        Vec3f pos(0.0f, 50.0f, 0.0f);
        help->setTrans(&pos);
    }
}

static const u32 s_helpButtons[4] = { 0x200, 0x200, 0x40, 0x400 };
static const u32 s_shutterButtons[4] = { 0x10, 0xC000, 0x200000, 0x200000 };

// Requests the files of the screen (the first step).
extern "C" void fn_2_BA2C(tyFigDisp2Task* task) {
    char path[0x40];
    task->m_files[0].readRequest(s_modelPath, Heaps::MenuResource, 0, 0);
    task->m_files[1].readRequest(s_standPath, Heaps::MenuResource, 0, 0);
    task->m_files[2].readRequest(s_figurePath, Heaps::MenuResource, 0, 0);
    task->m_files[3].readRequest(s_snapSavePath, Heaps::MenuResource, 0, 0);
    task->m_files[4].readRequest(s_wifiMsgPath, Heaps::MenuResource, 0, 0);
    task->m_files[5].readRequest(s_noticeWndPath, Heaps::MenuResource, 0, 0);
    u8 isWide = g_GameGlobal->getGlobalRecordMenuDatap()->m_isWidescreen;
    muFileIOHandle* file = &task->m_files[7];
    file->readRequest(isWide ? s_wideCameraPath : s_cameraPath, Heaps::MenuResource, 0, 0);
    task->m_files[8].readRequest(s_msgPath, Heaps::MenuResource, 0, 0);
    task->m_files[9].readRequest(s_nameMsgPath, Heaps::MenuResource, 0, 0);
    task->m_files[10].readRequest(s_categoryMsgPath, Heaps::MenuResource, 0, 0);
    sprintf(path, s_bgPathFormat, task->m_rule.m_bgNo);
    task->m_files[tyFigDisp2Task::File_Read].readRequest(path, task->m_bgBuf[task->m_bgSlot], 0, 0);
    task->m_bgSlot++;
    if (task->m_bgSlot >= 2) {
        task->m_bgSlot = 0;
    }
}

// HYPOTHESIS: the names of the animations of the stands.
enum { StandAnim_Still, StandAnim_Hide, StandAnim_Show };
static MuAnimIdxData s_standAnims[3] = {
    { 0.0f, 0.0f, 0, 0, 0x12 },
    { 0.0f, 19.0f, 0, 0, 0x12 },
    { 20.0f, 38.0f, 0, 0, 0x12 },
};

// Makes the screen when all files are read.
// Sets up the camera of the screen.
static inline void loadCamera(tyFigDisp2Task* task) {
    nw4r::g3d::ResAnmScn anm(NULL);
    task->m_scene->setCameraFromScene();
    task->m_cameraFile = loadResFile(&task->m_files[7]);
    anm = task->m_cameraFile.GetResAnmScn(0);
    anm.Bind();
    task->m_scene->setInfoCamAnm(&anm);
}

static inline void setStandAnim(tyFigDisp2Task* task, MuAnimIdxData* anim) {
    for (int i = 0; i < 4; i++) {
        task->unkE8[i + 8]->setAnimIdx(anim, false);
    }
}
static inline int getFigNum(tyFigDisp2Task* task) {
    int count = 0;
    for (int i = 0; i < 4; i++) {
        if (task->m_rule.m_figures.m_slots[i].m_isUsed) {
            count++;
        }
    }
    return count;
}
extern "C" int fn_2_BBC4(tyFigDisp2Task* task) {
    for (int i = 0; i < tyFigDisp2Task::File_Read; i++) {
        if (!task->m_files[i].isReady()) {
            return 0;
        }
    }
    if (!task->m_list->isLoadFinish()) {
        return 0;
    }
    if (!task->m_files[tyFigDisp2Task::File_Read].isReady()) {
        return 0;
    }
    task->createModel();
    loadCamera(task);
    task->initMsg();
    int bgSlot = task->m_bgSlot - 1;
    if (bgSlot < 0) {
        bgSlot = 1;
    }
    task->unkA0 = nw4r::g3d::ResFile(task->m_bgBuf[bgSlot]);
    nw4r::g3d::ResFile::Init(&task->unkA0);
    task->m_files[tyFigDisp2Task::File_Read].release();
    if (getFigNum(task) > 0) {
        return 1;
    }
    g_gfApplication->unkD0.endKeepScreen();
    task->m_scene->addMdlLayer8((nw4r::g3d::ScnMdl*)task->unk168[tyFigDisp2Task::Group_Command]);
    task->changeBG(task->unk254, &task->unkA0);
    task->m_scene->addMdlLayer8((nw4r::g3d::ScnMdl*)task->m_scnGroup);
    setStandAnim(task, s_standAnims);
    return 2;
}

void tyFigDisp2Task::mainStepInitialFigLoadInit(tyFigDisp2Task* task) {
    char path[0x40];
    for (int i = 0; i < 4; i++) {
        if (task->m_rule.m_figures.m_slots[i].m_isUsed) {
            sprintf(path, s_figPathFormat, task->m_list->m_data[task->m_rule.m_figures.m_slots[i].m_isUsed ? task->m_rule.m_figures.m_slots[i].m_figId : -1].name);
            task->m_files[File_Read].readRequest(path, task->m_figBuf[i], 0, 0);
            task->unk294 = i;
            return;
        }
    }
}

int tyFigDisp2Task::mainStepInitialFigLoadMain(tyFigDisp2Task* task) {
    char path[0x40];
    if (!task->m_files[File_Read].isReady()) {
        return 1;
    }
    nw4r::g3d::ResFile* resFile = &task->unkC4[task->unk294];
    *resFile = nw4r::g3d::ResFile(task->m_figBuf[task->unk294]);
    nw4r::g3d::ResFile::Init(resFile);
    task->m_files[File_Read].release();
    for (task->unk294++; task->unk294 < 4; task->unk294++) {
        int slot = task->unk294;
        if (task->m_rule.m_figures.m_slots[slot].m_isUsed) {
            sprintf(path, s_figPathFormat, task->m_list->m_data[task->m_rule.m_figures.m_slots[slot].m_isUsed ? task->m_rule.m_figures.m_slots[slot].m_figId : -1].name);
            task->m_files[File_Read].readRequest(path, task->m_figBuf[slot], 0, 0);
            return 1;
        }
    }
    g_gfApplication->unkD0.endKeepScreen();
    task->m_scene->addMdlLayer8((nw4r::g3d::ScnMdl*)task->unk168[Group_Command]);
    task->changeBG(task->unk254, &task->unkA0);
    task->m_scene->addMdlLayer8((nw4r::g3d::ScnMdl*)task->m_scnGroup);
    setStandAnim(task, s_standAnims);
    for (int i = 0; i < 4; i++) {
        if (task->m_rule.m_figures.m_slots[i].m_isUsed) {
            task->prepareFigMdl(i, task->m_rule.m_figures.m_slots[i].m_isUsed ? task->m_rule.m_figures.m_slots[i].m_figId : -1, &task->unkC4[i]);
            float x = task->m_rule.m_figures.m_slots[i].m_x;
            float z = task->m_rule.m_figures.m_slots[i].m_z;
            float y = task->getCorrectFigY(i, x, z);
            task->setFigPos(i, x, y, z);
            task->setFigRot(i, task->m_rule.m_figures.m_slots[i].m_rot);
        }
    }
    return 3;
}

void tyFigDisp2Task::mainStepNoFigureInit(tyFigDisp2Task* task) {
    task->m_msg->printIndex(6, 5, NULL);
}

int tyFigDisp2Task::mainStepNoFigureMain(tyFigDisp2Task* task) {
    gfPadStatus status;
    status = g_gfPadSystem->getSysPadStatus(0xF0);
    if (status.m_buttonsPressedThisFrame.bits != 0 || task->unk190.m_pressed != 0) {
        task->m_msg->printf(6, "");
        if (status.m_buttonsPressedThisFrame.bits & 0x1100) {
            return 4;
        }
        return 3;
    }
    return task->unk238;
}

void tyFigDisp2Task::mainStepSelCommandInit(tyFigDisp2Task* task) {
    cmPhotoController* controller =
        dynamic_cast<cmPhotoController*>(CameraController::getInstance()->m_currentController);
    task->dispCommandCursor(task->unk240, task->m_figSlot);
    task->unk190.unkA0_0 = 1;
    task->unk2FC = controller->unk28_0.unk18;
}


// Lets the trophy blink that the camera turned to.
static inline void updateCameraFig(tyFigDisp2Task* task, cmPhotoController* controller) {
    int figNo = controller->unk28_0.unk18;
    if (task->unk2FC != figNo) {
        if (figNo >= 0) {
            task->unk2EC[figNo] = 30;
        }
        task->unk2FC = figNo;
    }
}

// Turns the camera to a trophy.
static inline void setCameraFig(tyFigDisp2Task* task, cmPhotoController* controller, int slot) {
    controller->unk28_0.unk18 = slot;
    controller->initCameraParam(slot);
    if (slot >= 0) {
        task->unk2EC[slot] = 30;
    }
    task->unk2FC = slot;
}

int tyFigDisp2Task::mainStepSelCommandMain(tyFigDisp2Task* task) {
    cmPhotoController* controller =
        dynamic_cast<cmPhotoController*>(CameraController::getInstance()->m_currentController);
    int buttons = task->unk190.m_trigger;
    gfPadStatus status;
    status = g_gfPadSystem->getSysPadStatus(0xF0);
    int row = task->unk240;
    int slot = task->m_figSlot;
    fn_800A8C18(controller, 1);
    updateCameraFig(task, controller);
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
        if (row == 0 && task->m_rule.m_figures.m_slots[slot].m_isUsed && slot != controller->unk28_0.unk18) {
            setCameraFig(task, controller, slot);
        }
    }
    u32 pressed = status.m_buttonsPressedThisFrame.bits;
    int step = task->unk238;
    if (pressed & 0x1100) {
        switch (row) {
        case 1: {
            int count = 0;
            for (int i = 0; i < 4; i++) {
                if (task->m_rule.m_figures.m_slots[i].m_isUsed) {
                    count++;
                }
            }
            if (count > 0) {
                step = 13;
            }
            break;
        }
        case 0:
            if (task->m_rule.m_figures.m_slots[slot].m_isUsed) {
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
        u32 id = task->m_rule.m_figures.m_slots[i].m_isUsed ? task->m_rule.m_figures.m_slots[i].m_figId : 0xFFFFFFFF;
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
    task->m_scene->removeMdlLayer8((nw4r::g3d::ScnMdl*)task->unk168[Group_Command]);
}

int tyFigDisp2Task::mainStepInFigListMain(tyFigDisp2Task* task) {
    tyFigTableTask* table = task->unk184;
    switch (table->unk44) {
    case 3:
        table->exit();
        task->unk184 = NULL;
        task->m_scene->addMdlLayer8((nw4r::g3d::ScnMdl*)task->unk168[Group_Command]);
        return task->m_isFigChosen ? 5 : 3;
    case 0:
        break;
    case 1:
        task->m_figIndex = table->unk50[table->unk140];
        task->unk24C = table->unk12C;
        task->m_isFigChosen = true;
        break;
    case 2:
        task->m_isFigChosen = false;
        break;
    }
    return task->unk238;
}

void tyFigDisp2Task::mainStepLoadFigureInit(tyFigDisp2Task* task) {
    char path[0x40];
    int slot = task->m_figSlot;
    sprintf(path, s_figPathFormat, task->m_list->m_data[task->m_figIndex].name);
    task->m_files[File_Read].readRequest(path, task->m_figBuf[slot], 0, 0);
}

int tyFigDisp2Task::mainStepLoadFigureMain(tyFigDisp2Task* task) {
    if (!task->m_files[File_Read].isReady()) {
        return 5;
    }
    task->unkC4[task->m_figSlot] = nw4r::g3d::ResFile(task->m_figBuf[task->m_figSlot]);
    nw4r::g3d::ResFile::Init(&task->unkC4[task->m_figSlot]);
    task->appearFig(task->m_figSlot, task->m_figIndex, &task->unkC4[task->m_figSlot]);
    g_sndSystem->playSE((SndID)0x1EE6, -1, 0, 0, -1);
    task->m_files[File_Read].release();
    return 3;
}

// Stops the animation of an object at its start.
static inline void stopNodeAnim(MuObject* object) {
    if (0.0f != object->m_modelAnim->m_anmObjChrRes->GetUpdateRate()) {
        object->m_modelAnim->m_anmObjChrRes->SetUpdateRate(0.0f);
        object->setFrameNode(0.0f);
    }
}

void tyFigDisp2Task::mainStepMoveFigInit(tyFigDisp2Task* task) {
    cmPhotoController* controller =
        dynamic_cast<cmPhotoController*>(CameraController::getInstance()->m_currentController);
    controller->unkC = 1;
    task->m_scene->addMdlLayer6((nw4r::g3d::ScnMdl*)task->unk168[Group_Cursor]);
    RuleData::Slot* slot = &task->m_rule.m_figures.m_slots[task->m_figSlot];
    float x = slot->m_x;
    float z = slot->m_z;
    Vec3f pos(x, 0.0f, z);
    task->unkE8[18]->setTrans(&pos);
    for (int i = 0; i < 4; ++i) {
        stopNodeAnim(task->unkE8[s_arrowIndices[i]]);
    }
}

// Lets an arrow of the cursor move while the stick is pushed its way.
static inline void setArrowMoving(MuObject* arrow, bool isPushed) {
    if (isPushed) {
        if (0.0f == arrow->m_modelAnim->m_anmObjChrRes->GetUpdateRate()) {
            arrow->m_modelAnim->m_anmObjChrRes->SetUpdateRate(1.0f);
        }
    } else {
        stopNodeAnim(arrow);
    }
}

int tyFigDisp2Task::mainStepMoveFigMain(tyFigDisp2Task* task) {
    const float moveSpeed = 1.0f;
    float turnSpeed = 0.05235988f;
    cmPhotoController* controller = getPhotoController();
    gfPadStatus status;
    status = g_gfPadSystem->getSysPadStatus(0xF0);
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
    int slot = task->getFigSlot();
    x = task->m_rule.m_figures.m_slots[slot].m_x;
    z = task->m_rule.m_figures.m_slots[slot].m_z;
    x += stickX * moveSpeed;
    z -= stickY * moveSpeed;
    if (task->correctFig(&corrected, slot, x, z)) {
        x = corrected.m_x;
        z = corrected.m_z;
    }
    y = task->getCorrectFigY(slot, x, z);
    task->setFigPos(slot, x, y, z);
    controller->unk64_0 = x;
    controller->unk68 = z;
    figPos.m_x = x;
    figPos.m_y = y;
    figPos.m_z = z;
    controller->setFigPosList(slot, &figPos);
    cursorPos.m_x = x;
    cursorPos.m_y = y;
    cursorPos.m_z = z;
    task->unkE8[18]->setTrans(&cursorPos);
    setArrowMoving(task->unkE8[22], stickX > 0.0f);
    setArrowMoving(task->unkE8[20], stickX < 0.0f);
    setArrowMoving(task->unkE8[21], stickY > 0.0f);
    setArrowMoving(task->unkE8[19], stickY < 0.0f);
    angle = task->m_rule.m_figures.m_slots[task->m_figSlot].m_rot;
    float turn = task->getRotControl();
    angle -= turn * turnSpeed;
    if (angle > 3.1415927f) {
        angle -= 6.2831855f;
    }
    if (angle <= -3.1415927f) {
        angle += 6.2831855f;
    }
    task->setFigRot(task->m_figSlot, angle);
    if (status.m_buttonsPressedThisFrame.bits & 0x1300) {
        g_sndSystem->playSE((SndID)1, -1, 0, 0, -1);
        cmPhotoController* photo = dynamic_cast<cmPhotoController*>(CameraController::getInstance()->m_currentController);
        photo->unkC = 0;
        task->m_scene->removeMdlLayer6((nw4r::g3d::ScnMdl*)task->unk168[Group_Cursor]);
        return 3;
    }
    return task->unk238;
}

void tyFigDisp2Task::mainStepClearFigInit(tyFigDisp2Task* task) {
    cmPhotoController* controller =
        dynamic_cast<cmPhotoController*>(CameraController::getInstance()->m_currentController);
    int index = getNextFigSlot(task, -1);
    task->m_figSlot = index;
    dispClearCursor(task, index);
    task->unk190.unkA0_0 = 1;
    task->unk2FC = controller->unk28_0.unk18;
}

// Takes a trophy away.
static inline void removeFig(tyFigDisp2Task* task, int slot) {
    nw4r::g3d::ScnMdlExpand* group = task->unk168[slot];
    task->m_scene->removeMdlLayer2((nw4r::g3d::ScnMdl*)group);
    group->Remove(task->unkE8[slot + 8]->m_sceneModel);
    group->Destroy();
    task->unk168[slot] = NULL;
    delete task->unkE8[slot + 4];
    task->unkE8[slot + 4] = NULL;
    task->m_rule.m_figures.m_slots[slot].m_isUsed = 0;
    task->unk2EC[slot] = 0;
    dynamic_cast<cmPhotoController*>(CameraController::getInstance()->m_currentController)->removeFigPosList(slot);
}

int tyFigDisp2Task::mainStepClearFigMain(tyFigDisp2Task* task) {
    int figId;
    u32 pressed;
    int slot;
    cmPhotoController* controller;
    controller =
        dynamic_cast<cmPhotoController*>(CameraController::getInstance()->m_currentController);
    fn_800A8C18(controller, 1);
    updateCameraFig(task, controller);
    gfPadButtons buttons;
    buttons.bits = task->unk190.m_trigger;
    gfPadStatus status;
    status = g_gfPadSystem->getSysPadStatus(0xF0);
    slot = task->m_figSlot;
    if (buttons.bits & 2) {
        int next = getNextFigSlot(task, task->m_figSlot);
        if (next >= 0) {
            slot = next;
            int last = getPrevFigSlot(task, 4);
            if (next == last) {
                task->unk190.initRepeatCounter(2);
            }
        }
    }
    if (buttons.bits & 1) {
        int next = getPrevFigSlot(task, slot);
        if (next >= 0) {
            slot = next;
            int last = getNextFigSlot(task, -1);
            if (next == last) {
                task->unk190.initRepeatCounter(1);
            }
        }
    }
    pressed = status.m_buttonsPressedThisFrame.bits;
    if (pressed & 0x1100) {
        figId = task->m_rule.m_figures.m_slots[slot].m_isUsed ? task->m_rule.m_figures.m_slots[slot].m_figId : -1;
        controller = dynamic_cast<cmPhotoController*>(CameraController::getInstance()->m_currentController);
        if (slot == controller->unk28_0.unk18) {
            setCameraFig(task, controller, -1);
        }
        removeFig(task, slot);
        g_sndSystem->playSE((SndID)0x1EE7, -1, 0, 0, -1);
        int next = getNextFigSlot(task, slot);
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
        dispClearCursor(task, slot);
        task->m_figSlot = slot;
        if (slot != controller->unk28_0.unk18) {
            setCameraFig(task, controller, slot);
        }
    }
    if (pressed & 0x200) {
        g_sndSystem->playSE((SndID)2, -1, 0, 0, -1);
        return 3;
    }
    return task->unk238;
}

void tyFigDisp2Task::mainStepOpenBGListInit(tyFigDisp2Task* task) {
    task->m_scene->removeMdlLayer8((nw4r::g3d::ScnMdl*)task->unk168[Group_Command]);
    MuObject* list = task->unkE8[23];
    list->setFrameNode(0.0f);
    list->m_modelAnim->m_anmObjChrRes->SetUpdateRate(1.0f);
    int bgNo = task->m_rule.m_bgNo;
    task->unk254 = bgNo;
    MuObject* cursor = task->unkE8[24];
    float frame = bgNo;
    cursor->setFrameNode(frame);
    cursor->setFrameVisible(frame);
    task->m_scene->addMdlLayer8((nw4r::g3d::ScnMdl*)task->unk168[Group_BgList]);
}

int tyFigDisp2Task::mainStepOpenBGListMain(tyFigDisp2Task* task) {
    MuObject* list = task->unkE8[23];
    if (list->m_modelAnim->m_anmObjChrRes->GetFrame() >= 9.0f) {
        list->setFrameNode(9.0f);
        list->m_modelAnim->m_anmObjChrRes->SetUpdateRate(0.0f);
        return 10;
    }
    return task->unk238;
}

void tyFigDisp2Task::mainStepInBGListInit(tyFigDisp2Task* task) {
    MuObject* list = task->unkE8[23];
    list->setFrameNode(9.0f);
    list->m_modelAnim->m_anmObjChrRes->SetUpdateRate(0.0f);
}

int tyFigDisp2Task::mainStepInBGListMain(tyFigDisp2Task* task) {
    int flags = task->unk190.m_trigger;
    gfPadStatus status;
    status = g_gfPadSystem->getSysPadStatus(0xF0);
    int old = task->unk254;
    const int colNum = 2;
    const int rowNum = 2;
    int col = old % colNum;
    int row = old / colNum;
    if (flags & 2) {
        col = col < colNum - 1 ? col + 1 : 0;
        if (col == 1) task->unk190.initRepeatCounter(2);
    }
    if (flags & 1) {
        col = col > 0 ? col - 1 : colNum - 1;
        if (col == 0) task->unk190.initRepeatCounter(1);
    }
    if (flags & 4) {
        row = row < rowNum - 1 ? row + 1 : 0;
        if (row == 1) task->unk190.initRepeatCounter(4);
    }
    if (flags & 8) {
        row = row > 0 ? row - 1 : rowNum - 1;
        if (row == 0) task->unk190.initRepeatCounter(8);
    }
    MuObject* object;
    int selected = col + row * colNum;
    if (selected != old) {
        g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
        object = task->unkE8[24];
        float frame = selected;
        object->setFrameNode(frame);
        object->setFrameVisible(frame);
        task->unk254 = (u8)selected;
    }
    if (status.m_buttonsPressedThisFrame.bits & 0x1300) {
        if (status.m_buttonsPressedThisFrame.bits & 0x1100) {
            task->m_rule.m_bgNo = selected;
            g_sndSystem->playSE((SndID)1, -1, 0, 0, -1);
            return 0xB;
        }
        g_sndSystem->playSE((SndID)2, -1, 0, 0, -1);
        return 0xC;
    }
    return task->unk238;
}

void tyFigDisp2Task::mainStepLoadBGInit(tyFigDisp2Task* task) {
    char path[0x40];
    sprintf(path, s_bgPathFormat, task->m_rule.m_bgNo);
    task->m_files[File_Read].readRequest(path, task->m_bgBuf[task->m_bgSlot], 0, 0);
    task->m_bgSlot++;
    if (task->m_bgSlot >= 2) {
        task->m_bgSlot = 0;
    }
}

int tyFigDisp2Task::mainStepLoadBGMain(tyFigDisp2Task* task) {
    nw4r::g3d::ResFile resFile((void*)NULL);
    if (!task->m_files[File_Read].isReady()) {
        return 11;
    }
    int bgSlot = task->m_bgSlot - 1;
    if (bgSlot < 0) {
        bgSlot = 1;
    }
    resFile = nw4r::g3d::ResFile(task->m_bgBuf[bgSlot]);
    nw4r::g3d::ResFile::Init(&resFile);
    task->changeBG(task->m_rule.m_bgNo, &resFile);
    task->m_files[File_Read].release();
    task->updateFigPos();
    return 12;
}

void tyFigDisp2Task::mainStepCloseBGListInit(tyFigDisp2Task* task) {
    MuObject* list = task->unkE8[23];
    list->setFrameNode(10.0f);
    list->m_modelAnim->m_anmObjChrRes->SetUpdateRate(1.0f);
}

int tyFigDisp2Task::mainStepCloseBGListMain(tyFigDisp2Task* task) {
    MuObject* list = task->unkE8[23];
    if (list->m_modelAnim->m_anmObjChrRes->GetFrame() >= 19.0f) {
        list->setFrameNode(19.0f);
        list->m_modelAnim->m_anmObjChrRes->SetUpdateRate(0.0f);
        task->m_scene->removeMdlLayer8((nw4r::g3d::ScnMdl*)task->unk168[Group_BgList]);
        task->m_scene->addMdlLayer8((nw4r::g3d::ScnMdl*)task->unk168[Group_Command]);
        return 3;
    }
    return task->unk238;
}

void tyFigDisp2Task::mainStepAimInit(tyFigDisp2Task* task) {
    cmPhotoController* controller =
        dynamic_cast<cmPhotoController*>(CameraController::getInstance()->m_currentController);
    task->m_scene->removeMdlLayer8((nw4r::g3d::ScnMdl*)task->unk168[Group_Command]);
    task->unk259 = 1;
    task->setPhotoHelpVisible(1);
    setStandAnim(task, s_standAnims);
    task->updateFigPos();
    cmPhotoController* photo =
        dynamic_cast<cmPhotoController*>(CameraController::getInstance()->m_currentController);
    if (task->unk2E8) {
        photo->restore(task->unk2C0);
    }
    task->unk2FC = controller->unk28_0.unk18;
}

// Whether a button of a mask (one for each kind of controller) was pressed on any pad.
static inline bool isAnyPadPressed(const u32* buttons) {
    for (int i = 0; i < 8; i++) {
        gfPadStatus status;
        g_gfPadSystem->getSysPadStatus(i, &status);
        if (status.m_error == gfPadError::NONE && (status.m_buttonsPressedThisFrame.bits & buttons[status.m_controllerType])) {
            return true;
        }
    }
    return false;
}

// Keeps the camera of the photo screen for the next time it is opened.
static inline void storeCamera(tyFigDisp2Task* task) {
    task->unk2C0 = dynamic_cast<cmPhotoController*>(CameraController::getInstance()->m_currentController)->store();
    task->unk2E8 = 1;
}

int tyFigDisp2Task::mainStepAimMain(tyFigDisp2Task* task) {
    cmPhotoController* controller = getPhotoController();
    gfPadStatus status = g_gfPadSystem->getSysPadStatus(0xF0);
    fn_800A8C18(controller, 0);
    updateCameraFig(task, controller);
    if (isAnyPadPressed(s_helpButtons)) {
        int isVisible = task->unk259 == 0;
        task->unk259 = isVisible;
        MuAnimIdxData* anim = &s_standAnims[isVisible ? StandAnim_Show : StandAnim_Hide];
        setStandAnim(task, anim);
        task->updateFigPos();
    }
    task->setPhotoHelpVisible(task->unk259);
    if (status.m_buttonsPressedThisFrame.bits & 0x1000) {
        memset(&status, 0, sizeof(status));
        controller->updateControl(&status, false);
        task->setPhotoHelpVisible(0);
        task->m_scene->addMdlLayer8((nw4r::g3d::ScnMdl*)task->unk168[Group_Command]);
        task->unk259 = 1;
        setStandAnim(task, s_standAnims);
        task->updateFigPos();
        g_sndSystem->playSE((SndID)2, -1, 0, 0, -1);
        storeCamera(task);
        return 3;
    }
    if (isAnyPadPressed(s_shutterButtons)) {
        task->unk2EC[0] = 0;
        task->unk2EC[1] = 0;
        task->unk2EC[2] = 0;
        task->unk2EC[3] = 0;
        memset(controller->unk14, 0, sizeof(controller->unk14));
        task->setPhotoHelpVisible(0);
        g_sndSystem->playSE((SndID)4, -1, 0, 0, -1);
        storeCamera(task);
        return 15;
    }
    return task->unk238;
}

void tyFigDisp2Task::mainStepSnapSaveInit(tyFigDisp2Task* task) {
    task->m_scene->m_work->m_isLayerHidden = 1;
    task->m_snapSave = IfSnapSaveTask::create(&task->unkA8, &task->m_resFile, task->unkAC, task->unk18C, 1, Heaps::MenuInstance,
                                              Heaps::MenuResource, static_cast<HeapType>(0xFF));
    task->m_scene->addMdlLayer8((nw4r::g3d::ScnMdl*)task->unk18C);
}

int tyFigDisp2Task::mainStepSnapSaveMain(tyFigDisp2Task* task) {
    IfSnapSaveTask* snapSave = task->m_snapSave;
    if (snapSave->getState()) {
        snapSave->exit();
        task->m_snapSave = NULL;
        task->m_scene->removeMdlLayer8((nw4r::g3d::ScnMdl*)task->unk18C);
        task->m_scene->m_work->m_isLayerHidden = 0;
        return 14;
    }
    return task->unk238;
}

void tyFigDisp2Task::mainStepExitConfirmInit(tyFigDisp2Task* task) {
    task->m_wnd = fn_800BEEB8(1, task->m_msg->getBinary(), 6, &task->m_resFile, task->m_scnGroup, 0x17, 0, 0x2A, 0x2B, 0, 1, 0xF0);
}

int tyFigDisp2Task::mainStepExitConfirmMain(tyFigDisp2Task* task) {
    muNoticeWndTask* wnd = task->m_wnd;
    if (wnd->m_step == 3) {
        u8 selected = wnd->m_selected;
        wnd->exit();
        task->m_wnd = NULL;
        if (selected) {
            task->m_scene->setRuleData(&task->m_rule);
            gfSceneManager* manager = gfSceneManager::getInstance();
            manager->unk1 = 0;
            manager->processStep = 2;
        }
        g_sndSystem->playSE((SndID)6, -1, 0, 0, -1);
        return 3;
    }
    return task->unk238;
}
