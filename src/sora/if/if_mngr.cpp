#include <gf/gf_heap_manager.h>
#include <gm/gm_global.h>
#include <gm/gm_global_mode_melee.h>
#include <gf/gf_3d_scene.h>
#include <if/if_snap_save.h>
#include <if/if_wifi_intr_menu.h>
#include <gf/gf_archive.h>
#include <gf/gf_resource_loader.h>
#include <gf/gf_task.h>
#include <if/if_adv_boss.h>
#include <if/if_center.h>
#include <if/if_photo.h>
#include <if/if_minigame_homerun.h>
#include <if/if_minigame_training.h>
#include <if/if_mngr.h>
#include <ip/ip_switch.h>
#include <ms/ms_message.h>
#include <nw4r/g3d/g3d_scngroup.h>
#include <nw4r/g3d/g3d_obj.h>
#include <nw4r/g3d/g3d_resfile.h>
#include <mu/mu_notice_wnd.h>
#include <nt/nt_etc_file.h>
#include <sora_adv_stage/st_adventure_info_contact.h>
#include <sr/sr_common.h>
#include <stdio.h>
#include <string.h>
#include <types.h>

namespace nw4r {
namespace g3d {
class ScnChoice : public ScnGroup {
public:
    bool SetChoice(int idx);
    // BYTES: the stub ScnGroup has no ScnObj base, but Insert takes the group as a scene object.
    void InsertGroup(int idx, ScnGroup* group) { Insert(idx, reinterpret_cast<ScnObj*>(group)); }
};
} // namespace g3d
} // namespace nw4r

// HYPOTHESIS: the third display flag of IfPlayer, which the BrawlHeaders class does not declare.
struct IfPlayerFlags {
    u8 unk7 : 1;
    u8 unk6 : 1;
    u8 unk5 : 1;
};

class ifTask : public gfTask {
public:
    ifTask() : gfTask("IfTask", Category_Info, 0x10, 9, true) { }
    virtual void processDefault();
    virtual void renderPre();
};

class ifAnimTask : public gfTask {
public:
    ifAnimTask() : gfTask("IfAnimTask", Category_Info, 0x10, 9, true) { }
    virtual void processDefault();
};

// HYPOTHESIS: map names IfMngr::realizeResource, freeResource
extern "C" void fn_800DBB10(IfMngr* mngr);
extern "C" void fn_800DBD3C(IfMngr* mngr);
extern "C" void main__8IfPlayerFv(IfPlayer* player);
extern "C" void fn_80108E5C(IfAdvBoss* boss);
extern "C" int fn_800FBFDC(void* menu);
// HYPOTHESIS: map names IfPlayer::receiveShareStock, addDragoonParts
extern "C" void receiveShareStock__8IfPlayerFP5Vec3f(IfPlayer* player, Vec3f* pos);
// HYPOTHESIS: map names IfPhoto::startPause
extern "C" void fn_800F00D4(void* photo, int arg1, int arg2, int playerNo, bool arg4);
// HYPOTHESIS: map names IfCenter::dispKumiteKills
extern "C" void dispKumiteKills__8IfCenterFi(void* center, int kills);
// HYPOTHESIS: map names muNoticeWndTask::dispSubMsg
extern "C" void dispSubMsg__15muNoticeWndTaskFPCc(muNoticeWndTask* wnd, const char* text);
// HYPOTHESIS: map names IfAdvBoss::eraseBoss
extern "C" void fn_80109540(IfAdvBoss* boss, int index);

IfMngr* IfMngr::create() {
    return new (Heaps::System) IfMngr();
}

void IfMngr::destroy() {
    IfMngr* mngr = g_IfMngr;
    if (mngr != NULL) {
        fn_800DBD3C(mngr);
        if (mngr->unk18 != NULL) {
            mngr->unk18->Destroy();
            mngr->unk18 = NULL;
        }
        delete mngr;
    }
    g_IfMngr = NULL;
}

IfMngr::IfMngr() {
    unk0_0 = true;
    unk0_1 = false;
    unk4 = 0;
    m_hudGroup = NULL;
    m_photoGroup = NULL;
    m_timeGroup = NULL;
    m_game2DGroup = NULL;
    unk18 = NULL;
    m_ifCenter = NULL;
    unk48 = 0;
    m_ifPhoto = NULL;
    m_ifMinigameHomerun = NULL;
    m_ifMinigameTraining = NULL;
    unk7C = 0;
    unk80 = 0;
    unk84 = 0;
    unk88 = 0;
    m_ifWifiIntrMenu = NULL;
    unk90 = NULL;
    m_ifAdvBoss = NULL;
    unk98 = 0;
    unk9C = NULL;
    m_mainTask = NULL;
    m_animTask = NULL;
    unkA8 = 0;
    m_isPauseMenuActive = false;
    unkAC = 0;
    unkB0 = NULL;
    unkB4 = 0;
    unkB8 = NULL;
    unkBC = 0;
    unkC0 = NULL;
    unkC4 = NULL;
    for (int i = 0; i < 10; i++) {
        unk1C[i] = NULL;
    }
    memset(m_ifPlayers, 0, sizeof(m_ifPlayers));
    memset(unk68, 0, MAX_PLAYERS);
    g_IfMngr = this;
}

