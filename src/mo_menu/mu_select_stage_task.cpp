#define MU_MENU_CONTROLLER_TRIVIAL_DTOR
#define MU_SELCHAR_UNIT_DECLS
#define MU_NOTICE_WND_SELECTED_BOOL

#include <gf/gf_heap_manager.h>
#include <gf/gf_pad_system.h>
#include <gf/gf_task.h>
#include <gf/gf_task_scheduler.h>
#include <gm/gm_global.h>
#include <math.h>
#include <ms/ms_message.h>
#include <mt/mt_prng.h>
#include <mu/menu.h>
#include <mu/mu_menuroot.h>
#include <mu/mu_msg.h>
#include <mu/mu_notice_wnd.h>
#include <mu/mu_object.h>
#include <mu/mu_select_stage_file_task.h>
#include <mu/mu_select_stage_task.h>
#include <mu/mu_wifi_cnt_wnd.h>
#include <mu/wifi/mu_wifi_interface.h>
#include <nt/network.h>
#include <nw4r/g3d/g3d_scnmdlexpand.h>
#include <revolution/GX.h>
#include <revolution/OS.h>
#include <snd/snd_system.h>
#include <stdio.h>
#include <string.h>
#include <types.h>

// The stage selection screen (module sora_menu_sel_stage).
/// Function names come from the sora_menu_sel_stage map.

// ScnGroup::Construct(allocator, size, how many objects it holds)
extern "C" nw4r::g3d::ScnGroup* fn_801AB6CC(MEMAllocator* allocator, u32* size, int capacity);
// muWifiCntWndTask::create(...)
extern "C" muWifiCntWndTask* fn_800DA15C(int unk0, nw4r::g3d::ResFile* resFile, void* expand, const char* nodeName, int priority, int heap,
                                         int heap2);
// functions of muWifiInterfaceTask: the error that happened (and its code), the state of the entries, a request to join
// (the name of the player, the machine and the player number), how many players are there, and the stage that was chosen
extern "C" int fn_800CBCB0(muWifiInterfaceTask* task, int* code);
extern "C" int fn_800CCA9C(muWifiInterfaceTask* task, int* error, int* code);
extern "C" int fn_800D4EF0(muWifiInterfaceTask* task, wchar_t* name, u8* aid, int* player);
extern "C" int fn_800CA18C(muWifiInterfaceTask* task);
extern "C" void fn_800CA73C(muWifiInterfaceTask* task, int stage);
// muMenu: the symbols have three parameters, but the functions take these
extern "C" float getStageFrameNo__6muMenuFiii(int stageKind);
extern "C" int getCharColorNo__6muMenuFiii(int selchkind, int team);
extern "C" int exchangeMuStageKindToSrStageKind__6muMenuFiii(int stageKind);
extern "C" int exchangeMuStageKindToGmHideStageKind__6muMenuFiii(int stageKind);
extern "C" int exchangeGmCharacterKind2Something__6muMenuFi(int kind);
extern "C" void CalcWorld__Q34nw4r3g3d7ScnRootFv(void* scnRoot);
// MuStageTblPage: the table of the stages of a page
extern "C" int MuStageTblAcces_GetNumStageInPage__14MuStageTblPageFv(int page);
extern "C" int MuStageTblAcces_GetStageKind__14MuStageTblPageFv(int page, int index);
extern "C" int MuStageTblAcces_GetForceExistFlag__14MuStageTblPageFv(int page, int index);
extern "C" muSelectStageFileTask* fn_11_7590(int unk);
extern "C" void* qsort(void*, u32, u32, int (*)(const void*, const void*));
extern mtRand lbl_805A0420;

// MATCH-ONLY: the functions of the unit that call short later ones (initMsg, dispEditPreview, fn_11_7590) do not expand them.
#pragma auto_inline off

static muSelectStageFileTask* s_fileTask;

muSelectStageTask* muSelectStageTask::create(const Param* param) {
    muSelectStageTask* task = new (Heaps::MenuInstance) muSelectStageTask();
    task->m_mode = param->m_mode;
    task->m_unk264 = static_cast<s64*>(param->m_data1);
    task->m_unk268 = static_cast<u32*>(param->m_data2);
    task->m_unk26C = static_cast<s64*>(param->m_data3);
    task->m_unk270 = static_cast<u8*>(param->m_data4);
    if ((u32)param->m_mode <= 2) {
        task->initProcWithScreen(param);
    } else {
        if (param->m_mode == 3) {
            s_fileTask = fn_11_7590(1);
        }
        task->makeStageThumbTbl();
        task->m_unk6160 = 0;
    }
    return task;
}

muSelectStageTask::muSelectStageTask()
    : gfTask("muSelectStageTask", gfTask::Category_Menu, 15, 8, true),
      m_mode(0), m_unk44(1), m_task48(NULL), m_unk4C(NULL), m_scn50(NULL), m_step(0), m_page(0), m_unk244(0), m_unk248(-1),
      m_unk24C(-1), m_unk250(0), m_padNo(0), m_unk264(NULL), m_unk268(NULL), m_decision(0), m_unk288(NULL), m_unk604C(0),
      m_unk6050(0.0f), m_unk6054(0), m_unk6058(0), m_unk6059(0), m_unk605C(-1), m_unk6060(-1), m_msg(NULL), m_unk6068(NULL),
      m_task606C(NULL), m_unk6070(NULL), m_task6078(NULL), m_unk607C(0), m_unk6080(0), m_unk6084(0), m_unk6085(0),
      m_unk6088(0.0f), m_unk608C(0), m_unk6090(0.0f), m_unk6094(0), m_unk6140(0), m_unk6144(0), m_unk6148(0), m_unk614C(1),
      m_unk6150(1), m_unk6160(0), m_unk6164(0), m_unk6168(0), m_unk6169(1) {
    int i;
    unk2C_b1 = false;
    s_fileTask = NULL;
    for (i = 0; i < 3; i++) {
        m_buffers[i].m_buf = NULL;
        m_buffers[i].m_flag = 0;
    }
    for (i = 0; i < 0x70; i++) {
        m_objs[i] = NULL;
    }
    for (i = 0; i < 4; i++) {
        m_scn214[i] = NULL;
    }
    memset(m_unk28C, 0, sizeof(m_unk28C));
    memset(&m_selKind, 0, 12);
    memset(&m_unk27C, 0, 12);
    memset(&m_unk6154, 0, sizeof(m_unk6154));
}

muSelectStageTask::~muSelectStageTask() {
    int i;
    if (m_task6078 != NULL) {
        m_task6078->exit();
        m_task6078 = NULL;
    }
    if (m_task606C != NULL) {
        m_task606C->exit();
        m_task606C = NULL;
    }
    if (m_task48 != NULL) {
        m_task48->exit();
        m_task48 = NULL;
    }
    for (i = 0; i < 4; i++) {
        if (m_scn214[i] != NULL) {
            m_scn214[i]->Destroy();
        }
    }
    for (i = 0; i < 0x70; i++) {
        if (m_objs[i] != NULL) {
            delete m_objs[i];
        }
    }
    if (m_scn50 != NULL) {
        m_scn50->Destroy();
    }
    if (m_msg != NULL) {
        delete m_msg;
    }
    for (i = 0; i < 3; i++) {
        if (m_buffers[i].m_buf != NULL) {
            gfHeapManager::free(m_buffers[i].m_buf);
            m_buffers[i].m_buf = NULL;
        }
        m_buffers[i].m_flag = 0;
    }
}

void muSelectStageTask::exit() {
    if (s_fileTask != NULL) {
        s_fileTask->exit();
        s_fileTask = NULL;
    }
    gfTask::exit();
}

// Tables of the unit (defined where the module has them).
extern const float sRuleFrames[3];
extern const u8 sPageFrames[3];
extern const u32 sVariantButtons[4][2];
// The animations of the icons, of the button that changes the page, of the preview (sPreviewAnims[1]: the My Music option)
// and of the button that goes back. HYPOTHESIS: in the original they are statics of inline functions (the functions that use
// them share the flags that say they are set up).
extern MuAnimNameData sIconAnims[4];
extern MuAnimNameData sChangeAnims[4];
extern MuAnimNameData sPreviewAnims[2][3];
extern MuAnimNameData sBackAnims[3];

// The helpers below are expanded in the functions of the screen and have no symbols.

static inline bool isOnline(int mode) { return mode == 1 || mode == 4 || mode == 6; }

static inline bool inRange(int mode) {
    if (mode >= 4 && mode < 12) {
        return true;
    }
    return false;
}

static inline u32 numThumb(const muSelectStageTask* task, int page) {
    if (page == 0 || page == 1) {
        return task->m_buffers[page].m_flag;
    }
    return 0;
}

static inline u8 getThumb(const muSelectStageTask* task, int page, int index) {
    if (index < 0 || (u32)index >= numThumb(task, page)) {
        return 0xFF;
    }
    return task->m_buffers[page].m_buf[index];
}

static inline void reset(muSelectStageTask* task) {
    task->m_scn214[0]->Remove(task->m_objs[108]->m_sceneModel);
    for (int i = 0; i < 7; i++) {
        int priority;
        MuObject* object = task->m_objs[93 + i];
        if (object != NULL) {
            object->setFrameVisible(0.0f);
            priority = i + task->m_unk614C + 12;
            object->m_scnMdl->SetPriorityDrawOpa(priority);
            object->m_scnMdl->SetPriorityDrawXlu(priority);
        }
    }
}

static inline void reset2(muSelectStageTask* task) {
    task->m_scn214[0]->Remove(task->m_objs[108]->m_sceneModel);
    MuObject* object;
    int priority;
    int i;
    for (i = 0; i < 7; i++) {
        object = task->m_objs[93 + i];
        if (object != NULL) {
            object->setFrameVisible(0.0f);
            priority = i + task->m_unk614C + 12;
            object->m_scnMdl->SetPriorityDrawOpa(priority);
            object->m_scnMdl->SetPriorityDrawXlu(priority);
        }
    }
}

static inline void highlight(muSelectStageTask* task, int index) {
    int line = index - (int)task->m_unk6088;
    if (line >= 0 && line < 7) {
        MuObject* object = task->m_objs[93 + line];
        object->setFrameVisible(1.0f);
        object->m_scnMdl->SetPriorityDrawOpa(19);
        object->m_scnMdl->SetPriorityDrawXlu(19);
    }
}

inline void muSelectStageTask::addObj(nw4r::g3d::ScnObj* obj) { m_scn50->Insert(m_scn50->sceneItemsCount, obj); }

inline void muSelectStageTask::removeObj(nw4r::g3d::ScnObj* obj) { m_scn50->Remove(obj); }

static inline void resetVisible(MuObject* object) {
    object->setFrameVisible(0.0f);
    object->m_modelAnim->m_anmObjVisRes->SetUpdateRate(0.0f);
}

static inline void setColorFrame(MuObject* object, float frame, float rate) {
    object->setFrameMatCol(frame);
    object->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(rate);
}

