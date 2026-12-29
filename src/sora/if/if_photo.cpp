#include <snd/snd_system.h>
#include <revolution/OS/OSError.h>
#include <cm/cm_camera_controller.h>
// BYTES: this declaration order places the IfPhoto vtable between the two controller type names.
#include <if/if_photo.h>
#include <cm/cm_controller_photo.h>
#include <gf/gf_pad_system.h>
#include <gf/gf_task_scheduler.h>
#include <if/if_snap_save.h>
#include <memory.h>
#include <mu/mu_adv_name.h>
#include <mu/mu_msg.h>
#include <mu/mu_object.h>
#include <nw4r/g3d/g3d_scngroup.h>
#include <types.h>
#include <gm/gm_global.h>
#include <stdio.h>
#include <stddef.h>

// Message::halfToFull(dst, src); the header of Message does not declare it.
extern "C" int halfToFull__7MessageFPcPCc(char* dst, const char* src);

// The models of the photo mode: the window, the help of the photo and the help of the reset for each kind of controller.
static const muAdvNameModel s_windowModels[1] = {
    { "InfPause0000_TopN", 0, 0, 0xC0 },
};
static const muAdvNameModel s_photoHelpModels[5] = {
    { "InfPause0010_TopN", 1, 1, 0xC0 },
    { "InfPause0011_TopN", 2, 2, 0xC0 },
    { "InfPause0012_TopN", 3, 3, 0xC0 },
    { "InfPause0013_TopN", 4, 4, 0xC0 },
    { "InfPause0019_TopN", 5, 5, 0xC0 },
};
static const muAdvNameModel s_resetHelpModels[5] = {
    { "InfReset0010_TopN", 6, 6, 0xC0 },
    { "InfReset0011_TopN", 7, 7, 0xC0 },
    { "InfReset0012_TopN", 8, 8, 0xC0 },
    { "InfReset0013_TopN", 9, 9, 0xC0 },
    { "InfReset0019_TopN", 10, 10, 0xC0 },
};

// The two columns are the snapshot and help buttons for each controller type.
static const u32 s_photoButtons[4][2] = {
    { 0x10, 0x200 },
    { 0xC000, 0x200 },
    { 0x200000, 0x40 },
    { 0x200000, 0x400 },
};

struct PhotoStep {
    void (*m_init)(IfPhoto* photo);
    s32 (*m_main)(IfPhoto* photo);
};
static const PhotoStep s_photoSteps[4] = {
    { IfPhoto::photoStepNoneInit, NULL },
    { IfPhoto::photoStepCameraMoveInit, IfPhoto::photoStepCameraMoveMain },
    { IfPhoto::photoStepSnapSaveInit, IfPhoto::photoStepSnapSaveMain },
    { NULL, NULL },
};

static const u32 s_resetButtons[4] = { 0x1160, 0x1160, 0x1340, 0x11210 };
static const u32 s_retryButtons[4] = { 0x10, 0xC000, 0x200000, 0x100 };

IfPhoto::IfPhoto() {
    init();
}

void IfPhoto::init() {
    m_scnGroup = NULL;
    for (int i = 0; i < 11; i++) {
        m_objects[i] = NULL;
    }
    m_msg = NULL;
    m_step = 0;
    m_media[0].m_status = 0;
    m_media[0].m_free = 0;
    m_media[1].m_status = 0;
    m_media[1].m_free = 0;
    m_padNo = 0;
    m_playerNo = 0;
    m_cameraInput = 2;
    m_resFile = nw4r::g3d::ResFile();
    m_msgData = NULL;
    m_snapSaveTask = NULL;
    m_state = 0;
    m_inputWait = 0;
    m_isHelpShown = true;
    m_resFile2 = nw4r::g3d::ResFile();
    m_helpFlags = 0;
}

IfPhoto::~IfPhoto() {
    if (m_snapSaveTask != NULL) {
        m_snapSaveTask->exit();
        m_snapSaveTask = NULL;
    }
    m_msg->detachMuObject(m_objects[0]);

    // BYTES: the loop advances the base of the object by one pointer at a time.
    // Starting at m_objects instead changes the displacement of both accesses.
    int i = 0;
    u8* base = reinterpret_cast<u8*>(this);
    do {
        MuObject*& object = *reinterpret_cast<MuObject**>(base + offsetof(IfPhoto, m_objects));
        if (object != NULL) {
            delete object;
            object = NULL;
        }
        ++i;
        base += sizeof(MuObject*);
    } while (i < 11);
    if (m_msg != NULL) {
        delete m_msg;
        m_msg = NULL;
    }
}

