#define SQ_ADVENTURE_IMPL // the character sets of gmAdvData as std::bitset
#define IF_STANDARD_TASK_PRELOAD_INLINE
#define IF_STANDARD_TASK_CHECK_LOAD_INLINE
#define AUTO_PTR_CTOR_DEFAULT_ARG
#include <sq/sq_bitset.h>
// muAdvSaveLoadTask with muAdvSaveTask and muAdvLoadTask: the save and load menus of the adventure mode.
#include <types.h>

#include <gf/gf_task.h>
#include <gf/gf_3d_scene.h>
#include <gf/gf_file_io_handle.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_model.h>
#include <gf/gf_pad_status.h>
#include <gm/gm_global.h>
#include <math.h>
#include <memory.h>
#include <mu/adv/mu_adv_saveload.h>
#include <ms/ms_message.h>
#include <mu/menu.h>
#include <nw4r/g3d/g3d_anmclr.h>
#include <nw4r/g3d/g3d_anmtexpat.h>
#include <nw4r/g3d/g3d_anmvis.h>
#include <nw4r/math.h>
#include <snd/snd_system.h>
#include <stdio.h>
#include <string.h>

inline muRecorder::Data::~Data() { reset(0); }

// muMenuController::getPadStatus(merge...): the pad status of the pads of the controller, merged (main.dol, no name).
extern "C" gfPadStatus fn_800B9F90(muMenuController* controller, int unk);
// muMenuController::getControllerID() (main.dol, no name).
extern "C" u8 fn_800BA3D8(muMenuController* controller);
// GameGlobal::setAdventureSaveData(data) (main.dol, no name).
extern "C" void fn_8004EFA8(GameGlobal* global, const void* data);
// nw4r::g3d::ScnGroup::Construct(allocator, size, maxChildren) (main.dol, no name).
extern "C" nw4r::g3d::ScnGroup* fn_801AB6CC(MEMAllocator* allocator, u32* size, int maxChildren);

// The selected character of the save data to the number of its picture.
static short lbl_40_data_17DC0[34] = { 0,  1,  2,  3,  4,  5,  6,  7,  8,  9,  10, 11, 12, 13, 14, 15, 16,
                                       17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33 };

// MATCH-ONLY: the original calls it from renderPre.
#pragma auto_inline off
// TODO: clean up, give variables real names
namespace jj_42DF8 {
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

struct GXColor {
    u8 r, g, b, a;
};

struct CopiedMatAccess {
    u32 data[13];
};

extern "C" {
void __ct__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFPQ34nw4r3g3d6ScnMdlUl(
    void*, void*, u32);
void* GetResMatChan__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFb(void*, bool);
void GXGetChanCtrl__Q34nw4r3g3d10ResMatChanCF12_GXChannelIDPUcP11_GXColorSrcP11_GXColorSrcP10_GXLightIDP12_GXDiffuseFnP9_GXAttnFn(void*, u32, u8*, s32*, s32*, s32*, s32*, s32*);
void GXSetChanCtrl__Q34nw4r3g3d10ResMatChanF12_GXChannelIDUc11_GXColorSrc11_GXColorSrc10_GXLightID12_GXDiffuseFn9_GXAttnFn(void*, u32, u8, s32, s32, s32, s32, s32);
void GXGetChanMatColor__Q34nw4r3g3d10ResMatChanCF12_GXChannelIDP8_GXColor(void*, u32, GXColor*);
void GXSetChanMatColor__Q34nw4r3g3d10ResMatChanF12_GXChannelID8_GXColor(void*, u32, GXColor);
}

extern "C" void fn_40_42DF8(MuObject* self, u32 index, s32 alpha) {
    CopiedMatAccess access;
    __ct__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFPQ34nw4r3g3d6ScnMdlUl(
        &access, self->m_scnMdl, index);
    void* channels = GetResMatChan__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFb(&access, true);
    u32 channel = 2;

    for (s32 i = 0; i < 2; ++i) {
        s32 source, light, diffuse, attenuation, mask;
        u8 enable;
        GXColor color;

        GXGetChanCtrl__Q34nw4r3g3d10ResMatChanCF12_GXChannelIDPUcP11_GXColorSrcP11_GXColorSrcP10_GXLightIDP12_GXDiffuseFnP9_GXAttnFn(&channels, channel, &enable, &source, &light,
                    &diffuse, &attenuation, &mask);
        light = 0;
        GXSetChanCtrl__Q34nw4r3g3d10ResMatChanF12_GXChannelIDUc11_GXColorSrc11_GXColorSrc10_GXLightID12_GXDiffuseFn9_GXAttnFn(&channels, channel, enable, source, light,
                    diffuse, attenuation, mask);
        GXGetChanMatColor__Q34nw4r3g3d10ResMatChanCF12_GXChannelIDP8_GXColor(&channels, channel, &color);
        color.a = color.a * alpha / 255;
        GXSetChanMatColor__Q34nw4r3g3d10ResMatChanF12_GXChannelID8_GXColor(&channels, channel, color);
        channel = 3;
    }
}
}

#pragma auto_inline reset

// The adventure save data as GameGlobal::getAdventureSaveData puts it together: the offsets of two parts, the name of the
// player and the adventure data.
struct muAdvSaveData {
    u32 m_nameOffset;       // 0x00
    u32 m_dataOffset;       // 0x04
    u32 m_date;             // 0x08
    u8 m_isUsed;            // 0x0C
    u8 m_pad0D;
    wchar_t m_name[9];      // 0x0E HYPOTHESIS: the length
    gmAdvData m_advData;    // 0x20
};

