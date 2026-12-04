#define MU_NAME_CPP
// BYTES: the original of this unit does not emit the weak out-of-line destructor of muMenuController (the REL of the naming screen has
// no copy of it at all), which an empty user-declared destructor does here. Siblings that do have the copy do not define this.
#define MU_MENU_CONTROLLER_TRIVIAL_DTOR

// TODO(link): this is the second of the three translation units of the naming screen (see mu_select_character_name_entry.cpp). The
// .data and the .rodata of this file link byte-identical to the original's. Two functions are one register-allocation step from
// exact: initMsg (the loop over the three buttons of the Wii Remote menu keeps the pointer to the bones and the pointer to the models
// in swapped registers; block scopes and a separate loop counter did not change it) and deleteName (the original keeps index * 4 in
// a lower saved register than the name number and g_GameGlobal; taking the name number through an inline helper fixes the name
// number but not the other two).

#include <gf/gf_3d_scene.h>
#include <gf/gf_application.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_homemenu.h>
#include <gf/gf_pad_system.h>
#include <gf/gf_scene.h>
#include <gf/gf_shutdown_manager.h>
#include <gm/gm_global.h>
#include <ip/ip_padconfig.h>
#include <memory.h>
#include <mt/mt_prng.h>
#include <nw4r/g3d/g3d_anmchr.h>
#include <nw4r/g3d/g3d_anmclr.h>
#include <nw4r/g3d/g3d_scngroup.h>
#include <snd/snd_system.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <types.h>

#include <ms/ms_tag_processor.h>
#include <mu/menu.h>
#include <mu/mu_name.h>
#include <mu/mu_name_letter_table.h>
#include <mu/selchar/mu_select_character_name_entry.h>

// main.dol functions with names that the shared headers do not declare.
// The number of letters of a text (it stops at the end of the text or after as many letters as the second argument).
// Message::appendSubstr(destination, source, first letter, count): adds letters of a text
extern "C" void appendSubstr__7MessageFPcPCcii(char* dst, const char* src, int skip, int count);
// Message::writeTagClear(destination): writes the tag that clears the format of the text, returns the size of the tag
extern "C" int writeTagClear__7MessageFPc(char* dst);
// MuMsg::setFontWidthModeFixed(text number, width): the shared header does not have the width
extern "C" void setFontWidthModeFixed__5MuMsgFUlf(MuMsg* msg, u32 index, float width);
// qsort of the library of the program
extern "C" void qsort(void* base, unsigned long count, unsigned long size, int (*compare)(const void*, const void*));
// MuMsg::printData(text number, data, size)
// nw4r::g3d::ScnMdlExpand::Construct(allocator, size, capacity, base model) and PushBack(object, node name)
extern "C" nw4r::g3d::G3dObj* Construct__Q34nw4r3g3d12ScnMdlExpandFP12MEMAllocatorPUliPQ34nw4r3g3d6ScnMdl(MEMAllocator* allocator, u32* size, int capacity,
                                                                                                    void* scnMdl);
extern "C" void PushBack__Q34nw4r3g3d12ScnMdlExpandFPQ34nw4r3g3d6ScnObjPCc(void* scnMdl, void* object, const char* name);
// nw4r::g3d::ScnMdlExpand::PushBack(object, node): attaches the object to the node of the model
extern "C" void PushBack__Q34nw4r3g3d12ScnMdlExpandFPQ34nw4r3g3d6ScnObjUl(void* scnMdl, void* object, u32 node);
// muMenuController::getPadNo() and muMenuController::main()
extern "C" int fn_800BA3D8(muMenuController* controller);
// The name of the player that is given when there is no name (the "new name" line of the list).
extern "C" const char* fn_800B96B0();
// GameGlobal: the names that were saved
// gfPadSystem::getSysPadStatus, WPADProbe(channel, type), the sound of the Wii Remote, gfPadSystem::fn_8002B504()
extern "C" void fn_8002B504(gfPadSystem* system);
// Wii Remote name storage: the owner name of the Wii Remote, and the name it has to have
extern "C" int fn_802253B4(int channel, const u16** name);
extern "C" void fn_80225454(const u16* name);
// BYTES: bool avoids clrlwi emitted by the u8 declaration while preserving FiUc mangling
extern "C" bool setNameRumbleSwitch__10GameGlobalFiUc(GameGlobal* g, int index, bool value);


// Whether the number of letters is counted in letters and not in bytes.
static inline int msgLen(const char* text) {
    return msTagProcessor::strlenUtf8(text, 0x7FFF);
}

static inline void playSE(int id) {
    g_sndSystem->playSE(static_cast<SndID>(id), -1, 0, 0, -1);
}

