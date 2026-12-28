#define MU_NAME_CPP

// TODO(link): the third translation unit of the naming screen (see mu_select_character_name_entry.cpp). The .rodata links
// byte-identical. Not exact yet, and it cannot link yet: the original's string pool starts with "pos04", "pos05" and then the empty
// string, before "pos%02d", and ours has the empty string first (the first function that prints "" is mainStepRemoteMenuAppearInit,
// which is why its offsets into the pool differ). Moving "pos04"/"pos05" into static or static inline helpers defined earlier, an
// unused default argument or an unused table did not change the order: MWCC creates the literals in the order the code of the
// function references them. mainStepRemoteMenuAppearInit also keeps `readOk` and the loop pointers in other saved registers.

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


// The magic string that marks the data of the game on a Wii Remote, the random names and the names that cannot be used.
extern char* g_muNameRemoteMagic;

// Whether the number of letters is counted in letters and not in bytes.
static inline int msgLen(const char* text) {
    return msTagProcessor::strlenUtf8(text, 0x7FFF);
}

static inline void playSE(int id) {
    g_sndSystem->playSE(static_cast<SndID>(id), -1, 0, 0, -1);
}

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

static inline u32 ctrlWord(muNameTask* task, int offset) {
    return *reinterpret_cast<u32*>(reinterpret_cast<u8*>(&task->m_controller) + offset);
}


// The node animation of a model of the menu.
#define CHR_ANIM(obj) ((obj)->m_modelAnim->m_anmObjChrRes)

// The models of the part of the Wii Remote.
static const muNameModel sRemoteModels[5] = {
    {"MenRemote0000_TopN", 0xC, 0xC, 8},
    {"MenRemote0001_TopN", 0xD, 0x10, 0xA},
    {"MenRemote0002_TopN", 0x10, 0x10, 0xB},
    {"MenRemote0003_TopN", 0x11, 0x11, 9},
    {"MenRemote0003_TopN", 0x12, 0x12, 9},
};

// The models of the part of the Wii Remote: a window with a text, three buttons and a cursor.
// MATCH-ONLY: the function is not inlined into create, as in the original.
#pragma dont_inline on
void muNameTask::createRemoteModel(nw4r::g3d::ResFile* resFile, int priority) {
    MEMAllocator* allocator = gfHeapManager::getMEMAllocator(Heaps::MenuInstance);
    createObjResFile(sRemoteModels, 5, resFile, true, priority);
    m_scnMdls[2] = reinterpret_cast<nw4r::g3d::ScnMdl*>(
        Construct__Q34nw4r3g3d12ScnMdlExpandFP12MEMAllocatorPUliPQ34nw4r3g3d6ScnMdl(allocator, 0, 7, m_objects[Obj_RemoteWindow]->m_sceneModel));
    m_objects[Obj_RemoteWindow]->changeAnimN(5, 2, false, false);
    m_objects[Obj_RemoteIcon]->setFrameVisible(0.0f);
    m_objects[Obj_RemoteItem0]->setFrameVisible(1.0f);
    m_objects[Obj_RemoteItem1]->setFrameVisible(3.0f);
    m_objects[Obj_RemoteItem2]->setFrameVisible(2.0f);
}
#pragma dont_inline reset

// Writes a text that is made of two texts of the file of texts around a name.
void muNameTask::printBaseNameHelp(int msgIndexA, const u16* name, int msgIndexB, bool shown) {
    char text[0x100];
    char nameUtf8[0x18];
    char* part;
    u32 partLen;
    int size = writeTagClear__7MessageFPc(text);
    Message::getPrintIndexData(m_msgData, msgIndexA, &part, &partLen);
    memcpy(text + size, part, partLen);
    size += partLen;
    Message::utf16to8(nameUtf8, reinterpret_cast<const wchar_t*>(name));
    int nameLen = strlen(nameUtf8);
    memcpy(text + size, nameUtf8, nameLen);
    size += nameLen;
    Message::getPrintIndexData(m_msgData, msgIndexB, &part, &partLen);
    memcpy(text + size, part, partLen);
    size += partLen;
    text[size] = 0;
    m_msg->printData(6, text, size);
    float vis = shown ? 1.0f : 0.0f;
    m_objects[Obj_RemoteWindow]->setFrameVisible(vis);
}

// Shows which button of the menu of the Wii Remote is selected (the buttons that cannot be used look different).
void muNameTask::dispRemoteCursor(int selected) {
    int disabled[3];
    int* p = disabled;
    for (int i = 0; i < 3; i++) {
        *p++ = !m_remoteFlags[i];
    }
    for (int i = 0; i < 3; i++) {
        // HYPOTHESIS: sRemoteModels places the three MenRemote0001_TopN buttons at indices 13..15 (Obj_RemoteIcon + i).
        m_objects[Obj_RemoteIcon + i]->changeAnimN(i == selected ? 2 : disabled[i], 0x11, true, false);
    }
}