void muSelectStageTask::initProcWithScreen(const Param* param) {
    gmSelCharData* selCharData = g_GameGlobal->m_selCharData;
    m_unk4C = param->m_group;
    m_unk278 = param->m_padNo;
    m_unk288 = (void*)param->m_unk28;
    m_unk614C = param->m_unk18;
    if (selCharData->m_selCharType == 3) {
        m_unk6150 = param->m_unk2C;
    }
    if (selCharData->m_selCharType == 3 && param->m_unk2C) {
        m_unk6169 = 0;
    }
    fn_800B96E8(&m_unk6098, m_unk278 < 0 ? 0xF0 : (u8)m_unk278);
    m_unk6068 = static_cast<nw4r::g3d::ResFile*>(param->m_unk38);
    if (param->m_mode == 1) {
        m_unk6070 = (void*)param->m_unk40;
        m_unk6074 = static_cast<nw4r::g3d::ResFile*>(param->m_unk44);
        if (param->m_unk48 > 0) {
            m_unk607C = param->m_unk48;
        } else {
            m_unk607C = -1;
        }
    }
    if (param->m_mode == 0) {
        s_fileTask = fn_11_7590(0xFF);
    }
    m_task48 = muObjProcessTask::create(Heaps::MenuInstance);
    createObj(static_cast<nw4r::g3d::ResFile*>(param->m_msgData), static_cast<nw4r::g3d::ResFile*>(param->m_unk30),
              static_cast<nw4r::g3d::ResFile*>(param->m_unk34), static_cast<nw4r::g3d::ResFile*>(param->m_unk3C), param->m_unk18);
    m_scn50 = fn_801AB6CC(gfHeapManager::getMEMAllocator(Heaps::MenuInstance), NULL, 0x70);
    m_unk4C->Insert(m_unk4C->sceneItemsCount, m_scn50);
    if (param->m_mode != 2) {
        initMsg();
    }
    m_page = 0;
    makeStageThumbTbl();
    m_objs[104]->m_modelAnim->setUpdateRate(0.0f);
    m_objs[11]->m_modelAnim->m_anmObjVisRes->SetUpdateRate(0.0f);
    for (int i = 0; i < 39; i++) {
        m_objs[14 + i]->m_modelAnim->setUpdateRate(0.0f);
        m_objs[53 + i]->m_modelAnim->setUpdateRate(0.0f);
    }
    addObj(m_scn214[0]);
    if (m_mode != 2) {
        dispSelStageBackGround();
    }
    dispPage(m_page);
    for (int i = 0; (u32)i < numThumb(this, m_page); i++) {
        m_objs[14 + i]->setAnimName(&sIconAnims[2], true);
        m_objs[53 + i]->setAnimName(&sIconAnims[2], true);
    }
    m_objs[104]->setAnimName(&sChangeAnims[2], true);
    if (m_mode != 2) {
        m_objs[11]->setAnimName(&sPreviewAnims[0][1], true);
    } else {
        m_objs[11]->setAnimName(&sPreviewAnims[1][1], true);
    }
    if (m_mode != 2) {
        m_objs[2]->setAnimName(&sBackAnims[1], true);
    }
    MuObject* cursor = m_objs[107];
    cursor->setFrameTex(param->m_unk20 + 1);
    cursor->m_modelAnim->m_anmObjTexPatRes->SetUpdateRate(0.0f);
    resetVisible(cursor);
    m_unk244 = 0;
    m_unk248 = -1;
    if (isOnline(m_mode)) {
        muWifiInterfaceTask* wifi = g_muWifiInterfaceTask;
        u8 aid = Network::getMyAID();
        if (aid == 0xFF) {
            aid = 4;
        }
        wifi->m_aidInfos[aid].unk55 = 2;
        wifi->sendAIDInfo(false, 0xFE);
        m_unk6144 = param->m_unk4C;
        m_unk6148 = 0;
    }
    {
        Vec3f trans;
        MuObject* cursor = m_objs[107];
        trans = cursor->m_trans;
        trans.m_x = 3.5f;
        trans.m_y = -17.5f;
        cursor->setTrans(&trans);
    }
    if (m_unk278 >= 0) {
        int padNo = m_unk278;
        int i;
        gmPlayerInitData* player = g_GameGlobal->m_selCharData->m_playersInitData;
        for (i = 0; i < 4; i++, player++) {
            if (player->m_state == 0 && (u8)player->m_controllerNo - 1 == padNo) {
                break;
            }
        }
        if (i < 4) {
            int name = player->m_nameIndex;
            if (name == 0x78) {
                name = -1;
            }
            muMenu::startRumbleController(padNo, 10, name);
        }
    }
}

void muSelectStageTask::initMsg() {
    MuMsg* msg = MuMsg::create(1, Heaps::MenuInstance, 0x2B);
    m_msg = msg;
    msg->allocMsgBuf(0x100, 0x1D);
    msg->attachScnMdlSimple(0, m_objs[11]->m_sceneModel, 0, 0.0625f);
    msg->setFontColor(0, 0xFF, 0xFF, 0xFF, 0xFF);
    msg->setAlignMode(0, static_cast<MuMsg::AlignMode>(0));
    for (int i = 0; i < 7; i++) {
        MuObject* const& object = static_cast<MuObject*>(m_objs[93 + i]);
        u32 index = i + 1;
        msg->attachScnMdlSimple(index, object->m_sceneModel, 0, 0.0625f);
        msg->setFontColor(index, 0x71, 0x6B, 0x6C, 0xFF);
        msg->setAlignMode(index, static_cast<MuMsg::AlignMode>(1));
        msg->setHScale(index, 0.5f);
        msg->getHScale(index, 0.5f);
        index = i + 8;
        msg->attachScnMdlSimple(index, object->m_sceneModel, 1, 0.0625f);
        msg->setFontColor(index, 0x71, 0x6B, 0x6C, 0xFF);
        msg->setAlignMode(index, static_cast<MuMsg::AlignMode>(1));
        msg->setHScale(index, 0.5f);
        msg->getHScale(index, 0.5f);
        index = i + 15;
        msg->attachScnMdlSimple(index, object->m_sceneModel, 2, 0.0625f);
        msg->setFontColor(index, 0x71, 0x6B, 0x6C, 0xFF);
        msg->setAlignMode(index, static_cast<MuMsg::AlignMode>(1));
        msg->setHScale(index, 0.5f);
        msg->getHScale(index, 0.5f);
        index = i + 22;
        msg->attachScnMdlSimple(index, object->m_sceneModel, 3, 0.0625f);
        msg->setFontColor(index, 10, 6, 7, 0xFF);
        msg->setAlignMode(index, static_cast<MuMsg::AlignMode>(1));
    }
}

void muSelectStageTask::dispMelee() {
    gmSelCharData* data = g_GameGlobal->m_selCharData;
    gmSetRule* rule = g_GameGlobal->m_setRule;
    int kind = getRuleDispKind();
    if (kind != 0) {
        MuObject* object = m_objs[3];
        removeObj(object->m_sceneModel);
        object->m_modelAnim->setUpdateRate(0.0f);
        object->setFrameTex(kind);
        addObj(object->m_sceneModel);
        int mode = data->m_selCharType;
        bool special = inRange(mode);
        if (!special && ((u8)mode != 3 || !m_unk6150)) {
            MuObject* object = m_objs[4];
            int kind = rule->m_ruleByte;
            removeObj(object->m_sceneModel);
            object->m_modelAnim->setUpdateRate(0.0f);
            object->setFrameTex(sRuleFrames[kind]);
            addObj(object->m_sceneModel);
            int num;
            if (rule->m_ruleByte != 1) {
                num = rule->m_timeMinutes;
                if (num <= 0) {
                    num = -1;
                }
            } else {
                num = rule->m_stockCount;
            }
            dispMeleeRuleNum(num);
            const unk0Player* player = data->m_playerBlocks;
            const unk0Area* area = data->m_areaBlocks;
            for (int i = 0; i < 4; i++, player++, area++) {
                dispPlayerFace(i, player[2].m_state, area[2].m_charKind, player[2].m_colorFileNo, data->unk33, player[2].m_teamNo);
            }
        }
    }
}

// HYPOTHESIS: a model for createObjResFile: it is made for the objects m_first to m_last of m_objs.
struct unk71C0 {
    const char* m_name;
    u8 m_first;
    u8 m_last;
    u8 m_priority;
    u8 m_useIconRes : 1;            // the textures come from the other file
    u8 m_addIndex : 1;              // each object is drawn after the one before it
    u8 m_unused : 6;
};

void muSelectStageTask::createObj(nw4r::g3d::ResFile* mainRes, nw4r::g3d::ResFile* menuRes, nw4r::g3d::ResFile* iconRes,
                                  nw4r::g3d::ResFile* waitRes, int priority) {
    static const unk71C0 sMenuObjs[] = {
        {"MenSelmapBg", 0, 0, 0, false, false},
        {"MenSelmapPanel", 1, 1, 6, false, false},
        {"MenSelmapBack", 2, 2, 4, false, false},
        {"MenSelmapRule1_TopN", 3, 3, 8, false, false},
        {"MenSelmapRule2_TopN", 4, 4, 8, false, false},
        {"MenSelmapNum1_TopN", 5, 5, 9, false, false},
        {"MenSelmapNum2_TopN", 6, 6, 9, false, false},
        {"MenSelmapPlayer1_TopN", 7, 7, 9, true, false},
        {"MenSelmapPlayer2_TopN", 8, 8, 9, true, false},
        {"MenSelmapPlayer3_TopN", 9, 9, 9, true, false},
        {"MenSelmapPlayer4_TopN", 10, 10, 9, true, false},
        {"MenSelmapRandom", 106, 106, 5, false, false},
        {"MenSelmapEdit0000_TopN", 13, 13, 2, false, false},
        {"MenSelmapEdit0001_TopN", 100, 100, 20, false, false},
        {"MenSelmapEdit0001_TopN", 101, 101, 20, false, false},
        {"MenSelmapEdit0002_TopN", 93, 100, 12, false, true},
        {"MenSelmapEdit0003_TopN", 92, 92, 11, false, false},
        {"MenSelmapEdit0004_TopN", 102, 102, 21, false, false},
        {"MenSelmapEdit0005_TopN", 103, 103, 22, false, false},
        {"MenSelmapPlyenter_TopN", 109, 109, 8, false, false},
        {"MenSelmapLoading_TopN", 111, 111, 45, false, false},
    };
    static const unk71C0 sMainObjs[] = {
        {"MenSelmapChange", 104, 104, 6, false, false},
        {"MenSelmapPreview", 11, 11, 2, false, false},
        {"MenSelmapPos", 12, 12, 2, false, false},
        {"MenSelmapIcon", 14, 53, 3, false, false},
        {"MenSelmapShadow", 53, 92, 1, false, false},
        {"MenSelmapShadow", 105, 105, 1, false, false},
        {"MenSelmapCursorA", 107, 107, 44, false, false},
        {"MenSelMapCursorB", 108, 108, 10, false, false},
    };
    static const unk71C0 sWaitObjs[] = {
        {"InfCmnWait_TopN", 110, 110, 24, false, false},
    };
    createObjResFile(sMainObjs, 8, mainRes, NULL, priority);
    MEMAllocator* allocator = gfHeapManager::getMEMAllocator(Heaps::MenuInstance);
    m_scn214[0] = nw4r::g3d::ScnMdlExpand::Construct(allocator, NULL, 0x51, m_objs[12]->m_sceneModel);
    const char* name = "MenSelmapPos_TopN__0";
    if (m_mode == 2) {
        name = "MenSelmapPos_TopN__1";
    }
    m_objs[12]->changeNodeAnimN(name);
    if (menuRes != NULL) {
        createObjResFile(sMenuObjs, 21, menuRes, iconRes, priority);
        createObjResFile(sWaitObjs, 1, waitRes, NULL, priority);
        m_scn214[3] = nw4r::g3d::ScnMdlExpand::Construct(allocator, NULL, 1, m_objs[1]->m_sceneModel);
        m_scn214[1] = nw4r::g3d::ScnMdlExpand::Construct(allocator, NULL, 10, m_objs[13]->m_sceneModel);
        m_scn214[2] = nw4r::g3d::ScnMdlExpand::Construct(allocator, NULL, 1, m_objs[102]->m_sceneModel);
        m_scn214[2]->PushBack(m_objs[103]->m_sceneModel, "pos00");
        Vec3f pos;
        m_objs[13]->getPos(&pos, "pos00");
        m_unk6050 = pos.m_y;
    }
    muObjProcessTask* process = m_task48;
    process->m_objs = m_objs;
    process->m_count = 0x70;
}

void muSelectStageTask::createObjResFile(const void* table, int count, nw4r::g3d::ResFile* resFile, nw4r::g3d::ResFile* iconRes,
                                         int priority) {
    char animName[0x48];
    int num;
    int i;
    int j;
    const unk71C0* entry = static_cast<const unk71C0*>(table);
    MuObject* object;
    for (i = 0; i < count; i++, entry++) {
        num = 1;
        if (entry->m_first < entry->m_last) {
            num = entry->m_last - entry->m_first;
        }
        for (j = 0; j < num; j++) {
            nw4r::g3d::ResFile* textureRes = entry->m_useIconRes ? iconRes : NULL;
            int drawPriority = entry->m_priority + priority;
            if (entry->m_addIndex) {
                drawPriority += j;
            }
            object = MuObject::create(resFile, entry->m_name, drawPriority, textureRes, Heaps::MenuInstance);
            const char* name = entry->m_name;
            m_objs[entry->m_first + j] = object;
            strcpy(animName, name);
            strcat(animName, "__0");
            object->changeAnimN(animName);
        }
    }
}