// The init and main function of each step.
static const muNameTask::StepFunc sStepFuncs[muNameTask::Step_Count] = {
    {NULL, NULL},
    {muNameTask::mainStepAppearInit, muNameTask::mainStepAppearMain},
    {muNameTask::mainStepSelectNameInit, muNameTask::mainStepSelectNameMain},
    {muNameTask::mainStepNameFullInit, muNameTask::mainStepNameFullMain},
    {muNameTask::mainStepLeaveInit, muNameTask::mainStepLeaveMain},
    {muNameTask::mainStepNameEntryInit, muNameTask::mainStepNameEntryMain},
    {muNameTask::mainStepNameEntryLeaveInit, muNameTask::mainStepNameEntryLeaveMain},
    {muNameTask::mainStepAvoidListInit, muNameTask::mainStepAvoidListMain},
    {muNameTask::mainStepBackAvoidListInit, muNameTask::mainStepBackAvoidListMain},
    {muNameTask::mainStepRemoteSimpleSyncInit, muNameTask::mainStepRemoteSimpleSyncMain},
    {muNameTask::mainStepRemoteSimpleSyncStopInit, muNameTask::mainStepRemoteSimpleSyncStopMain},
    {muNameTask::mainStepDisableHomeButtonInit, muNameTask::mainStepDisableHomeButtonMain},
    {muNameTask::mainStepRemoteReadInit, muNameTask::mainStepRemoteReadMain},
    {muNameTask::mainStepRemoteReadErrorInit, muNameTask::mainStepRemoteReadErrorMain},
    {muNameTask::mainStepRemoteNoNameInit, muNameTask::mainStepRemoteNoNameMain},
    {muNameTask::mainStepRemoteMenuAppearInit, muNameTask::mainStepRemoteMenuAppearMain},
    {muNameTask::mainStepRemoteMenuInit, muNameTask::mainStepRemoteMenuMain},
    {muNameTask::mainStepRemoteNoNameCapacityInit, muNameTask::mainStepRemoteNoNameCapacityMain},
    {muNameTask::mainStepRemoteRestoreOverwriteConfirmInit, muNameTask::mainStepRemoteRestoreOverwriteConfirmMain},
    {muNameTask::mainStepRemoteRestoreCompleteInit, muNameTask::mainStepRemoteRestoreCompleteMain},
    {muNameTask::mainStepRemoteStoreOverwriteConfirmInit, muNameTask::mainStepRemoteStoreOverwriteConfirmMain},
    {muNameTask::mainStepRemoteStoreWriteInit, muNameTask::mainStepRemoteStoreWriteMain},
    {muNameTask::mainStepRemoteWriteErrorInit, muNameTask::mainStepRemoteWriteErrorMain},
    {muNameTask::mainStepRemoteStoreCompleteInit, muNameTask::mainStepRemoteStoreCompleteMain},
    {muNameTask::mainStepRemoteDisconnectInit, muNameTask::mainStepRemoteDisconnectMain},
};

// The models of the window, without their names (the names are filled in from the table below).
struct muNameWindowModels {
    muNameModel m[4];
};
extern muNameWindowModels sWindowModelTemplate;
extern char* sWindowModelNames[4][4];

static inline nw4r::g3d::ScnObj* scnObjOf(MuObject* object) {
    return reinterpret_cast<nw4r::g3d::ScnObj*>(object->m_sceneModel);
}

static inline nw4r::g3d::ScnObj* scnObjOf(nw4r::g3d::ScnMdl* mdl) {
    return reinterpret_cast<nw4r::g3d::ScnObj*>(mdl);
}

// Puts a model in the scene: on the node of the model that the menu is attached to, or in the group of the scene. These are macros
// because the model is looked up in each of the two cases.
#define ATTACH_TO_SCENE(task, obj)                                                                                            \
    do {                                                                                                                      \
        if ((task)->m_parentMdl != NULL) {                                                                                    \
            PushBack__Q34nw4r3g3d12ScnMdlExpandFPQ34nw4r3g3d6ScnObjUl((task)->m_parentMdl, obj, (task)->m_parentNode);        \
        } else {                                                                                                              \
            (task)->m_scnGroup->Insert((task)->m_scnGroup->sceneItemsCount, obj);                                             \
        }                                                                                                                     \
    } while (0)

#define DETACH_FROM_SCENE(task, obj)                                                                                          \
    do {                                                                                                                      \
        if ((task)->m_parentMdl != NULL) {                                                                                    \
            reinterpret_cast<nw4r::g3d::ScnGroup*>((task)->m_parentMdl)->Remove(obj);                                         \
        } else {                                                                                                              \
            (task)->m_scnGroup->Remove(obj);                                                                                  \
        }                                                                                                                     \
    } while (0)

// The merged status of all the pads, returned by value (the steps keep a copy of the whole status).
static inline gfPadStatus getAllSysPadStatus() {
    gfPadStatus status;
    g_gfPadSystem->getSysPadStatus(GF_PAD_SYSTEM_GET_ALL_PADS, &status);
    return status;
}

// Takes the models of the Wii Remote part off the scene.
static void detachRemoteModels(muNameTask* task) {
    nw4r::g3d::ScnGroup* models = reinterpret_cast<nw4r::g3d::ScnGroup*>(task->m_scnMdls[2]);
    while (models->sceneItemsCount != 0) {
        // HYPOTHESIS: an inline "remove the last item" helper that checks for an empty group itself.
        if (models->sceneItemsCount != 0) {
            models->Remove(static_cast<u32>(models->sceneItemsCount - 1));
        }
    }
    task->m_scnGroup->Remove(scnObjOf(task->m_scnMdls[2]));
}

muNameTask* muNameTask::create(nw4r::g3d::ScnGroup* scnGroup, int kind, nw4r::g3d::ResFile* windowRes, nw4r::g3d::ResFile* keyRes,
                               int padNo, int priority, nw4r::g3d::ScnMdl* parentMdl, const char* parentNode,
                               nw4r::g3d::ResFile* remoteRes, void* msgData, nw4r::g3d::ResFile* wndRes) {
    muNameTask* task = new (Heaps::MenuInstance) muNameTask();
    muNameWindowModels models = sWindowModelTemplate;
    models.m[0].m_name = sWindowModelNames[0][kind];
    models.m[1].m_name = sWindowModelNames[1][kind];
    models.m[2].m_name = sWindowModelNames[2][kind];
    models.m[3].m_name = sWindowModelNames[3][kind];
    task->createObjResFile(models.m, 4, windowRes, true, priority);
    MEMAllocator* allocator = gfHeapManager::getMEMAllocator(Heaps::MenuInstance);
    task->m_scnMdls[0] = reinterpret_cast<nw4r::g3d::ScnMdl*>(
        Construct__Q34nw4r3g3d12ScnMdlExpandFP12MEMAllocatorPUliPQ34nw4r3g3d6ScnMdl(allocator, 0, 2, task->m_objects[Obj_Window]->m_sceneModel));
    task->m_scnMdls[1] = reinterpret_cast<nw4r::g3d::ScnMdl*>(
        Construct__Q34nw4r3g3d12ScnMdlExpandFP12MEMAllocatorPUliPQ34nw4r3g3d6ScnMdl(allocator, 0, 4, task->m_objects[Obj_NameWindow]->m_sceneModel));
    PushBack__Q34nw4r3g3d12ScnMdlExpandFPQ34nw4r3g3d6ScnObjPCc(task->m_scnMdls[0], task->m_objects[muNameTask::Obj_List]->m_sceneModel, "pos00");
    task->m_objects[muNameTask::Obj_List]->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(1.0f);
    task->createKeyModels(keyRes, priority);
    if (remoteRes != NULL) {
        task->createRemoteModel(remoteRes, priority);
        task->m_remote = muNameRemoteTask::create();
    }
    task->initProc(scnGroup, kind, padNo, priority, parentMdl, parentNode, msgData, wndRes);
    return task;
}

