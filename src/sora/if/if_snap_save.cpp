#include <stddef.h>
#include <cstring>
#include <cstdio>
#include <gf/gf_pad_status.h>
#include <gf/gf_thread.h>
#include <revolution/OS/OSThread.h>
#include <revolution/GX/GXTypes.h>
#include <string.h>
#include <gf/gf_application.h>
#include <gf/gf_capture_util.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_shutdown_manager.h>
#include <gm/gm_global.h>
#include <gm/gm_stage_edit_data.h>
#include <if/if_snap_save.h>
#include <memory.h>
#include <mu/mu_msg.h>
#include <mu/mu_object.h>
#include <nw4r/g3d/g3d_scngroup.h>
#include <nw4r/g3d/g3d_scnmdl.h>
#include <revolution/OS/OSTime.h>
#include <snd/snd_system.h>
#include <types.h>
#include <gf/gf_pad_system.h>
#include <gf/gf_homemenu.h>
#include <gf/gf_memory_pool.h>
#include <new>


// HYPOTHESIS: still fn_ in other units; names from the map (mu_collection.o, nt_etc_file.o).
extern "C" muCollection* fn_800C35CC(void* mem, int kind, const nw4r::g3d::ResFile& resFile, const nw4r::g3d::ResFile& resFile2,
                                     void* msgData, nw4r::g3d::ScnGroup* scnGroup, int drawPriority,
                                     Heaps::HeapType heap, Heaps::HeapType heap2, int unk, int unk2);
extern "C" bool fn_800C39D8(muCollection* collection);
extern "C" void scanAll__12muCollectionFii(muCollection* collection, int unk, int unk2);
extern "C" void scan__12muCollectionFiii(muCollection* collection, int drive, int unk, int unk2);
extern "C" nw4r::g3d::ScnGroup* Construct__Q34nw4r3g3d12ScnMdlExpandFP12MEMAllocatorPUliPQ34nw4r3g3d6ScnMdl(
    MEMAllocator* allocator, u32* size, int capacity, nw4r::g3d::ScnMdl* scnMdl);
extern "C" bool PushBack__Q34nw4r3g3d12ScnMdlExpandFPQ34nw4r3g3d6ScnObjPCc(nw4r::g3d::ScnGroup* expand,
                                                                         nw4r::g3d::ScnObj* obj, const char* nodeName);

// HYPOTHESIS: IfSnapSaveTask::makeDataSizeMsg (0x800F227C has no map line of its own, still fn_) writes the
// free size text and returns its length.
extern "C" int fn_800F227C(IfSnapSaveTask* task, char* buf, u32 size, int unk);

// HYPOTHESIS: views of the game records read by the save flow.
struct IfSnapSaveAppData {
    u8 unk0[0x10];
    u8 unk10; // 0x10 HYPOTHESIS: the SD card can be used
};
struct IfSnapSaveStageEditData {
    u8 unk0[0x249C];
    u8 unk249C;
    u8 unk249D[3];
    u32 unk24A0;
};

// HYPOTHESIS: the wide flag is the high bit of the byte at 0x28 of the menu data.
struct IfSnapSaveMenuBits {
    u8 m_unk00[0x28];
    bool m_isWide : 1;
};

struct IfSnapSaveModelData {
    const char* m_name;
    u8 m_start;
    u8 m_end;
    u8 m_priority;
};

struct IfSnapSaveStepFunc {
    void (*m_init)(IfSnapSaveTask* task);
    s32 (*m_main)(IfSnapSaveTask* task);
};

struct IfSnapSaveCursorData {
    float m_frame;
    u8 m_play;
    s32 m_media;
};

struct IfSnapSaveErrorData {
    u8 m_objIndex;
    const char* m_nodeName;
};

struct IfSnapSaveSavingData {
    u8 m_cursorState;
    u32 m_lineIndex;
};

static const IfSnapSaveModelData s_modelTbl[5] = {
    { "InfPause0001_TopN", 0, 0, 0 },
    { "InfPause0100_TopN", 1, 1, 1 },
    { "InfPause0101_TopN", 2, 2, 3 },
    { "InfPause0102_TopN", 3, 5, 2 },
    { "InfCmnWait_TopN", 5, 5, 4 },
};

static const IfSnapSaveStepFunc s_stepTbl[12] = {
    { IfSnapSaveTask::photoStepNoneInit, NULL },
    { IfSnapSaveTask::photoStepShootInit, IfSnapSaveTask::photoStepShootMain },
    { IfSnapSaveTask::photoStepCaptureInit, IfSnapSaveTask::photoStepCaptureMain },
    { IfSnapSaveTask::photoStepFadeInit, IfSnapSaveTask::photoStepFadeMain },
    { IfSnapSaveTask::photoStepMediaScanWaitInit, IfSnapSaveTask::photoStepMediaScanWaitMain },
    { IfSnapSaveTask::photoStepSelectMediaInit, IfSnapSaveTask::photoStepSelectMediaMain },
    { IfSnapSaveTask::photoStepErrorInit, IfSnapSaveTask::photoStepErrorMain },
    { IfSnapSaveTask::photoStepConfirmStartInit, IfSnapSaveTask::photoStepConfirmStartMain },
    { IfSnapSaveTask::photoStepConfirmInit, IfSnapSaveTask::photoStepConfirmMain },
    { IfSnapSaveTask::photoStepSavingInit, IfSnapSaveTask::photoStepSavingMain },
    { IfSnapSaveTask::photoStepDoneInit, IfSnapSaveTask::photoStepDoneMain },
    { IfSnapSaveTask::photoStepWaitMediaInit, IfSnapSaveTask::photoStepWaitMediaMain },
};

// For each message, the model index, node index and font style.
static const u8 s_messageData[0x20] = {
    1, 0, 1,   1, 1, 1,   1, 2, 1,
    1, 3, 1,   4, 0, 2,   3, 0, 2,
    2, 0, 0,   2, 1, 0,   2, 2, 0,
};

static char s_sizeFormat[] = "%d";

static const IfSnapSaveErrorData s_errorTbl[2] = {
    { 4, "pos01" },
    { 3, "pos00" },
};

