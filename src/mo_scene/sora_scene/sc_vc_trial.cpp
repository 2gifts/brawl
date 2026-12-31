#include <gf/gf_application.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_homemenu.h>
#include <gf/gf_scene.h>
#include <gf/gf_task.h>
#include <gm/gm_global.h>
#include <memory.h>
#include <mu/menu.h>
#include <mu/mu_vc_trial.h>
#include <revolution/vi.h>
#include <snd/snd_bgm.h>
#include <string.h>
#include <sr/sr_common.h>
#include <types.h>

// Starts a title of the Virtual Console (main module): its identifier and how long the trial lasts.
extern "C" void VC_launch__FPCci(const char* titleId, int playSec);

// The identifiers of the titles of the vault (the same order as the titles of the menu; the empty ones have no trial).
static const char* s_titleIds[16] = {"HBDE", "HA9E", "HA8E", "HBIE", "HBAE", "HBCE", "HBEE", "HBGE",
                                     "HBFE", "HBBE", "",     "",     "",     "HBLE", "HBKE", ""};
static const char** s_titleIdTable = s_titleIds;

// The scene of the Virtual Console trial (module sora_scene): a menu scene that runs the task of the trial menu of
// sora_menu_main.rel (HYPOTHESIS: the trial is picked from the list of games in the main menu).
class scVCTrial : public muMenu {
public:
    u8 m_unk350[0x35C - 0x350];
    muVCTrialTask* m_task;              // 0x35C

    scVCTrial() : muMenu("scVCTrial"), m_task(NULL) { }
    static scVCTrial* create();
    virtual void start();
    virtual s32 process();
    virtual s32 exit();
    virtual void setModule();
};
static_assert(sizeof(scVCTrial) == 0x360, "Class is wrong size!");

scVCTrial* scVCTrial::create() {
    return new (Heaps::GlobalMode) scVCTrial();
}

void scVCTrial::setModule() {
    setLoadModule("sora_menu_main.rel", false);
}

// The bits of a title flag byte of the trial menu (the layout of muVCTrialTask::Title::m_flags).
struct scVCTrialFlags {
    u8 m_isAvailable : 1;
    u8 m_isNew : 1;
    u8 m_rest : 6;
};

// Starts the Home Button menu and the trial menu. When the console was started by the trial of the first title (the
// boot parameters of the Virtual Console launch), the menu starts on it. The flags of the titles come from the
// "hide" flags of the save data.
// TODO(match): the title flags are read into locals first (needs propagation off); registers of the "new" masks and
// the order of the bit inserts still differ.
#pragma push
#pragma opt_propagation off
void scVCTrial::start() {
    g_gfHomeMenu->start();
    int startTitle = -1;
    gfApplication* app = g_gfApplication;
    if ((*(int*)((u8*)app + 0xE4) >> 24) == 1) {
        if (*(int*)((u8*)app + 0x11C) != 0) {
            char id[8];
            memcpy(id, (u8*)app + 0x121, 4);
            id[4] = 0;
            if (strcmp(s_titleIdTable[0], id) == 0) {
                startTitle = 0;
            }
            *(int*)((u8*)app + 0x11C) = 0;
        }
        *(u32*)((u8*)g_gfApplication + 0xE4) &= 0x00FFFFFF;
        lbl_805A01D8->playBGM(0x2A, 1, 0);
    }
    u32* hide = (u32*)g_GameGlobal->getHideEtcAppFlag();
    u32 flags0 = hide[0];
    u32 flags1 = hide[1];
    u32 a2 = (flags0 >> 10) & 1;
    u32 a6 = (flags0 >> 12) & 1;
    u32 a7 = (flags0 >> 14) & 1;
    u32 a8 = (flags0 >> 6) & 1;
    u32 a14 = (flags0 >> 8) & 1;
    bool m8 = !(flags0 & 0x01000000);
    bool m14 = !(flags0 & 0x04000000);
    bool m6 = !(flags0 & 0x40000000);
    bool m2 = !(flags0 & 0x10000000);
    bool m7 = !(flags1 & 0x00000001);
    muVCTrialTask::Param param = {{0x80, 0x80, 0x00, 0x80, 0x80, 0x80, 0x00, 0x00, 0x00, 0x80, 0x80, 0x80, 0x80, 0x80, 0x00, 0x80}, 0};
    scVCTrialFlags* flags = reinterpret_cast<scVCTrialFlags*>(param.m_titleFlags);
    flags[2].m_isAvailable = a2;
    flags[2].m_isNew = m2;
    flags[6].m_isAvailable = a6;
    flags[6].m_isNew = m6;
    flags[7].m_isAvailable = a7;
    flags[7].m_isNew = m7;
    flags[8].m_isAvailable = a8;
    flags[8].m_isNew = m8;
    flags[14].m_isAvailable = a14;
    flags[14].m_isNew = m14;
    param.m_title = startTitle;
    muVCTrialTask* task = muVCTrialTask::create(&param);
    if (m_task != NULL) {
        m_task->exit();
    }
    m_task = task;
}

#pragma pop
s32 scVCTrial::exit() {
    if (m_task != NULL) {
        m_task->exit();
    }
    m_task = NULL;
    return 0;
}

// When the menu has a title picked, the screen goes black and the trial of the title starts.
s32 scVCTrial::process() {
    muVCTrialTask* task = m_task;
    if (task->m_isEnd == 1) {
        int title = task->m_selected;
        if (title == -1) {
            gfSceneManager* mgr = gfSceneManager::getInstance();
            mgr->unk1 = 0;
            mgr->processStep = 2;
        } else {
            int playSec = task->getPlaySec(title);
            VISetBlack(1);
            VIFlush();
            VIWaitForRetrace();
            VC_launch__FPCci(s_titleIdTable[title], playSec);
        }
    }
    return 0;
}