// Saves the name that was read from the Wii Remote in the record of the game. The result is the number of the name, -1 when
// there already is a name with that text (and overwrite is not set) and -2 when there is no room.
#pragma dont_inline on
int muNameTask::registRimoName(const u16* name, bool flag, const u8* data, bool overwrite) {
    char nameUtf8[0x18];
    Message::utf16to8(nameUtf8, reinterpret_cast<const wchar_t*>(name));
    GameGlobal* global = g_GameGlobal;
    int found = global->getNameNum(nameUtf8);
    if (!overwrite && found >= 0) {
        return -1;
    }
    int index = found;
    if (found < 0) {
        index = global->getNumName();
    }
    if (index >= 0x78) {
        return -2;
    }
    if (found < 0) {
        global->setName(index, reinterpret_cast<const wchar_t*>(name), 0);
    }
    setNameRumbleSwitch__10GameGlobalFiUc(global, index, flag);
    global->setButtonConfig(static_cast<u8>(index), reinterpret_cast<const ipButtonConfig*>(data));
    if (found < 0) {
        addNameList(static_cast<s16>(index));
    }
    updateAll();
    return index;
}
#pragma dont_inline reset

// Sound of the Wii Remote that starts to connect: the pads that are asked for the Wii Remote are the ones before the first Wii Remote.
void muNameTask::mainStepRemoteSimpleSyncInit(muNameTask* task) {
    MuObject* window = task->m_objects[Obj_RemoteWindow];
    playSE(0x22);
    task->m_scnGroup->Insert(task->m_scnGroup->sceneItemsCount, scnObjOf(task->m_scnMdls[2]));
    window->changeAnimN(0, 0x11, true, false);
    task->m_msg->printIndex(6, 0, task->m_msgData);
    task->m_objects[Obj_RemoteWindow]->setFrameVisible(0.0f);
    g_gfPadSystem->disconectWiiControler();
    task->m_remotePadNo = 4;
    task->m_remoteConnectedPad = -1;
    task->m_timer = 5;
}

// Waits for a Wii Remote to connect (the player can give up with the buttons of the system pad).
int muNameTask::mainStepRemoteSimpleSyncMain(muNameTask* task) {
    bool done = false;
    if (task->m_timer > 0) {
        if (--task->m_timer == 0) {
            fn_8002B504(g_gfPadSystem);
        }
        return task->m_step;
    }
    int channel = 0;
    do {
        u32 type;
        if (WPADProbe(channel, &type) == 0) {
            break;
        }
        channel++;
    } while (channel < 4);
    if (channel >= 4) {
        gfPadStatus pad;
        pad = g_gfPadSystem->getSysPadStatus(GF_PAD_SYSTEM_GET_ALL_PADS);
        if ((pad.m_buttonsPressedThisFrame.bits & GF_PAD_BUTTON_BIT_START) != 0 || (pad.m_buttonsPressedThisFrame.bits & GF_PAD_BUTTON_BIT_B) != 0) {
            playSE(2);
            done = true;
        }
    } else {
        task->m_remotePadNo = channel;
        done = true;
        task->m_remote->m_pad = channel;
    }
    if (done) {
        return Step_RemoteSimpleSyncStop;
    }
    return task->m_step;
}

void muNameTask::mainStepRemoteSimpleSyncStopInit(muNameTask* task) {
    g_gfPadSystem->startSimpleSync();
}

int muNameTask::mainStepRemoteSimpleSyncStopMain(muNameTask* task) {
    if (!g_gfPadSystem->m_flags34.f6) { // the simple sync callback has not fired yet
        return task->m_step;
    }
    if (task->m_remotePadNo >= 4) {
        detachRemoteModels(task);
        return Step_SelectName;
    }
    task->m_stepAfter = Step_RemoteRead;
    return Step_DisableHomeButton;
}

void muNameTask::mainStepDisableHomeButtonInit(muNameTask* task) {
}

// Waits until the home button is disabled.
int muNameTask::mainStepDisableHomeButtonMain(muNameTask* task) {
    if (g_gfHomeMenu->setBan(1, 3)) {
        return task->m_stepAfter;
    }
    return task->m_step;
}

// Reads the name that the Wii Remote keeps; the game cannot be left while that is going on.
void muNameTask::mainStepRemoteReadInit(muNameTask* task) {
    task->m_msg->printIndex(6, 8, task->m_msgData);
    task->m_returnCallback.m_canReturn = false;
    task->m_remote->read();
}