static const IfSnapSaveCursorData s_cursorTbl[10] = {
    { 0.0f, 0, 1 },  { 0.0f, 1, 1 },  { 10.0f, 0, 1 }, { 10.0f, 1, 1 }, { 19.0f, 0, 1 },
    { 20.0f, 0, 0 }, { 20.0f, 1, 0 }, { 30.0f, 0, 0 }, { 30.0f, 1, 0 }, { 39.0f, 0, 0 },
};

static const IfSnapSaveSavingData s_savingTbl[2] = {
    { 8, 0x55 },
    { 3, 0x54 },
};

IfSnapSaveTask* IfSnapSaveTask::create(nw4r::g3d::ResFile* resFile, nw4r::g3d::ResFile* resFile2, void* msgData,
                                       nw4r::g3d::ScnGroup* scnGroup, int drawPriority, Heaps::HeapType heap,
                                       Heaps::HeapType heap2, Heaps::HeapType dataHeap) {
    IfSnapSaveTask* task = new (heap) IfSnapSaveTask();
    task->initProc(0, resFile, resFile2, msgData, scnGroup, drawPriority, heap, heap2, dataHeap, true);
    return task;
}

// HYPOTHESIS: the one for a file that exists already.
#pragma push
#pragma opt_propagation off
IfSnapSaveTask* IfSnapSaveTask::create(nw4r::g3d::ResFile* resFile, nw4r::g3d::ResFile* resFile2, void* msgData,
                                       nw4r::g3d::ScnGroup* scnGroup, int drawPriority, void* fileData, void* unkA4,
                                       Heaps::HeapType heap, Heaps::HeapType heap2, Heaps::HeapType dataHeap) {
    static const u8 kinds[4] = { 0xFF, 0, 1, 2 };
    IfSnapSaveTask* task = new (heap) IfSnapSaveTask();
    Heaps::HeapType sectionHeap = dataHeap;
    if (dataHeap == 0xFF) {
        sectionHeap = heap2;
    }
    task->m_section.createSection(static_cast<nteFileDataPhotoBase*>(fileData), OSGetTime(), sectionHeap, 0, 0);
    task->unkA4 = unkA4;
    u32 type = static_cast<nteFileDataPhotoBase*>(fileData)->m_type;
    task->initProc(kinds[type], resFile, resFile2, msgData, scnGroup, drawPriority, heap, heap2, dataHeap,
                   false);
    return task;
}
#pragma pop

IfSnapSaveTask::IfSnapSaveTask()
    : gfTask("IfSnapSave", Category_Info, 0xE, 6, true), m_scnGroup(NULL), m_step(0), unk68(2), unk6C(0), m_captureBuffer(NULL), m_jpegBuffer(NULL), m_result(0) {
    unkA4 = NULL;
    unkA8 = 0;
    m_collection = NULL;
    m_scanEnable = false;
    m_scanWait = 0;
    m_scanState = 0;
    m_photoData = NULL;
    m_jpegWork = NULL;
    unkC8 = 0;
    m_kind = 0;
    m_dataHeap = (Heaps::HeapType)0xFF;
    unkD8 = 0;
    m_scanned = false;
    for (int i = 0; i < 6; i++) {
        m_objects[i] = NULL;
    }
    m_expand = NULL;
    memset(&m_stepWork, 0, sizeof(m_stepWork));
    for (int i = 0; i < 2; i++) {
        m_media[i].m_status = 0;
        m_media[i].m_free = 0;
    }
}

void IfSnapSaveTask::initProc(int kind, nw4r::g3d::ResFile* resFile, nw4r::g3d::ResFile* resFile2, void* msgData,
                              nw4r::g3d::ScnGroup* scnGroup, int drawPriority, Heaps::HeapType heap,
                              Heaps::HeapType heap2, Heaps::HeapType dataHeap, bool capture) {
    static const u8 collectionKinds[4] = { 1, 2, 3, 0 };
    unk2C_b1 = false;
    m_kind = kind;
    createModel(resFile, drawPriority, heap, heap2);
    initMsg(msgData, heap, heap2);
    m_scnGroup = scnGroup;
    m_cursorState = 0;
    if (kind == 2) {
        IfSnapSaveStageEditData* stageEdit = reinterpret_cast<IfSnapSaveStageEditData*>(g_GameGlobal->m_stageEditData);
        unkD8 = stageEdit->unk249C;
        unk68 = stageEdit->unk24A0 != 0;
    }
    m_dataHeap = dataHeap;
    if (dataHeap == 0xFF) {
        m_dataHeap = heap2;
    }
    int collectionKind = collectionKinds[kind];
    void* mem = operator new(sizeof(muCollection), heap);
    if (mem != NULL) {
        // BYTES: the two by-value file arguments travel as pointers to copies, second file first.
        nw4r::g3d::ResFile second = *resFile2;
        nw4r::g3d::ResFile first = *resFile;
        mem = fn_800C35CC(mem, collectionKind, first, second, msgData, scnGroup, drawPriority + 5, heap, heap, 1,
                          0xF0);
    }
    m_collection = static_cast<muCollection*>(mem);
    if (capture) {
        m_step = 1;
        m_captureBuffer = gfHeapManager::alloc(m_dataHeap, 0x12C000, 0x20);
        m_jpegBuffer = gfHeapManager::alloc(m_dataHeap, 0x19008);
        m_photoData = new (heap) nteFileDataPhoto(m_dataHeap);
        m_jpegWork = new (heap) gfJpegEncodeWork();
    } else {
        m_step = 3;
        m_captureBuffer = NULL;
    }
    if (s_stepTbl[m_step].m_init != NULL) {
        s_stepTbl[m_step].m_init(this);
    }
}

IfSnapSaveTask::~IfSnapSaveTask() {
    if (m_jpegWork != NULL) {
        delete m_jpegWork;
    }
    if (m_photoData != NULL) {
        delete m_photoData;
    }
    if (m_collection != NULL) {
        m_collection->exit();
    }
    destroyModel();
    if (m_jpegBuffer != NULL) {
        gfHeapManager::free(m_jpegBuffer);
    }
    if (m_captureBuffer != NULL) {
        gfHeapManager::free(m_captureBuffer);
    }
}