// The same as create, but the first models of the window were made by the menu that opens this one.
muNameTask* muNameTask::create1(nw4r::g3d::ScnGroup* scnGroup, int kind, MuObject** objects, nw4r::g3d::ScnMdl** scnMdls,
                                nw4r::g3d::ResFile* keyRes, int padNo, int priority, nw4r::g3d::ScnMdl* parentMdl,
                                const char* parentNode, nw4r::g3d::ResFile* remoteRes, void* msgData, nw4r::g3d::ResFile* wndRes) {
    muNameTask* task = new (Heaps::MenuInstance) muNameTask();
    task->m_objects[0] = objects[0];
    task->m_objects[1] = objects[1];
    task->m_objects[2] = objects[2];
    task->m_objects[3] = objects[3];
    task->m_scnMdls[0] = scnMdls[0];
    task->m_scnMdls[1] = scnMdls[1];
    task->m_sharedModels = true;
    task->createKeyModels(keyRes, priority);
    if (remoteRes != NULL) {
        task->createRemoteModel(remoteRes, priority);
        task->m_remote = muNameRemoteTask::create();
    }
    task->initProc(scnGroup, kind, padNo, priority, parentMdl, parentNode, msgData, wndRes);
    return task;
}

muNameTask::muNameTask()
    : gfTask("MuName", Category_Menu, 0xF, 8, true), m_kind(0), m_step(Step_None), m_stepPrev(Step_Count), m_stepAfter(0), m_scnGroup(NULL),
      m_controller(), m_msg(NULL), m_entry(), m_cursor(0), m_scroll(0), m_padNo(0), m_playerNo(0), m_resultKind(0), m_resultNameNo(0),
      m_timer(0), m_sharedModels(false), m_parentMdl(NULL), m_parentNode(0), m_remotePadNo(4), m_remoteNameNo(0), m_remote(NULL),
      m_remoteResult(0), m_remoteMenuSel(0), m_msgData(NULL), m_wnd(NULL), m_wndResFile(NULL), m_returnCallback(), m_remoteConnectedPad(-1),
      m_errorMsgId(0) {
    unk2C_b1 = false;
    for (int i = 0; i < Obj_Count; i++) {
        m_objects[i] = NULL;
    }
    m_scnMdls[0] = NULL;
    m_scnMdls[1] = NULL;
    m_scnMdls[2] = NULL;
    memset(m_slots, 0, sizeof(m_slots));
    memset(&m_remoteData, 0, sizeof(m_remoteData) + sizeof(m_pad448));
    memset(m_remoteFlags, 0, sizeof(m_remoteFlags));
}

muNameWindowModels sWindowModelTemplate = {{{NULL, 0, 0, 0}, {NULL, 1, 1, 1}, {NULL, 2, 2, 2}, {NULL, 3, 3, 3}}};

char* sWindowModelNames[4][4] = {
    {"MenMainOption0301_TopN", "MenMainIcon0141_TopN", "MenEvent0030_TopN", "MenTrnRule0041_TopN"},
    {"MenMainOption0302_TopN", "MenMainIcon0142_TopN", "MenEvent0031_TopN", "MenTrnRule0042_TopN"},
    {"MenMainOption0303_TopN", "MenMainIcon0143_TopN", "MenEvent0032_TopN", "MenTrnRule0043_TopN"},
    {"MenMainIcon0145_TopN", "MenMainIcon0145_TopN", "MenEvent0033_TopN", "MenTrnRule0141_TopN"},
};

void muNameTask::exit() {
    if (m_msg != NULL) {
        for (int i = 0; i < Obj_Count; i++) {
            if (m_objects[i] != NULL) {
                m_msg->detachMuObject(m_objects[i]);
            }
        }
    }
    gfTask::exit();
}

muNameTask::~muNameTask() {
    deleteModel();
    g_gfShutdownManager.unk8.remove(&m_returnCallback);
}

void muNameTask::deleteModel() {
    if (m_remote != NULL) {
        m_remote->exit();
        m_remote = NULL;
    }
    if (m_wnd != NULL) {
        m_wnd->exit();
        m_wnd = NULL;
    }
    m_entry.close();
    if (m_msg != NULL) {
        delete m_msg;
        m_msg = NULL;
    }
    for (int i = 0; i < 3; i++) {
        if (!m_sharedModels || i < 0 || i > 1) {
            if (m_scnMdls[i] != NULL) {
                reinterpret_cast<nw4r::g3d::G3dObj*>(m_scnMdls[i])->Destroy();
                m_scnMdls[i] = NULL;
            }
        }
    }
    for (int i = 0; i < Obj_Count; i++) {
        if (!m_sharedModels || i < 0 || i > 3) {
            if (m_objects[i] != NULL) {
                delete m_objects[i];
                m_objects[i] = NULL;
            }
        }
    }
}

// Shows the list at the cursor and the scroll position, and the arrows of the list when there are lines above or below.
// BYTES: initProc and updateAll both expand this one inline helper; calling updateAll from initProc instead gives the inlined copy
// the other register order for `visible` and `pos`.
static inline void updateListView(muNameTask* task) {
    task->dispUpdate(task->m_cursor, task->m_scroll);
    task->m_objects[muNameTask::Obj_List]->setFrameNode(static_cast<float>(task->m_cursor));
    MuObject* list = task->m_objects[muNameTask::Obj_List];
    int visible = 0;
    int pos = task->m_cursor + task->m_scroll;
    if (pos > 0) {
        visible |= 2;
    }
    if (pos < task->m_slotCount - 1) {
        visible |= 1;
    }
    list->setFrameVisible(static_cast<float>(visible));
}