int muNameTask::mainStepRemoteReadMain(muNameTask* task) {
    int result = task->m_remote->m_result;
    if (result == 1) {
        return task->m_step;
    }
    task->m_returnCallback.m_canReturn = true;
    task->m_remoteResult = result;
    if (result != 0) {
        task->m_remoteFlags[1] = true;
        task->m_remoteFlags[0] = false;
    } else {
        struct RemoteReadPacket {
            muNameRemoteData data;
            u32 sum;
        };
        *reinterpret_cast<RemoteReadPacket*>(&task->m_remoteData) = *reinterpret_cast<const RemoteReadPacket*>(task->m_remote->m_readBuf);
        task->m_remoteFlags[0] = true;
        task->m_remoteFlags[1] = true;
    }
    task->m_remoteFlags[2] = true;
    if (task->m_kind == Kind_TrnRule) {
        task->m_remoteFlags[1] = false;
    }
    if (g_GameGlobal->getNumName() <= 0) {
        task->m_remoteFlags[1] = false;
    }
    if (result == 2) {
        task->m_errorMsgId = 0xC;
        return Step_RemoteReadError;
    }
    if (result == 5) {
        task->m_errorMsgId = 0xD;
        return Step_RemoteReadError;
    }
    if (!task->m_remoteFlags[1] && !task->m_remoteFlags[0]) {
        return Step_RemoteNoName;
    }
    return Step_RemoteMenuAppear;
}

// Opens a notice window (kind: 0 one button, 1 yes and no).
static muNoticeWndTask* openNoticeWnd(muNameTask* task, int kind, int msgId) {
    return fn_800BEEB8(kind, task->m_msgData, msgId, task->m_wndResFile, task->m_scnGroup, task->m_priority + 0xC, 0, Heaps::MenuInstance,
                       Heaps::MenuResource, 0, 0, 0xF0);
}

// What the player answered to the window of the notice: 0 nothing yet, 1 the first button, 2 the other; the window is closed.
static int takeNoticeAnswer(muNameTask* task) {
    int answer;
    if (task->m_wnd->m_step != 3) {
        answer = 0;
    } else {
        answer = 2;
        if (task->m_wnd->m_selected != 0) {
            answer = 1;
        }
        task->m_wnd->exit();
        task->m_wnd = NULL;
    }
    return answer;
}

void muNameTask::mainStepRemoteReadErrorInit(muNameTask* task) {
    task->m_wnd = openNoticeWnd(task, 0, task->m_errorMsgId);
}

int muNameTask::mainStepRemoteReadErrorMain(muNameTask* task) {
    if (takeNoticeAnswer(task) == 0) {
        return task->m_step;
    }
    if (!task->m_remoteFlags[1] && !task->m_remoteFlags[0]) {
        return Step_RemoteNoName;
    }
    return Step_RemoteMenuAppear;
}

void muNameTask::mainStepRemoteNoNameInit(muNameTask* task) {
    task->m_msg->printIndex(6, 0xB, task->m_msgData);
    task->m_objects[Obj_RemoteWindow]->setFrameVisible(1.0f);
    task->m_timer = 30;
}

// Tells that the Wii Remote has no name; the player can go back after half a second.
int muNameTask::mainStepRemoteNoNameMain(muNameTask* task) {
    gfPadStatus pad = getAllSysPadStatus();
    if (--task->m_timer >= 0) {
        return task->m_step;
    }
    if ((pad.m_buttonsPressedThisFrame.bits & (GF_PAD_BUTTON_BIT_A | GF_PAD_BUTTON_BIT_START)) == 0) {
        return task->m_step;
    }
    playSE(1);
    g_gfHomeMenu->setBan(0, 3);
    detachRemoteModels(task);
    return Step_SelectName;
}

// The text and the place of the three buttons of the menu of the Wii Remote.
static const u8 sRemoteItems[3][2] = {{0x0F, 0x00}, {0x10, 0x01}, {0x11, 0x03}};

// The colors of the text of the buttons of the menu of the Wii Remote: a button that cannot be used, and one that can.
static const u8 sRemoteItemColors[2][4] = {{0xC5, 0xC5, 0xC5, 0xFF}, {0x00, 0x00, 0x00, 0xFF}};