void IfSnapSaveTask::createModel(nw4r::g3d::ResFile* resFile, int drawPriority, Heaps::HeapType heap,
                                 Heaps::HeapType heap2) {
    int i;
    const IfSnapSaveModelData* data;
    for (i = 0, data = s_modelTbl; i < 5; i++, data++) {
        int count = data->m_start < data->m_end ? data->m_end - data->m_start : 1;
        for (int j = 0; j < count; j++) {
            m_objects[data->m_start + j] =
                MuObject::create(resFile, data->m_name, data->m_priority + drawPriority, NULL, heap2);
            m_objects[data->m_start + j]->changeAnimN(data->m_name);
            m_objects[data->m_start + j]->m_modelAnim->setUpdateRate(0.0f);
        }
    }
    m_expand = Construct__Q34nw4r3g3d12ScnMdlExpandFP12MEMAllocatorPUliPQ34nw4r3g3d6ScnMdl(
        gfHeapManager::getMEMAllocator(heap2), NULL, 2, m_objects[1]->m_sceneModel);
}

void IfSnapSaveTask::initMsg(void* msgData, Heaps::HeapType heap, Heaps::HeapType heap2) {
    const u8* messageData;
    int messageIndex;
    u32 fontSetting;
    u32 fontType;
    if (g_HeapInfos[0x2F].m_name != NULL || g_HeapInfos[0x31].m_name != NULL) {
        fontSetting = 1;
        fontType = 0;
    } else {
        fontSetting = 8;
        fontType = 4;
    }
    m_msg = MuMsg::create(fontSetting, heap, heap2);
    m_msg->allocMsgBuf(0x200, 10);
    m_msg->setMsgData(msgData);
    for (messageIndex = 0, messageData = s_messageData; messageIndex < 9; messageIndex++, messageData += 3) {
        m_msg->attachScnMdlSimple(messageIndex, m_objects[messageData[0]]->m_sceneModel, messageData[1], 0.0625f);
        m_msg->getMessage()->setBufField34(messageIndex, 7);
        switch (messageData[2]) {
        case 1:
            m_msg->setFontColor(messageIndex, 255, 255, 255, 255);
            m_msg->setEdgeEnable(messageIndex, true);
            m_msg->setEdge(messageIndex, 0, 0, 0, 3.0f);
            break;
        case 2:
            m_msg->setFontColor(messageIndex, 128, 128, 128, 255);
            break;
        }
        m_msg->setFontType(messageIndex, fontType);
    }
    m_msg->getWScale(4, 48.0f);
    m_msg->getWScale(5, 48.0f);
    m_msg->getWScale(3, 48.0f);
    m_msg->printIndex(6, 0x47);
    m_msg->printIndex(7, 0x48);
    m_msg->printIndex(8, 0x49);
}

#pragma push
#pragma opt_propagation off
void IfSnapSaveTask::destroyModel() {
    void* nil = NULL;
    MuMsg* msg = m_msg;
    if (m_expand != NULL) {
        m_expand->Destroy();
        m_expand = (nw4r::g3d::ScnGroup*)nil;
    }
    msg->detachMuObject(m_objects[1]);
    msg->detachMuObject(m_objects[4]);
    msg->detachMuObject(m_objects[3]);
    delete msg;
    for (int i = 0; i < 6; i++) {
        if (m_objects[i] != NULL) {
            delete m_objects[i];
            m_objects[i] = NULL;
        }
    }
}
#pragma pop

void IfSnapSaveTask::updateMediaFreeState() {
    static const u8 drives[2] = { 0, 1 };
    for (int i = 0; i < 2; i++) {
        if (i == 0 && reinterpret_cast<IfSnapSaveAppData*>(g_GameGlobal->m_appData)->unk10 == 0) {
            m_media[i].m_status = 5;
            m_media[i].m_free = 0;
        } else {
            muCollectionDrive* drive = &m_collection->m_drives[drives[i]];
            switch (drive->m_state) {
            case 0:
            case 1:
                if (drive->m_state == 1 && drive->unk1 == 0) {
                    m_media[i].m_status = 4;
                    m_media[i].m_free = 0;
                } else {
                    m_media[i].m_status = 1;
                    m_media[i].m_free = drive->m_free;
                }
                break;
            case 2:
                m_media[i].m_status = 2;
                m_media[i].m_free = 0;
                break;
            case 3:
                m_media[i].m_status = 3;
                m_media[i].m_free = 0;
                break;
            }
        }
    }
}

extern "C" int fn_800F227C(IfSnapSaveTask* task, char* out, u32 value, int flag) {
    int size;
    MuMsg* msg = task->m_msg;
    int total = 0;
    if (flag) {
        const char* text = msg->getMsgData(0x4b, &size);
        memcpy(out, text, size);
        total = size;
        out += total;
    } else if (g_GameGlobal->getLanguage() != 0) {
        const char* text = msg->getMsgData(0x4a, &size);
        memcpy(out, text, size);
        total = size;
        out += total;
    }
    int length = sprintf(out, s_sizeFormat, static_cast<int>(value));
    out += length;
    total += length;
    if (g_GameGlobal->getLanguage() == 0) {
        const char* text = msg->getMsgData(0x4a, &size);
        memcpy(out, text, size);
        total += size;
    }
    return total;
}

// MATCH-ONLY: keep the shared 1.0f constant before the two message indices in .sdata2.
static const float s_frameOne[1] = { 1.0f };
// The message line of the panel of each media.
static const u8 s_mediaMsgTbl[2] = { 2, 1 };

void IfSnapSaveTask::mediaCursorStateInit(int state) {
    MuObject* obj = m_objects[1];
    float play = s_cursorTbl[state].m_play;
    float frame = s_cursorTbl[state].m_frame;
    s32 media = s_cursorTbl[state].m_media;
    m_cursorState = state;
    obj->setFrameNode(frame);
    obj->m_modelAnim->m_anmObjChrRes->SetUpdateRate(play ? s_frameOne[0] : 0.0f);
    u32 blocks = (m_section.getSize() + 0x1FFFF) / 0x20000;
    bool enough = false;
    if (m_media[media].m_status == 1 && m_media[media].m_free >= blocks) {
        enough = true;
    }
    m_objects[1]->setFrameMatCol(enough ? 0.0f : s_frameOne[0]);
}