// The numbers of the characters (bits of gmAdvData's character set) of the pictures of a panel, -1 for none.
struct muAdvSaveCharaList {
    int m_no[42];
};

// Fills in the panel of a slot from its save data (NULL: the slot is empty).
void muAdvSaveLoadTask::SlotInfo::set(int id, void* data) {
    muAdvSaveData* save = static_cast<muAdvSaveData*>(data);
    m_id = id;
    if (!save) {
        m_enabled = false;
        return;
    }
    muAdvSaveCharaList ids = { { 0, 1, 2, 3, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 19, 20, 21, 22, 24, 25, 4, 26, 27, 28, -1, -1, -1, -1, 35, 36, 37, 38, 39, 23, -1, 40, -1, 41, 42, 43 } };
    gmAdvData* adv = &save->m_advData;
    m_enabled = save->m_isUsed != 0;
    if (m_enabled) {
        m_kind = adv->unk5FC;
        m_ticks = adv->m_playTicks;
        int percent = (int)adv->m_unk2A8;
        m_count = 42;
        m_value = percent;
        m_mode = adv->m_globalFlags[31];
        m_count = 0;
        for (int i = 0; i < 42; ++i) {
            int no = ids.m_no[i];
            bool usable;
            if (i == 26) {
                // Any of the three Pokemon of the trainer.
                usable = adv->unk4898[29] || adv->unk4898[31];
                if (!usable) usable = adv->unk4898[33];
            } else {
                usable = no >= 0;
                if (usable) usable = adv->unk4898[no];
            }
            if (usable) {
                // A character that turned into another one is not shown twice.
                int other = -1;
                switch (no) {
                case 15: other = 14; break;
                case 4: other = 3; break;
                }
                bool hasOther = other >= 0;
                if (hasOther) hasOther = adv->unk4898[other];
                if (hasOther) usable = false;
                if (usable) {
                    u8 count = m_count;
                    m_list[count] = i;
                    m_count = count + 1;
                }
            }
        }
        Message::utf16to8(m_name, save->m_name);
        int selected = 0;
        for (int i = 0; i < 34; ++i) {
            if (adv->m_levels[i].m_kind) selected = i;
        }
        if (m_mode) selected = adv->unk2B0;
        m_selected = selected;
        m_mapped = lbl_40_data_17DC0[m_selected];
    }
}

// BYTES: the functions of the names come after SlotInfo::set (the order of the strings of the inline functions).
#include <mu/mu_vc_trial_name.h>

// A text of the message file: where it is and how long it is.
struct muVCTrialMsgText {
    const char* m_text;
    int m_size;

    muVCTrialMsgText(MuMsg* msg, u32 index) { m_text = msg->getMsgData(index, &m_size); }
};

// A text that is put together from several texts of the message file.
template <int N>
struct muVCTrialText {
    char m_data[N];
    int m_size;

    muVCTrialText() : m_size(0) { }
    void append(const char* text, u32 size) {
        char* dst = m_data + m_size;
        int used = m_size;
        memcpy(dst, text, size);
        m_size = used + size;
    }
    void append(const muVCTrialMsgText& text) { append(text.m_text, text.m_size); }
    void append(int no) {
        muVCTrialName<N + 1> name;
        name.append(no);
        append(name.m_str, strlen(name.m_str));
    }
    // Appends a text, a number and another text.
    void append(const muVCTrialMsgText& before, const s32& no, const muVCTrialMsgText& after) {
        append(before);
        muVCTrialName<N + 1> name;
        name.append(no);
        append(name.m_str, strlen(name.m_str));
        append(after);
    }
};

// Makes a group for at most maxChildren objects on a model.
static inline nw4r::g3d::ScnMdlExpand* createExpand(Heaps::HeapType heap, int maxChildren, nw4r::g3d::ScnMdl* model) {
    MEMAllocator* allocator = gfHeapManager::getMEMAllocator(heap);
    return nw4r::g3d::ScnMdlExpand::Construct(allocator, NULL, maxChildren, model);
}

// Makes an object of a model file.
static inline MuObject* createObject(nw4r::g3d::ResFile* file, const char* name, int priority, Heaps::HeapType heap) {
    return MuObject::create(file, name, priority, NULL, heap);
}

// Takes the panels off the message window before they are deleted.
// HYPOTHESIS: an inline of the original without a name in the map (its loop variables are allocated like this one's).
static inline void detachPanels(muAdvSaveLoadTask* task) {
    for (u32 i = 0; i < 4; i++) {
        task->unk1888->detachMuObject(task->unk1580[i].unk0.get());
    }
}

muAdvSaveLoadTask::muAdvSaveLoadTask(const muAdvSaveTaskParam* param, Heaps::HeapType heap, Heaps::HeapType resHeap, bool p4)
    : StandardMenu("AdvSaveLoad", param->unk0, resHeap == Heaps::MenuResource ? resHeap : static_cast<Heaps::HeapType>(0xFF)),
      unk1AC(heap), unk1B0(resHeap), unk1B8(0), unk1BC(0), unk1414(0), unk1418(-1), unk141C(-1), unk1420(0),
      unk1421(true), unk1422(false), unk1424(0), unk1428(0), unk142C(0), unk1430(0), unk1434(0.0f), unk1438(0.0f),
      unk143C(0x10), unk1440(false), unk1441(p4), unk1442(false), unk1443(false), unk1444(0) {
    unk2C_b1 = false;
    g_gfSceneRoot->setClearDepthBufferState(gfSceneRoot::Layer_Info, true);
    m_unk42_5 = true;
}