// HYPOTHESIS: the resource name per type; the other types use "info".
void IfMngr::loadResourceBody(int type, bool isOnline, int unused, u32 sub) {
    char path[0x40];
    const char* name;
    unk4 = type;
    unkBC = sub;
    switch (type) {
    case 2:
    case 6:
    case 9:
        name = "info_corps";
        break;
    case 1:
        name = "info_homerun";
        break;
    case 5:
        name = "info_training";
        break;
    case 7:
        name = "info_boss_battle";
        break;
    default:
        name = "info";
        break;
    }
    if (type == 0 || type == 5 || type == 1 || type == 4 || type == 7 || type == 9) {
        sprintf(path, "/info2/%s.pac", name);
    } else {
        sprintf(path, "/info2/%s_mg.pac", name);
    }
    unkC4 = new (Heaps::InfoResource) gfResourceLoader(false);
    unkC0 = new (Heaps::InfoResource) gfArchive;
    unkC4->loadResource(Heaps::InfoResource, path, unkC0, 0);
    unkA8 = isOnline;
}

bool IfMngr::isLoadResourceFinished() {
    if (unk0_1 == true) {
        return true;
    }
    if (!unkC4->isLoaded()) {
        return false;
    }
    fn_800DBB10(this);
    unk0_1 = true;
    return true;
}

extern "C" void* fn_800B03F0(gfArchive* archive, int index);

extern "C" void fn_800DBB10(IfMngr* mngr) {
    mngr->unk1C[0] = fn_800B03F0(mngr->unkC0, 0x1e);
    if (mngr->unk4 == 0 || mngr->unk4 == 5 || mngr->unk4 == 1 ||
        mngr->unk4 == 4 || mngr->unk4 == 7 || mngr->unk4 == 9) {
        mngr->unk1C[1] = fn_800B03F0(mngr->unkC0, 0x28);
    } else {
        mngr->unk1C[1] = fn_800B03F0(mngr->unkC0, 0x32);
    }
    mngr->unk48 = reinterpret_cast<u32>(mngr->unkC0->getData(0, Data_Type_Misc, 0x8c, 0xfffe));
    mngr->unk1C[3] = fn_800B03F0(mngr->unkC0, 0xa);
    mngr->unk1C[4] = fn_800B03F0(mngr->unkC0, 0xb);
    if (mngr->unk4 == 2 || mngr->unk4 == 6 || mngr->unk4 == 9) {
        mngr->unk1C[2] = fn_800B03F0(mngr->unkC0, 0x6e);
    }
    if (mngr->unk4 == 1) {
        mngr->unk1C[6] = fn_800B03F0(mngr->unkC0, 0x46);
    }
    if (mngr->unk4 == 5) {
        mngr->unk1C[7] = fn_800B03F0(mngr->unkC0, 0x50);
        mngr->unk7C = reinterpret_cast<u32>(mngr->unkC0->getData(0, Data_Type_Misc, 0x96, 0xfffe));
        mngr->unk80 = reinterpret_cast<u32>(mngr->unkC0->getData(0, Data_Type_Misc, 0x82, 0xfffe));
        mngr->unk84 = reinterpret_cast<u32>(
            mngr->unkC0->getData(0, Data_Type_Misc, 0x14, reinterpret_cast<int*>(&mngr->unk88), 0xfffe));
    }
    if (mngr->unk4 == 7) {
        mngr->unk1C[9] = fn_800B03F0(mngr->unkC0, 0x3c);
        mngr->unk98 = reinterpret_cast<u32>(mngr->unkC0->getData(0, Data_Type_Misc, 0x78, 0xfffe));
    }
    mngr->unk90 = mngr->unkC0->getData(0, Data_Type_Misc, 0xa0, 0xfffe);
    mngr->unk1C[8] = fn_800B03F0(mngr->unkC0, 0x64);
    mngr->unk1C[5] = fn_800B03F0(mngr->unkC0, 0x5a);
}

extern "C" void fn_800DBD3C(IfMngr* mngr) {
    if (mngr->unk1C[0]) mngr->unk1C[0] = 0;
    if (mngr->unk1C[1]) mngr->unk1C[1] = 0;
    if (mngr->unk48) mngr->unk48 = 0;
    if (mngr->unk1C[2]) mngr->unk1C[2] = 0;
    if (mngr->unk1C[3]) mngr->unk1C[3] = 0;
    if (mngr->unk1C[4]) mngr->unk1C[4] = 0;
    if (mngr->unk1C[5]) mngr->unk1C[5] = 0;
    if (mngr->unk1C[6]) mngr->unk1C[6] = 0;
    if (mngr->unk1C[7]) mngr->unk1C[7] = 0;
    if (mngr->unk7C) mngr->unk7C = 0;
    if (mngr->unk80) mngr->unk80 = 0;
    if (mngr->unk84) mngr->unk84 = 0;
    if (mngr->unk1C[9]) mngr->unk1C[9] = 0;
    if (mngr->unk98) mngr->unk98 = 0;
    if (mngr->unk1C[8]) mngr->unk1C[8] = 0;
    if (mngr->unk90) mngr->unk90 = 0;
    if (mngr->unkC0) {
        delete mngr->unkC0;
        mngr->unkC0 = 0;
    }
    if (mngr->unkC4) {
        delete mngr->unkC4;
        mngr->unkC4 = 0;
    }
    mngr->unk0_1 = false;
}