// Sets the menu up: the model of the list is put in the scene (on a node of another model, or in the group of the scene), the
// controller and the texts are made, the list of the names is read and the keyboard is made.
void muNameTask::initProc(nw4r::g3d::ScnGroup* scnGroup, int kind, int padNo, int priority, nw4r::g3d::ScnMdl* parentMdl,
                          const char* parentNode, void* msgData, nw4r::g3d::ResFile* wndRes) {
    int nodeId = 0;
    nw4r::g3d::ResMdl resMdl(NULL);
    if (parentMdl != NULL) {
        PushBack__Q34nw4r3g3d12ScnMdlExpandFPQ34nw4r3g3d6ScnObjPCc(parentMdl, m_scnMdls[0], parentNode);
        m_parentMdl = parentMdl;
        resMdl = nw4r::g3d::ResMdl(*reinterpret_cast<void**>(*reinterpret_cast<u8**>(reinterpret_cast<u8*>(parentMdl) + 0xE8) + 0xE8));
        nw4r::g3d::ResNode node = resMdl.GetResNode(parentNode);
        if (node.ptr() != NULL) {
            nodeId = node.ptr()->m_nodeIndex;
        }
        m_parentNode = nodeId;
    } else {
        scnGroup->Insert(scnGroup->sceneItemsCount, reinterpret_cast<nw4r::g3d::ScnObj*>(m_scnMdls[0]));
    }
    m_scnGroup = scnGroup;
    m_kind = kind;
    m_padNo = padNo;
    m_priority = priority;
    m_msgData = msgData;
    m_wndResFile = wndRes;
    fn_800B96E8(&m_controller, padNo & 0xFF);
    initMsg();
    m_entry.init(m_scnGroup, m_scnMdls[1], m_objects[Obj_KeyBase], &m_objects[Obj_Hiragana], m_objects[Obj_Cursor], m_objects[Obj_Line], 5,
                 m_msg, 0, false);
    makeNameList();
    g_gfShutdownManager.unk8.add(&m_returnCallback);
    m_step = Step_Appear;
    updateListView(this);
}

// Makes the models of the keyboard: the base, the sets of keys (hiragana, katakana, letters, digits, letters of Europe), the cursor
// and the line. The table is local to this function, so it is placed in the constants after the ones of the functions above.
inline void muNameTask::createKeyModels(nw4r::g3d::ResFile* resFile, int priority) {
    static const muNameModel sKeyModels[8] = {
        {"MenSelchrWbase", 4, 4, 4},
        {"MenSelchrWhiragana", 5, 5, 5},
        {"MenSelchrWkatakana", 6, 6, 5},
        {"MenSelchrWalphabet", 7, 7, 5},
        {"MenSelchrWeurope", 9, 9, 5},
        {"MenSelchrWnumber", 8, 8, 5},
        {"MenSelchrWcursor", 0xA, 0xA, 6},
        {"MenSelchrWline", 0xB, 0xB, 7},
    };
    createObjResFile(sKeyModels, 8, resFile, false, priority);
}

void muNameTask::createObjResFile(const muNameModel* models, int count, nw4r::g3d::ResFile* resFile, bool suffix, int priority) {
    int n;
    int i;
    int j;
    const muNameModel* model = models;
    MuObject* object;
    for (i = 0; i < count; i++, model++) {
        n = 1;
        if (model->m_start < model->m_end) {
            n = model->m_end - model->m_start;
        }
        for (j = 0; j < n; j++) {
            object = MuObject::create(resFile, model->m_name, model->m_priority + priority, NULL, Heaps::MenuInstance);
            m_objects[model->m_start + j] = object;
            char animName[0x40];
            strcpy(animName, model->m_name);
            if (suffix) {
                strcat(animName, "__0");
            }
            object->changeAnimN(animName);
            if (object->m_modelAnim != NULL) {
                object->m_modelAnim->setUpdateRate(0.0f);
            }
        }
    }
}

// The bones of the text of the three buttons of the menu of the Wii Remote.
static const u8 sRemoteItemBones[4] = {1, 2, 4, 0};

void muNameTask::initMsg() {
    m_msg = MuMsg::create(3, Heaps::MenuInstance, 0x2B);
    m_msg->allocMsgBuf(0x100, 0xC);
    int i;
    for (i = 0; i < 5; i++) {
        m_msg->attachScnMdlSimple(i, reinterpret_cast<nw4r::g3d::ScnMdlSimple*>(m_objects[Obj_List]->m_sceneModel), i, 1.0f / 12.0f);
        m_msg->setFontType(i, 1);
        m_msg->setAlignMode(i, MuMsg::Align_Center);
    }
    m_msg->attachScnMdlSimple(5, reinterpret_cast<nw4r::g3d::ScnMdlSimple*>(m_objects[Obj_KeyBase]->m_sceneModel), 0, 1.0f / 16.0f);
    m_msg->setFontType(5, 1);
    m_msg->setAlignMode(5, MuMsg::Align_Left);
    setFontWidthModeFixed__5MuMsgFUlf(m_msg, 5, 28.0f);
    m_msg->setFontColor(5, 0x80, 0x80, 0x80, 0xFF);
    if (m_remote != NULL) {
        m_msg->attachScnMdlSimple(6, reinterpret_cast<nw4r::g3d::ScnMdlSimple*>(m_objects[Obj_RemoteWindow]->m_sceneModel), 0,
                                  1.0f / 16.0f);
        m_msg->getWScale(6, 48.0f);
        for (i = 0; i < 3; i++) {
            m_msg->attachScnMdlSimple(7 + i, reinterpret_cast<nw4r::g3d::ScnMdlSimple*>(m_objects[Obj_RemoteIcon + i]->m_sceneModel),
                                      sRemoteItemBones[i], 1.0f / 16.0f);
        }
        m_msg->attachScnMdlSimple(10, reinterpret_cast<nw4r::g3d::ScnMdlSimple*>(m_objects[Obj_RemoteCursor]->m_sceneModel), 0,
                                  1.0f / 16.0f);
        m_msg->setFontColor(10, 0, 0, 0, 0xFF);
        m_msg->attachScnMdlSimple(11, reinterpret_cast<nw4r::g3d::ScnMdlSimple*>(m_objects[Obj_RemoteLine]->m_sceneModel), 0,
                                  1.0f / 16.0f);
        m_msg->setFontColor(11, 0, 0, 0, 0xFF);
    }
}