// Shows the menu of the Wii Remote: the name that is on the Wii Remote, the name that the player picked in the game and the
// three buttons (restore, store, close).
void muNameTask::mainStepRemoteMenuAppearInit(muNameTask* task) {
    nw4r::g3d::ScnMdl* models = task->m_scnMdls[2];
    task->m_msg->printf(6, "");
    bool readOk = task->m_remoteResult == 0;
    MuObject* remoteName = task->m_objects[Obj_RemoteCursor];
    nw4r::g3d::ScnMdl* models2 = task->m_scnMdls[2];
    reinterpret_cast<nw4r::g3d::ScnGroup*>(models2)->Remove(scnObjOf(remoteName));
    if (readOk) {
        char name[0x15];
        Message::utf16to8(name, reinterpret_cast<const wchar_t*>(task->m_remoteData.m_name));
        task->m_msg->printf(10, name);
        PushBack__Q34nw4r3g3d12ScnMdlExpandFPQ34nw4r3g3d6ScnObjPCc(models2, remoteName->m_sceneModel, "pos04");
    }
    if (task->m_remoteFlags[0]) {
        task->m_remoteMenuSel = 0;
    } else if (task->m_remoteFlags[1]) {
        task->m_remoteMenuSel = 1;
    } else {
        task->m_remoteMenuSel = 2;
    }
    if (task->m_remoteMenuSel == 0 || task->m_remoteNameNo < 0) {
        reinterpret_cast<nw4r::g3d::ScnGroup*>(task->m_scnMdls[2])->Remove(scnObjOf(task->m_objects[Obj_RemoteLine]));
    } else {
        wchar_t wide[6];
        g_GameGlobal->getNameUTF16(task->m_remoteNameNo, wide);
        MuObject* line = task->m_objects[Obj_RemoteLine];
        nw4r::g3d::ScnGroup* group = reinterpret_cast<nw4r::g3d::ScnGroup*>(task->m_scnMdls[2]);
        group->Remove(scnObjOf(line));
        PushBack__Q34nw4r3g3d12ScnMdlExpandFPQ34nw4r3g3d6ScnObjPCc(group, line->m_sceneModel, "pos05");
        char name[0x15];
        Message::utf16to8(name, wide);
        task->m_msg->printf(11, name);
    }
    for (int i = 0; i < 3; i++) {
        int objIdx = Obj_RemoteIcon + i;
        char posName[8];
        sprintf(posName, "pos%02d", sRemoteItems[i][1]);
        MuObject*& obj = task->m_objects[objIdx];
        // HYPOTHESIS: sRemoteModels places the three MenRemote0001_TopN buttons at indices 13..15 (Obj_RemoteIcon + i).
        PushBack__Q34nw4r3g3d12ScnMdlExpandFPQ34nw4r3g3d6ScnObjPCc(models, obj->m_sceneModel, posName);
        obj->changeAnimN(!task->m_remoteFlags[i], 0x11, false, false);
        const u8* color = sRemoteItemColors[task->m_remoteFlags[i] != 0];
        int msgIdx = 7 + i;
        task->m_msg->setFontColor(msgIdx, color[0], color[1], color[2], 0xFF);
        task->m_msg->printIndex(msgIdx, sRemoteItems[i][0], task->m_msgData);
    }
    task->m_objects[Obj_RemoteWindow]->changeAnimN(1, 0x11, true, false);
    task->m_remoteConnectedPad = task->m_remotePadNo + 4;
    playSE(0x23);
    g_sndSystem->playSERem(task->m_remotePadNo, static_cast<SndID>(1), -1, 0);
}

int muNameTask::mainStepRemoteMenuAppearMain(muNameTask* task) {
    if (task->m_objects[Obj_RemoteWindow]->isNodeAnimFinished()) {
        return Step_RemoteMenu;
    }
    return task->m_step;
}

// HYPOTHESIS: the frame of the open menu window (10) is the first word of a constant table with three more words (255, 20, 5)
// that nothing reads; the table keeps all four words in the .rodata of this unit.
static const struct {
    float m_openFrame;
    int m_unk[3];
} sRemoteMenuWindow = {10.0f, {255, 20, 5}};

void muNameTask::mainStepRemoteMenuInit(muNameTask* task) {
    MuObject* window = task->m_objects[Obj_RemoteWindow];
    window->changeAnimN(1, 0x11, false, false);
    window->setFrameNode(sRemoteMenuWindow.m_openFrame);
    window->setFrameMatCol(sRemoteMenuWindow.m_openFrame);
    task->dispRemoteCursor(task->m_remoteMenuSel);
    task->m_msg->printf(6, "");
}