void IfPhoto::createModel(nw4r::g3d::ResFile* modelFile, nw4r::g3d::ResFile* resFile,
                          void* msgData, nw4r::g3d::ResFile* resFile2, u32 helpFlags) {
    init();
    m_resFile = *resFile;
    m_msgData = msgData;
    m_resFile2 = *resFile2;
    createModelByTbl(modelFile, s_windowModels, 1);
    m_helpFlags = helpFlags;
    if (helpFlags & 3) {
        createModelByTbl(modelFile, s_photoHelpModels, 5);
        if (helpFlags & 2) {
            for (int index = 1; index < 6; index++) {
                m_objects[index]->setFrameVisible(1.0f);
            }
        }
    }
    if (helpFlags & 4) {
        createModelByTbl(modelFile, s_resetHelpModels, 5);
    }
    initMsg();
}

void IfPhoto::createModelByTbl(nw4r::g3d::ResFile* modelFile, const void* table, int count) {
    int copies;
    int index;
    int copy;
    const muAdvNameModel* entry = static_cast<const muAdvNameModel*>(table);
    for (index = 0; index < count; index++, entry++) {
        copies = 1;
        if (entry->m_start < entry->m_end) {
            copies = entry->m_end - entry->m_start;
        }
        for (copy = 0; copy < copies; copy++) {
            MuObject* object = MuObject::create(modelFile, entry->m_name, entry->m_priority,
                                               NULL, Heaps::MenuInstance);
            m_objects[entry->m_start + copy] = object;
            object->changeAnimN(entry->m_name);
            m_objects[entry->m_start + copy]->m_modelAnim->setUpdateRate(0.0f);
        }
    }
}

// HYPOTHESIS: the message windows of the photo mode, one (0x805A5128 in .sbss2, no owner in the splits).
extern const IfPhotoMsgSetting lbl_805A5128[1];

void IfPhoto::initMsg() {
    MuMsg* msg = MuMsg::create(10, (HeapType)42, 42);
    m_msg = msg;
    msg->allocMsgBuf(0x100, 1);
    for (int i = 0; i < 1; i++) {
        msg->attachScnMdlSimple(i, m_objects[lbl_805A5128[i].m_object]->m_sceneModel, lbl_805A5128[i].m_node, 0.0625f);
        msg->getMessage()->setBufField34(i, 7);
        switch (lbl_805A5128[i].m_kind) {
        case 1:
            msg->setFontColor(i, 0xFF, 0xFF, 0xFF, 0xFF);
            msg->setEdgeEnable(i, true);
            msg->setEdge(i, 0, 0, 0, 3.0f);
            break;
        case 2:
            msg->setFontColor(i, 0x80, 0x80, 0x80, 0xFF);
            break;
        }
        msg->setFontType(i, 4);
        msg->setFontType(i, 1);
        msg->setHScale(i, 0.8f);
        msg->getHScale(i, 0.8f);
        msg->setFontColor(i, 0xF0, 0xF0, 0xF0, 0xFF);
    }
}

void IfPhoto::startMelee(nw4r::g3d::ScnGroup* scnGroup) {
    m_scnGroup = scnGroup;
}

CameraController* IfPhoto::getCameraController() {
    return static_cast<CameraController*>(gfTaskScheduler::getInstance()->getTask("Camera"));
}

extern "C" void fn_800A8DA8(cmPhotoController*, s32);

// HYPOTHESIS: enter the pause camera, saving the current input for exitPause.
extern "C" void fn_800F00D4(void* self, int padNo, int playerNo, int lockNo, bool seamless) {
    CameraController* camera = IfPhoto::getCameraController();
    IfPhoto* photo = static_cast<IfPhoto*>(self);
    photo->m_state = 1;
    photo->m_cameraInput = camera->m_currentControllerKind;
    photo->m_isHelpShown = true;
    cmPhotoController* controller = dynamic_cast<cmPhotoController*>(camera->getCameraController(CameraController::Photo));
    if (controller->unk60 <= 0) {
        camera->changeInput(CameraController::Photo);
        controller->setSeamless(seamless);
        fn_800A8DA8(controller, 0);
        if (lockNo >= 0) {
            controller->unk28_0.unk18 = lockNo;
            controller->initCameraParam(lockNo);
        }
    }
    photo->m_padNo = padNo;
    photo->m_playerNo = playerNo;
    IfPhoto::photoStepCameraMoveInit(photo);
    photo->m_step = 1;
}