void IfSnapSaveTask::mediaCursorStateMain() {
    float frame = m_objects[1]->m_modelAnim->m_anmObjChrRes->GetFrame();
    switch (m_cursorState) {
    case 1:
        if (frame >= 9.0f) {
            mediaCursorStateInit(2);
        }
        break;
    case 3:
        if (frame >= 19.0f) {
            mediaCursorStateInit(4);
        }
        break;
    case 6:
        if (frame >= 29.0f) {
            mediaCursorStateInit(7);
        }
        break;
    case 8:
        if (frame >= 39.0f) {
            mediaCursorStateInit(9);
        }
        break;
    case 9:
        break;
    }
}

void IfSnapSaveTask::processDefault() {
    s32 step = m_step;
    scanMediaMain();
    if (s_stepTbl[m_step].m_main != NULL) {
        m_step = s_stepTbl[m_step].m_main(this);
    }
    if (m_step != step && s_stepTbl[m_step].m_init != NULL) {
        s_stepTbl[m_step].m_init(this);
    }
    mediaCursorStateMain();
}

void IfSnapSaveTask::scanMediaMain() {
    switch (m_scanState) {
    case 0:
        if (m_scanEnable && m_collection->m_busy == 0) {
            if (!m_scanned) {
                m_collection->scanAll(0, 0);
                m_scanned = true;
            } else {
                m_collection->scan(1, 0, 0);
            }
            m_scanState = 1;
        }
        break;
    case 1:
        if (m_collection->m_busy == 0) {
            updateMediaFreeState();
            m_scanWait = 60;
            m_scanState = 2;
        }
        break;
    case 2:
        if (--m_scanWait <= 0) {
            m_scanState = 0;
        }
        break;
    }
}

void IfSnapSaveTask::printMediaStatus(u32 msgIndex, u32 lineIndex, s32 status, u32 freeSize) {
    MuMsg* msg = m_msg;
    if (status == 1) {
        char buf[0x100];
        int length = fn_800F227C(this, buf, freeSize, 1);
        msg->printData(msgIndex, buf, length);
    } else {
        switch (status) {
        case 2:
            lineIndex = 0x4E;
            break;
        case 3:
            lineIndex = 0x51;
            break;
        case 4:
            lineIndex = 0x53;
            break;
        case 5:
            lineIndex = 0x30;
            break;
        }
        msg->printIndex(msgIndex, lineIndex);
    }
}

// TODO: clean up, give variables real names
namespace jj_800F27C8 {

struct Result { unsigned int width, height, size; };
extern "C" int fn_80260730(void*, void*, unsigned int, unsigned char, unsigned char, unsigned int, Result*);
extern "C" int fn_802608BC(void*, void*, unsigned int, void*, unsigned int, unsigned char, unsigned char, unsigned int);

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
extern "C" void* fn_800F27C8(void* self, void* data, unsigned int size) {
    unsigned char work[0x1c08];
    Result result;
    void* output;
    void* copy = gfHeapManager::alloc(*(Heaps::HeapType*)((char*)self + 0xd4), size, 0x20);
    memcpy(copy, data, size);
    fn_80260730(work, copy, size, 6, 4, 0, &result);
    output = gfHeapManager::alloc(*(Heaps::HeapType*)((char*)self + 0xd4), result.size, 0x20);
    fn_802608BC(work, copy, size, output, result.size, 6, 4, 0);
    gfHeapManager::free(copy);
    return output;
}
}

s32 IfSnapSaveTask::getState() {
    if (m_step != 0) {
        return 0;
    }
    if (fn_800C39D8(m_collection)) {
        return m_result;
    }
    return 0;
}

void IfSnapSaveTask::photoStepNoneInit(IfSnapSaveTask* task) { }

void IfSnapSaveTask::photoStepShootInit(IfSnapSaveTask* task) {
    MuObject* obj;
    int i = 0;
    // BYTES: use the task base so the load carries the object array offset.
    u8* cursor = reinterpret_cast<u8*>(task);
    while (i < 6) {
        MuObject* item = *reinterpret_cast<MuObject**>(cursor + offsetof(IfSnapSaveTask, m_objects));
        if (item != NULL) {
            task->m_scnGroup->Remove(item->m_sceneModel);
        }
        i++;
        cursor += sizeof(MuObject*);
    }
    if (task->m_expand != NULL) {
        task->m_scnGroup->Remove(task->m_expand);
    }
    obj = task->m_objects[0];
    task->m_scnGroup->Insert(task->m_scnGroup->sceneItemsCount, obj->m_sceneModel);
    obj->setFrameNode(0.0f);
    obj->setFrameMatCol(0.0f);
    obj->m_modelAnim->m_anmObjChrRes->SetUpdateRate(s_frameOne[0]);
    obj->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(s_frameOne[0]);
    task->unkC8 = OSGetTime();
}

s32 IfSnapSaveTask::photoStepShootMain(IfSnapSaveTask* task) {
    MuObject* obj = task->m_objects[0];
    if (obj->m_modelAnim->m_anmObjChrRes->GetFrame() < 7.0f) {
        return task->m_step;
    }
    obj->setFrameNode(7.0f);
    obj->setFrameMatCol(7.0f);
    obj->m_modelAnim->m_anmObjChrRes->SetUpdateRate(0.0f);
    obj->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(0.0f);
    return 2;
}

void IfSnapSaveTask::photoStepCaptureInit(IfSnapSaveTask* task) {
    gfApplication* app = g_gfApplication;
    task->m_stepWork.m_count = 0;
    app->unkED |= 2;
    app->unk10C = task->m_captureBuffer;
    task->unkC0 = 0;
    memset(task->m_jpegBuffer, 0, 0x19008);
}