// The colors of the names of the list: for each kind of line (a name, the line of a new name, ...) the color of each player.
static const u8 sNameColors[7][4][4] = {
    {{0x80, 0x80, 0x80, 0}, {0x80, 0x80, 0x80, 0}, {0x80, 0x80, 0x80, 0}, {0x80, 0x80, 0x80, 0}},
    {{0x19, 0x19, 0x19, 0}, {0x19, 0x19, 0x19, 0}, {0x19, 0x19, 0x19, 0}, {0x19, 0x19, 0x19, 0}},
    {{0x80, 0x80, 0x80, 0}, {0x77, 0x07, 0x03, 0}, {0x77, 0x07, 0x03, 0}, {0x77, 0x07, 0x03, 0}},
    {{0x19, 0x19, 0x19, 0}, {0x77, 0x07, 0x03, 0}, {0x77, 0x07, 0x03, 0}, {0x77, 0x07, 0x03, 0}},
    {{0x8A, 0x8A, 0x8A, 0}, {0x8A, 0x8A, 0x8A, 0}, {0x8A, 0x8A, 0x8A, 0}, {0x8A, 0x8A, 0x8A, 0}},
    {{0xC8, 0xC8, 0xC8, 0}, {0xC8, 0xC8, 0xC8, 0}, {0xC8, 0xC8, 0xC8, 0}, {0xC8, 0xC8, 0xC8, 0}},
    {{0x80, 0x80, 0x80, 0}, {0x80, 0x80, 0x80, 0}, {0x80, 0x80, 0x80, 0}, {0x80, 0x80, 0x80, 0}},
};


static int compareNameSlots(const void* a, const void* b);

// Makes the list of the names: the line of the new name and then a line for each name that was saved (a blank line is added when
// the list needs to scroll).
void muNameTask::makeNameList() {
    muNameSlot* slot = m_slots;
    slot->m_nameNo = -1;
    m_slotCount = 1;
    slot++;
    int count = g_GameGlobal->getNumName();
    for (int i = 0; i < count; i++, slot++) {
        slot->m_nameNo = i;
        m_slotCount++;
    }
    if (m_slotCount > 5) {
        slot->m_nameNo = -2;
        m_slotCount++;
    }
    if (count > 1) {
        qsort(m_slots, m_slotCount, sizeof(muNameSlot), compareNameSlots);
    }
}

// Orders the names of the list: the new name line comes first, the names follow in the order of the record of the game.
static int compareNameSlots(const void* a, const void* b) {
    s16 nameA = static_cast<const muNameSlot*>(a)->m_nameNo;
    s16 nameB = static_cast<const muNameSlot*>(b)->m_nameNo;
    if (nameA == -1) {
        return -1;
    }
    if (nameB == -1) {
        return 1;
    }
    if (nameA == -2) {
        return 1;
    }
    if (nameB == -2) {
        return -1;
    }
    GameGlobal* global = g_GameGlobal;
    char* dataA = reinterpret_cast<char*>(global->getGlobalRecordNameDatap(nameA));
    char* dataB = reinterpret_cast<char*>(global->getGlobalRecordNameDatap(nameB));
    int result = nameA - nameB;
    int diff = *reinterpret_cast<int*>(dataB + 0xF0) - *reinterpret_cast<int*>(dataA + 0xF0);
    if (diff != 0) {
        result = diff;
    }
    return result;
}

// Takes the line of the name with the number out of the list.
bool muNameTask::deleteNameID(int nameNo) {
    muNameSlot* slots = m_slots;
    for (int i = 0; i < m_slotCount; i++) {
        int id = static_cast<u16>(slots[i].m_nameNo + 2) > 1 ? static_cast<int>(slots[i].m_nameNo) : -1;
        if (nameNo == id) {
            deleteName(i);
            updateAll();
            return true;
        }
    }
    return false;
}

// Deletes the name of a line: the names after it move up in the record of the game, the numbers of the lines are made right
// and the list is scrolled back when it gets too short.
void muNameTask::deleteName(int index) {
    GameGlobal* global = g_GameGlobal;
    int nameNo = -1;
    s16 rawNameNo = m_slots[index].m_nameNo;
    if (static_cast<u16>(rawNameNo + 2) > 1) {
        nameNo = rawNameNo;
    }
    int count = global->getNumName();
    gmGlobalRecord::NameData* dst;
    for (int i = nameNo; i < count - 1; i++) {
        dst = global->getGlobalRecordNameDatap(i);
        *dst = *global->getGlobalRecordNameDatap(i + 1);
    }
    global->delName(count - 1);
    for (int i = index; i < m_slotCount - 1; i++) {
        m_slots[i] = m_slots[i + 1];
    }
    m_slotCount--;
    muNameSlot* slot = m_slots;
    for (int i = 0; i < m_slotCount; i++, slot++) {
        int id = slot->m_nameNo;
        if (id != -1 && id != -2 && id > nameNo) {
            slot->m_nameNo = id - 1;
        }
    }
    if (m_slotCount >= 1 && m_slotCount < 7 && (&m_slots[m_slotCount])[-1].m_nameNo == -2) {
        m_slotCount--;
    }
    if (m_scroll + 5 >= m_slotCount) {
        if (m_scroll != 0) {
            m_scroll--;
        }
        if (m_scroll + m_cursor >= m_slotCount) {
            int last = m_slotCount - m_scroll - 1;
            if (last >= 0) {
                m_cursor = last;
            } else {
                m_cursor = 0;
            }
        }
    }
}