void muSelectStageTask::dispSelStageBackGround() {
    static const u8 sIndices[3] = {0, 2, 0x6A};
    MuObject* object;
    for (int i = 0; i < 3; i++) {
        addObj(m_objs[sIndices[i]]->m_sceneModel);
    }
    addObj(m_scn214[3]);
    object = m_objs[2];
    object->m_modelAnim->setUpdateRate(0.0f);
    float frame;
    if (m_unk6150) {
        frame = isOnline(m_mode) ? 1.0f : 0.0f;
    } else {
        frame = 2.0f;
    }
    object->setFrameVisible(frame);
    if (isOnline(m_mode)) {
        object = m_objs[109];
        resetVisible(object);
        addObj(object->m_sceneModel);
        m_task6078 = fn_800DA15C(2, m_unk6074, m_scn214[3], "pos00", 0x22, 0x2A, 0x2A);
        if (m_unk607C >= 0) {
            m_task6078->setCounter(m_unk607C, 0);
        }
    }
    m_objs[106]->m_modelAnim->setUpdateRate(0.0f);
}

void muSelectStageTask::makeStageThumbTbl() {
    u32* bits = g_GameGlobal->getStageAppFlag();
    for (int i = 0; i < 3; ++i) {
        if (m_mode != 2 || i != 2) {
            m_buffers[i].m_buf = static_cast<u8*>(gfHeapManager::alloc(Heaps::MenuInstance, 0x27));
            m_buffers[i].m_flag = 0;
            int n = MuStageTblAcces_GetNumStageInPage__14MuStageTblPageFv(i);
            for (int j = 0; j < n; ++j) {
                if (m_mode == 2 && MuStageTblAcces_GetStageKind__14MuStageTblPageFv(i, j) == 0x1E) {
                    continue;
                }
                if (MuStageTblAcces_GetForceExistFlag__14MuStageTblPageFv(i, j) == 0) {
                    int id = exchangeMuStageKindToGmHideStageKind__6muMenuFiii(MuStageTblAcces_GetStageKind__14MuStageTblPageFv(i, j));
                    if (id != 0xC && !(bits[id / 32] & (1 << (id % 32)))) {
                        continue;
                    }
                }
                m_buffers[i].m_buf[m_buffers[i].m_flag] = j;
                ++m_buffers[i].m_flag;
            }
            if (m_mode == 2 && i == 1) {
                m_buffers[i].m_buf[m_buffers[i].m_flag] = 0xFF;
                ++m_buffers[i].m_flag;
            }
        }
    }
}

void muSelectStageTask::dispPage(int page) {
    nw4r::g3d::ScnMdlExpand* expand = m_scn214[0];
    while (expand->sceneItemsCount != 0) {
        if (expand->sceneItemsCount != 0) {
            expand->Remove(expand->sceneItemsCount - 1);
        }
    }
    if (m_mode != 2) {
        removeObj(m_scn214[1]);
        removeObj(m_objs[92]->m_sceneModel);
    }
    int i;
    if ((u32)page <= 1) {
        for (i = 0; (u32)i < numThumb(this, page); i++) {
            MuObject* object = m_objs[14 + i];
            {
                char name[8];
                nw4r::g3d::ScnMdl* model = object->m_sceneModel;
                sprintf(name, "pos%02d", i + 1);
                m_scn214[0]->PushBack(model, name);
            }
            {
                char name[8];
                nw4r::g3d::ScnMdl* model = m_objs[53 + i]->m_sceneModel;
                sprintf(name, "pos%02d", i + 1);
                m_scn214[0]->PushBack(model, name);
            }
            u8 thumb = getThumb(this, page, i);
            float frame;
            if (thumb != 0xFF) {
                frame = getStageFrameNo__6muMenuFiii(MuStageTblAcces_GetStageKind__14MuStageTblPageFv(page, thumb));
            } else {
                frame = 100.0f;
            }
            object->setFrameTex(frame);
            object->m_modelAnim->m_anmObjTexPatRes->SetUpdateRate(0.0f);
            m_objs[14 + i]->setAnimName(&sIconAnims[0], true);
            m_objs[53 + i]->setAnimName(&sIconAnims[0], true);
        }
    } else {
        dispEditPage(m_unk608C);
        addObj(m_scn214[1]);
        i = 0;
    }
    int nextPage = page;
    for (;;) {
        nextPage++;
        if (nextPage >= 3) {
            nextPage = 0;
        }
        if ((u32)nextPage <= 1) {
            if (numThumb(this, nextPage) != 0) {
                break;
            }
        } else if (m_mode == 0 && m_unk604C > 0) {
            break;
        }
    }
    if (page != nextPage) {
        char name[8];
        nw4r::g3d::ScnMdl* model = m_objs[104]->m_sceneModel;
        sprintf(name, "pos%02d", i + 1);
        m_scn214[0]->PushBack(model, name);
        MuObject* object = m_objs[104];
        object->m_modelAnim->m_anmObjTexPatRes->SetUpdateRate(0.0f);
        int nextPage = page;
        for (;;) {
            nextPage++;
            if (nextPage >= 3) {
                nextPage = 0;
            }
            if ((u32)nextPage <= 1) {
                if (numThumb(this, nextPage) != 0) {
                    break;
                }
            } else if (m_mode == 0 && m_unk604C > 0) {
                break;
            }
        }
        object->setFrameTex(sPageFrames[nextPage]);
    }
    MuObject* object = m_objs[12];
    object->m_modelAnim->setUpdateRate(0.0f);
    object->setFrame(1.0f + (float)i);
}

const u8 sPageFrames[3] = {3, 1, 2};

void muSelectStageTask::dispEditPage(float scroll) {
    nw4r::g3d::ScnMdlExpand* expand = m_scn214[1];
    while (expand->sceneItemsCount != 0) {
        if (expand->sceneItemsCount != 0) {
            expand->Remove(expand->sceneItemsCount - 1);
        }
    }
    dispEditList(scroll);
    addObj(m_objs[92]->m_sceneModel);
    for (int i = 0; i < 7; ++i) {
        resetVisible(m_objs[93 + i]);
    }
    setColorFrame(m_objs[100], 0.0f, 0.0f);
    setColorFrame(m_objs[101], 0.0f, 0.0f);
    resetVisible(m_objs[103]);
}

void muSelectStageTask::dispEditList(float scroll) {
    char name[8];
    nw4r::g3d::ScnMdlExpand* expand = m_scn214[1];
    int i;
    for (i = 0; i < 7; i++) {
        expand->Remove(m_objs[93 + i]->m_sceneModel);
    }
    expand->Remove(m_objs[100]->m_sceneModel);
    expand->Remove(m_objs[101]->m_sceneModel);
    expand->Remove(m_scn214[2]);
    double integral;
    int num = 6;
    float fraction = modf(scroll, &integral);
    if (0.0f != fraction) {
        num = 7;
    }
    int top = (int)scroll;
    double lastIntegral;
    int lastNum = 6;
    float lastFraction = modf(m_unk6090, &lastIntegral);
    if (0.0f != lastFraction) {
        lastNum = 7;
    }
    int lastTop = (int)m_unk6090;
    for (i = lastTop; i < top; i++) {
        EditEntry* entry = &m_unk28C[i];
        if (entry->m_file != -1) {
            s_fileTask->deleteFileData(entry->m_file);
            entry->m_file = -1;
        }
    }
    for (i = top + num; i < lastTop + lastNum; i++) {
        EditEntry* entry = &m_unk28C[i];
        if (entry->m_file != -1) {
            s_fileTask->deleteFileData(entry->m_file);
            entry->m_file = -1;
        }
    }
    m_unk6090 = scroll;
    m_unk6054 = 0;
    for (i = 0; i < num && top < m_unk604C; i++, top++) {
        EditEntry* entry = &m_unk28C[top];
        if (entry->m_file == -1) {
            entry->m_file = s_fileTask->loadFileData(entry->m_isSD == 1, entry->m_index);
        }
        dispEditLineData(i, top);
        sprintf(name, "pos%02d", i + 1);
        expand->PushBack(m_objs[93 + i]->m_sceneModel, name);
        m_unk6054++;
    }
    float offset = 0.0f;
    if (fraction > 0.0f) {
        offset = 4.9f * fraction;
    }
    MuObject* const& object = static_cast<MuObject*>(m_objs[13]);
    Vec3f pos;
    object->getPos(&pos, "pos00");
    pos.m_y = m_unk6050 + offset;
    object->setPos(&pos, "pos00");
    if (m_unk604C > 6) {
        expand->PushBack(m_scn214[2], "pos08");
        expand->PushBack(m_objs[100]->m_sceneModel, "pos09");
        expand->PushBack(m_objs[101]->m_sceneModel, "pos10");
        m_unk6058 = 1;
        m_unk6059 = 1;
    } else {
        m_unk6058 = 0;
        m_unk6059 = 0;
    }
    int const& count = static_cast<int>(m_unk604C);
    if (count > 6) {
        MuObject* const& bar = static_cast<MuObject*>(m_objs[103]);
        Vec3f barPos;
        bar->getPos(&barPos, "downN");
        float ratio = 6.0f / (float)count;
        barPos.m_y = -2.0f + -24.0f * ratio;
        bar->setPos(&barPos, "downN");
        bar->getPos(&barPos, "upN");
        float length = __fabsf(-24.0f);
        float barLength = length * ratio;
        barPos.m_y = scroll / (float)(count - 6) * -(length - barLength);
        bar->setPos(&barPos, "upN");
    }
}

void muSelectStageTask::dispEditLineData(int line, int index) {
    static const char* sMaterial = "thumbnailMat";
    float nodeFrame = 0.0f;
    EditEntry* const& entry = static_cast<EditEntry*>(&m_unk28C[index]);
    const EditEntry& file = m_unk28C[index];
    int state;
    if (file.m_file >= 0) {
        switch (s_fileTask->getFileData(file.m_file)->m_state) {
        case 3:
            state = 0;
            break;
        case 4:
            state = 2;
            break;
        default:
            state = 1;
            break;
        }
    } else {
        state = 1;
    }
    MuObject* object = m_objs[93 + line];
    if (state == 0) {
        OSCalendarTime time;
        OSTicksToCalendarTime(s_fileTask->getFileData(entry->m_file)->m_time, &time);
        if (g_GameGlobal->getLanguage() == 0) {
            m_msg->printf(line + 1, "%4d.%02d.%02d", time.year, time.month + 1, time.mday);
        } else {
            m_msg->printf(line + 1, "%2d.%02d.%4d", time.month + 1, time.mday, time.year);
        }
        m_msg->printf(line + 8, "%2d:%02d", time.hour, time.min);
        char name[0x18];
        Message::utf16to8(name, s_fileTask->getFileData(entry->m_file)->m_name);
        m_msg->printf(line + 15, name);
        char comment[0x48];
        Message::utf16to8(comment, s_fileTask->getFileData(entry->m_file)->m_comment);
        m_msg->printf(line + 22, comment);
        static const float sTypeFrames[4] = {0.0f, 1.0f, 2.0f, 0.0f};
        object->setFrameTex(sTypeFrames[s_fileTask->getFileData(entry->m_file)->m_type]);
        object->m_modelAnim->m_anmObjTexPatRes->SetUpdateRate(0.0f);
    } else {
        m_msg->printf(line + 1, "");
        m_msg->printf(line + 8, "");
        m_msg->printf(line + 15, "");
        m_msg->printf(line + 22, "");
        object->setFrameTex(0.0f);
        object->m_modelAnim->m_anmObjTexPatRes->SetUpdateRate(0.0f);
    }
    switch (state) {
    case 0: {
        GXTexObj texture;
        GXInitTexObj(&texture, s_fileTask->getFileData(entry->m_file)->m_image, 0xA0, 0x78, static_cast<GXTexFmt>(6),
                     static_cast<GXTexWrapMode>(0), static_cast<GXTexWrapMode>(0), 0);
        object->changeMaterialTex(sMaterial, &texture);
        if (s_fileTask->getFileData(entry->m_file)->m_unkC) {
            nodeFrame = 1.0f;
        }
        break;
    }
    case 1:
        {
            const char* texture = "MenSelmapEditThumbnail";
            object->changeMaterialTex(object->m_resMdl.GetResMat(sMaterial).ref().m_id, texture, NULL);
        }
        break;
    case 2:
        {
            const char* texture = "MenSelmapEditThumbnail2";
            object->changeMaterialTex(object->m_resMdl.GetResMat(sMaterial).ref().m_id, texture, NULL);
        }
        nodeFrame = 0.0f;
        break;
    }
    object->setFrameNode(nodeFrame);
    object->m_modelAnim->m_anmObjChrRes->SetUpdateRate(0.0f);
}