extern "C" nw4r::g3d::ScnChoice* Construct__Q34nw4r3g3d9ScnChoiceFP12MEMAllocatorPUli(MEMAllocator*, u32*, int);
extern "C" nw4r::g3d::ScnGroup* fn_801AB6CC(MEMAllocator*, u32*, int);
extern "C" void Bind__Q34nw4r3g3d9ResAnmScnFQ34nw4r3g3d9ResAnmScn(nw4r::g3d::ResAnmScnData**, nw4r::g3d::ResAnmScnData**);

// Indexed by the resource type passed to loadResourceBody.
static const int s_centerModelModes[] = {0, 0, 1, 2, 3, 0, 1, 0, 4, 6};

// BYTES: The read-only melee data keeps the team flag load after the player pointer store.
extern "C" void fn_800DBF08(IfMngr* mngr, const gmGlobalModeMelee* melee) {
    nw4r::g3d::ResAnmScnData* scene = NULL;
    nw4r::g3d::ResAnmScnData* binding;
    int i;

    MEMAllocator* allocator = gfHeapManager::getMEMAllocator(Heaps::InfoInstance);
    mngr->unk18 = Construct__Q34nw4r3g3d9ScnChoiceFP12MEMAllocatorPUli(allocator, NULL, 2);
    mngr->m_hudGroup = fn_801AB6CC(allocator, NULL, 0x20);
    if (!mngr->unkA8) {
        mngr->m_photoGroup = fn_801AB6CC(allocator, NULL, 6);
    }
    if (melee->m_meleeInitData.m_gameMode == 8) {
        mngr->m_timeGroup = fn_801AB6CC(allocator, NULL, 1);
    }
    mngr->m_game2DGroup = fn_801AB6CC(allocator, NULL, 6);

    IfCenter* center = new (Heaps::InfoInstance) IfCenter;
    mngr->m_ifCenter = center;
    center->createModel(reinterpret_cast<nw4r::g3d::ResFile*>(&mngr->unk1C[0]), reinterpret_cast<nw4r::g3d::ResFile*>(&mngr->unk1C[1]), reinterpret_cast<void*>(mngr->unk48), s_centerModelModes[mngr->unk4]);
    if (mngr->unk4 == 7 || melee->m_meleeInitData.m_gameMode == 8) {
        IfCenter* current = static_cast<IfCenter*>(mngr->m_ifCenter);
        int index = 2;
        if (mngr->unk4 == 7) {
            index = 1;
        }
        current->setTimePos(index);
    }

    int count = 0;
    if (melee->m_playersInitData[0].m_state != 3 && melee->m_playersInitData[0].m_state != 4) count = 1;
    if (melee->m_playersInitData[1].m_state != 3 && melee->m_playersInitData[1].m_state != 4) count++;
    if (melee->m_playersInitData[2].m_state != 3 && melee->m_playersInitData[2].m_state != 4) count++;
    if (melee->m_playersInitData[3].m_state != 3 && melee->m_playersInitData[3].m_state != 4) count++;
    if (melee->m_playersInitData[4].m_state != 3 && melee->m_playersInitData[4].m_state != 4) count++;
    if (melee->m_playersInitData[5].m_state != 3 && melee->m_playersInitData[5].m_state != 4) count++;
    if (melee->m_playersInitData[6].m_state != 3 && melee->m_playersInitData[6].m_state != 4) count++;

    IfPlayer::createPlayerLocator(reinterpret_cast<nw4r::g3d::ResFile*>(&mngr->unk1C[0]), count);
    int numPlayers = melee->m_meleeInitData.m_numPlayers;
    mngr->unkB4 = numPlayers >= 4 ? numPlayers : 4;
    for (i = 0; i < (int)mngr->unkB4; i++) {
        IfPlayer* player = new (Heaps::InfoInstance) IfPlayer(i);
        u8 rule = melee->m_meleeInitData.m_gameRule;
        mngr->m_ifPlayers[i] = player;
        player->createModel(rule, melee->m_meleeInitData.m_isTeams, reinterpret_cast<nw4r::g3d::ResFile*>(&mngr->unk1C[0]), reinterpret_cast<nw4r::g3d::ResFile*>(&mngr->unk1C[2]));
    }

    if (mngr->unk1C[5]) {
        IfPhoto* photo = new (Heaps::InfoInstance) IfPhoto;
        mngr->m_ifPhoto = photo;
        photo->createModel(reinterpret_cast<nw4r::g3d::ResFile*>(&mngr->unk1C[0]), reinterpret_cast<nw4r::g3d::ResFile*>(&mngr->unk1C[5]), mngr->unk90, reinterpret_cast<nw4r::g3d::ResFile*>(&mngr->unk1C[8]), mngr->unkBC);
    }
    if (mngr->unk1C[6]) {
        IfMinigameHomerun* homerun = new (Heaps::InfoInstance) IfMinigameHomerun;
        mngr->m_ifMinigameHomerun = homerun;
        homerun->createModel(reinterpret_cast<nw4r::g3d::ResFile*>(&mngr->unk1C[6]));
    }
    if (mngr->unk1C[7]) {
        IfMinigameTraining* training = new (Heaps::InfoInstance) IfMinigameTraining;
        mngr->m_ifMinigameTraining = training;
        training->createModel(reinterpret_cast<nw4r::g3d::ResFile*>(&mngr->unk1C[7]), reinterpret_cast<void*>(mngr->unk7C), reinterpret_cast<void*>(mngr->unk80),
                              reinterpret_cast<u8*>(mngr->unk84), mngr->unk88);
    }
    if (mngr->unk1C[9]) {
        IfAdvBoss::createLocator(reinterpret_cast<nw4r::g3d::ResFile*>(&mngr->unk1C[9]));
        IfAdvBoss* boss = IfAdvBoss::create(reinterpret_cast<void*>(mngr->unk98));
        mngr->m_ifAdvBoss = boss;
        boss->createModel(reinterpret_cast<nw4r::g3d::ResFile*>(&mngr->unk1C[9]));
    }
    if (mngr->unkA8) {
        IfWifiIntrMenu* menu = new (Heaps::InfoInstance) IfWifiIntrMenu;
        mngr->m_ifWifiIntrMenu = menu;
        menu->createModel(reinterpret_cast<nw4r::g3d::ResFile*>(&mngr->unk1C[0]), mngr->unk90);
    }

    if (g_GameGlobal->getGlobalRecordMenuDatap()->m_isWidescreen) {
        scene = reinterpret_cast<nw4r::g3d::ResFile*>(&mngr->unk1C[4])->GetResAnmScn(0).ptr();
    } else {
        scene = reinterpret_cast<nw4r::g3d::ResFile*>(&mngr->unk1C[3])->GetResAnmScn(0).ptr();
    }
    binding = scene;
    Bind__Q34nw4r3g3d9ResAnmScnFQ34nw4r3g3d9ResAnmScn(&scene, &binding);
    g_gfSceneRoot->setInfoCamResAnm(reinterpret_cast<nw4r::g3d::ResAnmScn*>(&scene));
}