// TODO: clean up, give variables real names
namespace jj_800F2AEC {
extern "C" void __dt__8gfThreadFv(void*, int);
extern "C" void __dl__FPv(void*);
struct ThreadEx {
    char pad[0x340];
    union {
        struct { u32 m340a : 8; u32 m340b : 8; u32 m340c : 16; };
        struct { u16 m340; u16 m342; };
    };
    u16 m344;
    char pad346[2];
    u32 m348;
    u32 m34c;
    void* m350;
    char pad354[4];
    void* m358;
};
struct Self {
    char pad00[0x60];
    int result;
    int counter;
    char pad68[0x1C];
    void* buffer84;
    unsigned char* buffer88;
    char pad8c[0x10];
    char object9c[8];
    void* objecta4;
    char pada8[0x14];
    void* objectbc;
    int state;
    gfThread* thread;
    int c8;
    int cc;
    char padd0[4];
    int d4;
};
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
static inline gfPadStatus getRaw() {
    gfPadStatus status;
    g_gfPadSystem->getSysPadStatus(0xF0, &status);
    return status;
}
static inline int getDirection() {
    PadCopy b(*(PadCopy*)&getRaw());
    if ((b.words[1] & 8) || ((signed char)b.b1 > 30)) return 1;
    if ((b.words[1] & 4) || ((signed char)b.b1 < -30)) return 2;
    if ((b.words[1] & 2) || ((signed char)b.b0 > 30)) return 3;
    if ((b.words[1] & 1) || ((signed char)b.b0 < -30)) return 4;
    return 0;
}
extern "C" void setData__16nteFileDataPhotoFPvUl(void*, const void*, unsigned int);
extern "C" void createSection__10nteSectionFP20nteFileDataPhotoBasexQ25Heaps8HeapTypeUcPv(void*, void*, int, int, int, int, int);
}

s32 IfSnapSaveTask::photoStepCaptureMain(IfSnapSaveTask* task) {
    using namespace jj_800F2AEC;
    Self* self = reinterpret_cast<Self*>(task);
    switch (self->state) {
    case 0:
        if (++self->counter == 2) {
            ThreadEx* t = (ThreadEx*)self->thread;
            t->m340b = self->d4;
            void* buffer = self->buffer84;
            char* data = (char*)self->buffer88 + 8;
            t = (ThreadEx*)self->thread;
            t->m342 = 0x280;
            t->m344 = 0x1E0;
            t->m348 = 6;
            t->m34c = 0x19000;
            t->m350 = buffer;
            t->m358 = data;
            OSResumeThread((OSThread*)((char*)self->thread + 8));
            self->state = 1;
        }
        break;
    case 1: {
        gfThread* t = self->thread;
        if (((s32)*(u32*)((char*)t + 0x340) >> 24) == 2) {
            self->state = 2;
            self->counter = 0;
            if (t != 0) {
                __dt__8gfThreadFv(t, 0);
                __dl__FPv(t);
            }
            self->thread = 0;
            gfHeapManager::free(self->buffer84);
            self->buffer84 =
                jj_800F27C8::fn_800F27C8(self, (char*)self->buffer88 + 8, 0x19000);
            unsigned char* p = self->buffer88;
            p[0] = (((u8*)g_GameGlobal->getGlobalRecordMenuDatap())[0x28] >> 7) & 1;
            *(u32*)(p + 4) = 0x19000;
            setData__16nteFileDataPhotoFPvUl(self->objectbc, self->buffer88, 0x19008);
            createSection__10nteSectionFP20nteFileDataPhotoBasexQ25Heaps8HeapTypeUcPv(self->object9c, self->objectbc, self->c8, self->cc, self->d4, 0, 0);
            void* buffer = self->buffer84;
            createSection__10nteSectionFP20nteFileDataPhotoBasexQ25Heaps8HeapTypeUcPv(self->object9c, self->objectbc, self->c8, self->cc, self->d4, 0, 0);
            self->objecta4 = buffer;
        }
        break;
    }
    case 2: {
        PadCopy a(*(PadCopy*)&getRaw());
        int dir = getDirection();
        if (a.words[3] != 0 || dir != 0 || ++self->counter >= 0xB4)
            return 3;
        break;
    }
    }
    return self->result;
}

void IfSnapSaveTask::photoStepFadeInit(IfSnapSaveTask* task) {
    MuObject* obj = task->m_objects[0];
    task->m_scnGroup->Remove(obj->m_sceneModel);
    task->m_scnGroup->Insert(task->m_scnGroup->sceneItemsCount, obj->m_sceneModel);
    obj->setFrameNode(8.0f);
    obj->setFrameMatCol(8.0f);
    obj->m_modelAnim->m_anmObjChrRes->SetUpdateRate(s_frameOne[0]);
    obj->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(s_frameOne[0]);
    MuObject* photoObj = task->m_objects[1];
    float frame;
    if (task->m_kind != 1) {
        photoObj->changeMaterialTex("PausePhotoMat", task->unkA4, 0xA0, 0x78);
        frame = static_cast<float>(reinterpret_cast<IfSnapSaveMenuBits*>(g_GameGlobal->getGlobalRecordMenuDatap())->m_isWide);
    } else {
        frame = 2.0f;
    }
    photoObj->setFrameVisible(frame);
    photoObj->m_modelAnim->m_anmObjVisRes->SetUpdateRate(0.0f);
}

s32 IfSnapSaveTask::photoStepFadeMain(IfSnapSaveTask* task) {
    MuObject* object = task->m_objects[0];
    gfPadStatus pad;
    pad = g_gfPadSystem->getSysPadStatus(0xF0);
    if (object->m_modelAnim->m_anmObjChrRes->GetFrame() >= 10.0f || pad.m_buttonsPressedThisFrame.bits != 0) {
        object->setFrameNode(10.0f);
        object->setFrameMatCol(10.0f);
        object->m_modelAnim->m_anmObjChrRes->SetUpdateRate(0.0f);
        object->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(0.0f);
        if (task->m_kind != 2) {
            g_sndSystem->playSE((SndID)1, -1, 0, 0, -1);
        }
        bool scanned;
        for (int mediaIndex = 0; mediaIndex < 2; mediaIndex++) {
            if (task->m_media[mediaIndex].m_status == 0) {
                scanned = false;
                goto scanComplete;
            }
        }
        scanned = true;
    scanComplete:
        if (scanned) {
            if (task->unkD8) {
                task->m_scnGroup->Insert(task->m_scnGroup->sceneItemsCount, task->m_expand);
                return 7;
            }
            return 5;
        }
        return 4;
    }
    return task->m_step;
}

void IfSnapSaveTask::photoStepMediaScanWaitInit(IfSnapSaveTask* task) {
    task->m_scanEnable = true;
}

