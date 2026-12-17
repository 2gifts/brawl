#pragma once

#include <gf/gf_task.h>
#include <if/if_utility.h>
#include <mu/mu_menu_controller.h>
#include <mu/mu_vc_trial.h>
#include <nw4r/g3d/g3d_resfile.h>
#include <nw4r/g3d/g3d_scngroup.h>

class MuMsg;
class tySealListDataManager;
class tyFigListDataManager;

class IfRewardListTask : public gfTask {
public:
    class Panel {
    public:
        Panel();
        ~Panel();

        muAutoPtr<MuObject> unk0;
        muAutoPtr<MuObject> unk4;
        muAutoPtr<MuObject> unk8;
        muAutoPtr<MuObject> unkC;
        muAutoPtr<MuObject> unk10;
        muG3dObjHolder<nw4r::g3d::ScnMdlExpand> unk14;
    };

    // HYPOTHESIS: a name of a model or of an animation, built by copying and adding to it (a 0x41 byte structure).
    struct Name {
        char m_str[0x41];
    };

    // HYPOTHESIS: one entry of a list of the notice: an id and how many of it were got.
    struct Entry {
        u16 m_id;
        u16 m_num;
    };

    void detachDialogMsg();
    virtual void processDefault();
    void createModel();
    void initMsg();
    void controllProc();
    void dispFigure(u32 index, u32 id, bool disp); // HYPOTHESIS: the name (the map has none for 0x800F9D8C)
    void dispSeal(u32 index, u32 id, bool disp);
    void updateScroll();
    void show();
    void add(u32 id, int num, Entry* list, u32 max, u16* count, const char* title);
    // HYPOTHESIS: true once the message and the sticker and trophy lists are loaded (map name IfRewardListTask::isLoadFinish).
    bool isLoadFinish();

    u32 unk40;
    u32 unk44;
    muMenuController unk48;
    int unkF0;
    int unkF4;                      // 0xF4 HYPOTHESIS: the draw priority of the next model
    int unkF8;                      // 0xF8 HYPOTHESIS: the kind of the dialog (0: none)
    float unkFC;                    // 0xFC HYPOTHESIS: the scroll position
    u8 unk100 : 1;
    u8 unk100_6 : 1; // tested by IfCoinShooter::update / onUpdate / isQuit (bit 0x40)
    u8 unk100_0 : 6;
    bool unk101;
    Name unk102;                    // 0x102 HYPOTHESIS: the name the model names start with
    nw4r::g3d::ResFile unk144;      // 0x144 HYPOTHESIS: the models
    nw4r::g3d::ResFile unk148;
    nw4r::g3d::ResFile unk14C[0x40]; // 0x14C HYPOTHESIS: the files of the figure pictures
    utility::AutoFile unk24C;       // 0x24C HYPOTHESIS: the archive of the figure pictures
    muG3dObjHolder<nw4r::g3d::ScnGroup> unk264;
    muAutoPtr<MuObject> unk268;
    muAutoPtr<MuObject> unk26C;
    muG3dObjHolder<nw4r::g3d::ScnMdlExpand> unk270;
    Panel unk274[8];
    muAutoPtr<MuMsg> unk334[3];     // 0x334 HYPOTHESIS: the texts of the panels
    muAutoPtr<MuMsg> unk340;
    void* unk344;                   // 0x344 HYPOTHESIS: the message file of the dialog
    utility::AutoFile unk348;       // 0x348 HYPOTHESIS: the message files of the texts of the panels
    utility::AutoFile unk360;
    utility::AutoFile unk378;
    void* unk390[3];                // 0x390 HYPOTHESIS: message files to use instead of the ones that are read
    tyFigListDataManager* unk39C;
    tySealListDataManager* unk3A0;
    Entry unk3A4[0x400];            // 0x3A4 HYPOTHESIS: the figures
    u16 unk13A4;
    Entry unk13A6[0x400];           // 0x13A6 HYPOTHESIS: the seals
    u16 unk23A6;
    Entry unk23A8[0x100];           // 0x23A8
    u16 unk27A8;
    u16 unk27AA;                    // 0x27AA HYPOTHESIS: the number of lines of the list
};
static_assert(sizeof(IfRewardListTask) == 0x27AC, "Class is the wrong size!"); // operator new in fn_800F7CCC