muAdvSaveLoadTask::~muAdvSaveLoadTask() {
    g_gfSceneRoot->setClearDepthBufferState(gfSceneRoot::Layer_Info, false);
    detachPanels(this);
}

void muAdvSaveLoadTask::loadResource() {
    unk1448.request("/menu/common/Wait.brres", unk1B0, 0);
    unk147C.request("/menu/cmnwindow/wifi_notice_wnd.brres", unk1B0, 0);
    unk14B0.request("/menu/common/CharaFaceTex.brres", unk1B0, 0);
    unk14E4.request("/menu/adventure/name_sel.brres", unk1B0, 0);
    unk1518.request("/menu/msg/adv_save_load.msbin", unk1B0, 0);
    unk1530.request("/menu/msg/adv_selmap.msbin", unk1B0, 0);
    unk1548.request("/menu/msg/wifi_common.msbin", unk1B0, 0);
    muMenu::loadMenuSound();
}

static inline void* getFileData(const utility::AutoFile& file) { return file.m_handle.getBuffer(); }

// Creates the save data window of the task from its resource files.
static inline muRecorder* createRecorder(muAdvSaveLoadTask* task) {
    return new (task->unk1AC) muRecorder(1, task->unk1448, task->unk147C, getFileData(task->unk1548), task->unk1560.get(),
                                         0x20, task->unk1AC, task->unk1B0, 0, fn_800BA3D8(&task->m_controller), "muRecorder");
}

void muAdvSaveLoadTask::createModel() {
    muVCTrialName<33> pos("pos0");
    unk143C = 0x10;
    unk1560.reset(fn_801AB6CC(gfHeapManager::getMEMAllocator(unk1AC), NULL, 5));
    g_gfSceneRoot->add(gfSceneRoot::Layer_Info,
                       static_cast<nw4r::g3d::ScnMdl*>(static_cast<nw4r::g3d::ScnObj*>(unk1560.get())));
    nw4r::g3d::ScnGroup* group = unk1560.get();

    unk1564.reset(createObject(&unk14E4, "MenAdvMenu0000_TopN", unk143C++, unk1B0));
    group->Insert(group->Size(), unk1564->m_sceneModel);

    unk1568.reset(createObject(&unk14E4, "MenAdvSave0000_TopN", unk143C++, unk1B0));
    unk1578.reset(createExpand(unk1AC, 2, unk1568->m_sceneModel));
    group->Insert(group->Size(), unk1578.get());

    unk156C.reset(createObject(&unk14E4, "MenAdvSave0001_TopN", unk143C++, unk1B0));
    unk157C.reset(createExpand(unk1AC, 5, unk156C->m_sceneModel));
    group->Insert(group->Size(), unk157C.get());

    for (u32 i = 0; i < 4; i++) {
        SaveBox& box = unk1580[i];
        unk143C = 0x18;
        box.unk0.reset(createObject(&unk14E4, "MenAdvSave0002_TopN", unk143C++, unk1B0));
        MuObject* object = box.unk0.get();
        setVisAnim(object, 0);
        box.unk0->m_modelAnim->m_anmObjVisRes->SetUpdateRate(0.0f);
        object = box.unk0.get();
        setTexPatAnim(object, 0);
        box.unk0->m_modelAnim->m_anmObjTexPatRes->SetUpdateRate(0.0f);
        nw4r::g3d::ScnMdlExpand* expand = createExpand(unk1AC, 4, box.unk0->m_sceneModel);
        box.unkB8.reset(expand);
        {
            muVCTrialName<33> node = pos + (int)i;
            unk157C->PushBack(expand, node.m_str);
        }

        box.unk4.reset(createObject(&unk14E4, "MenAdvSave0003_TopN", unk143C, unk1B0));
        {
            muVCTrialName<33> node = pos + 0;
            box.unkB8->PushBack(box.unk4->m_sceneModel, node.m_str);
        }
        object = box.unk4.get();
        setTexPatAnim(object, 0);
        box.unk4->m_modelAnim->m_anmObjTexPatRes->SetUpdateRate(0.0f);
        object = box.unk4.get();
        setClrAnim(object, 0);
        box.unk4->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(0.0f);

        box.unk8.reset(createObject(&unk14E4, "MenAdvSave0004_TopN", unk143C, unk1B0));
        object = box.unk8.get();
        setNodeAnim(object, 0);
        object = box.unk8.get();
        setClrAnim(object, 0);
        object = box.unk8.get();
        setTexSrtAnim(object, 0);

        // MATCH-ONLY: the two names are constant references: only the one of the loop below is kept in a register.
        const char* const& mdlName = "MenAdvSave0005_TopN";
        box.unkC.reset(MuObject::create(&unk14E4, mdlName, unk143C, NULL, unk1B0));
        object = box.unkC.get();
        setNodeAnim(object, 0);
        box.unkC->m_modelAnim->m_anmObjChrRes->SetUpdateRate(0.0f);
        expand = createExpand(unk1AC, 42, box.unkC->m_sceneModel);
        box.unkBC.reset(expand);
        {
            muVCTrialName<33> node = pos + 2;
            box.unkB8->PushBack(expand, node.m_str);
        }
        for (u32 j = 0; j < 42; j++) {
            const char* const& name = "MenAdvSave0006_TopN";
            std::auto_ptr<MuObject>* face = &box.unk10[j];
            face->reset(MuObject::create(&unk14E4, name, unk143C++, NULL, unk1B0));
        }
    }

    unk1570.reset(createObject(&unk14E4, "MenAdvSave0007_TopN", unk143C++, unk1B0));
    MuObject* object = unk1570.get();
    setClrAnim(object, 0);

    unk1574.reset(createObject(&unk14E4, "MenAdvSave0010_TopN", unk143C++, unk1B0));
    {
        muVCTrialName<33> node = pos + 0;
        unk1578->PushBack(unk1574->m_sceneModel, node.m_str);
    }
    object = unk1574.get();
    setVisAnim(object, 1);
    unk1574->m_modelAnim->m_anmObjVisRes->SetUpdateRate(0.0f);
    object = unk1574.get();
    setClrAnim(object, 0);

    nw4r::g3d::ResMdl& resMdl = unk1574->m_resMdl;
    unk1880 = resMdl.GetResNode("upN");
    unk1884 = resMdl.GetResNode("downN");

    unk1B4.reset(createRecorder(this));
    initMsg();
    updatePanel();
}