extern "C" CameraController::Kind fn_800F01B8(CameraController* camera) {
    return camera->m_currentControllerKind;
}

void IfPhoto::exitPause() {
    if (m_snapSaveTask) {
        m_snapSaveTask->exit();
        m_snapSaveTask = NULL;
    }
    CameraController* camera = getCameraController();
    cmPhotoController* photo = dynamic_cast<cmPhotoController*>(camera->getCameraController(CameraController::Photo));
    if (photo->unk60 <= 0) {
        camera->changeInput(static_cast<CameraController::Kind>(m_cameraInput));
    }
}

gfPadStatus IfPhoto::getPadStatus() {
    gfPadStatus status;
    g_gfPadSystem->getSysPadStatus(m_padNo, &status);
    return status;
}

// BYTES: the state of a pad as it is copied by value: the integers and the bytes word by word and byte by byte and the
// three stick vectors as floats (the lfs/stfs pairs of the original).
struct IfPhotoVec2 {
    float x, y;

    IfPhotoVec2() { }
    IfPhotoVec2(const IfPhotoVec2& other) {
        x = other.x;
        y = other.y;
    }
};

struct IfPhotoPad {
    u32 m_unk0;
    u32 m_held;             // 0x04 gfPadStatus::m_buttonsCurrentFrame2
    u32 m_unk8;
    u32 m_pressed;          // 0x0C gfPadStatus::m_buttonsPressedThisFrame
    u32 m_unk10[2];
    IfPhotoVec2 m_sticks[3]; // 0x18
    u8 m_unk30, m_unk31, m_unk32, m_unk33, m_unk34, m_unk35, m_unk36, m_unk37, m_unk38;
    int m_controllerType;   // 0x3C
};
static_assert(sizeof(IfPhotoPad) == sizeof(gfPadStatus), "Class is the wrong size!");

// HYPOTHESIS: inline functions in the original (getPadStatus has a copy that is called).
static inline gfPadStatus readPad(const IfPhoto* photo) {
    gfPadStatus status;
    g_gfPadSystem->getSysPadStatus(photo->m_padNo, &status);
    return status;
}

static inline int getControllerType(const IfPhoto* photo) {
    IfPhotoPad pad(*(IfPhotoPad*)&readPad(photo));
    return pad.m_controllerType;
}

static inline int getTriggerControllerType(const IfPhoto* photo) {
    gfPadStatus status;
    g_gfPadSystem->getSysPadStatus(photo->m_padNo, &status);
    gfPadStatus copy = status;
    IfPhotoPad pad(*(IfPhotoPad*)&copy);
    return pad.m_controllerType;
}

bool IfPhoto::isTriggerPushed(int trigger) {
    u32 mask;
    int type = getTriggerControllerType(this);
    if (type == 4) {
        mask = 0;
    } else {
        mask = s_photoButtons[type][trigger];
    }
    if (mask == 0) {
        return false;
    }
    IfPhotoPad pad(*(IfPhotoPad*)&readPad(this));
    return (pad.m_pressed & mask) != 0;
}

// The help model for each kind of controller.
static const u8 s_photoHelpObjects[4] = { 1, 2, 4, 3 };
static const u8 s_resetHelpObjects[4] = { 6, 7, 9, 8 };