int muSelectStageTask::getRuleDispKind() {
    // HYPOTHESIS: the kind of the rule for each kind of the select screen; m_custom: the rule can be the one of the user.
    struct RuleRow {
        u8 m_mode;
        u8 m_kind;
        u8 m_custom : 1;
        u8 m_unused : 7;
    };
    static const RuleRow sRows[6] = {{0, 1, 1}, {2, 3, 1}, {10, 6, 0}, {16, 7, 0}, {17, 8, 0}, {3, 9, 0}};
    gmSelCharData* data = g_GameGlobal->m_selCharData;
    int result = 0;
    if (data->m_selCharType == 1) {
        if (data->m_queueMeleeDropRule == 0) {
            result = 5;
            goto end;
        }
        result = 4;
        goto end;
    }
    const RuleRow* row = sRows;
    int i;
    for (i = 0; i < 6; i++, row++) {
        if (row->m_mode == data->m_selCharType) {
            break;
        }
    }
    if (i < 6) {
        result = row->m_kind;
        if (row->m_custom == 1 && data->unk33 == 1) {
            result = 2;
        }
    }
end:
    return result;
}

const float sRuleFrames[3] = {1.0f, 2.0f, 1.0f};

void muSelectStageTask::dispMeleeRuleNum(int num) {
    static const int sObjs[2] = {6, 5};
    int i;
    for (i = 0; i < 2; i++) {
        MuObject* object = m_objs[sObjs[i]];
        removeObj(object->m_sceneModel);
    }
    float digits[2];
    digits[1] = digits[0] = -1.0f;
    if (num < 0) {
        digits[0] = digits[1] = 10.0f;
    } else {
        for (i = 0; i < 2 && (num > 0 || i == 0); i++) {
            digits[i] = num % 10;
            num /= 10;
        }
    }
    for (i = 0; i < 2; i++) {
        if (!(digits[i] < 0.0f)) {
            MuObject* const& object = static_cast<MuObject*>(m_objs[sObjs[i]]);
            object->m_modelAnim->m_anmObjTexPatRes->SetUpdateRate(0.0f);
            object->setFrameTex(digits[i]);
            addObj(object->m_sceneModel);
        }
    }
}

void muSelectStageTask::dispPlayerFace(int player, int state, int charKind, u32 color, int isTeam, int team) {
    static const int sObjs[4] = {7, 8, 9, 10};
    MuObject* object = m_objs[sObjs[player]];
    removeObj(object->m_sceneModel);
    float frame;
    if (state != 3) {
        if (charKind == 0x29) {
            if (state != 1) {
                int area = player;
                if (isTeam == 1) {
                    static const u8 sTeamAreas[4] = {0, 1, 3, 0};
                    area = sTeamAreas[team];
                }
                frame = 501.0f + (float)area;
            } else {
                frame = 505.0f;
            }
        } else {
            frame = exchangeGmCharacterKind2Something__6muMenuFi(muMenu::exchangeMuSelchkind2MuStockchkind(charKind)) * 10 + 1;
            if (isTeam == 0) {
                frame += (float)color;
            } else {
                static const u8 sTeamColors[4] = {0, 1, 3, 0};
                frame += (float)getCharColorNo__6muMenuFiii(charKind, sTeamColors[team]);
            }
        }
    } else {
        frame = 0.0f;
    }
    object->m_modelAnim->m_anmObjTexPatRes->SetUpdateRate(0.0f);
    object->setFrameTex(frame);
    addObj(object->m_sceneModel);
}

void muSelectStageTask::processDefault() {
    if ((u32)m_mode <= 2) {
        processDefaultWithScreen();
    } else {
        processDefaultWithoutScreen();
    }
}

void muSelectStageTask::processDefaultWithScreen() {
    fn_800B9984(&m_unk6098);
    if (m_unk27C) {
        Vec3f pos;
        if (m_unk280 == 0) {
            pos = m_objs[14 + m_unk284]->getGlobalPosition();
        } else {
            pos = m_objs[93 + m_unk284]->getGlobalPosition();
        }
        {
            const Vec2f& cursorPos = Vec2f(pos.m_x, pos.m_y);
            MuObject* cursor = m_objs[107];
            // MATCH-ONLY: a temporary, so that it lies below the pairs.
            Vec3f* trans = &Vec3f();
            *trans = cursor->m_trans;
            trans->m_x = cursorPos.m_x;
            trans->m_y = cursorPos.m_y;
            cursor->setTrans(trans);
        }
        m_unk27C = 0;
    }
    if (isOnline(m_mode)) {
        onlineProc();
    }
    if (m_mode == 0 && m_step != 10) {
        updateEditList();
    }
    if (m_page == 2 && m_step == 0) {
        float speed = ((float)m_unk608C - m_unk6088) / 10.0f;
        m_unk6088 = __fabsf(speed) > 0.001f ? m_unk6088 + speed : m_unk608C;
        dispEditList(m_unk6088);
    }
    switch (m_step) {
    case 0:
        selectingProc();
        break;
    case 1: {
        if (0.0f == m_objs[14]->m_modelAnim->m_anmObjChrRes->GetUpdateRate()) {
            m_step = 10;
        }
        MuObject* object = m_objs[2];
        if (object != NULL) {
            setColorFrame(object, 15.0f, 0.0f);
        }
        break;
    }
    case 2:
        if (m_mode == 2) {
            if (0.0f != m_objs[14]->m_modelAnim->m_anmObjChrRes->GetUpdateRate()) {
                return;
            }
        } else if (!m_objs[111]->isClrAnimFinished()) {
            break;
        }
        if (isOnline(m_mode)) {
            fn_800CA73C(g_muWifiInterfaceTask, m_selStage);
        }
        m_step = 10;
        m_decision = 1;
        break;
    case 3:
        break;
    case 4:
        randomProc();
        break;
    case 5:
        editLoadingProc();
        break;
    case 6:
        if (m_task606C->m_step == 3) {
            if (m_task606C != NULL) {
                m_task606C->exit();
                m_task606C = NULL;
            }
            g_sndSystem->playSE(static_cast<SndID>(6), -1, 0, 0, -1);
            addObj(m_objs[107]->m_sceneModel);
            m_step = 0;
        }
        break;
    case 7:
        if (m_task606C->m_step == 3) {
            if (m_task606C->m_selected) {
                g_sndSystem->playSE(static_cast<SndID>(2), -1, 0, 0, -1);
                m_step = 1;
                m_decision = 2;
            } else {
                m_step = 0;
            }
            if (m_task606C != NULL) {
                m_task606C->exit();
                m_task606C = NULL;
            }
            g_sndSystem->playSE(static_cast<SndID>(6), -1, 0, 0, -1);
            addObj(m_objs[107]->m_sceneModel);
        }
        break;
    case 9: {
        muWifiInterfaceTask* wifi = g_muWifiInterfaceTask;
        u8 aid;
        int player;
        if (wifi->isCancelApprovalCalled(&aid, &player) && aid == m_unk6084 && player == m_unk6085) {
            m_step = 0;
            if (m_task606C != NULL) {
                m_task606C->exit();
                m_task606C = NULL;
            }
            g_sndSystem->playSE(static_cast<SndID>(6), -1, 0, 0, -1);
            addObj(m_objs[107]->m_sceneModel);
        } else if (m_task606C->m_step == 3) {
            wifi->answerRequestedEntry(m_task606C->m_selected, m_unk6084, m_unk6085);
            m_step = 0;
            if (m_task606C != NULL) {
                m_task606C->exit();
                m_task606C = NULL;
            }
            g_sndSystem->playSE(static_cast<SndID>(6), -1, 0, 0, -1);
            addObj(m_objs[107]->m_sceneModel);
        }
        break;
    }
    case 8:
        if (m_task606C != NULL && m_task606C->m_step == 3) {
            if (m_unk6148 == 3) {
                m_decision = 2;
            } else {
                m_decision = 3;
            }
            m_step = 1;
        }
        break;
    case 10:
        if (s_fileTask == NULL) {
            m_step = 11;
        } else {
            s_fileTask->m_devNotReady = 1;
            s_fileTask->cancelAllLoadFileData();
            if (s_fileTask->isDropReady()) {
                m_step = 11;
            }
        }
        break;
    }
}

void muSelectStageTask::updateEditList() {
    int nextPage;
    int rev1 = s_fileTask->getFileListRevesion(1);
    int rev0 = s_fileTask->getFileListRevesion(0);
    if (rev1 != m_unk6060 || rev0 != m_unk605C) {
        MuObject* object;
        makeEditList();
        m_unk608C = 0;
        m_unk6088 = 0.0f;
        dispEditList(0.0f);
        EditEntry* entry = m_unk28C;
        for (int i = 0; i < 6; i++, entry++) {
            if (entry->m_file == -1) {
                entry->m_file = s_fileTask->loadFileData(entry->m_isSD == 1, entry->m_index);
            }
        }
        m_unk6060 = rev1;
        m_unk605C = rev0;
        {
            nextPage = m_page;
            object = m_objs[104];
            object->m_modelAnim->m_anmObjTexPatRes->SetUpdateRate(0.0f);
            for (;;) {
                nextPage++;
                if (nextPage >= 3) {
                    nextPage = 0;
                }
                if ((u32)nextPage <= 1) {
                    if (numThumb(this, nextPage) != 0) {
                        break;
                    }
                } else if (m_mode == 0 && m_unk604C > 0) {
                    break;
                }
            }
            object->setFrameTex(sPageFrames[nextPage]);
        }
        m_unk24C = -1;
        if (m_page == 2) {
            m_unk244 = 1;
        }
    }
}

void muSelectStageTask::makeEditList() {
    int i;
    int count = 0;
    s_fileTask->deleteAllFileData();
    EditEntry* entry = m_unk28C;
    for (i = 0; i < s_fileTask->getNumFile(0) && count < 2000; ++i) {
        entry->m_isSD = 0;
        ++count;
        entry->m_index = i;
        entry->m_file = -1;
        ++entry;
    }
    entry = &m_unk28C[count];
    for (i = 0; i < s_fileTask->getNumFile(1) && count < 2000; ++i) {
        entry->m_isSD = 1;
        ++count;
        entry->m_index = i;
        entry->m_file = -1;
        ++entry;
    }
    m_unk604C = count;
    qsort(m_unk28C, count, sizeof(EditEntry), editListCompare);
}

int muSelectStageTask::editListCompare(const void* a, const void* b) {
    const EditEntry* entryA = static_cast<const EditEntry*>(a);
    const EditEntry* entryB = static_cast<const EditEntry*>(b);
    bool isSDA = entryA->m_isSD;
    bool isSDB = entryB->m_isSD;
    int indexA = entryA->m_index;
    int indexB = entryB->m_index;
    if (s_fileTask->isDeliveryData(isSDA, indexA)) {
        return -1;
    }
    return strcmp(s_fileTask->getFileName(isSDB, indexB), s_fileTask->getFileName(isSDA, indexA));
}