void muAdvSaveLoadTask::initMsg() {
    unk1888.reset(MuMsg::create(1, unk1AC, unk1B0));
    unk1888->allocMsgBuf(0x100, 24);
    void* messages = unk1518.m_handle.getBuffer();
    unk1888->setMsgData(messages);
    u32 message = 0;
    for (u32 box = 0; box < 4; ++box) {
        for (int line = 0; line < 6; ++line, ++message) {
            float size = line <= 3 ? 1.0f / 12.0f : 1.0f / 18.0f;
            unk1888->attachScnMdlSimple(message, unk1580[box].unk0->m_sceneModel, line, size);
            MuMsg::AlignMode align;
            switch (line) {
            case 0: case 1: case 2: case 3: align = MuMsg::Align_Center; break;
            case 4: case 5: align = MuMsg::Align_Left; break;
            }
            unk1888->setAlignMode(message, align);
        }
    }
}

// A text of the message file by its number: where it is and how long it is.
struct muMsgIndexText {
    char* m_text;
    u32 m_size;

    muMsgIndexText(void* data, u32 index) { Message::getPrintIndexData(data, index, &m_text, &m_size); }
};

void muAdvSaveLoadTask::dispMsg(const SlotInfo& info, u32 panel, float scroll) {
    float visible = 1.0f;
    if (panel == 0) {
        visible = 1.0f - scroll;
    } else if (panel == 3) {
        visible = scroll;
    }
    u8 alpha = 255.0f * visible;
    u32 first = panel * 6;
    u32 line = first;
    unk1888->setFontColor(line++, 0, 0, 0, alpha);
    unk1888->setFontColor(line++, 0x48, 0x23, 5, alpha);
    unk1888->setFontColor(line++, 0x48, 0x23, 6, alpha);
    unk1888->setFontColor(line++, 0x48, 0x23, 7, alpha);
    unk1888->setFontColor(line++, 0xFF, 0xFF, 0xFF, alpha);
    unk1888->setFontColor(line++, 0xFF, 0xFF, 0xFF, alpha);

    u32 msg = first;
    if (info.m_name[0] == '\0') {
        unk1888->printIndex(msg++, 4, NULL);
    } else {
        unk1888->printf(msg++, info.m_name);
    }
    {
        muVCTrialText<0x80> text;
        muVCTrialMsgText unit(unk1888.get(), 7);
        text.append(info.m_value);
        text.append(unit);
        unk1888->printData(msg++, text.m_data, text.m_size);
        msg++;
    }
    {
        u32 sec = info.m_ticks / OS_TIME_SPEED;
        u32 min = sec / 60;
        u32 hour = min / 60;
        min -= hour * 60;
        char time[0x20];
        if (hour != 0) {
            sprintf(time, "%d:%02d", hour, min);
        } else {
            sprintf(time, " 0:%02d", min);
        }
        unk1888->printf(msg++, time);
        msg++;
    }
    {
        muVCTrialText<0x80> text;
        muMsgIndexText mapped(unk1530.m_handle.getBuffer(), info.m_mapped);
        text.append(mapped.m_text, mapped.m_size);
        unk1888->printData(msg++, text.m_data, text.m_size);
    }
}

void muAdvSaveLoadTask::update() {
    controllProc();
    updateScroll();
    updatePanel();
}

bool muAdvSaveLoadTask::loading(bool advance) {
    if (unk1418 < 0) return true;
    if (unk1B4->unk100 != 0) return false;
    if (unk141C >= 0) return true;
    {
        muRecorder::Data data = unk1B4->getAdvData();
        muRecorder::Data& destination = unk1348[unk1418];
        void* buffer = data.unk0;
        data.unk0 = 0;
        destination.reset(buffer);
    }
    initSlotList(unk1418 + 1);
    if (unk1B4->unk104 != 0) {
        unk141C = unk1418;
        return false;
    }
    if (advance && unk1418 >= 0 && unk141C < 0) {
        if ((u32)unk1418 < 50) {
            ++unk1418;
            unk1B4->loadAdv(unk1418);
        } else {
            unk1418 = -1;
        }
    }
    return true;
}

muRecorder::Data muRecorder::getAdvData() {
    Data data;
    void* buffer = m_advData.unk0;
    m_advData.unk0 = 0;
    data.reset(buffer);
    return data;
}

// The speed of the sub stick, up and down.
static inline float getStickSpeed(muMenuController* controller) {
    gfPadStatus pad = fn_800B9F90(controller, 0);
    return utility::adjustStick(pad.m_subStickY, 0.1f, 0.5f);
}