// BYTES: the camera step inlines the complete help display routine during initialization.
#pragma push
#pragma inline_max_auto_size(1000)
void IfPhoto::dispHelp(bool isShown) {
    nw4r::g3d::ScnGroup* group = m_scnGroup;
    while (group->sceneItemsCount != 0) {
        if (group->sceneItemsCount != 0) {
            group->Remove((u32)(group->sceneItemsCount - 1));
        }
    }
    if (isShown) {
        m_scnGroup->Insert(m_scnGroup->sceneItemsCount, m_objects[0]->m_sceneModel);
        if ((m_helpFlags & 1) || (m_helpFlags & 2)) {
            gfPadStatus raw;
            g_gfPadSystem->getSysPadStatus(m_padNo, &raw);
            gfPadStatus copy = raw;
            IfPhotoPad pad(*(IfPhotoPad*)&copy);
            int index;
            if (pad.m_controllerType >= 0 && pad.m_controllerType < 4) {
                index = s_photoHelpObjects[pad.m_controllerType];
            } else {
                index = 5;
            }
            m_scnGroup->Insert(m_scnGroup->sceneItemsCount, m_objects[index]->m_sceneModel);
        }
        if (m_helpFlags & 4) {
            gfPadStatus raw;
            g_gfPadSystem->getSysPadStatus(m_padNo, &raw);
            gfPadStatus copy = raw;
            IfPhotoPad pad(*(IfPhotoPad*)&copy);
            int index;
            if (pad.m_controllerType >= 0 && pad.m_controllerType < 4) {
                index = s_resetHelpObjects[pad.m_controllerType];
            } else {
                index = 10;
            }
            m_scnGroup->Insert(m_scnGroup->sceneItemsCount, m_objects[index]->m_sceneModel);
        }
    }
}
#pragma pop

void IfPhoto::removeAllObj() {
    nw4r::g3d::ScnGroup* group = m_scnGroup;
    while (group->sceneItemsCount != 0) {
        // nw4r ScnGroup::PopBack
        if (group->sceneItemsCount != 0) {
            group->Remove((u32)(group->sceneItemsCount - 1));
        }
    }
}

bool IfPhoto::haveSnapHelp() {
    return m_helpFlags & 1;
}

bool IfPhoto::haveRetryHelp() {
    return (m_helpFlags >> 1) & 1;
}

bool IfPhoto::haveResetHelp() {
    return (m_helpFlags >> 2) & 1;
}

void IfPhoto::getMediaState(IfSnapSaveMedia* media, int kind) {
    // HYPOTHESIS: the nonzero media kind leaves the free-size value unset.
    int status;
    u32 size;
    if (kind == 0) {
        size = 0x1000000;
        status = 0;
    } else {
        status = 1;
    }
    switch (status) {
    case 0:
        size >>= 17;
        status = 0;
        break;
    }
    media->m_status = status;
    media->m_free = size;
}

bool IfPhoto::getSaveEnable(IfSnapSaveMedia* media, u32 size) {
    bool enable = false;
    if (media->m_status == 0 && media->m_free >= size) {
        enable = true;
    }
    return enable;
}

bool IfPhoto::checkReset() {
    IfPhotoPad pad(*(IfPhotoPad*)&readPad(this));
    int type = getControllerType(this);
    if (type == 4) {
        return false;
    }
    u32 mask = s_resetButtons[type];
    return (pad.m_held & mask) == mask;
}

bool IfPhoto::checkRetry() {
    IfPhotoPad pad(*(IfPhotoPad*)&readPad(this));
    int type = getControllerType(this);
    if (type == 4) {
        return false;
    }
    u32 mask = s_retryButtons[type];
    return (mask & pad.m_held) != 0;
}

void IfPhoto::main() {
    s32 previousStep = m_step;
    if (s_photoSteps[previousStep].m_main != NULL) {
        m_step = s_photoSteps[previousStep].m_main(this);
    }
    if (m_step != previousStep) {
        if (s_photoSteps[m_step].m_init != NULL) {
            s_photoSteps[m_step].m_init(this);
        }
    }
}

void IfPhoto::photoStepNoneInit(IfPhoto*) { }

// The camera step's inline copy of getMediaState (the shift of the free size is already folded there).
static inline void getMediaStateInline(IfSnapSaveMedia* media, int kind) {
    int status;
    u32 size;
    if (kind == 0) {
        size = 0x1000000;
        status = 0;
    } else {
        status = 1;
    }
    switch (status) {
    case 0:
        size = 0x1000000 >> 17;
        status = 0;
        break;
    }
    media->m_status = status;
    media->m_free = size;
}

