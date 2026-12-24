#pragma once

#include <StaticAssert.h>
#include <gf/gf_task.h>
#include <mt/mt_vector.h>
#include <mu/mu_menu_controller.h>
#include <mu/mu_object.h>
#include <nw4r/g3d/g3d_scngroup.h>
#include <types.h>

namespace nw4r { namespace g3d { class ScnMdlExpand; } }
class MuMsg;
class muNoticeWndTask;
class muWifiCntWndTask;

// The stage selection screen (module sora_menu_sel_stage). The main menu creates it
// for the My Music option, where the player first picks the stage whose music list is shown.
/// Function names come from the sora_menu_sel_stage map.
// HYPOTHESIS: only what muProcOptSong reads is declared; the size (0x616C) is the one create allocates.
class muSelectStageTask : public gfTask {
public:
    // What create is given. The constructor sets the defaults; the members create copies are named by where they go.
    // HYPOTHESIS: the names follow how create and the callers (muProcOptSong, sora_scene) fill the members.
    struct Param {
        int m_mode;                 // 0x00 copied to m_mode (2: the My Music option)
        void* m_data1;              // 0x04 copied to 0x264
        void* m_data2;              // 0x08 copied to 0x268
        void* m_data4;              // 0x0C copied to 0x270
        void* m_data3;              // 0x10 copied to 0x26C
        nw4r::g3d::ScnGroup* m_group; // 0x14 the scene group the screen draws in
        int m_unk18;                // 0x18
        void* m_msgData;            // 0x1C HYPOTHESIS: a message file of the caller
        int m_unk20;                // 0x20
        int m_padNo;                // 0x24 the pad that uses the screen (0xF0: the pad of the system menu)
        int m_unk28;                // 0x28
        u8 m_unk2C;                 // 0x2C
        void* m_unk30;              // 0x30
        void* m_unk34;              // 0x34
        void* m_unk38;              // 0x38
        void* m_unk3C;              // 0x3C
        int m_unk40;                // 0x40
        void* m_unk44;              // 0x44
        int m_unk48;                // 0x48
        u8 m_unk4C;                 // 0x4C

        Param() {
            m_data1 = NULL;
            m_data2 = NULL;
            m_data4 = NULL;
            m_data3 = NULL;
            m_msgData = NULL;
#ifdef MU_PROC_OPT_SONG_PARAM_CTOR
            // MATCH-ONLY: muProcOptSong::init materializes the default 1 before -1 and 0xF0.
            m_unk2C = 1;
#endif
            m_unk20 = -1;
            m_padNo = 0xF0;
            m_unk28 = 0;
            m_unk2C = 1;
            m_unk30 = NULL;
            m_unk34 = NULL;
            m_unk38 = NULL;
            m_unk3C = NULL;
            m_unk40 = 0;
            m_unk44 = NULL;
            m_unk48 = 0;
            m_unk4C = 0;
        }
    };

    // HYPOTHESIS: the stages of one page (the index of each one in the table of the page) and how many there are.
    struct Buffer {
        u8* m_buf;
        u8 m_flag;
    };

    // HYPOTHESIS: one stage that can be chosen (the page, the index in the page, the stage kind). HYPOTHESIS: the three
    // words can also be read as an array (the copy that processDefaultWithoutScreen keeps stays in memory).
    struct StageRef {
        union {
            struct {
                int page;
                int index;
                int stage;
            };
            int v[3];
        };
    };

    // HYPOTHESIS: one line of the list of the custom stages.
    struct EditEntry {
        u8 m_isSD : 1;              // 0x0 the file is on the SD card
        u8 m_rest : 7;
        int m_index;                // 0x4 the index of the file in the list of the device
        int m_file;                 // 0x8 the loaded data of the file (-1: not loaded)
    };