// Opens a notice window when a slot could not be loaded and goes on with the next slot; true if there was no error.
// HYPOTHESIS: an inline of the original without a name in the map.
inline bool muAdvSaveLoadTask::checkLoadError() {
    if (unk141C >= 0) {
        muVCTrialText<0x200> text;
        if (unk141C > 0) {
            text.append(muVCTrialMsgText(unk1888.get(), 1), unk141C, muVCTrialMsgText(unk1888.get(), 2));
        } else {
            text.append(muVCTrialMsgText(unk1888.get(), 3));
        }
        int size;
        void* group = unk1560.get();
        size = text.m_size;
        unk188C.reset(fn_800BF048(0, text.m_data, size, &unk147C, group, unk143C, 0, unk1AC, unk1B0, 0, 0,
                                  fn_800BA3D8(&m_controller)));
        unk141C = -1;
        if (unk1418 >= 0 && unk141C < 0) {
            if ((u32)unk1418 < 50) {
                ++unk1418;
                unk1B4->loadAdv(unk1418);
            } else {
                unk1418 = -1;
            }
        }
        return false;
    }
    return true;
}

// Takes the whole part out of a value and leaves the rest in it.
static inline int takeWhole(float& value) {
    float whole;
    value = modff(value, &whole);
    return whole;
}

// Moves the list by the sub stick.
static inline void scrollByStick(muAdvSaveLoadTask* task) {
    task->unk1438 += getStickSpeed(&task->m_controller);
    if (__fabsf(task->unk1438) >= 1.0f) {
        task->moveScrollCore(-takeWhole(task->unk1438));
    }
}

// HYPOTHESIS: the original is a coroutine whose states are source lines (like muRecorder::processDefault).
void muAdvSaveLoadTask::controllProc() {
    gfPadStatus pad = fn_800B9F90(&m_controller, 0);
    switch (unk1430) {
    case 0:
        unk1430 = 821;
    case 821:
        unk1B4->check();
        unk1430 = 825;
        break;
    case 825:
        if (!muMenu::isLoadFinishMenuSound()) {
            break;
        }
        if (--unk142C > 0) {
            break;
        }
        unk142C = 0;
        if (unk1B4->unk100 != 0) {
            break;
        }
        if (!onCheckFinished(unk1B4->unk104 == 0)) {
            goto finish;
        }
        unk1418 = 0;
        unk1B4->loadAdv(unk1418);
        unk1430 = 849;
        break;
    case 849:
        loading(true);
        if (unk1BC < 1) {
            break;
        }
    select:
        unk1440 = false;
        unk1430 = 860;
        break;
    case 860: {
        unk1B8 = 0;
        loading(true);
        bool isOk = checkLoadError();
        if (!isOk) {
            goto decided;
        }

        if (unk1BC <= 3) {
            unk1424 = 0;
        } else if (m_controller.m_trigger & 1) {
            if (unk1424 != 0) {
                g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
            }
            unk1424 = 0;
        } else if (m_controller.m_trigger & 2) {
            if (unk1424 != 1) {
                g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
            }
            unk1424 = 1;
        }

        if (unk1443) {
            float whole;
            float rest = modff(unk1434, &whole);
            int top = whole;
            int last = top + (0.0f == rest ? -1 : 0);
            const int& bottom = last + 4;
            int cursor = unk1414;
            if (cursor >= top && cursor < bottom) {
                unk1443 = false;
            }
        } else {
            switch (unk1424) {
            case 0:
                if (moveCursor()) {
                    goto decided;
                }
                break;
            case 1: {
                int prev = unk1414;
                if (m_controller.m_trigger & 8) {
                    moveScrollCore(-3);
                } else if (m_controller.m_trigger & 4) {
                    moveScrollCore(3);
                } else if (m_controller.m_held == 0) {
                    scrollByStick(this);
                }
                if (prev != unk1414 && unk1444 <= 0) {
                    unk1444 = 3;
                    g_sndSystem->playSE(static_cast<SndID>(7), -1, 0, 0, -1);
                }
                break;
            }
            }
        }
        if (!(m_controller.m_held & 0xC)) {
            if (0.0f == utility::adjustStick(fn_800B9F90(&m_controller, 0).m_subStickY, 0.1f, 0.5f)) {
                unk1442 = false;
            }
        }
        if (pad.m_buttonsPressedThisFrame.bits & 0x200) {
            g_sndSystem->playSE(static_cast<SndID>(2), -1, 0, 0, -1);
            onCancel();
            unk1440 = true;
            goto decided;
        }
        return;
    }
    decided:
        unk1430 = 908;
        break;
    case 908:
        loading(true);
        if (unk188C.get() != NULL) {
            if (unk188C->m_step != 3) {
                break;
            }
            unk1420 = unk188C->m_selected;
            unk1421 = unk1421 && unk1420 == 0;
            unk188C.reset(NULL);
            g_sndSystem->playSE(static_cast<SndID>(6), -1, 0, 0, -1);
            if (unk1420 == 0) {
                goto select;
            }
        }
        if (unk1440) {
            goto finish;
        }
        unk1430 = 937;
        break;
    case 937:
        if (!loading(false)) {
            break;
        }
        onDecided();
        unk1430 = 946;
        break;
    case 946:
        if (unk1B4->unk100 != 0) {
            break;
        }
        afterDecided();
        unk1430 = 955;
        break;
    case 955:
        if (unk1B4->unk100 != 0) {
            break;
        }
        if (unk1418 >= 0 && unk141C < 0) {
            if ((u32)unk1418 < 50) {
                ++unk1418;
                unk1B4->loadAdv(unk1418);
            } else {
                unk1418 = -1;
            }
        }
        if (unk1441) {
            goto select;
        }
    finish:
        if (unk1422) {
            unk1890.reset(utility::FadeOutTask::create(unk1AC));
        }
        unk1418 = -1;
        unk1430 = 973;
        break;
    case 973:
        if (unk1890.get() != NULL && !unk1890->isFinish()) {
            break;
        }
        if (unk1B4->unk100 != 0) {
            break;
        }
        unk1B8 = 1;
        break;
    }
}