extern "C" void fn_800DC2E0(IfMngr* mngr) {
    if (mngr->m_ifCenter) {
        delete static_cast<IfCenter*>(mngr->m_ifCenter);
        mngr->m_ifCenter = NULL;
    }
    for (int i = 0; i < MAX_PLAYERS; i++) {
        if (mngr->m_ifPlayers[i]) {
            delete mngr->m_ifPlayers[i];
            mngr->m_ifPlayers[i] = NULL;
        }
    }
    IfPlayer::destroyPlayerLocator();

    if (mngr->m_ifPhoto) {
        delete static_cast<IfPhoto*>(mngr->m_ifPhoto);
        mngr->m_ifPhoto = NULL;
    }
    if (mngr->m_ifMinigameHomerun) {
        delete static_cast<IfMinigameHomerun*>(mngr->m_ifMinigameHomerun);
        mngr->m_ifMinigameHomerun = NULL;
    }
    if (mngr->m_ifMinigameTraining) {
        delete static_cast<IfMinigameTraining*>(mngr->m_ifMinigameTraining);
        mngr->m_ifMinigameTraining = NULL;
    }
    if (mngr->m_ifAdvBoss) {
        IfAdvBoss::destroyLocator();
        delete static_cast<IfAdvBoss*>(mngr->m_ifAdvBoss);
        mngr->m_ifAdvBoss = NULL;
    }
    if (mngr->m_ifWifiIntrMenu) {
        delete static_cast<IfWifiIntrMenu*>(mngr->m_ifWifiIntrMenu);
        mngr->m_ifWifiIntrMenu = NULL;
        mngr->unkAC = 0;
    }

    if (mngr->unkB0) {
        mngr->unkB0->exit();
        mngr->unkB0 = NULL;
    }
    if (mngr->unk9C) {
        mngr->unk9C->exit();
        mngr->unk9C = NULL;
    }
    if (mngr->unkB8) {
        delete mngr->unkB8;
        mngr->unkB8 = NULL;
    }

    g_gfSceneRoot->removeInfoCamResAnm();
    if (mngr->m_mainTask) {
        mngr->m_mainTask->exit();
        mngr->m_mainTask = NULL;
    }
    if (mngr->m_animTask) {
        mngr->m_animTask->exit();
        mngr->m_animTask = NULL;
    }

    if (mngr->m_hudGroup) {
        reinterpret_cast<nw4r::g3d::G3dObj*>(mngr->m_hudGroup)->Destroy();
        mngr->m_hudGroup = NULL;
    }
    if (mngr->m_photoGroup) {
        reinterpret_cast<nw4r::g3d::G3dObj*>(mngr->m_photoGroup)->Destroy();
        mngr->m_photoGroup = NULL;
    }
    if (mngr->m_timeGroup) {
        reinterpret_cast<nw4r::g3d::G3dObj*>(mngr->m_timeGroup)->Destroy();
        mngr->m_timeGroup = NULL;
    }
    if (mngr->m_game2DGroup) {
        reinterpret_cast<nw4r::g3d::G3dObj*>(mngr->m_game2DGroup)->Destroy();
        mngr->m_game2DGroup = NULL;
    }
    if (mngr->unk18) {
        reinterpret_cast<nw4r::g3d::G3dObj*>(mngr->unk18)->Destroy();
        mngr->unk18 = NULL;
    }
}