void muSelectStageTask::onlineProc() {
    muWifiInterfaceTask* wifi = g_muWifiInterfaceTask;
    int msgId;
    if (m_decision != 0) {
        return;
    }
    int error;
    int code;
    if (m_step != 8) {
        error = fn_800CBCB0(wifi, &code);
        if (error != 0) {
            if (m_task606C != NULL) {
                if (m_task606C != NULL) {
                    m_task606C->exit();
                    m_task606C = NULL;
                }
                g_sndSystem->playSE(static_cast<SndID>(6), -1, 0, 0, -1);
                addObj(m_objs[107]->m_sceneModel);
            }
            int errorMsgId = muWifiInterfaceTask::getErrorMsgID(error);
            {
                m_unk244 = 0;
                MuObject* const& back = static_cast<MuObject*>(m_objs[2]);
                back->setFrameMatCol(0.0f);
                back->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(0.0f);
                MuObject* const& object = static_cast<MuObject*>(m_objs[106]);
                object->setFrameMatCol(0.0f);
                object->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(0.0f);
                removeObj(m_objs[107]->m_sceneModel);
                m_task606C = fn_800BEEB8(0, m_unk6070, errorMsgId, m_unk6068, m_scn50, 0x17, 0, 0x2A, 0x2A, 0, 0, 0xF0);
            }
            if (muWifiInterfaceTask::haveErrorCode(error)) {
                char text[0x80];
                u32 size;
                char* message;
                Message::getPrintIndexData(m_unk6070, 0x13, &message, &size);
                memcpy(text, message, size);
                size += sprintf(text + size, "%05d", code);
                m_task606C->dispSubMsg(text);
            }
            m_step = 8;
        }
    }
    if (m_step == 8) {
        return;
    }
    if (m_unk6144 && m_unk6148 != 2) {
        msgId = -1;
        if (m_unk6148 == 0) {
            switch (fn_800CCA9C(wifi, &error, &code)) {
            case 1:
                break;
            case 2:
                m_unk6148 = 1;
                break;
            case 6:
                msgId = 0x1B;
                break;
            case 7:
                msgId = 0x1C;
                break;
            }
        } else {
            switch (wifi->isPermittedEntry(0)) {
            case 0:
                break;
            case 1:
                m_unk6148 = 2;
                break;
            case 2:
                msgId = 0x1B;
                break;
            }
        }
        if (msgId >= 0) {
            if (m_task606C != NULL) {
                if (m_task606C != NULL) {
                    m_task606C->exit();
                    m_task606C = NULL;
                }
                g_sndSystem->playSE(static_cast<SndID>(6), -1, 0, 0, -1);
                addObj(m_objs[107]->m_sceneModel);
            }
            {
                m_unk244 = 0;
                MuObject* const& back = static_cast<MuObject*>(m_objs[2]);
                back->setFrameMatCol(0.0f);
                back->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(0.0f);
                MuObject* const& object = static_cast<MuObject*>(m_objs[106]);
                object->setFrameMatCol(0.0f);
                object->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(0.0f);
                removeObj(m_objs[107]->m_sceneModel);
                m_task606C = fn_800BEEB8(0, m_unk6070, msgId, m_unk6068, m_scn50, 0x17, 0, 0x2A, 0x2A, 0, 0, 0xF0);
            }
            m_step = 8;
            m_unk6148 = 3;
            return;
        }
    }
    if (m_step == 0 || m_step == 7) {
        wchar_t name[6];
        int player;
        if (fn_800D4EF0(wifi, name, &m_unk6084, &player)) {
            m_unk6085 = player;
            if (m_task606C != NULL) {
                if (m_task606C != NULL) {
                    m_task606C->exit();
                    m_task606C = NULL;
                }
                g_sndSystem->playSE(static_cast<SndID>(6), -1, 0, 0, -1);
                addObj(m_objs[107]->m_sceneModel);
            }
            openJoinConfirmDlg(name);
            m_step = 9;
        }
    }
    int count = fn_800CA18C(g_muWifiInterfaceTask);
    m_objs[109]->setFrameVisible(count);
    bool running;
    if (!isOnline(m_mode)) {
        running = false;
    } else {
        switch (m_step) {
        case 0:
        case 7:
        case 9:
            running = true;
            break;
        default:
            running = false;
            break;
        }
    }
    if (running && m_unk607C > 0) {
        m_unk607C--;
        if (m_unk607C <= 300 && m_unk607C % 60 == 0) {
            g_sndSystem->playSE(static_cast<SndID>(10), -1, 0, 0, -1);
        }
        m_task6078->setCounter((m_unk607C + 59) / 60, 0);
        if (m_unk607C == 0) {
            if (m_task606C != NULL) {
                if (m_task606C != NULL) {
                    m_task606C->exit();
                    m_task606C = NULL;
                }
                g_sndSystem->playSE(static_cast<SndID>(6), -1, 0, 0, -1);
                addObj(m_objs[107]->m_sceneModel);
            }
            {
                m_unk244 = 0;
                MuObject* const& back = static_cast<MuObject*>(m_objs[2]);
                back->setFrameMatCol(0.0f);
                back->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(0.0f);
                MuObject* const& object = static_cast<MuObject*>(m_objs[106]);
                object->setFrameMatCol(0.0f);
                object->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(0.0f);
            }
            {
                const StageRef& result = selectRandom(0);
                const StageRef& ref = StageRef(result);
                if (ref.page != 2) {
                    m_selKind = 1;
                    m_selStage = exchangeMuStageKindToSrStageKind__6muMenuFiii(ref.stage);
                } else {
                    m_selKind = 3;
                    m_selStage = ref.index;
                }
                if (ref.page == 2) {
                    s_fileTask->m_devNotReady = 1;
                    s_fileTask->requestLoad(0, ref.index);
                    m_unk6160 = 1;
                }
                m_unk6154 = ref;
            }
            m_step = 4;
            m_objs[107]->setFrameVisible(1.0f);
        }
    }
}

void muSelectStageTask::selectingProc() {
    m_unk250++;
    if (m_unk250 <= 9) {
        if (m_unk250 == 9) {
            if (m_mode == 0) {
                dispMelee();
            }
            if (m_unk44) {
                if (m_mode == 2) {
                    Vec3f pos;
                    pos = m_objs[12]->getGlobalPosition("pos01");
                    {
                        const Vec2f& cursorPos = Vec2f(pos.m_x, pos.m_y);
                        MuObject* cursor = m_objs[107];
                        // MATCH-ONLY: a temporary, so that it lies below the pairs.
                        Vec3f* trans = &Vec3f();
                        *trans = cursor->m_trans;
                        trans->m_x = cursorPos.m_x;
                        trans->m_y = cursorPos.m_y;
                        cursor->setTrans(trans);
                    }
                }
                m_unk44 = 0;
            }
            removeObj(m_objs[107]->m_sceneModel);
            addObj(m_objs[107]->m_sceneModel);
        }
        return;
    }
    if (!m_unk6094) {
        movePointer();
        pointPointer();
    }
    switch (buttonProc()) {
    case 1:
        if (m_mode == 2) {
            for (int i = 0; (u32)i < numThumb(this, m_page); i++) {
                m_objs[14 + i]->setAnimName(&sIconAnims[3], true);
                m_objs[53 + i]->setAnimName(&sIconAnims[3], true);
            }
            m_objs[104]->setAnimName(&sChangeAnims[3], true);
            removeObj(m_objs[107]->m_sceneModel);
            m_scn214[0]->Remove(m_objs[108]->m_sceneModel);
            m_step = 3;
            m_decision = 1;
        } else if (m_selKind == 3) {
            {
                void* msgData = m_unk288;
                m_unk244 = 0;
                MuObject* const& back = static_cast<MuObject*>(m_objs[2]);
                back->setFrameMatCol(0.0f);
                back->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(0.0f);
                MuObject* const& object = static_cast<MuObject*>(m_objs[106]);
                object->setFrameMatCol(0.0f);
                object->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(0.0f);
                removeObj(m_objs[107]->m_sceneModel);
                m_task606C = fn_800BEEB8(3, msgData ? msgData : m_unk6070, 0, m_unk6068, m_scn50, 0x17, 0, 0x2A, 0x2A, 0, 0, 0xF0);
            }
            EditEntry* entry = &m_unk28C[m_selStage];
            s_fileTask->requestLoad(entry->m_isSD == 1, entry->m_index);
            m_unk6140 = 0x78;
            MuObject* object = m_objs[110];
            object->setTrans(&Vec3f(0.0f, 5.0f, 0.0f));
            object->setFrame(0.0f);
            object->m_modelAnim->setUpdateRate(1.0f);
            addObj(object->m_sceneModel);
            m_step = 5;
        } else {
            {
                m_step = 2;
                MuObject* object = m_objs[111];
                if (m_mode != 2) {
                    addObj(object->m_sceneModel);
                    object->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(1.0f);
                    if (m_unk6169) {
                        g_sndSystem->stopBGM(0);
                        g_sndSystem->playSE(static_cast<SndID>(0x16), -1, 0, 0, -1);
                    }
                }
            }
            if (isOnline(m_mode)) {
                m_objs[107]->setFrameVisible(1.0f);
            }
        }
        break;
    case 2:
        if (m_mode == 2) {
            for (int i = 0; (u32)i < numThumb(this, m_page); i++) {
                m_objs[14 + i]->setAnimName(&sIconAnims[3], true);
                m_objs[53 + i]->setAnimName(&sIconAnims[3], true);
            }
            m_objs[104]->setAnimName(&sChangeAnims[3], true);
            removeObj(m_objs[107]->m_sceneModel);
            m_scn214[0]->Remove(m_objs[108]->m_sceneModel);
            if (m_mode != 2) {
                m_objs[11]->setAnimName(&sPreviewAnims[0][2], true);
            } else {
                m_objs[11]->setAnimName(&sPreviewAnims[1][2], true);
            }
            if (m_mode != 2) {
                m_objs[2]->setAnimName(&sBackAnims[2], true);
            }
        }
        if (m_mode == 1) {
            {
                m_unk244 = 0;
                MuObject* const& back = static_cast<MuObject*>(m_objs[2]);
                back->setFrameMatCol(0.0f);
                back->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(0.0f);
                MuObject* const& object = static_cast<MuObject*>(m_objs[106]);
                object->setFrameMatCol(0.0f);
                object->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(0.0f);
                removeObj(m_objs[107]->m_sceneModel);
                m_task606C = fn_800BEEB8(1, m_unk6070, 0x1A, m_unk6068, m_scn50, 0x17, 0, 0x2A, 0x2A, 0, 0, 0xF0);
            }
            m_step = 7;
        } else {
            m_step = 1;
            m_decision = 2;
        }
        break;
    case 3:
        {
            m_unk244 = 0;
            MuObject* const& back = static_cast<MuObject*>(m_objs[2]);
            back->setFrameMatCol(0.0f);
            back->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(0.0f);
            MuObject* const& object = static_cast<MuObject*>(m_objs[106]);
            object->setFrameMatCol(0.0f);
            object->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(0.0f);
        }
        {
            const StageRef& result = selectRandom(1);
            const StageRef& ref = StageRef(result);
            if (ref.page != 2) {
                m_selKind = 1;
                m_selStage = exchangeMuStageKindToSrStageKind__6muMenuFiii(ref.stage);
            } else {
                m_selKind = 3;
                m_selStage = ref.index;
            }
            if (ref.page == 2) {
                s_fileTask->m_devNotReady = 1;
                s_fileTask->requestLoad(0, ref.index);
                m_unk6160 = 1;
            }
            m_unk6154 = ref;
        }
        m_step = 4;
        break;
    }
}

void muSelectStageTask::openJoinConfirmDlg(const wchar_t* name) {
    char buffer[0x100];
    char number[0x18];
    char* text;
    u32 size;

    u32 pos = Message::writeTagClear(buffer);
    Message::getPrintIndexData(m_unk6070, 31, &text, &size);
    memcpy(buffer + pos, text, size);
    pos += size;

    Message::utf16to8(number, name);
    u32 len = strlen(number);
    memcpy(buffer + pos, number, len);
    pos += len;

    Message::getPrintIndexData(m_unk6070, 32, &text, &size);
    memcpy(buffer + pos, text, size);
    pos += size;
    buffer[pos] = 0;

    removeObj(m_objs[107]->m_sceneModel);
    m_task606C = fn_800BF048(1, buffer, pos + 1, m_unk6068, m_scn50, 23, 60, 42, 42, 0, 0, 240);
    m_task606C->m_unk120 = 1;
    m_task606C->unk128 = 0x2055;
    m_task606C->setYesButtonLabel(m_unk6070, 33);
    m_task606C->setNoButtonLabel(m_unk6070, 34);
}