// The menu of the Wii Remote: up and down move the cursor over the buttons that can be used, A picks one and B closes the menu.
int muNameTask::mainStepRemoteMenuMain(muNameTask* task) {
    if (task->m_remoteConnectedPad < 0) {
        return Step_RemoteDisconnect;
    }
    u32 ctrlBits = ctrlWord(task, 0x10);
    int selected = task->m_remoteMenuSel;
    if ((ctrlBits & GF_PAD_BUTTON_BIT_DPAD_UP) != 0) {
        int i;
        for (i = selected - 1; i >= 0; i--) {
            if (task->m_remoteFlags[i]) {
                break;
            }
        }
        if (i >= 0) {
            selected = i;
        }
    }
    if ((ctrlBits & GF_PAD_BUTTON_BIT_DPAD_DOWN) != 0) {
        int i;
        for (i = selected + 1; i < 3; i++) {
            if (task->m_remoteFlags[i]) {
                break;
            }
        }
        if (i < 3) {
            selected = i;
        }
    }
    if (selected != static_cast<const muNameTask*>(task)->m_remoteMenuSel) {
        playSE(0);
        task->m_remoteMenuSel = selected;
        task->dispRemoteCursor(selected);
        if (selected == 0 || task->m_remoteNameNo < 0) {
            reinterpret_cast<nw4r::g3d::ScnGroup*>(task->m_scnMdls[2])->Remove(scnObjOf(task->m_objects[Obj_RemoteLine]));
        } else {
            wchar_t wide[6];
            g_GameGlobal->getNameUTF16(task->m_remoteNameNo, wide);
            nw4r::g3d::ScnGroup* group = reinterpret_cast<nw4r::g3d::ScnGroup*>(task->m_scnMdls[2]);
            MuObject* line = task->m_objects[Obj_RemoteLine];
            group->Remove(scnObjOf(line));
            PushBack__Q34nw4r3g3d12ScnMdlExpandFPQ34nw4r3g3d6ScnObjPCc(group, line->m_sceneModel, "pos05");
            char name[0x15];
            Message::utf16to8(name, wide);
            task->m_msg->printf(11, name);
        }
    }
    gfPadStatus pad;
    pad = g_gfPadSystem->getSysPadStatus(GF_PAD_SYSTEM_GET_ALL_PADS);
    u32 pressed = pad.m_buttonsPressedThisFrame.bits;
    if ((pressed & (GF_PAD_BUTTON_BIT_A | GF_PAD_BUTTON_BIT_START)) != 0) {
        switch (selected) {
        case 0: {
            playSE(1);
            switch (task->registRimoName(task->m_remoteData.m_name, task->m_remoteData.m_flag == 1, task->m_remoteData.m_data, false)) {
            case -1:
                return Step_RemoteRestoreOverwriteConfirm;
            case -2:
                return Step_RemoteNoNameCapacity;
            default:
                return Step_RemoteRestoreComplete;
            }
        }
        case 1:
            playSE(1);
            if (task->m_remoteResult == 0 || task->m_remoteResult == 3) {
                return Step_RemoteStoreOverwriteConfirm;
            }
            task->m_stepAfter = Step_RemoteStoreWrite;
            return Step_DisableHomeButton;
        case 2:
            g_gfHomeMenu->setBan(0, 3);
            detachRemoteModels(task);
            playSE(2);
            return Step_SelectName;
        }
    }
    if ((pressed & GF_PAD_BUTTON_BIT_B) != 0) {
        g_gfHomeMenu->setBan(0, 3);
        detachRemoteModels(task);
        playSE(2);
        return Step_SelectName;
    }
    return task->m_step;
}

// The notice that there is no room for another name.
void muNameTask::mainStepRemoteNoNameCapacityInit(muNameTask* task) {
    task->m_wnd = openNoticeWnd(task, 0, 7);
}

int muNameTask::mainStepRemoteNoNameCapacityMain(muNameTask* task) {
    if (task->m_remoteConnectedPad < 0) {
        return Step_RemoteDisconnect;
    }
    if (takeNoticeAnswer(task) == 0) {
        return task->m_step;
    }
    return Step_RemoteMenu;
}

// Asks whether the name that is in the game with the same text can be overwritten.
void muNameTask::mainStepRemoteRestoreOverwriteConfirmInit(muNameTask* task) {
    task->m_wnd = openNoticeWnd(task, 1, 6);
}

int muNameTask::mainStepRemoteRestoreOverwriteConfirmMain(muNameTask* task) {
    if (task->m_remoteConnectedPad < 0) {
        return Step_RemoteDisconnect;
    }
    int answer = takeNoticeAnswer(task);
    if (answer == 0) {
        return task->m_step;
    }
    if (answer == 1) {
        task->registRimoName(task->m_remoteData.m_name, task->m_remoteData.m_flag == 1, task->m_remoteData.m_data, true);
        return Step_RemoteRestoreComplete;
    }
    return Step_RemoteMenu;
}