// The number of the name that the cursor is on (-1: the line of the new name).
int muNameTask::getCurNameIndex() {
    int id = m_slots[m_scroll + m_cursor].m_nameNo;
    // -1 (new name) and -2 (end of the list) are not names; the test is one unsigned range check.
    int result = (u16)(id + 2) > 1 ? id : -1;
    if (result == -1) {
        return -1;
    }
    return result;
}

// Adds the line of a name that was just made, under the line of the new name.
void muNameTask::addNameList(int nameNo) {
    for (int i = m_slotCount - 1; i >= 1; i--) {
        m_slots[i + 1] = m_slots[i];
    }
    m_slots[1].m_nameNo = nameNo;
    m_slots[1].m_taken = false;
    m_slotCount++;
    if (m_slotCount > 5) {
        muNameSlot* slot = &m_slots[m_slotCount];
        if (slot[-1].m_nameNo != -2) {
            slot->m_nameNo = -2;
            m_slots[m_slotCount].m_taken = false;
            m_slotCount++;
        }
    }
}

void muNameTask::processDefault() {
    fn_800B9984(&m_controller);
    if (m_remoteConnectedPad >= 0) {
        gfPadStatus status;
        g_gfPadSystem->getSysPadStatus(m_remoteConnectedPad, &status);
        if (status.m_error != 0) {
            m_remoteConnectedPad = -1;
        }
    }
    if (m_stepPrev != m_step) {
        void (*init)(muNameTask*) = sStepFuncs[m_step].m_init;
        if (init != NULL) {
            init(this);
        }
        m_stepPrev = m_step;
    }
    int (*main)(muNameTask*) = sStepFuncs[m_step].m_main;
    if (main != NULL) {
        m_step = main(this);
    }
}

// Writes the lines of the list that are on the screen (5 lines, the color depends on whether the name is taken, the cursor is on it
// and whether a new name can still be made).
void muNameTask::dispUpdate(int cursor, int scroll) {
    const muNameSlot* slot = &m_slots[static_cast<u16>(scroll)];
    int i;
    int s = scroll;
    int count = m_slotCount;
    for (i = 0; i < 5; i++, slot++, s++) {
        if (s < count) {
            int nameNo = static_cast<u16>(slot->m_nameNo + 2) > 1 ? static_cast<int>(slot->m_nameNo) : -1;
            int colorKind;
            if (nameNo != -1) {
                if (!slot->m_taken) {
                    if (i != cursor) {
                        colorKind = 0;
                    } else {
                        colorKind = 1;
                    }
                } else {
                    if (i != cursor) {
                        colorKind = 5;
                    } else {
                        colorKind = 6;
                    }
                }
            } else if (g_GameGlobal->getNameCapacityRest() > 0) {
                if (i != cursor) {
                    colorKind = 2;
                } else {
                    colorKind = 3;
                }
            } else {
                colorKind = 4;
            }
            const u8* color = sNameColors[colorKind][m_kind];
            m_msg->setFontColor(i, color[0], color[1], color[2], 0xFF);
            if (nameNo == -1) {
                m_msg->printf(i, fn_800B96B0());
            } else {
                char name[0x20];
                g_GameGlobal->getName(nameNo, name);
                m_msg->printf(i, name);
            }
        } else {
            m_msg->printf(i, "");
        }
    }
}

// Shows the cursor and the arrows of the list.
void muNameTask::updateAll() {
    updateListView(this);
}

// Marks the line of a name as taken (another player has it). The result: 0 done, 1 there is no such line, 2 it was already taken.
int muNameTask::disableSelectName(int nameNo) {
    int i = 0;
    muNameSlot* slot = m_slots;
    int count = m_slotCount;
    for (; i < count; i++, slot++) {
        if (slot->m_nameNo != -1 && slot->m_nameNo != -2 && slot->m_nameNo == nameNo) {
            break;
        }
    }
    int idx = i < count ? i : -1;
    if (idx < 0) {
        return 1;
    }
    if (m_slots[idx].m_taken == 1) {
        return 2;
    }
    m_slots[idx].m_taken = true;
    dispUpdate(m_cursor, m_scroll);
    return 0;
}

// A word of the state of the controller of the menu: +0x8 the buttons that are held, +0xC the buttons that were just pressed and
// +0x10 the buttons that were pressed (with the repeat of the held directions).
static inline u32 ctrlWord(muNameTask* task, int offset) {
    return *reinterpret_cast<u32*>(reinterpret_cast<u8*>(&task->m_controller) + offset);
}


// The node animation of a model of the menu.
#define CHR_ANIM(obj) ((obj)->m_modelAnim->m_anmObjChrRes)

void muNameTask::mainStepAppearInit(muNameTask* task) {
    MuObject* window = task->m_objects[Obj_Window];
    window->setFrameNode(0.0f);
    CHR_ANIM(window)->SetUpdateRate(1.0f);
}

int muNameTask::mainStepAppearMain(muNameTask* task) {
    MuObject* window = task->m_objects[Obj_Window];
    if (CHR_ANIM(window)->GetFrame() >= 9.0f) {
        window->setFrameNode(9.0f);
        CHR_ANIM(window)->SetUpdateRate(0.0f);
        return Step_SelectName;
    }
    return task->m_step;
}

void muNameTask::mainStepSelectNameInit(muNameTask* task) {
    MuObject* window = task->m_objects[Obj_Window];
    window->setFrameNode(9.0f);
    CHR_ANIM(window)->SetUpdateRate(0.0f);
}