void muSelectStageTask::randomProc() {
    if (m_selKind == 3) {
        switch (m_unk6160) {
        case 1: {
            if (s_fileTask->m_editState != 0) {
                return;
            }
            m_unk268[m_selStage / 32] |= 1 << (m_selStage % 32);
            if (s_fileTask->m_editError != 0) {
                OSReport("エディットステージデータが異常なので、通常ステージから再選択します。\n");
                {
                    m_unk244 = 0;
                    MuObject* const& back = static_cast<MuObject*>(m_objs[2]);
                    back->setFrameMatCol(0.0f);
                    back->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(0.0f);
                    MuObject* const& object = static_cast<MuObject*>(m_objs[106]);
                    object->setFrameMatCol(0.0f);
                    object->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(0.0f);
                }
                {
                    const StageRef& result = selectRandom(0);
                    const StageRef& ref = StageRef(result);
                    if (ref.page != 2) {
                        m_selKind = 1;
                        m_selStage = exchangeMuStageKindToSrStageKind__6muMenuFiii(ref.stage);
                    } else {
                        m_selKind = 3;
                        m_selStage = ref.index;
                    }
                    if (ref.page == 2) {
                        s_fileTask->m_devNotReady = 1;
                        s_fileTask->requestLoad(0, ref.index);
                        m_unk6160 = 1;
                    }
                    m_unk6154 = ref;
                }
                return;
            }
            int line;
            int index = m_unk6154.index;
            int i;
            const EditEntry* entry = m_unk28C;
            for (i = 0; i < m_unk604C; i++, entry++) {
                if (!entry->m_isSD && entry->m_index == index) {
                    line = i;
                    goto found1;
                }
            }
            line = -1;
            found1:;
            int top;
            if (m_unk604C <= 6) {
                top = 0;
            } else {
                top = line - 2;
                if (top < 0) {
                    top = 0;
                } else if (top > m_unk604C - 6) {
                    top = m_unk604C - 6;
                }
            }
            m_unk608C = top;
            m_unk6088 = top;
            dispEditList(m_unk6088);
            m_unk6164 = line - top;
            m_unk6160 = 2;
            break;
        }
        case 2:
            int line;
            int index = m_unk6154.index;
            int i;
            const EditEntry* entry = m_unk28C;
            for (i = 0; i < m_unk604C; i++, entry++) {
                if (!entry->m_isSD && entry->m_index == index) {
                    line = i;
                    goto found2;
                }
            }
            line = -1;
            found2:;
            const EditEntry* found = &m_unk28C[line];
            int state;
            if (found->m_file >= 0) {
                switch (s_fileTask->getFileData(found->m_file)->m_state) {
                case 3:
                    state = 0;
                    break;
                case 4:
                    state = 2;
                    break;
                default:
                    state = 1;
                    break;
                }
            } else {
                state = 1;
            }
            if (state != 1) {
                m_unk6160 = 3;
            }
            break;
        }
        if (m_unk6160 != 3) {
            return;
        }
    }
    if (m_unk6154.page != m_page) {
        m_page = m_unk6154.page;
        dispPage(m_page);
    }
    if (m_selKind == 1) {
        int index = m_unk6154.index;
        m_unk27C = 1;
        m_unk280 = 0;
        m_unk284 = index;
        reset2(this);
        {
            char name[8];
            nw4r::g3d::ScnMdl* model = m_objs[108]->m_sceneModel;
            sprintf(name, "pos%02d", index + 1);
            m_scn214[0]->PushBack(model, name);
        }
        dispPreview(m_unk6154.index + 2);
        *m_unk264 |= (s64)1 << m_unk6154.stage;
    } else {
        dispEditList(m_unk608C);
        m_unk27C = 1;
        m_unk280 = 1;
        m_unk284 = m_unk6164;
        int line;
        int index = m_unk6154.index;
        int i;
        const EditEntry* entry = m_unk28C;
        for (i = 0; i < m_unk604C; i++, entry++) {
            if (!entry->m_isSD && entry->m_index == index) {
                line = i;
                goto found3;
            }
        }
        line = -1;
        found3:;
        reset2(this);
        highlight(this, line);
        dispEditPreview(line);
    }
    {
        m_step = 2;
        MuObject* object = m_objs[111];
        if (m_mode != 2) {
            addObj(object->m_sceneModel);
            object->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(1.0f);
            if (m_unk6169) {
                g_sndSystem->stopBGM(0);
                g_sndSystem->playSE(static_cast<SndID>(0x16), -1, 0, 0, -1);
            }
        }
    }
}

void muSelectStageTask::editLoadingProc() {
    m_unk6140--;
    if (s_fileTask->m_editState == 0 && m_unk6140 <= 0) {
        if (m_task606C != NULL) {
            m_task606C->exit();
            m_task606C = NULL;
        }
        g_sndSystem->playSE(static_cast<SndID>(6), -1, 0, 0, -1);
        addObj(m_objs[107]->m_sceneModel);
        removeObj(m_objs[110]->m_sceneModel);
        if (s_fileTask->m_editError == 0) {
            m_step = 2;
            MuObject* object = m_objs[111];
            if (m_mode != 2) {
                addObj(object->m_sceneModel);
                object->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(1.0f);
                if (m_unk6169) {
                    g_sndSystem->stopBGM(0);
                    g_sndSystem->playSE(static_cast<SndID>(0x16), -1, 0, 0, -1);
                }
            }
        } else {
            {
                int msgId = s_fileTask->m_editError == 1 ? 1 : 2;
                void* msgData = m_unk288;
                m_unk244 = 0;
                MuObject* back = m_objs[2];
                back->setFrameMatCol(0.0f);
                back->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(0.0f);
                MuObject* object = m_objs[106];
                object->setFrameMatCol(0.0f);
                object->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(0.0f);
                removeObj(m_objs[107]->m_sceneModel);
                m_task606C = fn_800BEEB8(0, msgData ? msgData : m_unk6070, msgId, m_unk6068, m_scn50, 0x17, 0, 0x2A, 0x2A, 0, 0, 0xF0);
            }
            m_step = 6;
        }
    }
}

int muSelectStageTask::buttonProc() {
    int result = 0;
    gfPadStatus status;
    g_gfPadSystem->getSysPadStatus(m_unk278, &status);
    if (m_unk6150 && (status.m_buttonsPressedThisFrame.bits & 0x200)) {
        g_sndSystem->playSE(static_cast<SndID>(2), -1, 0, 0, -1);
        return 2;
    }
    if (m_unk6094) {
        bool wrapped = false;
        u32 trigger;
        int line = m_unk608C;
        u32 pressed = m_unk6098.m_pressed;
        if (line >= m_unk604C - 6 && (pressed & 4)) {
            m_unk608C = 0;
            wrapped = true;
        }
        if (m_unk608C <= 0 && (pressed & 8)) {
            m_unk608C = m_unk604C - 6;
            wrapped = true;
        }
        if (!wrapped) {
            trigger = m_unk6098.m_trigger;
            if (trigger & 4) {
                int last;
                int line;
                last = m_unk604C - 6;
                line = m_unk608C + 6;
                if (line > last) {
                    line = last;
                }
                m_unk608C = line;
            }
            if (trigger & 8) {
                int line = m_unk608C - 6;
                if (line < 0) {
                    line = 0;
                }
                m_unk608C = line;
            }
        }
        if (line != m_unk608C) {
            g_sndSystem->playSE(static_cast<SndID>(7), -1, 0, 0, -1);
        }
        if (!(status.m_buttonsCurrentFrame2.bits & 0x100) && !(status.m_buttonsCurrentFrame2.bits & 0x1000)) {
            m_unk6094 = 0;
            addObj(m_objs[107]->m_sceneModel);
            Vec3f top;
            Vec3f bottom;
            top = m_objs[103]->getGlobalPosition("upN");
            bottom = m_objs[103]->getGlobalPosition("downN");
            top.m_y = (top.m_y + bottom.m_y) / 2.0f;
            {
                // MATCH-ONLY: temporaries, so that they lie below the other vectors.
                Vec3f* trans = &Vec3f();
                Vec2f* pos = &Vec2f();
                pos->m_x = top.m_x;
                pos->m_y = top.m_y;
                MuObject* cursor = m_objs[107];
                *trans = cursor->m_trans;
                trans->m_x = pos->m_x;
                trans->m_y = pos->m_y;
                cursor->setTrans(trans);
            }
        }
    }
    if ((status.m_buttonsPressedThisFrame.bits & 0x100) || (status.m_buttonsPressedThisFrame.bits & 0x1000)) {
        int padNo = m_unk278;
        if (padNo == 0xF0) {
            int i;
            for (i = 0; i < 8; i++) {
                gfPadStatus status;
                g_gfPadSystem->getSysPadStatus(i, &status);
                if ((status.m_buttonsPressedThisFrame.bits & 0x100) || (status.m_buttonsPressedThisFrame.bits & 0x1000)) {
                    padNo = i;
                    goto found;
                }
            }
            padNo = -1;
            found:;
        }
        switch (m_unk244) {
        case 0x35: {
            int nextPage = m_page;
            for (;;) {
                nextPage++;
                if (nextPage >= 3) {
                    nextPage = 0;
                }
                if ((u32)nextPage <= 1) {
                    if (numThumb(this, nextPage) != 0) {
                        break;
                    }
                } else if (m_mode == 0 && m_unk604C > 0) {
                    break;
                }
            }
            m_page = nextPage;
            dispPage(m_page);
            reset2(this);
            removeObj(m_objs[11]->m_sceneModel);
            m_unk248 = -1;
            m_unk24C = -1;
            setColorFrame(m_objs[104], 0.0f, 0.0f);
            result = 0;
            g_sndSystem->playSE(static_cast<SndID>(0x23), -1, 0, 0, -1);
            break;
        }
        case 0x36:
            result = 3;
            g_sndSystem->playSE(static_cast<SndID>(0x13), -1, 0, 0, -1);
            break;
        case 0x37:
            g_sndSystem->playSE(static_cast<SndID>(2), -1, 0, 0, -1);
            result = 2;
            break;
        case 0x30: {
            int line = m_unk608C - 1;
            if (line < 0) {
                line = m_unk604C - 6;
            }
            m_unk608C = line;
            g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
            break;
        }
        case 0x31: {
            int line = m_unk608C + 1;
            if (line > m_unk604C - 6) {
                line = 0;
            }
            m_unk608C = line;
            g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
            break;
        }
        case 0x32:
            m_unk6094 = 1;
            removeObj(m_objs[107]->m_sceneModel);
            g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
            break;
        case 0x33: {
            int line = m_unk608C - 6;
            if (line < 0) {
                line = 0;
            }
            m_unk608C = line;
            g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
            break;
        }
        case 0x34: {
            int last;
            int line;
            last = m_unk604C - 6;
            line = m_unk608C + 6;
            if (line > last) {
                line = last;
            }
            m_unk608C = line;
            g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
            break;
        }
        default:
            if (m_page != 2) {
                int index = m_unk248;
                if (index >= 0) {
                    int page = m_page;
                    u8 thumb = getThumb(this, page, index);
                    int stage;
                    if (thumb == 0xFF) {
                        stage = 0x29;
                    } else {
                        stage = MuStageTblAcces_GetStageKind__14MuStageTblPageFv(page, thumb);
                    }
                    if (stage == 0x29) {
                        m_selKind = 2;
                    } else {
                        m_selKind = 1;
                        m_selStage = exchangeMuStageKindToSrStageKind__6muMenuFiii(stage);
                    }
                    // MATCH-ONLY: temporaries, as above.
                    Vec3f* trans = &Vec3f();
                    *trans = m_objs[107]->m_trans;
                    Vec2f* temp = &Vec2f(trans->m_x, trans->m_y);
                    Vec2f* cursor = &Vec2f(*temp);
                    Vec2f* pos = &Vec2f();
                    *pos = *cursor;
                    if (!isObjPointed(pos, m_objs[14 + index], -1)) {
                        m_unk27C = 1;
                        m_unk280 = 0;
                        m_unk284 = m_unk248;
                    }
                    g_sndSystem->playSE(static_cast<SndID>(0x13), -1, 0, 0, -1);
                    if (m_mode != 2) {
                        int i;
                        gmPlayerInitData* player = g_GameGlobal->m_selCharData->m_playersInitData;
                        for (i = 0; i < 4; i++, player++) {
                            if (player->m_state == 0 && (u8)player->m_controllerNo - 1 == padNo) {
                                break;
                            }
                        }
                        if (i < 4) {
                            int name = player->m_nameIndex;
                            if (name == 0x78) {
                                name = -1;
                            }
                            muMenu::startRumbleController(padNo, 10, name);
                        }
                    }
                    {
                        u8 variant;
                        gfPadStatus status;
                        g_gfPadSystem->getSysPadStatus(padNo, &status);
                        if (status.m_buttonsCurrentFrame2.bits & sVariantButtons[status.m_controllerType][0]) {
                            variant = 1;
                        } else {
                            variant = (status.m_buttonsCurrentFrame2.bits & sVariantButtons[status.m_controllerType][1]) ? 2 : 0;
                        }
                        m_unk25C = variant;
                    }
                    m_padNo = padNo;
                    result = 1;
                }
            } else if (m_unk24C >= 0) {
                m_selStage = m_unk24C;
                m_selKind = 3;
                g_sndSystem->playSE(static_cast<SndID>(0x13), -1, 0, 0, -1);
                if (m_mode != 2) {
                    int i;
                    gmPlayerInitData* player = g_GameGlobal->m_selCharData->m_playersInitData;
                    for (i = 0; i < 4; i++, player++) {
                        if (player->m_state == 0 && (u8)player->m_controllerNo - 1 == padNo) {
                            break;
                        }
                    }
                    if (i < 4) {
                        int name = player->m_nameIndex;
                        if (name == 0x78) {
                            name = -1;
                        }
                        muMenu::startRumbleController(padNo, 10, name);
                    }
                }
                {
                    u8 variant;
                    gfPadStatus status;
                    g_gfPadSystem->getSysPadStatus(padNo, &status);
                    if (status.m_buttonsCurrentFrame2.bits & sVariantButtons[status.m_controllerType][0]) {
                        variant = 1;
                    } else {
                        variant = (status.m_buttonsCurrentFrame2.bits & sVariantButtons[status.m_controllerType][1]) ? 2 : 0;
                    }
                    m_unk25C = variant;
                }
                m_padNo = padNo;
                result = 1;
            }
            if (result != 1) {
                if ((status.m_buttonsPressedThisFrame.bits & 0x1000) && m_mode != 2) {
                    result = 3;
                    g_sndSystem->playSE(static_cast<SndID>(0x13), -1, 0, 0, -1);
                } else {
                    result = 0;
                }
            }
            break;
        }
    }
    return result;
}