s32 IfSnapSaveTask::photoStepMediaScanWaitMain(IfSnapSaveTask* task) {
    // MATCH-ONLY: the early exit keeps the native per-drive branches.
    bool scanned;
    for (int i = 0; i < 2; i++) {
        if (task->m_media[i].m_status == 0) {
            scanned = false;
            goto done;
        }
    }
    scanned = true;
done:
    if (!scanned) {
        return task->m_step;
    }
    if (task->unkD8) {
        task->m_scnGroup->Insert(task->m_scnGroup->sceneItemsCount, task->m_expand);
        return 7;
    }
    return 5;
}

static inline u32 snapBlocks(u32 size) {
    return (size + 0x1FFFF) / 0x20000;
}

static inline bool snapHasRoom(IfSnapSaveTask* task, int slot) {
    u32 blocks = snapBlocks(task->m_section.getSize());
    bool enough = false;
    if (task->m_media[slot].m_status == 1 && task->m_media[slot].m_free >= blocks) {
        enough = true;
    }
    return enough;
}

static inline void snapRemoveAll(IfSnapSaveTask* task) {
    for (int i = 0; i < 6; i++) {
        if (task->m_objects[i] != NULL) {
            task->m_scnGroup->Remove(task->m_objects[i]->m_sceneModel);
        }
    }
}

// HYPOTHESIS: the cursor states (indices of s_cursorTbl) that the media selection starts on.
enum { SelectCursor_Media1 = 0, SelectCursor_Media0 = 5 };

static inline void snapSelectInit(IfSnapSaveTask* task) {
    snapRemoveAll(task);
    if (task->m_expand != NULL) {
        task->m_scnGroup->Remove(task->m_expand);
    }
    task->m_scnGroup->Insert(task->m_scnGroup->sceneItemsCount, task->m_objects[0]->m_sceneModel);
    task->m_scnGroup->Insert(task->m_scnGroup->sceneItemsCount, task->m_expand);
    char buf[0x80];
    int length = fn_800F227C(task, buf, snapBlocks(task->m_section.getSize()), 0);
    task->m_msg->printData(0, buf, length);
    {
        bool enough = snapHasRoom(task, 1);
        MuObject* obj = task->m_objects[3];
        nw4r::g3d::ScnGroup* expand = task->m_expand;
        int disabled = !enough;
        expand->Remove(obj->m_sceneModel);
        if (disabled) {
            PushBack__Q34nw4r3g3d12ScnMdlExpandFPQ34nw4r3g3d6ScnObjPCc(expand, obj->m_sceneModel, s_errorTbl[1].m_nodeName);
            obj->setFrameVisible(disabled == 1 ? 0.0f : s_frameOne[0]);
        }
        if (task->m_media[1].m_status != 0) {
            task->printMediaStatus(1, 1, task->m_media[1].m_status, task->m_media[1].m_free);
        } else {
            task->m_msg->printf(1, "");
        }
    }
    {
        bool enough = snapHasRoom(task, 0);
        MuObject* obj = task->m_objects[4];
        nw4r::g3d::ScnGroup* expand = task->m_expand;
        int disabled = !enough;
        expand->Remove(obj->m_sceneModel);
        if (disabled) {
            PushBack__Q34nw4r3g3d12ScnMdlExpandFPQ34nw4r3g3d6ScnObjPCc(expand, obj->m_sceneModel, s_errorTbl[0].m_nodeName);
            obj->setFrameVisible(disabled == 1 ? 0.0f : s_frameOne[0]);
        }
        if (task->m_media[0].m_status != 0) {
            task->printMediaStatus(2, 0, task->m_media[0].m_status, task->m_media[0].m_free);
        } else {
            task->m_msg->printf(2, "");
        }
    }
    if (task->unk68 == 2) {
        if (!snapHasRoom(task, 0) && snapHasRoom(task, 1)) {
            task->unk68 = 1;
        } else {
            task->unk68 = 0;
        }
    }
    task->mediaCursorStateInit(task->unk68 == 0 ? SelectCursor_Media0 : SelectCursor_Media1);
}

void IfSnapSaveTask::photoStepSelectMediaInit(IfSnapSaveTask* task) {
    snapSelectInit(task);
}

static inline void playMenuSE(int id) {
    g_sndSystem->playSE((SndID)id, -1, 0, 0, -1);
}

// HYPOTHESIS: inline functions in the original (both step functions below have a copy of them).
static inline bool isMediaEnough(IfSnapSaveTask* task, const IfSnapSaveMedia& media) {
    u32 blocks = (task->m_section.getSize() + 0x1FFFF) / 0x20000;
    bool enough = false;
    if (media.m_status == 1 && media.m_free >= blocks) {
        enough = true;
    }
    return enough;
}

// Shows the state of a media: the mark of a media that can not be used and the text of its free size.
static inline void updateMediaPanel(IfSnapSaveTask* task, int index) {
    IfSnapSaveMedia media = task->m_media[index];
    u32 blocks = (task->m_section.getSize() + 0x1FFFF) / 0x20000;
    bool enough = false;
    if (media.m_status == 1 && media.m_free >= blocks) {
        enough = true;
    }
    nw4r::g3d::ScnGroup* expand = task->m_expand;
    MuObject* obj = task->m_objects[s_errorTbl[index].m_objIndex];
    int disabled = !enough;
    expand->Remove(obj->m_sceneModel);
    if (disabled) {
        PushBack__Q34nw4r3g3d12ScnMdlExpandFPQ34nw4r3g3d6ScnObjPCc(expand, obj->m_sceneModel, s_errorTbl[index].m_nodeName);
        obj->setFrameVisible(disabled == 1 ? 0.0f : s_frameOne[0]);
    }
    if (media.m_status != 0) {
        task->printMediaStatus(s_mediaMsgTbl[index], index, media.m_status, media.m_free);
    } else {
        task->m_msg->printf(s_mediaMsgTbl[index], "");
    }
}