// The list of the names: A picks the name (the line of the new name opens the keyboard), B leaves, the directions move the cursor.
int muNameTask::mainStepSelectNameMain(muNameTask* task) {
    int count = 0;
    count = count + task->m_slotCount;
    bool moved = false;
    bool scrolled = false;
    gfPadStatus pad;
    pad = g_gfPadSystem->getSysPadStatus(task->m_padNo);
    u32 ctrlBits = ctrlWord(task, 0x10);
    u32 pressed = pad.m_buttonsPressedThisFrame.bits;
    if ((pressed & GF_PAD_BUTTON_BIT_B) != 0) {
        task->m_resultKind = Result_Cancelled;
        task->m_resultNameNo = 0;
        return Step_Leave;
    }
    if (task->m_remote != NULL && (pressed & (0x00800000 | GF_PAD_BUTTON_BIT_START)) != 0) {
        if (g_GameGlobal->getNumName() <= 0) {
            task->m_remoteNameNo = -1;
        } else {
            const muNameSlot* use = &task->m_slots[task->m_scroll + task->m_cursor];
            if (task->m_slots[task->m_scroll + task->m_cursor].m_nameNo == -1) {
                use = &task->m_slots[task->m_scroll + task->m_cursor] + 1;
            } else if (task->m_slots[task->m_scroll + task->m_cursor].m_nameNo == -2) {
                use = &task->m_slots[task->m_scroll + task->m_cursor] - 1;
            }
            task->m_remoteNameNo = use->m_nameNo;
        }
        return Step_RemoteSimpleSync;
    }
    u32 decide = task->m_remote != NULL ? GF_PAD_BUTTON_BIT_A : GF_PAD_BUTTON_BIT_A | GF_PAD_BUTTON_BIT_START;
    if ((pressed & decide) != 0) {
        const muNameSlot* slot = &task->m_slots[task->m_scroll + task->m_cursor];
        if (slot->m_taken) {
            playSE(3);
        } else {
            task->m_playerNo = muMenuController::getAButtonPushedControllerID();
            int id = slot->m_nameNo;
            int nameNo = static_cast<u16>(id + 2) > 1 ? id : -1;
            if (nameNo == -1) {
                if (g_GameGlobal->getNameCapacityRest() <= 0) {
                    playSE(3);
                    return Step_NameFull;
                }
                playSE(1);
                return Step_NameEntry;
            }
            playSE(1);
            task->m_resultNameNo = nameNo;
            task->m_resultKind = Result_Chosen;
        }
    }
    if ((ctrlBits & GF_PAD_BUTTON_BIT_DPAD_UP) != 0) {
        if (task->m_cursor != 0) {
            task->m_cursor--;
            moved = true;
        } else if (task->m_scroll != 0) {
            task->m_scroll--;
            scrolled = true;
        }
    }
    if ((ctrlBits & GF_PAD_BUTTON_BIT_DPAD_DOWN) != 0) {
        if (task->m_scroll + task->m_cursor < count - 1) {
            if (task->m_cursor < 4) {
                task->m_cursor++;
                moved = true;
            } else if (task->m_scroll < count - 5) {
                task->m_scroll++;
                scrolled = true;
            }
        }
    }
    if (moved || scrolled) {
        task->updateAll();
        playSE(0);
    }
    return task->m_step;
}

// The notice that the list is full is shown for 30 frames.
void muNameTask::mainStepNameFullInit(muNameTask* task) {
    ATTACH_TO_SCENE(task, scnObjOf(task->m_objects[Obj_Unk3]));
    task->m_nameFullTimer = 30;
}

int muNameTask::mainStepNameFullMain(muNameTask* task) {
    if (--task->m_nameFullTimer > 0) {
        return task->m_step;
    }
    DETACH_FROM_SCENE(task, scnObjOf(task->m_objects[Obj_Unk3]));
    return Step_SelectName;
}

void muNameTask::mainStepLeaveInit(muNameTask* task) {
    MuObject* window = task->m_objects[Obj_Window];
    window->setFrameNode(10.0f);
    CHR_ANIM(window)->SetUpdateRate(1.0f);
}

int muNameTask::mainStepLeaveMain(muNameTask* task) {
    MuObject* window = task->m_objects[Obj_Window];
    if (CHR_ANIM(window)->GetFrame() >= 19.0f) {
        window->setFrameNode(19.0f);
        CHR_ANIM(window)->SetUpdateRate(0.0f);
        task->m_resultKind = Result_Closed;
        task->m_resultNameNo = 0;
        return Step_None;
    }
    return task->m_step;
}

// Opens the keyboard (the window of the list goes away unless the menu is the one of the events).
void muNameTask::mainStepNameEntryInit(muNameTask* task) {
    if (task->m_kind != Kind_Event) {
        MuObject* window = task->m_objects[Obj_Window];
        window->setFrameNode(20.0f);
        CHR_ANIM(window)->SetUpdateRate(1.0f);
    }
    ATTACH_TO_SCENE(task, scnObjOf(task->m_scnMdls[1]));
    MuObject* nameWindow = task->m_objects[Obj_NameWindow];
    nameWindow->setFrameNode(0.0f);
    CHR_ANIM(nameWindow)->SetUpdateRate(1.0f);
    task->m_entry.m_padNo = task->m_playerNo;
    task->m_entry.open(NULL, NULL, 5);
    playSE(5);
}