// Tells that the name of the Wii Remote is now in the game.
void muNameTask::mainStepRemoteRestoreCompleteInit(muNameTask* task) {
    nw4r::g3d::ScnGroup* models2 = reinterpret_cast<nw4r::g3d::ScnGroup*>(task->m_scnMdls[2]);
    MuObject* item2 = task->m_objects[Obj_RemoteItem2];
    playSE(0x27);
    task->printBaseNameHelp(9, task->m_remoteData.m_name, 10, true);
    task->m_timer = 30;
    {
        nw4r::g3d::ScnGroup* models = reinterpret_cast<nw4r::g3d::ScnGroup*>(task->m_scnMdls[2]);
        MuObject* line = task->m_objects[Obj_RemoteLine];
        models->Remove(scnObjOf(line));
        PushBack__Q34nw4r3g3d12ScnMdlExpandFPQ34nw4r3g3d6ScnObjPCc(models, line->m_sceneModel, "pos05");
    }
    char name[0x20];
    Message::utf16to8(name, reinterpret_cast<const wchar_t*>(task->m_remoteData.m_name));
    task->m_msg->printf(11, name);
    task->m_objects[Obj_RemoteWindow]->changeAnimN(2, 0x11, false, false);
    models2->Remove(scnObjOf(item2));
    PushBack__Q34nw4r3g3d12ScnMdlExpandFPQ34nw4r3g3d6ScnObjPCc(models2, item2->m_sceneModel, "pos05");
}

// Waits half a second and then for a button.
int muNameTask::mainStepRemoteRestoreCompleteMain(muNameTask* task) {
    gfPadStatus pad = getAllSysPadStatus();
    if (--task->m_timer >= 0) {
        return task->m_step;
    }
    if ((pad.m_buttonsPressedThisFrame.bits & (GF_PAD_BUTTON_BIT_A | GF_PAD_BUTTON_BIT_START)) == 0) {
        return task->m_step;
    }
    playSE(1);
    g_gfHomeMenu->setBan(0, 3);
    detachRemoteModels(task);
    return Step_SelectName;
}

// Asks whether the name on the Wii Remote can be overwritten (when it has one).
void muNameTask::mainStepRemoteStoreOverwriteConfirmInit(muNameTask* task) {
    task->m_wnd = openNoticeWnd(task, 1, task->m_remoteResult == 0 ? 1 : 2);
}

int muNameTask::mainStepRemoteStoreOverwriteConfirmMain(muNameTask* task) {
    if (task->m_remoteConnectedPad < 0) {
        return Step_RemoteDisconnect;
    }
    int answer = takeNoticeAnswer(task);
    if (answer == 0) {
        return task->m_step;
    }
    if (answer == 1) {
        task->m_stepAfter = Step_RemoteStoreWrite;
        return Step_DisableHomeButton;
    }
    return Step_RemoteMenu;
}

// Writes the name that the player picked to the Wii Remote.
void muNameTask::mainStepRemoteStoreWriteInit(muNameTask* task) {
    GameGlobal* global = g_GameGlobal;
    task->m_msg->printIndex(6, 3, task->m_msgData);
    task->m_objects[Obj_RemoteWindow]->setFrameVisible(0.0f);
    muNameRemoteData data;
    memset(&data, 0, sizeof(data));
    global->getNameUTF16(task->m_remoteNameNo, reinterpret_cast<wchar_t*>(data.m_name));
    data.m_flag = global->getNameRumbleSwitch(task->m_remoteNameNo);
    *reinterpret_cast<ipButtonConfig*>(data.m_data) = *global->getButtonConfig(static_cast<u8>(task->m_remoteNameNo));
    task->m_returnCallback.m_canReturn = false;
    task->m_remote->write(&data);
    task->m_objects[Obj_RemoteWindow]->changeAnimN(3, 0x11, true, false);
}

int muNameTask::mainStepRemoteStoreWriteMain(muNameTask* task) {
    int result = task->m_remote->m_result;
    if (result == 1) {
        return task->m_step;
    }
    task->m_returnCallback.m_canReturn = true;
    int next = Step_RemoteStoreComplete;
    if (result == 6) {
        next = Step_RemoteWriteError;
    }
    return next;
}

void muNameTask::mainStepRemoteWriteErrorInit(muNameTask* task) {
    task->m_wnd = openNoticeWnd(task, 0, 0xC);
}

int muNameTask::mainStepRemoteWriteErrorMain(muNameTask* task) {
    if (takeNoticeAnswer(task) == 0) {
        return task->m_step;
    }
    return Step_RemoteMenu;
}