#pragma push
#pragma opt_propagation off
void IfPhoto::photoStepCameraMoveInit(IfPhoto* photo) {
    char text[0x10];
    char message[0x30];
    int playerNo = photo->m_playerNo;
    if (playerNo >= 0) {
        if (playerNo >= 7) {
            OSReport("IfPhoto::photoStepCameraMoveInit playerNo = %d\n", playerNo);
        }
        if (g_GameGlobal->getLanguage() == 0) {
            sprintf(text, "%dP PAUSE", playerNo + 1);
        } else {
            sprintf(text, "P%d PAUSE", playerNo + 1);
        }
    } else {
        sprintf(text, "PAUSE");
    }
    halfToFull__7MessageFPcPCc(message, text);
    photo->m_msg->printf(0, message);
    getMediaStateInline(&photo->m_media[1], 1);
    getMediaStateInline(&photo->m_media[0], 0);
    float frame;
    if (photo->getSaveEnable(&photo->m_media[0], 1) || photo->getSaveEnable(&photo->m_media[1], 1)) {
        frame = 0.0f;
    } else {
        frame = 1.0f;
    }
    photo->m_objects[0]->setFrameVisible(frame);
    bool shown = photo->m_isHelpShown;
    photo->dispHelp(shown);
    photo->m_inputWait = 30;
}
#pragma pop

extern "C" gfCameraController* fn_800F1750(CameraController* camera);
extern "C" int fn_800F1758(const gfPadStatus* pad);
extern "C" sndSystem* fn_800F1774();

// BYTES: the camera step calls the pad and menu helpers out of line.
#pragma push
#pragma dont_inline on
s32 IfPhoto::photoStepCameraMoveMain(IfPhoto* photo) {
    CameraController* camera = getCameraController();
    cmPhotoController* controller = NULL;
    gfPadStatus pad = photo->getPadStatus();
    photo->getMediaState(&photo->m_media[1], 1);
    if (photo->haveSnapHelp() && fn_800F01B8(camera) == CameraController::Photo) {
        controller = dynamic_cast<cmPhotoController*>(fn_800F1750(camera));
        controller->updateControl(&pad, false);
    }
    if (--photo->m_inputWait < 0) {
        if (photo->haveResetHelp() && photo->checkReset()) {
            photo->m_state = 3;
            return photo->m_step;
        }
        if (photo->haveRetryHelp() && photo->checkRetry()) {
            photo->m_state = 4;
            return photo->m_step;
        }
        if (fn_800F1758(&pad)) {
            photo->m_state = 2;
            return photo->m_step;
        }
        if (photo->haveSnapHelp()) {
            if (photo->isTriggerPushed(1)) {
                photo->m_isHelpShown = !photo->m_isHelpShown;
                photo->dispHelp(photo->m_isHelpShown);
            }
            if ((photo->getSaveEnable(&photo->m_media[0], 1) || photo->getSaveEnable(&photo->m_media[1], 1)) &&
                photo->isTriggerPushed(0)) {
                if (controller) {
                    controller->clearControl();
                }
                fn_800F1774()->playSE((SndID)4, -1, 0, 0, -1);
                OSReport("SE Snapshot if_photo.cpp\n");
                photo->removeAllObj();
                return 2;
            }
        }
    }
    photo->dispHelp(photo->m_isHelpShown);
    return photo->m_step;
}
#pragma pop

extern "C" gfCameraController* fn_800F1750(CameraController* camera) {
    return camera->m_currentController;
}

extern "C" int fn_800F1758(const gfPadStatus* pad) {
    return (pad->m_buttonsPressedThisFrame.bits & GF_PAD_BUTTON_BIT_START) >> 12;
}

void cmPhotoController::clearControl() {
    memset(unk14, 0, sizeof(unk14));
}

extern "C" sndSystem* fn_800F1774() {
    return g_sndSystem;
}

void IfPhoto::photoStepSnapSaveInit(IfPhoto* photo) {
    photo->m_snapSaveTask = IfSnapSaveTask::create(&photo->m_resFile, &photo->m_resFile2, photo->m_msgData,
        photo->m_scnGroup, 0xC4, Heaps::MenuInstance, Heaps::MenuInstance, Heaps::Network);
}

s32 IfPhoto::photoStepSnapSaveMain(IfPhoto* photo) {
    if (photo->m_snapSaveTask->getState() != 0) {
        photo->m_snapSaveTask->exit();
        photo->m_snapSaveTask = NULL;
        return 1;
    }
    return photo->m_step;
}