bool muAdvSaveLoadTask::moveCursor() {
    gfPadStatus pad = fn_800B9F90(&m_controller, 0);
    u32 trigger = m_controller.m_trigger;
    int prev = unk1414;
    bool isScroll = false;
    if (pad.m_buttonsPressedThisFrame.bits & 0x100) {
        bool isSelected = onSelected();
        if (isSelected) {
            g_sndSystem->playSE(static_cast<SndID>(1), -1, 0, 0, -1);
        }
        return isSelected;
    }
    if (trigger & 8) {
        unk1414 = prev - 1 > 0 ? prev - 1 : 0;
        unk1428 = unk1428 < unk1414 ? unk1428 : unk1414;
    } else if (trigger & 4) {
        int cursor = prev + 1;
        int last = unk1BC - 1;
        unk1414 = cursor < last ? cursor : last;
        int top = unk1414 - 2;
        unk1428 = unk1428 > top ? unk1428 : top;
    } else if (m_controller.m_held == 0) {
        isScroll = true;
        unk1438 += getStickSpeed(&m_controller);
        if (__fabsf(unk1438) >= 1.0f) {
            float whole;
            unk1438 = modff(unk1438, &whole);
            moveScrollCore(-(int)whole);
        }
    }
    if (prev != unk1414) {
        if (isScroll) {
            if (unk1444 <= 0) {
                unk1444 = 3;
                g_sndSystem->playSE(static_cast<SndID>(7), -1, 0, 0, -1);
            }
        } else {
            g_sndSystem->playSE(static_cast<SndID>(0), -1, 0, 0, -1);
        }
    }
    return false;
}

void muAdvSaveLoadTask::moveScrollCore(int amount) {
    int maximum = unk1BC - 3;
    if (maximum <= 0) return;
    int selection = unk1414 - unk1428;
    unk1428 += amount;
    bool wrap = !unk1442 && unk1418 < 0;
    if (unk1428 < 0) {
        unk1443 = wrap && unk1428 <= amount;
        unk1428 = unk1443 ? maximum : 0;
    } else if (unk1428 > maximum) {
        unk1443 = wrap && unk1428 >= maximum + amount;
        unk1428 = unk1443 ? 0 : maximum;
    }
    unk1414 = unk1428 + selection;
    unk1442 = true;
}


// MATCH-ONLY (stripped by the linker): the original pools the empty string between dispMsg's strings and the data of
// updateScroll.
const char* muAdvSaveLoadTaskEmptyName() {
    return "";
}

void muAdvSaveLoadTask::updateScroll() {
    int wait = unk1444 - 1;
    unk1444 = wait > 0 ? wait : 0;
    unk1578->Remove(unk1574->m_sceneModel);
    if (unk1BC > 3) {
        muVCTrialName<17> pos("pos0");
        muVCTrialName<17> node = pos + 0;
        unk1578->PushBack(unk1574->m_sceneModel, node.m_str);

        float target = unk1428;
        float step = 0.1f * (target - unk1434);
        unk1434 += step;
        if (nw4r::math::FAbs(step) < 1e-5f) {
            unk1434 = target;
        }
        float low = -33.4f;
        float count = unk1BC;
        float y = 35.4f * (-unk1434 / count);
        float above = y - low;
        y = nw4r::math::FSelect(above, y, low);
        Vec3f up(0.0f, y, 0.0f);
        unk1880.SetTranslate(up.m_x, up.m_y, up.m_z);
        int shown = unk1BC < 3 ? unk1BC : 3;
        const float& bottom = 35.4f * (-(unk1434 + shown) / count);
        Vec3f down(0.0f, nw4r::math::FSelect(bottom - -2.0f, -2.0f, bottom) - y, 0.0f);
        unk1884.SetTranslate(down.m_x, down.m_y, down.m_z);
        unk1574->setFrameVisible((int)(unk1424 == 1));
    }
}

// The measures of the list of slots. HYPOTHESIS: the member names; only the height of a panel is read from the table, the
// scroll code above has the others as constants (0.1, 35.4, -2 and -33.4 are the same numbers).
struct muAdvSaveListLayout {
    float m_panelHeight;    // 0x00
    float m_unk4;           // 0x04
    float m_scrollRate;     // 0x08
    float m_barHeight;      // 0x0C
    float m_barBottom;      // 0x10
    float m_barTop;         // 0x14
    int m_unk18;            // 0x18
    int m_unk1C;            // 0x1C
    int m_unk20;            // 0x20
    u8 m_unk24;             // 0x24
};
static const muAdvSaveListLayout sListLayout = { 13.3f, 13.3f, 0.1f, 35.4f, -2.0f, -33.4f, 3, 3, 3, 26 };

static inline muVCTrialName<17> getFaceNode(const char* const& prefix, int no) {
    const char* zero = no < 10 ? "0" : "";
    return muVCTrialName<17>(prefix) + zero + no;
}