// MATCH-ONLY: __restrict lets the scheduler move the loads of the mode record above the stores to this.
void IfMngr::startMelee(gmGlobalModeMelee* __restrict melee) {
    gmMeleeInitData* init = &melee->m_meleeInitData;
    u8 gameMode = init->m_gameMode;
    unk0_0 = false;
    for (int i = 0; i < 7; i++) {
        unk68[i] = i;
    }
    int mode;
    if (gameMode == 6 && init->m_0x1_0) {
        mode = 2;
    } else if (init->m_0x2_7) {
        if (init->m_0x1_0) {
            mode = 2;
        } else {
            mode = 1;
        }
    } else {
        mode = 0;
    }
    reinterpret_cast<IfCenter*>(m_ifCenter)->startMelee(m_hudGroup, mode, static_cast<u8>(init->m_0x2_1), init->m_timeLimitFrames, m_timeGroup);
    IfPlayer::startMelee(m_hudGroup);
    if (m_ifWifiIntrMenu != NULL) {
        static_cast<IfWifiIntrMenu*>(m_ifWifiIntrMenu)->startMelee(m_hudGroup);
    }
    if (m_ifMinigameHomerun != NULL) {
        static_cast<IfMinigameHomerun*>(m_ifMinigameHomerun)->startMelee(m_hudGroup);
    }
    if (m_ifMinigameTraining != NULL) {
        static_cast<IfMinigameTraining*>(m_ifMinigameTraining)->startMelee(m_hudGroup);
    }
    if (m_ifAdvBoss != NULL) {
        IfAdvBoss::startScene(m_hudGroup);
    }
    unk18->InsertGroup(0, m_hudGroup);
    if (m_ifPhoto != NULL) {
        static_cast<IfPhoto*>(m_ifPhoto)->startMelee(m_photoGroup);
        unk18->InsertGroup(1, m_photoGroup);
    }
    unk18->SetChoice(0);
    g_gfSceneRoot->add(gfSceneRoot::Layer_Info, reinterpret_cast<nw4r::g3d::ScnMdl*>(unk18));
    if (m_timeGroup != NULL) {
        g_gfSceneRoot->add(gfSceneRoot::Layer_Info, reinterpret_cast<nw4r::g3d::ScnMdl*>(m_timeGroup));
    }
    g_gfSceneRoot->add(gfSceneRoot::Layer_Info, reinterpret_cast<nw4r::g3d::ScnMdl*>(m_game2DGroup));
    ifTask* task = new (Heaps::InfoInstance) ifTask;
    task->init();
    task->unk2C_b1 = false;
    m_mainTask = task;
    ifAnimTask* animTask = new (Heaps::InfoInstance) ifAnimTask;
    animTask->init();
    animTask->unk2C_b1 = true;
    m_animTask = animTask;
    m_isPauseMenuActive = false;
    unkAC = 0;
}

void IfMngr::main() {
    bool paused;
    if (!m_isPauseMenuActive) {
        paused = false;
    } else if (m_ifPhoto == NULL) {
        paused = false;
    } else {
        paused = static_cast<IfPhoto*>(m_ifPhoto)->m_state == 1;
    }
    if (!paused) {
        reinterpret_cast<IfCenter*>(m_ifCenter)->main();
        for (int i = 0; i < MAX_PLAYERS; i++) {
            if (m_ifPlayers[i] != NULL) {
                main__8IfPlayerFv(m_ifPlayers[i]);
            }
        }
        IfPlayer::arrowMain(m_ifPlayers, MAX_PLAYERS);
    }
    if (m_ifMinigameHomerun != NULL) {
        static_cast<IfMinigameHomerun*>(m_ifMinigameHomerun)->main();
    }
    if (m_ifMinigameTraining != NULL) {
        static_cast<IfMinigameTraining*>(m_ifMinigameTraining)->main();
    }
    if (m_ifAdvBoss != NULL) {
        fn_80108E5C(static_cast<IfAdvBoss*>(m_ifAdvBoss));
    }
    if (m_isPauseMenuActive) {
        reinterpret_cast<IfPhoto*>(m_ifPhoto)->main();
    }
    if (getIntrMenuState() == 1) {
        switch (fn_800FBFDC(m_ifWifiIntrMenu)) {
        case 0:
        case 2:
            unkAC = 0;
            break;
        case 3:
            unkAC = 2;
            break;
        case 4:
            unkAC = 3;
            break;
        }
    }
    if (unk18 != NULL) {
        unk18->G3dProc(8, 0, 0);
    }
}