// HYPOTHESIS: the buttons of each kind of pad that choose another version of the stage (1, 2).
const u32 sVariantButtons[4][2] = {{0xC00, 0x60}, {0xC00, 0x60}, {0x200000, 0x400000}, {0x40000, 0x10}};

void muSelectStageTask::movePointer() {
    gfPadStatus status;
    g_gfPadSystem->getSysPadStatus(m_unk278, &status);
    float x;
    float y;
    if ((status.m_buttonsCurrentFrame2.bits & 2) || (status.m_buttonsCurrentFrame2.bits & 1) || (status.m_buttonsCurrentFrame2.bits & 8) || (status.m_buttonsCurrentFrame2.bits & 4)) {
        x = 0.0f;
        y = 0.0f;
        if (status.m_buttonsCurrentFrame2.bits & 2) {
            x = 0.6f;
        }
        if (status.m_buttonsCurrentFrame2.bits & 1) {
            x = -0.6f;
        }
        if (status.m_buttonsCurrentFrame2.bits & 8) {
            y = 0.6f;
        }
        if (status.m_buttonsCurrentFrame2.bits & 4) {
            y = -0.6f;
        }
    } else {
        {
            char value = status.m_stickX;
            char size = value < 0 ? -value : value;
            int amount = size;
            if (amount > 0x7F) {
                amount = 0x7F;
            }
            if (amount >= 30) {
                float result = (float)(amount - 30) / 97.0f;
                if (value < 0) {
                    result = -result;
                }
                x = result;
            } else {
                x = 0.0f;
            }
        }
        {
            char value = status.m_stickY;
            char size = value < 0 ? -value : value;
            int amount = size;
            if (amount > 0x7F) {
                amount = 0x7F;
            }
            if (amount >= 30) {
                float result = (float)(amount - 30) / 97.0f;
                if (value < 0) {
                    result = -result;
                }
                y = result;
            } else {
                y = 0.0f;
            }
        }
    }
    Vec2f pos;
    {
        Vec3f trans;
        trans = m_objs[107]->m_trans;
        const Vec2f& cursor = Vec2f(static_cast<const Vec2f&>(Vec2f(trans.m_x, trans.m_y)));
        pos = cursor;
    }
    float speedX = 1.6f;
    pos.m_x += x * speedX;
    if (pos.m_x > 30.0f) {
        pos.m_x = 30.0f;
    } else if (pos.m_x < -30.0f) {
        pos.m_x = -30.0f;
    }
    float speedY = 1.6f;
    pos.m_y += y * speedY;
    if (pos.m_y > 19.5f) {
        pos.m_y = 19.5f;
    } else if (pos.m_y < -19.5f) {
        pos.m_y = -19.5f;
    }
    {
        Vec3f trans;
        MuObject* cursor = m_objs[107];
        trans = cursor->m_trans;
        trans.m_x = pos.m_x;
        trans.m_y = pos.m_y;
        cursor->setTrans(&trans);
    }
}

void muSelectStageTask::pointPointer() {
    Vec2f pos;
    {
        Vec3f trans;
        trans = m_objs[107]->m_trans;
        const Vec2f& cursor = Vec2f(static_cast<const Vec2f&>(Vec2f(trans.m_x, trans.m_y)));
        pos = cursor;
    }
    int article = getPointedArticle(&pos);
    if ((u32)m_page <= 1) {
        pointPointerThumb(article);
    } else {
        pointPointerEditList(article);
    }
    if (article != m_unk244) {
        switch (m_unk244) {
        case 0x37:
            setColorFrame(m_objs[2], 0.0f, 0.0f);
            break;
        case 0x35:
            setColorFrame(m_objs[104], 0.0f, 0.0f);
            break;
        case 0x36: {
            MuObject* object = m_objs[106];
            object->setFrame(0.0f);
            object->m_modelAnim->setUpdateRate(0.0f);
            break;
        }
        case 0x30: {
            MuObject* object = m_objs[100];
            object->setFrame(0.0f);
            object->m_modelAnim->setUpdateRate(0.0f);
            break;
        }
        case 0x31: {
            MuObject* object = m_objs[101];
            object->setFrame(0.0f);
            object->m_modelAnim->setUpdateRate(0.0f);
            break;
        }
        case 0x32:
            resetVisible(m_objs[103]);
            break;
        }
        switch (article) {
        case 0x37:
            setColorFrame(m_objs[2], 0.0f, 1.0f);
            break;
        case 0x35:
            setColorFrame(m_objs[104], 0.0f, 1.0f);
            break;
        case 0x36: {
            MuObject* object = m_objs[106];
            object->setFrame(0.0f);
            object->m_modelAnim->setUpdateRate(1.0f);
            break;
        }
        case 0x30: {
            MuObject* object = m_objs[100];
            object->setFrame(0.0f);
            object->m_modelAnim->setUpdateRate(1.0f);
            break;
        }
        case 0x31: {
            MuObject* object = m_objs[101];
            object->setFrame(0.0f);
            object->m_modelAnim->setUpdateRate(1.0f);
            break;
        }
        case 0x32: {
            MuObject* object = m_objs[103];
            object->setFrameVisible(2.0f);
            object->m_modelAnim->m_anmObjVisRes->SetUpdateRate(0.0f);
            break;
        }
        }
        if (article != 0) {
            g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
        }
        m_unk244 = article;
    }
}

void muSelectStageTask::pointPointerThumb(int article) {
    bool changed = false;
    if (article == m_unk244) {
        return;
    }
    int index;
    if (article >= 2 && article < 0x29) {
        index = article - 2;
        if (m_unk244 == 0 && index == m_unk248) {
            changed = false;
        } else {
            changed = true;
        }
    } else if (article != 0) {
        index = -1;
    } else {
        index = m_unk248;
        if (index >= 0) {
            if (m_unk244 < 2 || m_unk244 >= 0x29) {
                changed = true;
            } else {
                changed = false;
            }
        }
    }
    if (index >= 0) {
        reset(this);
        {
            char name[8];
            nw4r::g3d::ScnMdl* model = m_objs[108]->m_sceneModel;
            sprintf(name, "pos%02d", index + 1);
            m_scn214[0]->PushBack(model, name);
        }
        if (changed) {
            m_objs[14 + index]->setAnimName(&sIconAnims[1], true);
            m_objs[53 + index]->setAnimName(&sIconAnims[1], true);
        }
    } else {
        reset(this);
    }
    if (index >= 0) {
        m_unk248 = index;
    }
    int preview;
    if (article != 0) {
        preview = article;
    } else {
        preview = 0;
        if (m_unk248 >= 0) {
            preview = m_unk248 + 2;
        }
    }
    if (preview != 0) {
        dispPreview(preview);
    } else {
        removeObj(m_objs[11]->m_sceneModel);
    }
}

void muSelectStageTask::pointPointerEditList(int article) {
    if (article == m_unk244) {
        return;
    }
    int index;
    if (article >= 41 && article < 48) {
        index = article + (int)m_unk6088 - 41;
    } else {
        index = -1;
    }
    if (index >= 0) {
        reset2(this);
        highlight(this, index);
    } else {
        reset(this);
    }
    if (index >= 0) {
        dispEditPreview(index);
    } else if (article != 0) {
        dispPreview(article);
    } else {
        removeObj(m_objs[11]->m_sceneModel);
    }
    m_unk24C = index;
}

void muSelectStageTask::dispPreview(int article) {
    float frame = -1.0f;
    removeObj(m_objs[11]->m_sceneModel);
    MuObject* object = m_objs[11];
    addObj(object->m_sceneModel);
    if (article >= 2 && article < 0x29) {
        int index = article - 2;
        u8 thumb = getThumb(this, m_page, index);
        if (thumb != 0xFF) {
            frame = getStageFrameNo__6muMenuFiii(MuStageTblAcces_GetStageKind__14MuStageTblPageFv(m_page, thumb));
        } else {
            frame = 100.0f;
        }
    } else {
        switch (article) {
        case 0x35: {
            static const u8 sFrames[3] = {0x54, 0x52, 0x53};
            int nextPage = m_page;
            for (;;) {
                nextPage++;
                if (nextPage >= 3) {
                    nextPage = 0;
                }
                if ((u32)nextPage <= 1) {
                    if (numThumb(this, nextPage) != 0) {
                        break;
                    }
                } else if (m_mode == 0 && m_unk604C > 0) {
                    break;
                }
            }
            frame = sFrames[nextPage];
            break;
        }
        case 0x36:
            frame = 80.0f;
            break;
        case 0x37:
            frame = m_mode == 1 ? 85.0f : 81.0f;
            break;
        }
    }
    if (frame >= 0.0f) {
        object->m_modelAnim->m_anmObjTexPatRes->SetUpdateRate(0.0f);
        object->setFrameTex(frame);
    }
    resetVisible(object);
    if (m_mode == 0) {
        m_msg->printf(0, "");
    }
}

static inline void setVis(MuObject* object, muSelectStageFileData* data) {
    object->setFrameVisible(data->m_unkC ? 2.0f : 1.0f);
}