void muAdvSaveLoadTask::updatePanel() {
    muVCTrialName<33> pos("pos0");
    SaveBox* boxes;
    int cursor = unk1414;
    float whole;
    float rest = modff(unk1434, &whole);
    int top = whole;
    int left = unk1BC - top;
    cursor -= top;
    int count = left < 4 ? left : 4;

    Vec3f trans(0.0f, sListLayout.m_panelHeight * rest, 0.0f);
    unk156C->setTrans(&trans);
    unk157C->Remove(unk1570->m_sceneModel);
    if (unk1424 == 0 && cursor >= 0 && cursor < count) {
        muVCTrialName<33> node = pos + cursor;
        unk157C->PushBack(unk1570->m_sceneModel, node.m_str);
    }

    boxes = unk1580;
    for (int i = 0; i < count; i++) {
        const SlotInfo& info = unk1C0[top + i];
        SaveBox& box = boxes[i];
        int kind = 3;
        if (info.m_id == 0) {
            kind = 1;
        }
        if (!info.m_enabled) {
            int shown = 2;
            if (kind == 1) {
                shown = 0;
            }
            kind = shown;
        }
        box.unk0->setFrameVisible(kind);
        box.unk0->setFrameTex(info.m_id);
        switch (kind) {
        case 1:
        case 3: {
            float frame = info.m_kind + 1;
            box.unk4->setFrameTex(frame);
            box.unk4->setFrameMatCol(frame);
            box.unkB8->Remove(box.unk8->m_sceneModel);
            if (info.m_mode) {
                muVCTrialName<33> node = pos + 1;
                box.unkB8->PushBack(box.unk8->m_sceneModel, node.m_str);
            }
            box.unkC->setFrameNode(info.m_count - 1);
            for (u32 j = 0; j < 42; j++) {
                box.unkBC->Remove(box.unk10[j]->m_sceneModel);
            }
            for (int j = 0; j < info.m_count; j++) {
                std::auto_ptr<MuObject>* face = &box.unk10[j];
                (*face)->changeMaterialTex("Char_Face_Mat", info.m_list[j] + 1, &unk14B0);
                muVCTrialName<17> node = getFaceNode("pos", j);
                box.unkBC->PushBack((*face)->m_sceneModel, node.m_str);
            }
            dispMsg(info, i, rest);
            break;
        }
        case 0:
        case 2: {
            int frame = 0;
            box.unk4->setFrameTex(frame);
            box.unk4->setFrameMatCol(frame);
            box.unkB8->Remove(box.unk8->m_sceneModel);
            for (u32 j = 0; j < 42; j++) {
                box.unkBC->Remove(box.unk10[j]->m_sceneModel);
            }
            u32 line = i * 6;
            unk1888->printf(line++, "");
            unk1888->printf(line++, "");
            unk1888->printf(line++, "");
            unk1888->printf(line++, "");
            unk1888->printf(line++, "");
            unk1888->printf(line++, "");
            break;
        }
        }
    }

    for (u32 i = 0; i < 4; i++) {
        SaveBox& box = boxes[i];
        unk157C->Remove(box.unkB8.get());
        if ((int)i < count || 0.0f != rest) {
            muVCTrialName<33> node = pos + (int)i;
            unk157C->PushBack(box.unkB8.get(), node.m_str);
        }
    }
}

// The alpha of a material: all but the panel's own keep the full one.
static inline u8 getMatAlpha(u32 i, u32 panel, u8 alpha, int panelAlpha) { return i != panel ? alpha : (u8)panelAlpha; }

// HYPOTHESIS: the accessor of the model resource of an object.
static inline nw4r::g3d::ResMdl* getResMdl(MuObject* object) { return &object->m_resMdl; }

// Sets the alpha of the materials of an object: one for the panel itself (lambert235) and one for all the others.
static inline void setPanelAlpha(MuObject* object, u8 alpha, bool hasPanel) {
    nw4r::g3d::ResMdl* mdl = getResMdl(object);
    nw4r::g3d::ResMat mat = mdl->GetResMat("lambert235");
    u32 panel;
    if (hasPanel && mat.IsValid()) {
        panel = mat.ref().m_id;
    } else {
        panel = (u32)-1;
    }
    const int& panelAlpha = alpha * 0x33 / 255;
    for (u32 i = 0; i < mdl->GetResMatNumEntries(); i++) {
        jj_42DF8::fn_40_42DF8(object, i, getMatAlpha(i, panel, alpha, panelAlpha));
    }
}

void muAdvSaveLoadTask::renderPre() {
    if (m_unk42_6) {
        float whole;
        float rest = modff(unk1434, &whole);
        float visible = 1.0f - rest;
        int index = 0;
        for (int i = 0; i < 2; i++) {
            SaveBox& box = unk1580[index];
            u8 alpha = 255.0f * visible;
            setPanelAlpha(box.unk0.get(), alpha, true);
            setPanelAlpha(box.unk4.get(), alpha, false);
            setPanelAlpha(box.unk8.get(), alpha, false);
            setPanelAlpha(box.unkC.get(), alpha, false);
            for (u32 j = 0; j < 42; j++) {
                setPanelAlpha(box.unk10[j].get(), alpha, false);
            }
            visible = rest;
            index = 3;
        }
    }
}

muAdvSaveTask* muAdvSaveTask::create(const muAdvSaveTaskParam* param, Heaps::HeapType p2, u32 p3) {
    return new (p2) muAdvSaveTask(param, p2, static_cast<Heaps::HeapType>(p3));
}

muAdvSaveTask::~muAdvSaveTask() {}

bool muAdvSaveTask::onCheckFinished(bool isOk) { return isOk; }