s32 IfSnapSaveTask::photoStepSelectMediaMain(IfSnapSaveTask* task) {
    int i;
    int cursor = 5;
    if (task->unk68 == 1) {
        cursor = 0;
    }
    IfSnapSaveTask* self = task;
    for (i = 0; i < 2; i++) {
        updateMediaPanel(self, i);
    }
    jj_800F2AEC::PadCopy pad(*(jj_800F2AEC::PadCopy*)&jj_800F2AEC::getRaw());
    int direction = jj_800F2AEC::getDirection();
    if (direction == 3 && task->unk68 == 1) {
        playMenuSE(0);
        cursor = 5;
        task->unk68 = 0;
    }
    if (direction == 4 && task->unk68 == 0) {
        playMenuSE(0);
        cursor = 0;
        task->unk68 = 1;
    }
    task->mediaCursorStateInit(cursor);
    if ((pad.words[3] & GF_PAD_BUTTON_BIT_A) && task->m_media[task->unk68].m_status != 0) {
        if (isMediaEnough(task, task->m_media[task->unk68])) {
            playMenuSE(1);
            return 7;
        }
        playMenuSE(3);
        return 6;
    }
    if (pad.words[3] & GF_PAD_BUTTON_BIT_B) {
        playMenuSE(2);
        task->m_result = 2;
        return 11;
    }
    return task->m_step;
}

#pragma push
#pragma opt_propagation off
void IfSnapSaveTask::photoStepErrorInit(IfSnapSaveTask* task) {
    u32 index = task->unk68;
    IfSnapSaveMedia* media = &task->m_media[index];
    MuObject* obj = task->m_objects[s_errorTbl[index].m_objIndex];
    nw4r::g3d::ScnGroup* expand = task->m_expand;
    expand->Remove(obj->m_sceneModel);
    PushBack__Q34nw4r3g3d12ScnMdlExpandFPQ34nw4r3g3d6ScnObjPCc(expand, obj->m_sceneModel, s_errorTbl[index].m_nodeName);
    obj->setFrameVisible(s_frameOne[0]);
    u32 lineIndex;
    switch (media->m_status) {
    case 1:
        lineIndex = 0x50;
        if (task->unk68 == 0) {
            lineIndex = 0x4F;
        }
        break;
    case 2:
        lineIndex = 0x4E;
        break;
    case 3:
        lineIndex = 0x51;
        break;
    case 4:
        lineIndex = 0x52;
        break;
    case 5:
        lineIndex = 0x30;
        break;
    }
    u32 msgIndex = 5;
    if (task->unk68 == 0) {
        msgIndex = 4;
    }
    task->m_msg->printIndex(msgIndex, lineIndex);
    task->m_stepWork.m_count = 0;
}
#pragma pop

s32 IfSnapSaveTask::photoStepErrorMain(IfSnapSaveTask* task) {
    if (++task->m_stepWork.m_count < 15) {
        return task->m_step;
    }
    gfPadStatus pad;
    pad = g_gfPadSystem->getSysPadStatus(0xF0);
    if ((pad.m_buttonsPressedThisFrame.bits & GF_PAD_BUTTON_BIT_A) || task->m_stepWork.m_count >= 420) {
        g_sndSystem->playSE((SndID)1, -1, 0, 0, -1);
        u32 messageIndex = 5;
        if (task->unk68 == 0) {
            messageIndex = 4;
        }
        task->m_msg->printf(messageIndex, "");
        return 5;
    }
    return task->m_step;
}

void IfSnapSaveTask::photoStepConfirmStartInit(IfSnapSaveTask* task) {
    task->mediaCursorStateInit(task->unk68 == 0 ? 6 : 1);
    int msgIndex = 2;
    if (task->unk68 == 0) {
        msgIndex = 1;
    }
    task->m_msg->printf(msgIndex, "");
    nw4r::g3d::ScnGroup* expand = task->m_expand;
    expand->Remove(task->m_objects[3]->m_sceneModel);
    expand->Remove(task->m_objects[4]->m_sceneModel);
}

s32 IfSnapSaveTask::photoStepConfirmStartMain(IfSnapSaveTask* task) {
    // MATCH-ONLY: a loop-shaped test reproduces the native block order.
    while (task->m_cursorState == 6 || task->m_cursorState == 1) {
        return task->m_step;
    }
    return 8;
}

void IfSnapSaveTask::photoStepConfirmInit(IfSnapSaveTask* task) {
    task->mediaCursorStateInit(task->unk68 == 0 ? 7 : 2);
    MuObject* obj = task->m_objects[2];
    task->m_scnGroup->Insert(task->m_scnGroup->sceneItemsCount, obj->m_sceneModel);
    task->m_stepWork.m_flag = true;
    obj->setFrameNode(0.0f);
}

static inline void updateConfirmPanel(IfSnapSaveTask* task, int index) {
    IfSnapSaveMedia media = task->m_media[index];
    u32 blocks = (task->m_section.getSize() + 0x1FFFF) / 0x20000;
    bool enough = false;
    if (media.m_status == 1 && media.m_free >= blocks) {
        enough = true;
    }
    nw4r::g3d::ScnGroup* expand = task->m_expand;
    MuObject* obj = task->m_objects[s_errorTbl[index].m_objIndex];
    // BYTES: compare as a bool here, then as a signed integer for the visibility frame.
    bool disabled = enough == false;
    expand->Remove(obj->m_sceneModel);
    if (disabled) {
        PushBack__Q34nw4r3g3d12ScnMdlExpandFPQ34nw4r3g3d6ScnObjPCc(expand, obj->m_sceneModel, s_errorTbl[index].m_nodeName);
        obj->setFrameVisible(static_cast<int>(disabled) == 1 ? 0.0f : s_frameOne[0]);
    }
    if (media.m_status != 0) {
        task->printMediaStatus(s_mediaMsgTbl[index], index, media.m_status, media.m_free);
    } else {
        task->m_msg->printf(s_mediaMsgTbl[index], "");
    }
}

s32 IfSnapSaveTask::photoStepConfirmMain(IfSnapSaveTask* task) {
    int media = task->unk68;
    updateConfirmPanel(task, media);
    jj_800F2AEC::PadCopy pad(*(jj_800F2AEC::PadCopy*)&jj_800F2AEC::getRaw());
    int direction = jj_800F2AEC::getDirection();
    if (direction == 3 && task->m_stepWork.m_flag) {
        playMenuSE(0);
        task->m_stepWork.m_flag = false;
        task->m_objects[2]->setFrameNode(s_frameOne[0]);
    }
    if (direction == 4 && !task->m_stepWork.m_flag) {
        playMenuSE(0);
        task->m_stepWork.m_flag = true;
        task->m_objects[2]->setFrameNode(0.0f);
    }
    if (pad.words[3] & GF_PAD_BUTTON_BIT_A) {
        int step;
        if (task->m_stepWork.m_flag) {
            playMenuSE(1);
            step = 9;
        } else {
            playMenuSE(2);
            step = 5;
        }
        task->m_scnGroup->Remove(task->m_objects[2]->m_sceneModel);
        return step;
    }
    if (pad.words[3] & GF_PAD_BUTTON_BIT_B) {
        playMenuSE(2);
        task->m_scnGroup->Remove(task->m_objects[2]->m_sceneModel);
        return 5;
    }
    return task->m_step;
}