void muSelectStageTask::dispEditPreview(int index) {
    static const char* sMaterial = "thumbnailMat";
    removeObj(m_objs[11]->m_sceneModel);
    EditEntry* entry = &m_unk28C[index];
    int state;
    if (entry->m_file >= 0) {
        switch (s_fileTask->getFileData(entry->m_file)->m_state) {
        case 3:
            state = 0;
            break;
        case 4:
            state = 2;
            break;
        default:
            state = 1;
            break;
        }
    } else {
        state = 1;
    }
    if (state != 0) {
        return;
    }
    char comment[0x50];
    Message::utf16to8(comment, s_fileTask->getFileData(entry->m_file)->m_comment);
    m_msg->printf(0, comment);
    MuObject* object = m_objs[11];
    GXTexObj texture;
    GXInitTexObj(&texture, s_fileTask->getFileData(entry->m_file)->m_image, 0xA0, 0x78, static_cast<GXTexFmt>(6),
                 static_cast<GXTexWrapMode>(0), static_cast<GXTexWrapMode>(0), 0);
    object->changeMaterialTex(sMaterial, &texture);
    setVis(object, s_fileTask->getFileData(entry->m_file));
    object->m_modelAnim->m_anmObjVisRes->SetUpdateRate(0.0f);
    addObj(object->m_sceneModel);
}

int muSelectStageTask::getPointedArticle(const Vec2f* pos) {
    // HYPOTHESIS: a button of the screen: its object and what is pointed at when the cursor is on it.
    struct unk200 {
        u8 m_object;
        u8 m_article;
    };
    static const unk200 sButtons[2] = {{0x68, 0x35}, {0x6A, 0x36}};
    const unk200* button = sButtons;
    for (int i = 0; i < 2; i++, button++) {
        MuObject* object = m_objs[button->m_object];
        if (object != NULL && isObjPointed(pos, object, -1)) {
            return button->m_article;
        }
    }
    if (m_unk6150 && m_objs[2] != NULL && isObjPointed(pos, m_objs[2], -1)) {
        return 0x37;
    }
    int i;
    if (m_page != 2) {
        for (i = 0; (u32)i < numThumb(this, m_page); i++) {
            if (isObjPointed(pos, m_objs[14 + i], -1)) {
                return i + 2;
            }
        }
    } else {
        if (m_unk6058 && isObjPointed(pos, m_objs[13], -1)) {
            return 0x30;
        }
        if (m_unk6059 && isObjPointed(pos, m_objs[13], 2)) {
            return 0x31;
        }
        if ((m_unk6058 || m_unk6059) && isObjPointed(pos, m_objs[103], -1)) {
            return 0x32;
        }
        if ((m_unk6058 || m_unk6059) && isObjPointed(pos, m_objs[102], -1)) {
            MuObject* bar = m_objs[103];
            Vec3f barPos;
            barPos = bar->getGlobalPosition("upN");
            if (barPos.m_y < pos->m_y) {
                return 0x33;
            }
            barPos = bar->getGlobalPosition("downN");
            if (barPos.m_y > pos->m_y) {
                return 0x34;
            }
        }
        MenuRoot* root = dynamic_cast<MenuRoot*>(gfTaskScheduler::getInstance()->getTask("SelectStageTask"));
        CalcWorld__Q34nw4r3g3d7ScnRootFv(root->scene);
        int line = (int)m_unk6088;
        for (i = 0; i < m_unk6054; i++, line++) {
            EditEntry* entry = &m_unk28C[line];
            int state;
            if (entry->m_file >= 0) {
                switch (s_fileTask->getFileData(entry->m_file)->m_state) {
                case 3:
                    state = 0;
                    break;
                case 4:
                    state = 2;
                    break;
                default:
                    state = 1;
                    break;
                }
            } else {
                state = 1;
            }
            if (state == 0 && isObjPointed(pos, m_objs[93 + i], -1)) {
                return i + 0x29;
            }
        }
    }
    return 0;
}

bool muSelectStageTask::isObjPointed(const Vec2f* pos, MuObject* object, int index) {
    char left[8];
    char right[8];
    strcpy(left, "colL");
    strcpy(right, "colR");
    if (index >= 0) {
        char number[8];
        sprintf(number, "%d", index);
        strcat(left, number);
        strcat(right, number);
    }
    Vec3f leftPos;
    leftPos = object->getGlobalPosition(left);
    Vec3f rightPos;
    rightPos = object->getGlobalPosition(right);
    if (pos->m_x >= leftPos.m_x && pos->m_x <= rightPos.m_x && pos->m_y >= leftPos.m_y && pos->m_y <= rightPos.m_y) {
        return true;
    }
    return false;
}

MuAnimNameData sIconAnims[4] = {{10.0f, 10.0f, 0, "MenSelmapIcon", 1},
                                       {0.0f, 10.0f, 0, "MenSelmapIcon", 1},
                                       {11.0f, 20.0f, 0, "MenSelmapIcon", 1},
                                       {21.0f, 30.0f, 0, "MenSelmapIcon", 1}};
MuAnimNameData sChangeAnims[4] = {{10.0f, 10.0f, 0, "MenSelmapChange", 1},
                                         {0.0f, 10.0f, 0, "MenSelmapChange", 1},
                                         {11.0f, 20.0f, 0, "MenSelmapChange", 1},
                                         {21.0f, 30.0f, 0, "MenSelmapChange", 1}};
MuAnimNameData sPreviewAnims[2][3] = {
    {{9.0f, 9.0f, 0, "MenSelmapPreview", 1}, {0.0f, 9.0f, 0, "MenSelmapPreview", 1}, {10.0f, 19.0f, 0, "MenSelmapPreview", 1}},
    {{29.0f, 29.0f, 0, "MenSelmapPreview", 1}, {20.0f, 29.0f, 0, "MenSelmapPreview", 1}, {30.0f, 39.0f, 0, "MenSelmapPreview", 1}}};
MuAnimNameData sBackAnims[3] = {
    {9.0f, 9.0f, 0, "MenSelmapBack", 1}, {0.0f, 9.0f, 0, "MenSelmapBack", 1}, {10.0f, 19.0f, 0, "MenSelmapBack", 1}};

void muSelectStageTask::resumeSelect() {
    for (int i = 0; (u32)i < numThumb(this, m_page); i++) {
        m_objs[14 + i]->setAnimName(&sIconAnims[2], true);
        m_objs[53 + i]->setAnimName(&sIconAnims[2], true);
    }
    m_objs[104]->setAnimName(&sChangeAnims[2], true);
    m_unk250 = 0;
    m_unk244 = 0;
    m_step = 0;
    m_decision = 0;
}

muSelectStageTask::StageRef muSelectStageTask::selectRandom(int useCustom) {
    StageRef list[1117];
    s64* mask = m_unk264;
    int count = makeRandomStageListBody(list, *mask, 1, useCustom);
    if (count <= 0) {
        *mask = 0;
        memset(m_unk268, 0, 0x80);
        count = makeRandomStageListBody(list, *mask, 1, useCustom);
        if (count <= 0) {
            count = makeRandomStageListBody(list, *mask, 0, useCustom);
        }
    }
    return list[(int)(count * lbl_805A0420.randf())];
}

muSelectStageTask::StageRef muSelectStageTask::selectSequential() {
    StageRef list[1117];
    s64* mask = m_unk26C;
    int count = makeRandomStageListBody(list, *mask, 1, 0);
    if (count <= 0) {
        *mask = 0;
        memset(m_unk268, 0, 0x80);
        count = makeRandomStageListBody(list, *mask, 1, 0);
        if (count <= 0) {
            count = makeRandomStageListBody(list, *mask, 0, 0);
        }
    }
    int index;
    if (*m_unk270 == 0) {
        index = count * lbl_805A0420.randf();
        for (int i = 0; i < index; i++) {
            *m_unk26C |= (s64)1 << list[i].stage;
        }
        *m_unk270 = true;
    } else {
        index = 0;
    }
    return list[index];
}

static inline s64 stageBit(int stage) {
    if (stage >= 31) {
        return (s64)1 << (stage + 9);
    }
    return (s64)1 << stage;
}

static inline int isStageOn(int stage) {
    // HYPOTHESIS: the stage switches of the save data (bit n: stage n, see muProcStageSwitch).
    gmGlobalRecord::MenuData* record = g_GameGlobal->getGlobalRecordMenuDatap();
    if (record->m_stageSwitch.m_mask & stageBit(stage)) {
        return true;
    }
    return false;
}

int muSelectStageTask::makeRandomStageListBody(StageRef* list, s64 mask, int checkRecord, int useCustom) {
    long page;
    int count = 0;
    for (page = 0; page < 3; page++) {
        if (page != 2) {
            for (int i = 0; (u32)i < numThumb(this, page); i++) {
                int stage;
                u8 idx = getThumb(this, page, i);
                if (idx == 0xFF) {
                    stage = 0x29;
                } else {
                    stage = MuStageTblAcces_GetStageKind__14MuStageTblPageFv(page, idx);
                }
                if (checkRecord && !isStageOn(stage)) {
                    continue;
                }
                if ((mask & ((s64)1 << stage)) == 0) {
                    list->page = page;
                    count++;
                    list->index = i;
                    list->stage = stage;
                    list++;
                }
            }
        } else if (s_fileTask != NULL && useCustom) {
            if (checkRecord && !isStageOn(0x29)) {
                continue;
            }
            int n = s_fileTask->getNumFile(0);
            if (n > 1000) {
                n = 1000;
            }
            for (int i = 0; i < n; i++) {
                if (!(m_unk268[i / 32] & (1 << (i % 32)))) {
                    list->page = page;
                    count++;
                    list->index = i;
                    list->stage = 0x29;
                    list++;
                }
            }
        }
    }
    return count;
}

void muSelectStageTask::processDefaultWithoutScreen() {
    StageRef ref;
    switch (m_unk6160) {
    case 0: {
        bool custom = false;
        if (s_fileTask != NULL && s_fileTask->m_lists[0].m_isListed == 1) {
            custom = true;
            if (s_fileTask->getFileListRevesion(0) <= 0) {
                return;
            }
        }
        if ((u32)(m_mode - 3) <= 1) {
            int useCustom;
            if (m_unk6168 || isOnline(m_mode) || !custom) {
                useCustom = false;
            } else {
                useCustom = true;
            }
            ref = selectRandom(useCustom);
        } else {
            ref = selectSequential();
        }
        if (ref.page != 2) {
            m_selKind = 1;
            m_selStage = exchangeMuStageKindToSrStageKind__6muMenuFiii(ref.stage);
        } else {
            m_selKind = 3;
            m_selStage = ref.index;
        }
        if (ref.page == 2) {
            s_fileTask->m_devNotReady = 1;
            s_fileTask->requestLoad(0, ref.index);
            m_unk6160 = 1;
            m_unk268[m_selStage / 32] |= 1 << (m_selStage % 32);
        } else {
            m_unk6160 = 3;
            if ((u32)(m_mode - 3) <= 1) {
                *m_unk264 |= (s64)1 << ref.stage;
            } else {
                *m_unk26C |= (s64)1 << ref.stage;
            }
        }
        m_unk6154 = ref;
        break;
    }
    case 1:
        if (s_fileTask->m_editState != 0) {
            return;
        }
        m_unk268[m_selStage / 32] |= 1 << (m_selStage % 32);
        if (s_fileTask->m_editError != 0) {
            OSReport("エディットステージデータが異常なので、通常ステージから再選択します。\n");
            m_unk6168 = true;
            m_unk6160 = 0;
            return;
        }
        m_unk6160 = 3;
        break;
    }
    if (m_unk6160 == 3 && m_decision != 1) {
        if (isOnline(m_mode)) {
            fn_800CA73C(g_muWifiInterfaceTask, m_selStage);
        }
        m_decision = 1;
        m_step = 11;
    }
}

// HYPOTHESIS: creates the task that loads the custom stages (no name in the map).
extern "C" muSelectStageFileTask* fn_11_7590(int unk) {
    muSelectStageFileTask* task = new (Heaps::MenuInstance) muSelectStageFileTask();
    if (static_cast<u8>(g_GameGlobal->m_appData->_0x0[0x10]) != 0) {
        task->m_lists[0].m_isListed = true;
    }
    task->m_unk39C = unk;
    task->m_state = 0;
    return task;
}
#pragma auto_inline reset