void muAdvSaveTask::initSlotList(u32 slot) {
    unk1BC = 0;
    for (int i = 1; i < (int)slot; i++) {
        unk1C0[unk1BC++].set(i, unk1348[i].unk0);
    }
}

bool muAdvSaveTask::onSelected() {
    int msgId = unk1C0[unk1414].m_enabled ? 11 : 9;
    unk188C.reset(fn_800BEEB8(1, unk1888->getBinary(), msgId, &unk147C, unk1560.get(), unk143C, 0, unk1AC, unk1B0, 0, 0,
                              fn_800BA3D8(&m_controller)));
    return true;
}

// Adds the time since the last update to the play time of the adventure (as adAutoSave::init).
static inline void updatePlayTime() {
    gmAdvData* adv = g_GameGlobal->m_advData;
    if (!adv->m_flags.m_unk1 && !adv->m_flags.m_unk0) {
        s64 playTicks, totalTicks, playElapsed, totalElapsed;
        gmAdvData* advData;
        u32 ticksPerSecond, frameTicks;
        GameGlobal* game;
        playTicks = adv->m_playTicks;
        totalTicks = adv->m_totalTicks;
        s64 now = OSGetTime();
        game = g_GameGlobal;
        advData = game->m_advData;
        ticksPerSecond = OS_TIME_SPEED;
        playElapsed = now - advData->m_playStamp;
        totalElapsed = now - advData->m_totalStamp;
        frameTicks = ticksPerSecond / 60;
        playElapsed -= playElapsed % frameTicks;
        totalElapsed -= totalElapsed % frameTicks;
        if (!advData->m_flags.m_unk3) {
            totalElapsed = 0;
        }
        totalElapsed += playElapsed;
        playTicks += playElapsed;
        totalTicks += totalElapsed;
        s64 limit = (s64)ticksPerSecond * 3599999;
        if (playTicks > limit) {
            playTicks = limit;
        }
        if (totalTicks > limit) {
            totalTicks = limit;
        }
        advData->m_playTicks = playTicks;
        game->m_advData->m_totalTicks = totalTicks;
        game->m_advData->m_playFrames += playElapsed / frameTicks;
        g_GameGlobal->m_advData->m_playFramesTotal += totalElapsed / (OS_TIME_SPEED / 60);
        if (g_GameGlobal->m_advData->m_playFrames > 2159996400U) {
            g_GameGlobal->m_advData->m_playFrames = 2159996400U;
        }
        if (g_GameGlobal->m_advData->m_playFramesTotal > 2159996400U) {
            g_GameGlobal->m_advData->m_playFramesTotal = 2159996400U;
        }
        gmAdvData* stamps = g_GameGlobal->m_advData;
        stamps->m_playStamp = OSGetTime();
        stamps = g_GameGlobal->m_advData;
        stamps->m_totalStamp = OSGetTime();
    }
}

// Updates the play time of the adventure, puts its save data into a slot and writes it.
static inline void saveSlot(muAdvSaveTask* task, s32 slot) {
    updatePlayTime();

    GameGlobal* game = g_GameGlobal;
    void* data = gfHeapManager::alloc(task->unk1B0, GameGlobal::getAdventureSaveDataSize());
    game->getAdventureSaveData(data);
    task->unk1348[slot].reset(data);
    task->initSlotList(task->unk1BC + 1);
    task->unk1B4->saveAdv(slot);
}

void muAdvSaveTask::onDecided() {
    saveSlot(this, unk1C0[unk1414].m_id);
}

void muAdvSaveTask::afterDecided() { unk1B4->saveAdv(0); }

void muAdvSaveTask::onCancel() {
    if (unk1421) {
        unk188C.reset(fn_800BEEB8(1, unk1888->getBinary(), 12, &unk147C, unk1560.get(), unk143C, 0, unk1AC, unk1B0, 0, 0,
                              fn_800BA3D8(&m_controller)));
    }
}

muAdvLoadTask* muAdvLoadTask::create(const muAdvLoadTaskParam* param) {
    return new (Heaps::MenuInstance) muAdvLoadTask(param, Heaps::MenuInstance, Heaps::MenuResource);
}

bool muAdvLoadTask::onCheckFinished(bool isOk) { return true; }

void muAdvLoadTask::initSlotList(u32 slot) {
    unk1BC = 0;
    for (int i = 0; i < (int)slot; i++) {
        SlotInfo& info = unk1C0[unk1BC];
        info.set(i, unk1348[i].unk0);
        if (i == 0 || info.m_enabled) {
            unk1BC++;
        }
    }
}

bool muAdvLoadTask::onSelected() {
    const SlotInfo& info = unk1C0[unk1414];
    void* data = unk1348[info.m_id].unk0;
    if (info.m_enabled && data != NULL) {
        unk188C.reset(fn_800BEEB8(1, unk1888->getBinary(), 10, &unk147C, unk1560.get(), unk143C, 0, unk1AC, unk1B0, 0, 0,
                              fn_800BA3D8(&m_controller)));
    } else {
        unk188C.reset(fn_800BEEB8(0, unk1888->getBinary(), 0, &unk147C, unk1560.get(), unk143C, 0, unk1AC, unk1B0, 0, 0,
                              fn_800BA3D8(&m_controller)));
    }
    return true;
}

void muAdvLoadTask::onDecided() {
    fn_8004EFA8(g_GameGlobal, unk1348[unk1C0[unk1414].m_id].unk0);
    unk1422 = true;
}

void muAdvLoadTask::afterDecided() {}

void muAdvLoadTask::onCancel() {}

s32 muAdvLoadTask::isLoaded() const { return unk1420; }