void IfMngr::startPauseMenu(int arg1, int arg2, int playerNo, bool arg4) {
    fn_800F00D4(m_ifPhoto, arg1, arg2, playerNo >= 0 ? unk68[playerNo] : -1, arg4);
    unk18->SetChoice(1);
    m_isPauseMenuActive = true;
}

void IfMngr::exitPauseMenu() {
    static_cast<IfPhoto*>(m_ifPhoto)->exitPause();
    unk18->SetChoice(0);
    m_isPauseMenuActive = false;
}

// HYPOTHESIS: the pause menu state used by the stage operators.
int IfMngr::fn_800DCA50() {
    return static_cast<IfPhoto*>(m_ifPhoto)->m_state;
}

void IfMngr::startIntrMenu(int padNo, int kind) {
    static_cast<IfWifiIntrMenu*>(m_ifWifiIntrMenu)->startMenu(padNo, kind);
    unkAC = 1;
}

void IfMngr::exitIntrMenu() {
    static_cast<IfWifiIntrMenu*>(m_ifWifiIntrMenu)->endMenu();
    unkAC = 0;
}

int IfMngr::getIntrMenuState() {
    if (m_ifWifiIntrMenu == NULL) {
        return 0;
    }
    return unkAC;
}

void IfMngr::openDlg(int arg1, int msgId, int arg3) {
    int kind = arg3 != 0;
    void* msgData = unk90;
    if (unkB0 != NULL) {
        unkB0->deleteWnd();
        unkB0->exit();
        unkB0 = NULL;
    }
    unkB0 = fn_800BEEB8(kind, msgData, msgId, reinterpret_cast<nw4r::g3d::ResFile*>(&unk1C[8]), m_hudGroup, 0x60, 0, Heaps::MenuInstance,
                        Heaps::MenuInstance, 1, 1, 0xF0);
}

void IfMngr::closeDlg() {
    if (unkB0 != NULL) {
        unkB0->deleteWnd();
        unkB0->exit();
        unkB0 = NULL;
    }
}

int IfMngr::getDlgState() {
    muNoticeWndTask* wnd = unkB0;
    if (wnd == NULL) {
        return 0;
    }
    if (wnd->m_step != 3) {
        return 1;
    }
    int state = 3;
    if (wnd->m_selected != 0) {
        state = 2;
    }
    return state;
}

void IfMngr::setDlgDWCErrorCode(int code) {
    u32 size;
    char* text;
    char buf[128];
    Message::getPrintIndexData(unk90, 0x13, &text, &size);
    memcpy(buf, text, size);
    size += sprintf(buf + size, "%05d", code);
    unkB0->dispSubMsg(buf);
}

bool IfMngr::sharePlayerStock(int giver, int receiver) {
    Vec3f stock;
    if (!m_ifPlayers[giver]->giveShareStock(&stock)) {
        return false;
    }
    receiveShareStock__8IfPlayerFP5Vec3f(m_ifPlayers[receiver], &stock);
    return true;
}

void IfMngr::addPlayerDragoonParts(int playerNo, int part) {
    m_ifPlayers[playerNo]->addDragoonParts(part);
}

void IfMngr::deletePlayerDragoonParts(int playerNo, int part) {
    m_ifPlayers[playerNo]->deleteDragoonParts(part);
}

void IfMngr::setPlayerDragoonPartsComplete(int playerNo, int arg2) {
    m_ifPlayers[playerNo]->setDragoonPartsComplete(arg2);
}

void IfMngr::resetPlayerDragoonParts(int playerNo) {
    m_ifPlayers[playerNo]->resetDragoonParts();
}

void IfMngr::setHomerunDistance(float distance) {
    static_cast<IfMinigameHomerun*>(m_ifMinigameHomerun)->setDistance(distance);
}

void IfMngr::dispHomerunResult(bool newRecord) {
    static_cast<IfMinigameHomerun*>(m_ifMinigameHomerun)->dispResult(newRecord);
}

extern "C" u32 fn_800DCD94(IfMngr* mngr) {
    u32 step = static_cast<IfMinigameHomerun*>(mngr->m_ifMinigameHomerun)->m_step;
    return step != 1;
}

void IfMngr::dispHomerunVersusResult(float distance0, float distance1, float distance2) {
    static_cast<IfMinigameHomerun*>(m_ifMinigameHomerun)->dispVersusResult(distance0, distance1, distance2);
}

void IfMngr::dispHomerunStart(int arg1, int arg2) {
    static_cast<IfMinigameHomerun*>(m_ifMinigameHomerun)->dispStart(arg1, arg2);
}

bool IfMngr::isFinishedHomerunStartAnim() {
    return static_cast<IfMinigameHomerun*>(m_ifMinigameHomerun)->unk115 == 0;
}

extern "C" void fn_800DCDD4(IfMngr* mngr, int kind, int team, float distance) {
    static_cast<IfMinigameHomerun*>(mngr->m_ifMinigameHomerun)->dispHistory(kind, distance, team);
}