// Tells that the name is now on the Wii Remote.
void muNameTask::mainStepRemoteStoreCompleteInit(muNameTask* task) {
    GameGlobal* global = g_GameGlobal;
    MuObject* item2 = task->m_objects[Obj_RemoteItem2];
    nw4r::g3d::ScnGroup* models2 = reinterpret_cast<nw4r::g3d::ScnGroup*>(task->m_scnMdls[2]);
    playSE(0x27);
    wchar_t wide[6];
    global->getNameUTF16(task->m_remoteNameNo, wide);
    task->printBaseNameHelp(4, reinterpret_cast<const u16*>(wide), 5, true);
    task->m_timer = 30;
    {
        nw4r::g3d::ScnGroup* models = reinterpret_cast<nw4r::g3d::ScnGroup*>(task->m_scnMdls[2]);
        MuObject* cursor = task->m_objects[Obj_RemoteCursor];
        models->Remove(scnObjOf(cursor));
        char name[0x15];
        Message::utf16to8(name, reinterpret_cast<const wchar_t*>(wide));
        task->m_msg->printf(10, name);
        PushBack__Q34nw4r3g3d12ScnMdlExpandFPQ34nw4r3g3d6ScnObjPCc(models, cursor->m_sceneModel, "pos04");
    }
    task->m_objects[Obj_RemoteWindow]->setFrameNode(0.0f);
    CHR_ANIM(task->m_objects[Obj_RemoteWindow])->SetUpdateRate(0.0f);
    task->m_objects[Obj_RemoteWindow]->setFrameMatCol(0.0f);
    task->m_objects[Obj_RemoteWindow]->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(0.0f);
    models2->Remove(scnObjOf(item2));
    PushBack__Q34nw4r3g3d12ScnMdlExpandFPQ34nw4r3g3d6ScnObjPCc(models2, item2->m_sceneModel, "pos04");
}

int muNameTask::mainStepRemoteStoreCompleteMain(muNameTask* task) {
    gfPadStatus pad = getAllSysPadStatus();
    if (--task->m_timer >= 0) {
        return task->m_step;
    }
    if ((pad.m_buttonsPressedThisFrame.bits & (GF_PAD_BUTTON_BIT_A | GF_PAD_BUTTON_BIT_START)) == 0) {
        return task->m_step;
    }
    playSE(1);
    g_gfHomeMenu->setBan(0, 3);
    detachRemoteModels(task);
    return Step_SelectName;
}

// The Wii Remote went away: a notice tells so.
void muNameTask::mainStepRemoteDisconnectInit(muNameTask* task) {
    if (task->m_wnd != NULL) {
        task->m_wnd->exit();
        task->m_wnd = NULL;
    }
    task->m_wnd = openNoticeWnd(task, 0, 0xE);
}

int muNameTask::mainStepRemoteDisconnectMain(muNameTask* task) {
    if (takeNoticeAnswer(task) == 0) {
        return task->m_step;
    }
    g_gfHomeMenu->setBan(0, 3);
    detachRemoteModels(task);
    return Step_SelectName;
}

// The bytes of the status of the pad system: bit 7 of the byte at 0x35 says that the request for the game data of the Wii Remote
// is over, and the code at 0xB6C is how it ended.
static inline bool isGameDataRequestOver() {
    return g_gfPadSystem->m_flags35.f7 != 0;
}

static inline bool wcscmpEqual(const u16* a, const u16* b) {
    while (*a != 0 || *b != 0) {
        if (*a != *b) {
            return false;
        }
        a++;
        b++;
    }
    return true;
}

static inline bool isBufZero(const u8* p) {
    for (int i = 0; i < 0x3C; i++, p++) {
        if (*p != 0) {
            return false;
        }
    }
    return true;
}

static inline int getGameDataRequestCode() {
    return *reinterpret_cast<int*>(reinterpret_cast<u8*>(g_gfPadSystem) + 0xB6C);
}

// What the Wii Remote has to keep as the name of its owner, so that the game can tell its own data.
static const int sGameDataSize = 0x40;

muNameRemoteTask* muNameRemoteTask::create() {
    muNameRemoteTask* task = new (Heaps::MenuInstance) muNameRemoteTask();
    wchar_t owner[0x18];
    Message::utf8to16(owner, g_muNameRemoteMagic);
    fn_80225454(reinterpret_cast<const u16*>(owner));
    return task;
}

inline muNameRemoteTask::muNameRemoteTask() : gfTask("MuNameRemoteTask", Category_Menu, 0xF, 8, true) {
    m_pad = 0;
    m_wait = 0;
    m_readRetries = 0;
    m_writeRetries = 0;
    m_result = 0;
    m_state = State_Idle;
    m_verifying = false;
    unk2C_b1 = false;
    memset(m_readBuf, 0, sizeof(m_readBuf));
    memset(m_writeBuf, 0, sizeof(m_writeBuf));
}

muNameRemoteTask::~muNameRemoteTask() {
}

void muNameRemoteTask::processDefault() {
    switch (m_state) {
    case State_Reading:
        readProcess();
        break;
    case State_Writing:
        writeProcess();
        break;
    }
}

// Starts to read what the Wii Remote keeps.
void muNameRemoteTask::read() {
    m_readRetries = 0;
    m_wait = 0;
    g_gfPadSystem->readGameDataRequest(m_pad & 0xFF, reinterpret_cast<int>(m_readBuf), sGameDataSize, 0);
    m_result = 1;
    m_state = State_Reading;
}