void IfSnapSaveTask::photoStepSavingInit(IfSnapSaveTask* task) {
    MuObject* obj;
    const IfSnapSaveSavingData* data = &s_savingTbl[task->unk68];
    task->mediaCursorStateInit(data->m_cursorState);
    obj = task->m_objects[5];
    task->m_scnGroup->Insert(task->m_scnGroup->sceneItemsCount, obj->m_sceneModel);
    Vec3f pos(0.0f, -3.0f, 0.0f);
    obj->setTrans(&pos);
    obj->setFrame(0.0f);
    obj->m_modelAnim->setUpdateRate(s_frameOne[0]);
    task->m_msg->printIndex(3, data->m_lineIndex);
    task->unk94 = 0x78;
    task->unk98 = 0;
    task->m_scanEnable = false;
    g_gfShutdownManager.unkD = false;
}

void gmAddStageEditCount(u32 count);
// BYTES: the key is passed by value in the symbol, but the original hands over the record's own key without a copy.
extern "C" void overwriteIf1000__12muCollectionFQ212muCollection7FileKeyii(muCollection* collection,
                                                                          const muCollection::FileKey* key, int size,
                                                                          int unk);

// The save step: the confirmed snapshot, replay or stage is written through the collection (an edited stage that was
// already saved is overwritten), and the result of the request picks the next step.
static inline gmStageEditData* getStageEditData_() { return g_GameGlobal->m_stageEditData; }
static inline bool isSaved_(muCollection* c) { return c->m_result == 0; }
s32 IfSnapSaveTask::photoStepSavingMain(IfSnapSaveTask* task) {
    gmStageEditData* stageEdit;
    bool isSaved;
    u32 data;
    u32 size;
    switch (task->unk98) {
    case 0:
        if (g_gfHomeMenu->setBan(1, 5) && task->m_collection->m_busy == 0) {
            if (task->unkD8 != 0) {
                gmStageEditData* stageEdit = g_GameGlobal->m_stageEditData;
                stageEdit->m_isNew = (task->unk68 == 0) == (stageEdit->m_cursor == 0);
                task->unkD8 = stageEdit->m_isNew;
            }
            data = reinterpret_cast<u32>(task->m_section.getData());
            size = task->m_section.getSize();
            if (task->unkD8 != 0) {
                overwriteIf1000__12muCollectionFQ212muCollection7FileKeyii(
                    task->m_collection,
                    reinterpret_cast<muCollection::FileKey*>(&g_GameGlobal->m_stageEditData->m_cursor), data, size);
            } else {
                // HYPOTHESIS: the arguments are the drive, the data and its size (see mu/mu_collection.h).
                task->m_collection->write(reinterpret_cast<void*>(task->unk68 != 0), data, size);
            }
            task->unk98 = 1;
        }
        break;
    case 1:
        if (task->m_collection->m_busy == 0) {
            stageEdit = getStageEditData_();
            isSaved = task->m_collection->m_result == 0;
            if (task->unkD8 != 0 && isSaved) {
                task->m_collection->erase(*reinterpret_cast<muCollection::FileKey*>(&stageEdit->m_cursor));
                task->unk98 = 2;
            } else {
                task->m_scanEnable = true;
                task->unk98 = 3;
            }
            if (isSaved || task->m_collection->m_result == 1) {
                if (task->m_kind == 2 && task->unkD8 == 0) {
                    gmAddStageEditCount(1);
                }
                if (isSaved) {
                    stageEdit->m_isNew = true;
                    task->unkD8 = 1;
                    stageEdit->m_cursor = task->unk68 != 0;
                    strcpy(stageEdit->m_name, task->m_collection->m_fileName.m_name);
                }
            } else {
                stageEdit->m_isNew = false;
                task->unkD8 = 0;
            }
        }
        break;
    case 2:
        if (task->m_collection->m_busy == 0) {
            task->m_scanEnable = true;
            task->unk98 = 3;
        }
        break;
    }
    if (task->unk98 != 3) {
        return task->m_step;
    }
    if (task->m_cursorState == 8 || task->m_cursorState == 3) {
        return task->m_step;
    }
    task->m_scnGroup->Remove(task->m_objects[5]->m_sceneModel);
    task->m_msg->printf(3, "");
    if (task->m_collection->m_result != 0 && task->m_collection->m_result != 1) {
        g_gfHomeMenu->setBan(0, 5);
        g_gfShutdownManager.unkD = true;
        return 5;
    }
    return 10;
}

void IfSnapSaveTask::photoStepDoneInit(IfSnapSaveTask* task) {
    task->m_stepWork.m_count = 0;
    g_sndSystem->playSE((SndID)0x27, -1, 0, 0, -1);
    task->m_msg->printIndex(3, 0x4C);
}

s32 IfSnapSaveTask::photoStepDoneMain(IfSnapSaveTask* task) {
    if (++task->m_stepWork.m_count < 15) {
        return task->m_step;
    }
    gfPadStatus pad;
    pad = g_gfPadSystem->getSysPadStatus(0xF0);
    if ((pad.m_buttonsPressedThisFrame.bits & GF_PAD_BUTTON_BIT_A) || task->m_stepWork.m_count >= 60) {
        g_gfHomeMenu->setBan(0, 5);
        g_gfShutdownManager.unkD = true;
        task->m_msg->printf(3, "");
        task->m_result = 1;
        return 11;
    }
    return task->m_step;
}

void IfSnapSaveTask::photoStepWaitMediaInit(IfSnapSaveTask* task) {
    task->m_scanEnable = false;
}

s32 IfSnapSaveTask::photoStepWaitMediaMain(IfSnapSaveTask* task) {
    if (task->m_collection->m_busy == 0) {
        return 0;
    }
    return task->m_step;
}