void IfMngr::dispCorps(const void* corps, int count) {
    static_cast<IfCenter*>(m_ifCenter)->dispCorps(static_cast<const IfCenter::CorpsEntry*>(corps), count,
                                                  reinterpret_cast<nw4r::g3d::ResFile*>(&unk1C[2]));
}

void IfMngr::eraseCorps() {
    static_cast<IfCenter*>(m_ifCenter)->eraseCorps();
}

void IfMngr::dispKumiteKills(int kills) {
    reinterpret_cast<IfCenter*>(m_ifCenter)->dispKumiteKills(kills);
}

extern "C" void fn_800DCDFC(IfMngr* mngr, int padNo, int playerNo) {
    static_cast<IfMinigameTraining*>(mngr->m_ifMinigameTraining)->openMenu(padNo, playerNo);
}

void IfMngr::closeTrainingMenu() {
    static_cast<IfMinigameTraining*>(m_ifMinigameTraining)->closeMenu();
}

int IfMngr::getTrainingSpeed() {
    return static_cast<IfMinigameTraining*>(m_ifMinigameTraining)->m_speed;
}

int IfMngr::getTrainingGenerateItemKind() {
    return static_cast<IfMinigameTraining*>(m_ifMinigameTraining)->m_generateItemKind;
}

int IfMngr::getTrainingNumCP() {
    return static_cast<IfMinigameTraining*>(m_ifMinigameTraining)->m_numCP;
}

int IfMngr::getTrainingCPAI() {
    return static_cast<IfMinigameTraining*>(m_ifMinigameTraining)->m_cpAI;
}

int IfMngr::getTrainingCPDamage() {
    return static_cast<IfMinigameTraining*>(m_ifMinigameTraining)->m_cpDamage;
}

bool IfMngr::isTrainingQuit() {
    return static_cast<IfMinigameTraining*>(m_ifMinigameTraining)->m_quit;
}

void IfMngr::setTrainingStatusDamage(int damage) {
    IfMinigameTraining* training = static_cast<IfMinigameTraining*>(m_ifMinigameTraining);
    training->m_damage = damage;
    if (training->m_statusVisible) {
        training->printStatusDamage(damage);
    }
}

void IfMngr::setTrainingStatusCombo(int combo) {
    IfMinigameTraining* training = static_cast<IfMinigameTraining*>(m_ifMinigameTraining);
    training->m_combo = combo;
    if (training->m_statusVisible) {
        training->printStatusCombo(combo);
    }
}

void IfMngr::setTrainingStatusTotalDamage(int damage) {
    IfMinigameTraining* training = static_cast<IfMinigameTraining*>(m_ifMinigameTraining);
    training->m_totalDamage = damage;
    if (training->m_statusVisible) {
        training->printStatusTotalDamage(damage);
    }
}

// HYPOTHESIS: stAdventureInfoDisp shares the five-word layout of IfAdvBossDispInfo.
extern "C" void fn_801092E0(IfAdvBoss* boss, stAdventureInfoDisp info);

extern "C" void fn_800DCEA8(IfMngr* mngr, stAdventureInfoDisp info) {
    if (mngr->m_ifAdvBoss != NULL) {
        fn_801092E0(static_cast<IfAdvBoss*>(mngr->m_ifAdvBoss), info);
    }
}

void IfMngr::eraseBoss(int index) {
    IfAdvBoss* boss = static_cast<IfAdvBoss*>(m_ifAdvBoss);
    if (boss != NULL) {
        fn_80109540(boss, index);
    }
}

void IfMngr::setBossDamageDisp(int index) {
    IfAdvBoss* boss = static_cast<IfAdvBoss*>(m_ifAdvBoss);
    if (boss != NULL) {
        boss->m_isDamageDisp[index] = true;
        boss->m_damageIndex = index;
    }
}

void IfMngr::setBossDeathDisp(int index) {
    IfAdvBoss* boss = static_cast<IfAdvBoss*>(m_ifAdvBoss);
    if (boss != NULL) {
        boss->m_isDeathDisp[index] = true;
        boss->m_deathFrame[index] = 0;
        boss->m_deathIndex = index;
    }
}

void IfMngr::setBossMoveDispFlag(bool flag) {
    IfAdvBoss* boss = static_cast<IfAdvBoss*>(m_ifAdvBoss);
    if (boss != NULL) {
        boss->m_isMoveDisp = flag;
    }
}

bool IfMngr::saveReplay() {
    if (unk9C != NULL) {
        return false;
    }
    unkB8 = new (Heaps::MenuInstance) nteFileDataReplay(Heaps::MenuInstance);
    void* buffer;
    u32 size;
    ipSwitch::getInstance()->m_keyRecorder->getBufferData(&buffer, &size);
    unkB8->setData(buffer, size);
    unk9C = IfSnapSaveTask::create(reinterpret_cast<nw4r::g3d::ResFile*>(&unk1C[5]), reinterpret_cast<nw4r::g3d::ResFile*>(&unk1C[8]), unk90, m_hudGroup, 0x60, unkB8, 0, Heaps::MenuInstance, Heaps::MenuInstance,
                        Heaps::MenuInstance);
    return true;
}