static inline bool checkRemoteSum(const u8* buf) {
    const u8* q = buf;
    u32 sum = 0;
    for (int i = 0; i < 0x3C; i++, q++) {
        sum += *q;
    }
    if (*reinterpret_cast<const u32*>(buf + 0x3C) == sum) {
        return true;
    }
    return false;
}

// How the request for the data ended: the data has to belong to the game (the owner name of the Wii Remote and a sum of the bytes
// are checked).
int muNameRemoteTask::getReadStatus() {
    if (!isGameDataRequestOver()) {
        return Status_Busy;
    }
    int code = getGameDataRequestCode();
    if (code != 0) {
        switch (code) {
        case -5:
            return Status_Unknown3;
        case -6:
            return Status_Unknown4;
        case -3:
        default:
            return Status_NoRemote;
        }
    }
    const u16* ownerName;
    if (fn_802253B4(m_pad, &ownerName) != 0) {
        return Status_BadData;
    }
    wchar_t magic[0x12];
    Message::utf8to16(magic, g_muNameRemoteMagic);
    if (!wcscmpEqual(ownerName, reinterpret_cast<const u16*>(magic))) {
        return Status_BadData;
    }
    if (isBufZero(m_readBuf)) {
        return Status_BadData;
    }
    if (!checkRemoteSum(m_readBuf)) {
        return Status_BadData;
    }
    return Status_Ok;
}

void muNameRemoteTask::readProcess() {
    if (m_wait > 0) {
        if (--m_wait <= 0) {
            g_gfPadSystem->readGameDataRequest(m_pad & 0xFF, reinterpret_cast<int>(m_readBuf), sGameDataSize, 0);
        }
        return;
    }
    int status = getReadStatus();
    if (status == Status_Busy) {
        return;
    }
    if (status == Status_Ok) {
        m_result = 0;
        m_state = State_Idle;
        return;
    }
    if (m_readRetries >= 3) {
        m_result = status;
        m_state = State_Idle;
        return;
    }
    m_readRetries++;
    m_wait = 5;
}

// Starts to write the name to the Wii Remote (the sum of the bytes is added to the data).
void muNameRemoteTask::write(const muNameRemoteData* data) {
    m_writeRetries = 0;
    m_verifying = false;
    *reinterpret_cast<muNameRemoteData*>(m_writeBuf) = *data;
    u32 sum = 0;
    const u8* p = m_writeBuf;
    for (int i = 0; i < 0x3C; i++, p++) {
        sum += *p;
    }
    *reinterpret_cast<u32*>(&m_writeBuf[0x3C]) = sum;
    g_gfPadSystem->writeGameDataRequest(m_pad & 0xFF, reinterpret_cast<int>(m_writeBuf), sGameDataSize, 0);
    m_result = 1;
    m_state = State_Writing;
    m_verifying = false;
}

// Waits for the write, then reads the data back and compares it; a write that failed is tried again up to 3 times.
void muNameRemoteTask::writeProcess() {
    if (m_verifying) {
        int status = getReadStatus();
        if (status == Status_Busy) {
            return;
        }
        if (status == Status_Ok && memcmp(m_readBuf, m_writeBuf, sGameDataSize) == 0) {
            m_result = 0;
            m_state = State_Idle;
            return;
        }
        if (m_writeRetries >= 3) {
            m_result = Status_Failed;
            m_state = State_Idle;
            return;
        }
        g_gfPadSystem->writeGameDataRequest(m_pad & 0xFF, reinterpret_cast<int>(m_writeBuf), sGameDataSize, 0);
        m_verifying = false;
        m_wait = 0;
        m_writeRetries++;
        return;
    }
    if (m_wait > 0) {
        if (--m_wait <= 0) {
            g_gfPadSystem->writeGameDataRequest(m_pad & 0xFF, reinterpret_cast<int>(m_writeBuf), sGameDataSize, 0);
        }
        return;
    }
    int status;
    if (!g_gfPadSystem->m_flags35.f7) {
        status = Status_Busy;
    } else {
        status = Status_Ok;
        if (getGameDataRequestCode() != 0) {
            status = Status_Failed;
        }
    }
    if (status == Status_Busy) {
        return;
    }
    if (status == Status_Ok) {
        m_readRetries = 0;
        m_wait = 0;
        g_gfPadSystem->readGameDataRequest(m_pad & 0xFF, reinterpret_cast<int>(m_readBuf), sGameDataSize, 0);
        m_result = 1;
        m_verifying = true;
        return;
    }
    if (m_writeRetries >= 3) {
        m_result = status;
        m_state = State_Idle;
        return;
    }
    m_writeRetries++;
    m_wait = 5;
}





