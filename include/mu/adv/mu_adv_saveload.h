// Local BrawlHeaders shadow: muAdvSaveLoadTask and SaveBox declarations.
#pragma once

#include <StaticAssert.h>
#include <ad/ad_list.h>
#include <gf/gf_task.h>
#include <sr/sr_common.h>
#include <types.h>

struct muAdvSaveTaskParam {
    u8 unk0;
    u32 unk4;
};
static_assert(sizeof(muAdvSaveTaskParam) == 0x8, "Size is the wrong size!");

// HYPOTHESIS: the same parameters as the save menu's (both are given to the constructor of muAdvSaveLoadTask).
struct muAdvLoadTaskParam : public muAdvSaveTaskParam { };
static_assert(sizeof(muAdvLoadTaskParam) == 0x8, "Size is the wrong size!");

#include <if/if_utility.h>
#include <mu/mu_vc_trial.h>
#include <mu/mu_notice_wnd.h>
#include <nw4r/g3d/g3d_scngroup.h>
#include <mu/mu_recorder.h>
#include <std/auto_ptr.h>

class muAdvSaveLoadTask : public utility::StandardMenu {
public:
    class SaveBox {
    public:
        std::auto_ptr<MuObject> unk0;
        std::auto_ptr<MuObject> unk4;
        std::auto_ptr<MuObject> unk8;
        std::auto_ptr<MuObject> unkC;
        std::auto_ptr<MuObject> unk10[42];
        // HYPOTHESIS: these holders own objects through the G3dObj interface.
        muG3dObjHolder<nw4r::g3d::ScnMdlExpand> unkB8;
        muG3dObjHolder<nw4r::g3d::ScnMdlExpand> unkBC;
    };

    // What a panel shows of one save slot. The name is from the map (muAdvSaveLoadTask::SlotInfo::set).
    struct SlotInfo {
        u8 m_enabled : 1;           // 0x00 the slot holds data
        u8 m_mode : 1;
        u8 m_rest : 6;
        s8 m_kind;                  // 0x01
        char m_name[21];            // 0x02
        u8 m_list[42];              // 0x17 the pictures of the characters that joined
        u8 m_count;                 // 0x41 how many of them
        s16 m_id;                   // 0x42 the number of the slot
        s16 m_selected;             // 0x44
        s16 m_mapped;               // 0x46
        int m_value;                // 0x48
        int m_pad4C;
        s64 m_ticks;                // 0x50 the play time

        void set(int id, void* data);
    };

    Heaps::HeapType unk1AC;
    Heaps::HeapType unk1B0;
    muTaskHolder<muRecorder> unk1B4;
    s32 unk1B8;
    s32 unk1BC;
    SlotInfo unk1C0[51];
    muRecorder::Data unk1348[51];
    s32 unk1414;
    s32 unk1418;
    s32 unk141C;
    u8 unk1420; // HYPOTHESIS: the button that was chosen in the last notice window
    bool unk1421;
    bool unk1422;
    s32 unk1424;
    s32 unk1428;
    s32 unk142C;
    s32 unk1430; // HYPOTHESIS: the state of controllProc (a source line)
    float unk1434; // HYPOTHESIS: interpolated scroll position used by the two paging nodes.
    float unk1438; // HYPOTHESIS: the part of the sub stick movement that is less than one line
    s32 unk143C; // HYPOTHESIS: the draw priority of the next model
    bool unk1440;
    bool unk1441;
    bool unk1442;
    bool unk1443;
    s32 unk1444; // HYPOTHESIS: the remaining page count, clamped after each scroll update.
    utility::AutoResFile unk1448;
    utility::AutoResFile unk147C;
    utility::AutoResFile unk14B0;
    utility::AutoResFile unk14E4;
    utility::AutoFile unk1518;
    utility::AutoFile unk1530;
    utility::AutoFile unk1548;
    muG3dObjHolder<nw4r::g3d::ScnGroup> unk1560;
    std::auto_ptr<MuObject> unk1564;
    std::auto_ptr<MuObject> unk1568;
    std::auto_ptr<MuObject> unk156C;
    std::auto_ptr<MuObject> unk1570;
    std::auto_ptr<MuObject> unk1574; // HYPOTHESIS: the model object attached to the scroll group.
    muG3dObjHolder<nw4r::g3d::ScnMdlExpand> unk1578; // HYPOTHESIS: expanded model that holds the moving list object.
    muG3dObjHolder<nw4r::g3d::ScnMdlExpand> unk157C;
    SaveBox unk1580[4];
    nw4r::g3d::ResNode unk1880; // HYPOTHESIS: node that tracks the first page's scroll position.
    nw4r::g3d::ResNode unk1884; // HYPOTHESIS: node that tracks the last visible page's scroll position.
    std::auto_ptr<MuMsg> unk1888;
    muTaskHolder<muNoticeWndTask> unk188C;
    muTaskHolder<utility::FadeOutTask> unk1890;

    muAdvSaveLoadTask(const muAdvSaveTaskParam* param, Heaps::HeapType heap, Heaps::HeapType resHeap, bool p4);

    virtual ~muAdvSaveLoadTask();
    virtual void update();
    virtual void loadResource();
    virtual void createModel();
    virtual void renderPre();
    virtual bool onCheckFinished(bool isOk) = 0;
    virtual void initSlotList(u32 slot) = 0;
    virtual bool onSelected() = 0;
    virtual void onDecided() = 0;
    virtual void onCancel() = 0;
    virtual void afterDecided() = 0;
    void controllProc();
    bool checkLoadError();
    bool moveCursor();
    void dispMsg(const SlotInfo& info, u32 panel, float scroll);
    void updateScroll();
    void updatePanel();
    void moveScrollCore(int amount);
    void initMsg();
    // HYPOTHESIS: the flag controls whether to request the next slot.
    bool loading(bool advance);
};
static_assert(sizeof(muAdvSaveLoadTask::SaveBox) == 0xC0, "SaveBox size");

struct muAdvSaveTask : public muAdvSaveLoadTask {
    muAdvSaveTask(const muAdvSaveTaskParam* param, Heaps::HeapType heap, Heaps::HeapType resHeap)
        : muAdvSaveLoadTask(param, heap, resHeap, true) {
        unk1422 = true;
    }
    virtual ~muAdvSaveTask();
    virtual bool onCheckFinished(bool isOk);
    virtual void initSlotList(u32 slot);
    virtual bool onSelected();
    virtual void onDecided();
    virtual void onCancel();
    virtual void afterDecided();

    // TODO: type of p3
    static muAdvSaveTask* create(const muAdvSaveTaskParam* param, Heaps::HeapType p2, u32 p3);
};
static_assert(sizeof(muAdvSaveTask) == 0x1898, "Class is wrong size!");

struct muAdvLoadTask : public muAdvSaveLoadTask {
    muAdvLoadTask(const muAdvLoadTaskParam* param, Heaps::HeapType heap, Heaps::HeapType resHeap)
        : muAdvSaveLoadTask(param, heap, resHeap, false) { }
    virtual ~muAdvLoadTask() {}
    virtual bool onCheckFinished(bool isOk);
    virtual void initSlotList(u32 slot);
    virtual bool onSelected();
    virtual void onDecided();
    virtual void onCancel();
    virtual void afterDecided();

    s32 isLoaded() const;
    static muAdvLoadTask* create(const muAdvLoadTaskParam* param);
};
static_assert(sizeof(muAdvLoadTask) == 0x1898, "Class is wrong size!");