bool IfMngr::isSaveReplayFinished(int* state) {
    if (unk9C == NULL) {
        return true;
    }
    *state = static_cast<IfSnapSaveTask*>(unk9C)->getState();
    if (*state != 0) {
        unk9C->exit();
        unk9C = NULL;
        delete unkB8;
        unkB8 = NULL;
        return true;
    }
    return false;
}

void IfMngr::doHeartSwap(int areaNo1, int areaNo2) {
    u8 playerNo = unk68[areaNo1];
    unk68[areaNo1] = unk68[areaNo2];
    unk68[areaNo2] = playerNo;
    IfPlayer* player1 = m_ifPlayers[areaNo1];
    u32 loupeId = player1->m_loupeId;
    player1->m_loupeId = m_ifPlayers[areaNo2]->m_loupeId;
    player1->setLoupeVisible(player1->m_isLoupeVisible);
    IfPlayer* player2 = m_ifPlayers[areaNo2];
    player2->m_loupeId = loupeId;
    player2->setLoupeVisible(player2->m_isLoupeVisible);
    u32 damage = m_ifPlayers[areaNo1]->unk18;
    m_ifPlayers[areaNo1]->updateDamageHP(m_ifPlayers[areaNo2]->unk18, 0);
    m_ifPlayers[areaNo2]->updateDamageHP(damage, 0);
    int colorNo = m_ifPlayers[areaNo1]->m_portraitColorNo;
    m_ifPlayers[areaNo1]->m_portraitColorNo = m_ifPlayers[areaNo2]->m_portraitColorNo;
    m_ifPlayers[areaNo2]->m_portraitColorNo = colorNo;
    int teamNo = m_ifPlayers[areaNo1]->m_teamNo;
    m_ifPlayers[areaNo1]->m_teamNo = m_ifPlayers[areaNo2]->m_teamNo;
    m_ifPlayers[areaNo2]->m_teamNo = teamNo;
    int characterKind1;
    int type1 = m_ifPlayers[areaNo1]->getStockFace(&characterKind1);
    int characterKind2;
    int type2 = m_ifPlayers[areaNo2]->getStockFace(&characterKind2);
    m_ifPlayers[areaNo1]->setStockFace(type2, characterKind2);
    m_ifPlayers[areaNo2]->setStockFace(type1, characterKind1);
}

void IfMngr::initHeartSwap() {
    int areaNo;
    int playerNo;
    for (areaNo = 0; areaNo < MAX_PLAYERS; areaNo++) {
        playerNo = unk68[areaNo];
        if (areaNo != playerNo) {
            break;
        }
    }
    if (areaNo < MAX_PLAYERS) {
        u32 damage = m_ifPlayers[areaNo]->unk18;
        m_ifPlayers[areaNo]->updateDamageHP(m_ifPlayers[playerNo]->unk18, 0);
        m_ifPlayers[playerNo]->updateDamageHP(damage, 0);
        int colorNo = m_ifPlayers[areaNo]->m_portraitColorNo;
        m_ifPlayers[areaNo]->m_portraitColorNo = m_ifPlayers[playerNo]->m_portraitColorNo;
        m_ifPlayers[playerNo]->m_portraitColorNo = colorNo;
        int teamNo = m_ifPlayers[areaNo]->m_teamNo;
        m_ifPlayers[areaNo]->m_teamNo = m_ifPlayers[playerNo]->m_teamNo;
        m_ifPlayers[playerNo]->m_teamNo = teamNo;
        int characterKind1;
        int type1 = m_ifPlayers[areaNo]->getStockFace(&characterKind1);
        int characterKind2;
        int type2 = m_ifPlayers[playerNo]->getStockFace(&characterKind2);
        m_ifPlayers[areaNo]->setStockFace(type2, characterKind2);
        m_ifPlayers[playerNo]->setStockFace(type1, characterKind1);
        for (u8 index = 0; index < MAX_PLAYERS; index++) {
            if (index != unk68[index]) {
                unk68[index] = index;
                IfPlayer* player = m_ifPlayers[index];
                player->m_loupeId = player->unk34C;
                player->setLoupeVisible(player->m_isLoupeVisible);
            }
        }
    }
}

void ifAnimTask::processDefault() {
    nw4r::g3d::ScnGroup* group = g_IfMngr->m_game2DGroup;
    if (group != NULL) {
        group->G3dProc(8, 0, 0);
    }
}

void ifTask::renderPre() {
    int i;
    IfMngr* mngr = g_IfMngr;
    int count;
    u8 work[0x78];
    IfPlayer::portriteRenderMainFastInit(reinterpret_cast<Rect2D*>(work), &count, MAX_PLAYERS);
    IfPlayer::loupeRenderPreInit();
    for (i = 0; i < MAX_PLAYERS; i++) {
        IfPlayer* player = mngr->m_ifPlayers[i];
        if (player != NULL && reinterpret_cast<IfPlayerFlags*>(player)->unk5) {
            player->portriteRenderMainFast(reinterpret_cast<Rect2D*>(work), count);
            mngr->m_ifPlayers[i]->loupeRenderPre();
        }
    }
}

void ifTask::processDefault() {
    g_IfMngr->main();
}