    int m_mode;                     // 0x40
    u8 m_unk44;                     // 0x44 HYPOTHESIS: the cursor was not put on a stage yet
    muObjProcessTask* m_task48;     // 0x48 the task that updates m_objs
    nw4r::g3d::ScnGroup* m_unk4C;   // 0x4C the scene group of the caller
    nw4r::g3d::ScnGroup* m_scn50;   // 0x50 the scene group of the screen (destroyed by the destructor)
    MuObject* m_objs[0x70];         // 0x54 the objects of the screen
    nw4r::g3d::ScnMdlExpand* m_scn214[4]; // 0x214 the models that others are attached to
    int m_step;                     // 0x224 HYPOTHESIS: 1 when the player backed out, 11 once a stage was chosen
    int m_page;                     // 0x228 the page that is shown (2: the custom stages)
    Buffer m_buffers[3];            // 0x22C
    int m_unk244;                   // 0x244 HYPOTHESIS: the article under the cursor
    int m_unk248;                   // 0x248 HYPOTHESIS: the stage under the cursor (-1: none)
    int m_unk24C;                   // 0x24C HYPOTHESIS: the custom stage under the cursor (-1: none)
    int m_unk250;                   // 0x250 frames since the screen was opened
    int m_selKind;                  // 0x254 what was chosen: 0 (HYPOTHESIS: random), 1 a stage (m_selStage), 2 the custom stages
    int m_selStage;                 // 0x258
    u8 m_unk25C;                    // 0x25C
    int m_padNo;                    // 0x260
    s64* m_unk264;                  // 0x264 the stages that the random choice has used
    u32* m_unk268;                  // 0x268 the custom stages that the random choice has used
    s64* m_unk26C;                  // 0x26C the stages that the choice in turn has used
    u8* m_unk270;                   // 0x270 HYPOTHESIS: the choice in turn has started
    int m_decision;                 // 0x274 HYPOTHESIS: 1 when a stage was chosen, 2 when the screen has closed
    int m_unk278;                   // 0x278 the pad of the system that uses the screen (< 0: any)
    u8 m_unk27C;                    // 0x27C HYPOTHESIS: put the cursor on an object in the next frame
    int m_unk280;                   // 0x280 HYPOTHESIS: 0 a stage, 1 a line of the custom stages
    int m_unk284;                   // 0x284 HYPOTHESIS: its index
    void* m_unk288;                 // 0x288 a message file for the errors
    EditEntry m_unk28C[2000];       // 0x28C the custom stages
    int m_unk604C;                  // 0x604C how many custom stages there are
    float m_unk6050;                // 0x6050
    int m_unk6054;                  // 0x6054 how many lines of the list are shown
    u8 m_unk6058;                   // 0x6058 HYPOTHESIS: the list can go up
    u8 m_unk6059;                   // 0x6059 HYPOTHESIS: the list can go down
    int m_unk605C;                  // 0x605C the revision of the file list of the console
    int m_unk6060;                  // 0x6060 the revision of the file list of the SD card
    MuMsg* m_msg;                   // 0x6064
    nw4r::g3d::ResFile* m_unk6068;  // 0x6068 the models of the notice window
    muNoticeWndTask* m_task606C;    // 0x606C the notice window
    void* m_unk6070;                // 0x6070 the message file of the notices
    nw4r::g3d::ResFile* m_unk6074;  // 0x6074 the models of the counter
    muWifiCntWndTask* m_task6078;   // 0x6078 the counter of an online match
    int m_unk607C;                  // 0x607C the frames that are left
    int m_unk6080;                  // 0x6080
    u8 m_unk6084;                   // 0x6084 the machine that asks to join
    u8 m_unk6085;                   // 0x6085 its player
    float m_unk6088;                // 0x6088 HYPOTHESIS: where the list is scrolled to
    int m_unk608C;                  // 0x608C HYPOTHESIS: the line the list scrolls to
    float m_unk6090;                // 0x6090 HYPOTHESIS: where the list was drawn last
    u8 m_unk6094;                   // 0x6094 HYPOTHESIS: the scroll bar is held
    muMenuController m_unk6098;     // 0x6098
    int m_unk6140;                  // 0x6140 the frames that the loading window is shown at least
    u8 m_unk6144;                   // 0x6144
    int m_unk6148;                  // 0x6148
    int m_unk614C;                  // 0x614C the draw priority of the objects
    u8 m_unk6150;                   // 0x6150 HYPOTHESIS: the player can go back
    StageRef m_unk6154;             // 0x6154 the stage that the random choice gave
    int m_unk6160;                  // 0x6160 the step of the random choice
    int m_unk6164;                  // 0x6164
    u8 m_unk6168;                   // 0x6168
    u8 m_unk6169;                   // 0x6169 HYPOTHESIS: stop the music when a stage is chosen

    muSelectStageTask();
    static muSelectStageTask* create(const Param* param);
    virtual ~muSelectStageTask();
    void exit();
    void resumeSelect();
    virtual void processDefault();
    void processDefaultWithScreen();
    void processDefaultWithoutScreen();
    void initProcWithScreen(const Param* param);
    void initMsg();
    void dispMelee();
    void createObj(nw4r::g3d::ResFile* mainRes, nw4r::g3d::ResFile* menuRes, nw4r::g3d::ResFile* iconRes,
                   nw4r::g3d::ResFile* waitRes, int priority);
    void createObjResFile(const void* table, int count, nw4r::g3d::ResFile* resFile, nw4r::g3d::ResFile* iconRes, int priority);
    void dispSelStageBackGround();
    void makeStageThumbTbl();
    void dispPage(int page);
    void dispEditPage(float scroll);
    void dispEditList(float scroll);
    void dispEditLineData(int line, int index);
    int getRuleDispKind();
    void dispMeleeRuleNum(int num);
    void dispPlayerFace(int player, int state, int charKind, u32 color, int isTeam, int team);
    void updateEditList();
    void makeEditList();
    static int editListCompare(const void* a, const void* b);
    void onlineProc();
    void selectingProc();
    void openJoinConfirmDlg(const wchar_t* name);
    void randomProc();
    void editLoadingProc();
    int buttonProc();
    void movePointer();
    void pointPointer();
    void pointPointerThumb(int article);
    void pointPointerEditList(int article);
    void dispPreview(int article);
    void dispEditPreview(int index);
    int getPointedArticle(const Vec2f* pos);
    bool isObjPointed(const Vec2f* pos, MuObject* object, int index);
    StageRef selectRandom(int useCustom);
    StageRef selectSequential();
    int makeRandomStageListBody(StageRef* list, s64 mask, int checkRecord, int useCustom);

    // Inline helpers of the unit (they have no symbols).
    // HYPOTHESIS: the names (tyFigDisp1RootTask has functions with these names that do the same).
    void addObj(nw4r::g3d::ScnObj* obj);
    void removeObj(nw4r::g3d::ScnObj* obj);

    // HYPOTHESIS: an inline helper (muProcOptSong expands it twice); the decision only counts in mode 2 or once the
    // step is 11.
    int getDecision() const {
        if (m_mode == 2) {
            return m_decision;
        }
        if (m_step != 11) {
            return 0;
        }
        return m_decision;
    }
};
static_assert(sizeof(muSelectStageTask) == 0x616C, "Class is wrong size!");