// The keyboard: when the name is decided and nobody has it, it is made and added to the list.
int muNameTask::mainStepNameEntryMain(muNameTask* task) {
    int next = task->m_step;
    bool allowRandom = true;
    if (task->m_kind != Kind_Event) {
        MuObject* window = task->m_objects[Obj_Window];
        if (CHR_ANIM(window)->GetUpdateRate() > 0.0f) {
            float endFrame = 24.0f;
            if (CHR_ANIM(window)->GetFrame() >= endFrame) {
                window->setFrameNode(endFrame);
                CHR_ANIM(window)->SetUpdateRate(0.0f);
            }
        }
    }
    MuObject* nameWindow = task->m_objects[Obj_NameWindow];
    if (CHR_ANIM(nameWindow)->GetUpdateRate() > 0.0f) {
        float endFrame = 4.0f;
        if (CHR_ANIM(nameWindow)->GetFrame() >= endFrame) {
            nameWindow->setFrameNode(endFrame);
            CHR_ANIM(nameWindow)->SetUpdateRate(1.0f);
        }
    }
    gfPadStatus pad;
    pad = g_gfPadSystem->getSysPadStatus(task->m_padNo);
    pad.m_buttonsCurrentFrame2.bits = ctrlWord(task, 0x8);
    pad.m_buttonsPressedThisFrame.bits = ctrlWord(task, 0xC);
    pad.m_buttonsPressedThisFrame2.bits = ctrlWord(task, 0x10);
    char name[0x1c];
    if (task->m_kind == Kind_Event) {
        allowRandom = false;
    }
    int result = task->m_entry.main(&pad, name, allowRandom, true);
    switch (result) {
    case MuSelctChrNameEntry::Result_Decided: {
        if (g_GameGlobal->getNameNum(name) >= 0 || !MuSelctChrNameEntry::isNameValid(name) || g_GameGlobal->getNameCapacityRest() <= 0) {
            playSE(3);
        } else {
            int color = muMenuController::getAButtonPushedControllerID();
            if (color == -1) {
                color = 0;
            }
            wchar_t wide[6];
            Message::utf8to16(wide, name);
            GameGlobal* global = g_GameGlobal;
            result = global->getNumName();
            global->setName(result, wide, color);
            task->addNameList(result);
            task->m_playerNo = muMenuController::getAButtonPushedControllerID();
            task->updateAll();
            task->m_resultNameNo = result;
            task->m_resultKind = Result_NewName;
            next = Step_NameEntryLeave;
        }
        break;
    }
    case MuSelctChrNameEntry::Result_Cancelled:
        next = Step_NameEntryLeave;
        break;
    case MuSelctChrNameEntry::Result_Editing:
        break;
    default:
        break;
    }
    return next;
}

void muNameTask::mainStepNameEntryLeaveInit(muNameTask* task) {
    if (task->m_kind != Kind_Event) {
        MuObject* window = task->m_objects[Obj_Window];
        window->setFrameNode(25.0f);
        CHR_ANIM(window)->SetUpdateRate(1.0f);
    }
    MuObject* nameWindow = task->m_objects[Obj_NameWindow];
    nameWindow->setFrameNode(5.0f);
    CHR_ANIM(nameWindow)->SetUpdateRate(1.0f);
    playSE(6);
}

// HYPOTHESIS: the end frames of the animations of the windows (29: the list window, 19: the list window when it leaves, 9: the
// name window) are a constant table with three more words (8, 4, 0) that nothing reads. Only the first frame is read from the
// table (the other two places use their own constants), but the table keeps all six words in the .rodata of this unit.
static const struct {
    float m_endFrames[3];
    int m_unk[3];
} sWindowEndFrames = {{29.0f, 19.0f, 9.0f}, {8, 4, 0}};

int muNameTask::mainStepNameEntryLeaveMain(muNameTask* task) {
    MuObject* window;
    bool windowDone = true;
    bool nameWindowDone = true;
    if (task->m_kind != Kind_Event) {
        window = task->m_objects[Obj_Window];
        if (CHR_ANIM(window)->GetUpdateRate() > 0.0f) {
            float endFrame = sWindowEndFrames.m_endFrames[0];
            if (CHR_ANIM(window)->GetFrame() >= endFrame) {
                window->setFrameNode(endFrame);
                CHR_ANIM(window)->SetUpdateRate(0.0f);
            } else {
                windowDone = false;
            }
        }
    }
    MuObject* nameWindow = task->m_objects[Obj_NameWindow];
    if (CHR_ANIM(nameWindow)->GetUpdateRate() > 0.0f) {
        float endFrame = 9.0f;
        if (CHR_ANIM(nameWindow)->GetFrame() >= endFrame) {
            nameWindow->setFrameNode(endFrame);
            CHR_ANIM(nameWindow)->SetUpdateRate(1.0f);
        } else {
            nameWindowDone = false;
        }
    }
    if (windowDone && nameWindowDone) {
        task->m_entry.close();
        DETACH_FROM_SCENE(task, scnObjOf(task->m_scnMdls[1]));
        return Step_SelectName;
    }
    return task->m_step;
}

// The window of the list goes away so that the menu that opened this one can show something else on the screen.
void muNameTask::mainStepAvoidListInit(muNameTask* task) {
    if (task->m_kind != Kind_Event) {
        MuObject* window = task->m_objects[Obj_Window];
        window->setFrameNode(20.0f);
        CHR_ANIM(window)->SetUpdateRate(1.0f);
    }
}

int muNameTask::mainStepAvoidListMain(muNameTask* task) {
    if (task->m_kind != Kind_Event) {
        MuObject* window = task->m_objects[Obj_Window];
        if (CHR_ANIM(window)->GetUpdateRate() > 0.0f) {
            float endFrame = 24.0f;
            if (CHR_ANIM(window)->GetFrame() >= endFrame) {
                window->setFrameNode(endFrame);
                CHR_ANIM(window)->SetUpdateRate(0.0f);
            }
        }
    }
    return task->m_step;
}

void muNameTask::mainStepBackAvoidListInit(muNameTask* task) {
    if (task->m_kind != Kind_Event) {
        MuObject* window = task->m_objects[Obj_Window];
        window->setFrameNode(25.0f);
        CHR_ANIM(window)->SetUpdateRate(1.0f);
    }
}

int muNameTask::mainStepBackAvoidListMain(muNameTask* task) {
    MuObject* window;
    bool done = true;
    if (task->m_kind != Kind_Event) {
        window = task->m_objects[Obj_Window];
        if (CHR_ANIM(window)->GetUpdateRate() > 0.0f) {
            float endFrame = sWindowEndFrames.m_endFrames[0];
            if (CHR_ANIM(window)->GetFrame() >= endFrame) {
                window->setFrameNode(endFrame);
                CHR_ANIM(window)->SetUpdateRate(0.0f);
            } else {
                done = false;
            }
        }
    }
    if (done) {
        task->m_resultKind = Result_ListShown;
        task->m_resultNameNo = 0;
        return Step_SelectName;
    }
    return task->m_step;
}

bool muCbNameRemoteReturn::returnStatus() const {
    return m_canReturn;
}



