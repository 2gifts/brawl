#define SC_MELEE_FULL
#include <ef/ef_screen.h>
#include <ft/ft_manager.h>
#include <gf/gf_application.h>
#include <gf/gf_file_io_manager.h>
#include <gf/gf_pad_system.h>
#include <gf/gf_scene.h>
#include <gm/gm_global.h>
#include <gm/gm_global_mode_melee.h>
#include <gm/gm_result_info.h>
#include <gm/gm_stage_data.h>
#include <ip/ip_padrec.h>
#include <ip/ip_switch.h>
#include <gf/gf_3d_scene.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_memory_pool.h>
#include <gf/gf_slow_manager.h>
#include <cm/cm_camera_controller.h>
#include <cm/cm_quake.h>
#include <mt/mt_prng.h>
#include <ph/ph_Interface.h>
#include <string.h>
#include <sc/sc_melee.h>
#include <sc/sc_melee_local.h>
#include <snd/snd_bgm.h>
#include <snd/snd_system.h>
#include <so/so_world.h>
#include <sr/sr_common.h>
#include <ec/ec_mgr.h>
#include <gf/gf_rumble.h>
#include <gf/gf_task_scheduler.h>
#include <gm/gm_common.h>
#include <it/it_manager.h>
#include <st/loader/st_loader.h>
#include <st/loader/st_loader_stage_star_fox.h>
#include <st/loader/st_loader_manager.h>
#include <st/operator/st_operator.h>
#include <st/operator/st_operator_bgm.h>
#include <st/operator/st_operator_controller.h>
#include <st/operator/st_operator_info.h>
#include <st/operator/st_operator_network.h>
#include <st/operator/st_operator_uploader.h>
#include <st/st_event_rule.h>
#include <st/stage.h>
#include <types.h>

// A static pair of the module that its initializer function fills in (the same shape as the one of scButton).
// HYPOTHESIS: the names; the pairs are not read in this unit.
struct scMeleeEntry {
    int m_id;
    int m_shown;
    scMeleeEntry(int id, int shown) : m_id(id), m_shown(shown) { }
};
static scMeleeEntry s_entryHidden(0xFF, 0);
static scMeleeEntry s_entryShown(0xFF, 1);

// The melee mode the scene keeps while it runs; the other melee scenes copy it from GameGlobal as well.
scMeleeModeCopy lbl_1_bss_90;
// The notification the replay recorder sends when a sync command arrives; it remembers the command 6.
class NoContest_IKeyRecord_SyncCommandCallback {
public:
    virtual bool notify_SyncCommand(u8 command, u16 value);
    u8 m_unk4;
};

// HYPOTHESIS: a work area of the scene (5000 bytes) that the scene clears when it starts.
static u8 s_workArea[0x1388];

// HYPOTHESIS: one entry of the table of boot parameters (five words) that the current boot parameter is taken from.
struct scMeleeBootParam {
    int m_unk[5];
};
static scMeleeBootParam s_bootParams[35] = { { { 1, 0, 0, 0, 0 } } };
static scMeleeBootParam s_currentBootParam;
static NoContest_IKeyRecord_SyncCommandCallback s_noContest;

// HYPOTHESIS: the structure the boot parameter number comes from (the high six bits of its byte 8).
struct scMeleeBootInfo {
    u8 m_unk0[8];
    u8 m_index : 6;
    u8 : 2;
};

static inline scMeleeBootParam* getBootParam(int index) {
    if (index >= 0 && index <= 0x22) {
        return &s_bootParams[index];
    }
    return NULL;
}

// HYPOTHESIS: the id every handle of the scene starts with (a data word of the module).
static u32 s_handleId = 0xFFFFFFFF;

static inline void initHandle(scMeleeHandle& handle) {
    handle.m_id = s_handleId;
    handle.m_val = 0;
}

// HYPOTHESIS: the event-wide tuning block of sora_melee (see st_event_rule.cpp); the scene resets the one instance.
struct GlobalEventRule {
    u8 m_flags : 7;
    u8 : 1;
    float m_rates[5];
    void init();
};
extern GlobalEventRule lbl_27_bss_5B58;

// What the scene touches of the application and the file io manager.
struct scMeleeFrameWork {
    u8 m_unk0[0xF8];
    u16 m_frameRate;
    u16 m_unkFA;
    int m_unkFC;
};
struct scMeleeFileIOFlags {
    u8 m_unk0[0x98];
    u8 m_unk98_b7 : 1;
    u8 m_unk98_b6 : 1;
    u8 m_unk98_b5 : 1;
    u8 m_unk98_b4 : 1;
    u8 m_unk98_b3 : 4;
};
struct scMeleeItemSets {
    u8 m_unk0[0xC];
    gmStageData::ItemCollection m_sets[4];
};
extern "C" void fn_8009C61C(CameraController* camera);

scMelee* scMelee::create() {
    return new (Heaps::GlobalMode) scMelee("scMelee");
}

scMelee::scMelee(const char* name) : gfScene(name) {
    initHandle(m_handles[0]);
    initHandle(m_handles[1]);
    initHandle(m_handles[2]);
    m_unkEC = -1;
    m_slowId.m_id = 0xFF;
    m_unkFB = 0xFF;
    clearInstance();
}

scMelee::~scMelee() { }

void scMelee::clearInstance() {
    m_loaderStage = NULL;
    m_loaderStageStarFox = NULL;
    m_loaderInfo = NULL;
    m_loaderStageSe = NULL;
    m_loaderPokemonSe = NULL;
    m_loaderSandbag = NULL;
    m_loaderStageAdvCommon = NULL;
    m_operatorBgm = NULL;
    m_operatorAppearanceFighter = NULL;
    m_operatorReadyGo = NULL;
    m_operatorDropItem = NULL;
    m_operatorRuleGameMode = NULL;
    m_operatorRuleMelee = NULL;
    m_operatorReadyGoSuddenDeath = NULL;
    m_operatorNoContest = NULL;
    m_operatorNetwork = NULL;
    m_operatorController = NULL;
    m_operatorInfo = NULL;
    m_operatorFighterChange = NULL;
    m_operatorDefeatBoss = NULL;
    m_operatorEndProduction = NULL;
    m_operatorAppearanceHelper = NULL;
    m_operatorUploader = NULL;
    m_eventRule = NULL;
    for (int i = 0; i < MAX_PLAYERS; i++) {
        m_loaderPlayers[i] = NULL;
        m_operatorFighterRebirths[i] = NULL;
    }
    m_operatorDebugIntrusions[0] = NULL;
    m_operatorDebugIntrusions[1] = NULL;
    m_operatorDebugFighterReset = NULL;
    m_operatorDebugStagePause = NULL;
    m_stageEvent = NULL;
    initHandle(m_handles[0]);
    initHandle(m_handles[1]);
    initHandle(m_handles[2]);
    m_unkD0 = 0;
    m_unkD1 = 4;
    m_endNum = 0;
    memset(&lbl_1_bss_90, 0, 0x320);
    memset(s_workArea, 0, sizeof(s_workArea));
    for (int k = 0; k < 5; k++) {
        s_currentBootParam.m_unk[k] = s_bootParams[0].m_unk[k];
    }
    unkD8_b7 = 0;
    unkD8_b6 = 0;
    m_unkDC = 0;
    unkD8_b4 = 0;
    unkD8_b5 = 1;
    unkD8_b3 = 0;
    unkD8_b2 = 0;
    unkD8_b1 = 1;
    lbl_27_bss_5B58.init();
    gfSlowManager::reset();
    m_slowId.m_id = 0xFF;
    m_unkFB = 0xFF;
    m_unkFC = 1;
    m_padFlags = g_gfPadSystem->m_motorMask;
    g_efScreen->reset();
    m_unkEC = -1;
    scMeleeFrameWork* app = reinterpret_cast<scMeleeFrameWork*>(g_gfApplication);
    app->m_frameRate = 60;
    app->m_unkFC = 60;
    fn_8009C61C(CameraController::getInstance());
    m_unkE8 = 0;
    s_noContest.m_unk4 = 0;
}

void scMelee::createManagers() {
    if (g_HeapInfos[0xD].m_name != NULL) {
        phInterface* physics = new (Heaps::Physics) phInterface();
        phInterface::s_instance = physics;
        static_cast<gfTask*>(physics)->init();
    }
    g_ftManager->setDefault();
    g_ftManager->start();
    scMeleeItemSets* sets = reinterpret_cast<scMeleeItemSets*>(g_GameGlobal->m_stageData);
    sets->m_sets[0].m_num = 0;
    sets->m_sets[1].m_num = 0;
    sets->m_sets[2].m_num = 0;
    sets->m_sets[3].m_num = 0;
    g_gfSceneRoot->unk465_5 = 0;
    reinterpret_cast<scMeleeFileIOFlags*>(g_gfFileIOManager)->m_unk98_b4 = 0;
}

void scMelee::setupSuddenDeath() {
    GameGlobal* global = g_GameGlobal;
    lbl_1_bss_90 = *(scMeleeModeCopy*)global->m_modeMelee;
    lbl_1_bss_90.m_meleeInitData.m_gameRule = 1;
    lbl_1_bss_90.m_meleeInitData.m_0x1_1 = false;
    lbl_1_bss_90.m_meleeInitData.m_0x2_7 = false;
    lbl_1_bss_90.m_meleeInitData.m_timeLimitFrames = 0;
    lbl_1_bss_90.m_meleeInitData.m_scoreDisplay = false;
    lbl_1_bss_90.m_meleeInitData.m_isStamina = false;
    lbl_1_bss_90.m_meleeInitData.m_0x3_2 = false;
    lbl_1_bss_90.m_meleeInitData.m_0x5_5 = false;
    gmResultInfo* result = global->m_resultInfo;
    for (int i = 0; i < 4; i++) {
        if (lbl_1_bss_90.m_playersInitData[i].m_state != 3) {
            int stock;
            do {
                if (((u8*)result)[1] == 1) {
                gmPlayerResultInfo* info = &result->m_playersResultInfo[lbl_1_bss_90.m_playersInitData[i].m_playerNo];
                    if (info->m_isStamina) {
                        stock = 1;
                        break;
                    }
                    if (info->m_rank == 0) {
                        stock = 1;
                        break;
                    }
                    int startStock = info->m_startStockCount;
                    if (result->m_decisionKind == gmResultInfo::Decision_Timeup || *(u32*)&info->_248[0xC] < (u32)result->m_framesElapsed || startStock > 0) {
                        stock = startStock < 0 ? 1 : startStock;
                        break;
                    }
                }
                stock = 1;
            } while (0);
            bool isRemain;
            if (lbl_1_bss_90.m_meleeInitData.m_isTeams == false) {
                isRemain = result->m_playersResultInfo[lbl_1_bss_90.m_playersInitData[i].m_playerNo].m_rank == 0 && stock > 0;
            } else {
                isRemain = result->m_teamResultInfo[(u8)lbl_1_bss_90.m_playersInitData[i].m_teamNo].m_rank == 0 && stock > 0;
            }
            if (isRemain) {
                lbl_1_bss_90.m_playersInitData[i].m_stockCount = 1;
                lbl_1_bss_90.m_playersInitData[i].m_startDamage = 300;
                lbl_1_bss_90.m_playersInitData[i].m_isStamina = false;
            } else {
                lbl_1_bss_90.m_playersInitData[i].m_stockCount = 0;
            }
        }
    }
    *((u8*)g_ftManager + 0x6A) = 1;
    *((u8*)g_ftManager + 0x6D) = 0;
    unkD8_b7 = 0;
    unkD8_b6 = 0;
    unkD8_b4 = 0;
    unkD8_b5 = 1;
}

s32 scMelee::exit() {
    stopGameFirst(false);
    stopGame(true);
    quitRemove(true);
    return 0;
}

void scMelee::stopGameFirst(bool pause) {
    if (!unkD8_b4) {
        unkD8_b4 = true;
        if (m_operatorInfo != NULL) {
            m_operatorInfo->m_bb = 0;
        }
        if (m_operatorInfo != NULL) {
            m_operatorInfo->m_bc = 0;
        }
        if (m_stageEvent != NULL) {
            static_cast<scStageEventWork*>(m_stageEvent)->m_unk34_b5 = 0;
        }
        if (g_Stage != NULL) {
            g_Stage->forceStopAppear();
        }
        g_ftManager->gameSet();
    }
    if (m_operatorRuleGameMode != NULL) {
        m_operatorRuleGameMode->requestPause(true);
    }
    if (m_operatorRuleMelee != NULL) {
        m_operatorRuleMelee->requestPause(true);
    }
    if (m_slowId.m_id != 0xFF) {
        const u8& request = m_slowId.m_id;
        u8 id = request;
        gfSlowManager::removeRequest(id);
        m_slowId.m_id = 0xFF;
    }
    if (pause) {
        g_gfApplication->setPause(1, 1);
        ipSwitch::getInstance()->m_keyRecorder->getCurrentFrameNo();
        m_randSeed = randseed();
        if (static_cast<stOperatorController*>(m_operatorController)->isPlaying()) {
            ipSwitch::getInstance()->suspendPlay();
            g_gfFileIOManager->setSyncMode(false);
        } else {
            ipSwitch::getInstance()->m_keyRecorder->setSyncCommand(4, 1);
        }
    }
}

// The states a scene handle takes at the waits of stopGame, in the module's data that is not split to the units yet.
extern int g_ftItemEnabled;
extern "C" const float lbl_1_rodata_898;
extern "C" cmQuake* fn_8009D2DC();
extern "C" void fn_800790FC(sndBgmRateSystem* rateSystem, int unk);
extern "C" int lbl_1_data_4FE0[];
// The cut-in manager of sora_melee (names from the map).
class soCutInManager {
public:
    bool isPlay();
    void requestEnd();
};
extern soCutInManager* lbl_27_bss_2CC8;
extern "C" void fn_80052704(u16 id, int num);
extern "C" void fn_80052AC0(u16 id, int num);
extern "C" void fn_80051440(u16 num);
u32 gmLotCD();

// Stops the game step by step: the state of the third handle is 2 once everything is removed, and its value is the
// step to go on with. With the flag set it does not return before that.
void scMelee::stopGame(bool unk) {
    int* states = lbl_1_data_4FE0;
    if ((int)m_handles[2].m_id == 2) {
        return;
    }
    do {
        switch (m_handles[2].m_val) {
        case 0:
            m_handles[2].m_id = states[0x560 / 4];
            m_handles[2].m_val = 0xBF3;
        case 0xBF3:
            if (unkD8_b1) {
                g_gfPadSystem->m_frameCounter = 0;
                g_gfApplication->unkED &= ~4;
                m_handles[2].m_id = states[0x564 / 4];
                m_handles[2].m_val = 0xBF9;
                break;
            }
        case 0xBF9:
            while (m_loaderStageStarFox != NULL && !static_cast<stLoader*>(m_loaderStageStarFox)->isLoad()) {
                m_handles[2].m_id = states[0x568 / 4];
                m_handles[2].m_val = 0xC00;
                goto wait;
        case 0xC00:;
            }
            if (g_ftManager != NULL) {
                g_ftManager->stopGame();
            }
            if (lbl_27_bss_2CC8->isPlay()) {
                lbl_27_bss_2CC8->requestEnd();
            }
            g_gfApplication->clearPause();
            ipSwitch::getInstance()->m_keyRecorder->getCurrentFrameNo();
            if (m_slowId.m_id != 0xFF) {
                const u8& request = m_slowId.m_id;
                u8 id = request;
                gfSlowManager::removeRequest(id);
                m_slowId.m_id = 0xFF;
            }
            g_gfPadSystem->m_gfRumble->HSD_PadRumbleActiveAll();
            g_gfPadSystem->m_gfRumble->HSD_PadRumbleRemoveAll();
            if (g_ftItemEnabled != 0) {
                itManager::getInstance()->removeItemAll();
                *((u8*)itManager::getInstance() + 0xBC) = 1;
                itManager::getInstance()->removeItemArchive(4);
                while (!itManager::getInstance()->isRemovedItemArchive(4)) {
                    m_handles[2].m_id = states[0x56C / 4];
                    m_handles[2].m_val = 0xC43;
                    goto wait;
        case 0xC43:;
                }
            }
            if (m_stageEvent != NULL) {
                static_cast<scStageEventWork*>(m_stageEvent)->m_unk34_b7 = 0;
            }
            g_ecMgr->killEffectGroup(0, 0, true, true, 0);
            for (int i = 0; i < MAX_PLAYERS; i++) {
                if (m_loaderPlayers[i] != NULL) {
                    static_cast<stLoader*>(m_loaderPlayers[i])->removeEntity();
                }
            }
            if (m_loaderStage != NULL) {
                static_cast<stLoader*>(m_loaderStage)->removeEntity();
            }
            if (m_loaderSandbag != NULL) {
                static_cast<stLoader*>(m_loaderSandbag)->removeEntity();
            }
            if (m_loaderInfo != NULL) {
                static_cast<stLoader*>(m_loaderInfo)->removeEntity();
            }
            if (m_loaderStageAdvCommon != NULL) {
                static_cast<stLoader*>(m_loaderStageAdvCommon)->removeEntity();
            }
            for (int i = 0; i < MAX_PLAYERS; i++) {
                if (m_operatorFighterRebirths[i] != NULL) {
                    static_cast<stLoader*>(m_operatorFighterRebirths[i])->removeEntity();
                }
            }
            if (m_operatorDropItem != NULL) {
                m_operatorDropItem->requestPause(true);
            }
            if (m_operatorFighterChange != NULL) {
                static_cast<stOperator*>(m_operatorFighterChange)->requestPause(true);
            }
            if (m_operatorInfo != NULL) {
                m_operatorInfo->requestPause(true);
            }
            if (m_loaderStageStarFox != NULL) {
                static_cast<stLoaderStageStarFox*>(m_loaderStageStarFox)->setStage(NULL);
            }
            if (m_operatorReadyGo != NULL) {
                static_cast<stOperator*>(m_operatorReadyGo)->requestPause(true);
            }
            if (m_operatorReadyGoSuddenDeath != NULL) {
                static_cast<stOperator*>(m_operatorReadyGoSuddenDeath)->requestPause(true);
            }
            gmMeleeInitData* initData = &g_GameGlobal->m_modeMelee->m_meleeInitData;
            if (!((*(u8*)&s_currentBootParam.m_unk[4] >> 3) & 1) && !unkD8_b3 && initData->m_gameMode != 0x21 && !initData->m_0x5a_4) {
                u16 j;
                int i;
                scMeleeItemSets* sets = (scMeleeItemSets*)g_GameGlobal->m_stageData;
                // Steps one set further on each pass, so the current one is always its first.
                scMeleeItemSets* set = sets;
                for (i = 0; i < 4; i++, set = (scMeleeItemSets*)((u8*)set + sizeof(gmStageData::ItemCollection))) {
                    for (j = 0; j < set->m_sets[0].m_num; j++) {
                        switch (set->m_sets[0].m_kinds[j]) {
                        case 0x17:
                            fn_80052704(set->m_sets[0].m_variations[j], 1);
                            break;
                        case 0x33:
                            fn_80052AC0(set->m_sets[0].m_variations[j], 1);
                            break;
                        case 0xB:
                            gmSetBGMIDUseEnable(gmLotCD());
                            break;
                        case 0xF:
                            fn_80051440(set->m_sets[0].m_variations[j]);
                            break;
                        }
                    }
                }
                sets->m_sets[0].m_num = 0;
                sets->m_sets[1].m_num = 0;
                sets->m_sets[2].m_num = 0;
                sets->m_sets[3].m_num = 0;
            }
            m_handles[2].m_id = states[0x570 / 4];
            m_handles[2].m_val = 0xC67;
            break;
        }
    wait:
        if (unk) {
            gfTaskScheduler::getInstance()->updateStatus();
        }
    } while (unk && (int)m_handles[2].m_id != 2);
}

// Removes everything the game made step by step, the same way with the second handle.
void scMelee::quitRemove(bool unk) {
    int* states = lbl_1_data_4FE0;
    scMeleeFrameWork* app;
    scMeleeBootParam* first;
    if ((int)m_handles[1].m_id == 2) {
        return;
    }
    do {
        switch (m_handles[1].m_val) {
        case 0:
            m_handles[1].m_id = states[0x574 / 4];
            m_handles[1].m_val = 0xC7C;
        case 0xC7C:
            if (m_loaderStageStarFox != NULL) {
                static_cast<stLoaderStageStarFox*>(m_loaderStageStarFox)->m_isLocked = 1;
            }
            if (m_operatorController != NULL) {
                static_cast<stOperatorController*>(m_operatorController)->stopController();
            }
            if (m_operatorNetwork != NULL) {
                static_cast<stOperatorNetwork*>(m_operatorNetwork)->stopControllerAsync(1);
            }
        case 0xC8C:
            if (m_operatorNetwork != NULL && !static_cast<stOperatorNetwork*>(m_operatorNetwork)->isStopControllerComplete()) {
                m_handles[1].m_id = states[0x578 / 4];
                m_handles[1].m_val = 0xC8C;
                goto wait;
            }
            if (m_operatorRuleGameMode != NULL) {
                m_operatorRuleGameMode->adjustResultInfo();
            }
            gfSlowManager::reset();
            app = (scMeleeFrameWork*)g_gfApplication;
            app->m_frameRate = 60;
            app->m_unkFC = 60;
            g_efScreen->reset();
            g_sndSystem->resumeClear();
            g_sndSystem->m_hbmState = 0;
            fn_8009C61C(CameraController::getInstance());
            g_soWorld->m_8 = lbl_1_rodata_898;
            g_gfPadSystem->maskMotor(m_padFlags);
            if (m_loaderInfo != NULL) {
                static_cast<stLoader*>(m_loaderInfo)->setGlobalModeMelee(g_GameGlobal->m_modeMelee);
            }
            for (int i = 0; i < MAX_PLAYERS; i++) {
                if (m_loaderPlayers[i] != NULL) {
                    static_cast<stLoader*>(m_loaderPlayers[i])->setGlobalModeMelee(g_GameGlobal->m_modeMelee);
                }
                if (m_operatorFighterRebirths[i] != NULL) {
                    static_cast<stOperator*>(m_operatorFighterRebirths[i])->requestExit();
                }
            }
            if (unk) {
                if (lbl_805A01D8 != NULL) {
                    fn_800790FC(lbl_805A01D8, 0);
                }
                if (m_operatorBgm != NULL) {
                    static_cast<stOperatorBgm*>(m_operatorBgm)->requestStop();
                }
            }
            if (m_operatorInfo != NULL) {
                m_operatorInfo->stopOperatorRequest();
            }
            if (m_operatorUploader != NULL) {
                static_cast<stOperatorUploader*>(m_operatorUploader)->requestExit();
            }
            if (m_loaderStageSe != NULL) {
                static_cast<stLoader*>(m_loaderStageSe)->removeEntity();
            }
            if (m_loaderPokemonSe != NULL) {
                static_cast<stLoader*>(m_loaderPokemonSe)->removeEntity();
            }
            if (g_ftItemEnabled != 0) {
                itManager::getInstance()->finish();
                *((u8*)itManager::getInstance() + 0xFF5) = 0;
                while (*(int*)((u8*)itManager::getInstance() + 0x4C) != 2) {
                    m_handles[1].m_id = states[0x57C / 4];
                    m_handles[1].m_val = 0xCD5;
                    goto wait;
        case 0xCD5:;
                }
            }
            if (g_ftManager != NULL) {
                g_ftManager->removeTechniqResourceAll();
                while (!g_ftManager->isResourceRemoveSync()) {
                    m_handles[1].m_id = states[0x580 / 4];
                    m_handles[1].m_val = 0xCDB;
                    goto wait;
        case 0xCDB:;
                }
                g_ftManager->quitGame();
            }
        case 0xCE1:
        case 0xCE2:
            if (m_operatorInfo != NULL && m_operatorInfo->isEnableOperation() == true) {
                m_handles[1].m_id = states[0x584 / 4];
                m_handles[1].m_val = 0xCE1;
                goto wait;
            }
            if (m_operatorUploader != NULL && !static_cast<stOperatorUploader*>(m_operatorUploader)->m_isDone) {
                m_handles[1].m_id = states[0x588 / 4];
                m_handles[1].m_val = 0xCE2;
                goto wait;
            }
            m_handles[1].m_id = states[0x58C / 4];
            m_handles[1].m_val = 0xCE5;
            goto wait;
        case 0xCE5:
            if (g_stLoaderManager == NULL) {
                for (int i = 0; i < MAX_PLAYERS; i++) {
                    if (m_loaderPlayers[i] != NULL) {
                        static_cast<stLoader*>(m_loaderPlayers[i])->setLockRequested();
                    }
                }
                if (m_loaderStage != NULL) {
                    static_cast<stLoader*>(m_loaderStage)->setLockRequested();
                }
                if (m_loaderSandbag != NULL) {
                    static_cast<stLoader*>(m_loaderSandbag)->setLockRequested();
                }
                if (m_loaderInfo != NULL) {
                    static_cast<stLoader*>(m_loaderInfo)->setLockRequested();
                }
                if (m_loaderStageSe != NULL) {
                    static_cast<stLoader*>(m_loaderStageSe)->setLockRequested();
                }
                if (m_loaderPokemonSe != NULL) {
                    static_cast<stLoader*>(m_loaderPokemonSe)->setLockRequested();
                }
                if (m_loaderStageStarFox != NULL) {
                    static_cast<stLoader*>(m_loaderStageStarFox)->setLockRequested();
                }
                if (m_loaderStageAdvCommon != NULL) {
                    static_cast<stLoader*>(m_loaderStageAdvCommon)->setLockRequested();
                }
        case 0xCF7:
        case 0xCF8:
        case 0xCF9:
        case 0xCFA:
        case 0xCFB:
        case 0xCFC:
        case 0xCFD:
        case 0xCFE:
        case 0xCFF:
        case 0xD00:
        case 0xD01:
        case 0xD02:
        case 0xD03:
        case 0xD04:
        case 0xD05:
                if (m_loaderPlayers[0] != NULL && !static_cast<stLoader*>(m_loaderPlayers[0])->isFinish()) {
                    m_handles[1].m_id = states[0x590 / 4];
                    m_handles[1].m_val = 0xCF7;
                    goto wait;
                }
                if (m_loaderPlayers[1] != NULL && !static_cast<stLoader*>(m_loaderPlayers[1])->isFinish()) {
                    m_handles[1].m_id = states[0x594 / 4];
                    m_handles[1].m_val = 0xCF8;
                    goto wait;
                }
                if (m_loaderPlayers[2] != NULL && !static_cast<stLoader*>(m_loaderPlayers[2])->isFinish()) {
                    m_handles[1].m_id = states[0x598 / 4];
                    m_handles[1].m_val = 0xCF9;
                    goto wait;
                }
                if (m_loaderPlayers[3] != NULL && !static_cast<stLoader*>(m_loaderPlayers[3])->isFinish()) {
                    m_handles[1].m_id = states[0x59C / 4];
                    m_handles[1].m_val = 0xCFA;
                    goto wait;
                }
                if (m_loaderPlayers[4] != NULL && !static_cast<stLoader*>(m_loaderPlayers[4])->isFinish()) {
                    m_handles[1].m_id = states[0x5A0 / 4];
                    m_handles[1].m_val = 0xCFB;
                    goto wait;
                }
                if (m_loaderPlayers[5] != NULL && !static_cast<stLoader*>(m_loaderPlayers[5])->isFinish()) {
                    m_handles[1].m_id = states[0x5A4 / 4];
                    m_handles[1].m_val = 0xCFC;
                    goto wait;
                }
                if (m_loaderPlayers[6] != NULL && !static_cast<stLoader*>(m_loaderPlayers[6])->isFinish()) {
                    m_handles[1].m_id = states[0x5A8 / 4];
                    m_handles[1].m_val = 0xCFD;
                    goto wait;
                }
                if (m_loaderStage != NULL && !static_cast<stLoader*>(m_loaderStage)->isFinish()) {
                    m_handles[1].m_id = states[0x5AC / 4];
                    m_handles[1].m_val = 0xCFE;
                    goto wait;
                }
                if (m_loaderStage != NULL && !static_cast<stLoader*>(m_loaderStage)->isFinish()) {
                    m_handles[1].m_id = states[0x5B0 / 4];
                    m_handles[1].m_val = 0xCFF;
                    goto wait;
                }
                if (m_loaderInfo != NULL && !static_cast<stLoader*>(m_loaderInfo)->isFinish()) {
                    m_handles[1].m_id = states[0x5B4 / 4];
                    m_handles[1].m_val = 0xD00;
                    goto wait;
                }
                if (m_loaderStageSe != NULL && !static_cast<stLoader*>(m_loaderStageSe)->isFinish()) {
                    m_handles[1].m_id = states[0x5B8 / 4];
                    m_handles[1].m_val = 0xD01;
                    goto wait;
                }
                if (m_loaderPokemonSe != NULL && !static_cast<stLoader*>(m_loaderPokemonSe)->isFinish()) {
                    m_handles[1].m_id = states[0x5BC / 4];
                    m_handles[1].m_val = 0xD02;
                    goto wait;
                }
                if (m_loaderStageStarFox != NULL && !static_cast<stLoader*>(m_loaderStageStarFox)->isFinish()) {
                    m_handles[1].m_id = states[0x5C0 / 4];
                    m_handles[1].m_val = 0xD03;
                    goto wait;
                }
                if (m_loaderSandbag != NULL && !static_cast<stLoader*>(m_loaderSandbag)->isFinish()) {
                    m_handles[1].m_id = states[0x5C4 / 4];
                    m_handles[1].m_val = 0xD04;
                    goto wait;
                }
                if (m_loaderStageAdvCommon != NULL && !static_cast<stLoader*>(m_loaderStageAdvCommon)->isFinish()) {
                    m_handles[1].m_id = states[0x5C8 / 4];
                    m_handles[1].m_val = 0xD05;
                    goto wait;
                }
                for (int i = 0; i < MAX_PLAYERS; i++) {
                    if (m_loaderPlayers[i] != NULL) {
                        static_cast<gfTask*>(m_loaderPlayers[i])->exit();
                        m_loaderPlayers[i] = NULL;
                    }
                }
                if (m_loaderStage != NULL) {
                    static_cast<gfTask*>(m_loaderStage)->exit();
                    m_loaderStage = NULL;
                }
                if (m_loaderInfo != NULL) {
                    static_cast<gfTask*>(m_loaderInfo)->exit();
                    m_loaderInfo = NULL;
                }
                if (m_loaderStageSe != NULL) {
                    static_cast<gfTask*>(m_loaderStageSe)->exit();
                    m_loaderStageSe = NULL;
                }
                if (m_loaderPokemonSe != NULL) {
                    static_cast<gfTask*>(m_loaderPokemonSe)->exit();
                    m_loaderPokemonSe = NULL;
                }
                if (m_loaderStageStarFox != NULL) {
                    static_cast<gfTask*>(m_loaderStageStarFox)->exit();
                    m_loaderStageStarFox = NULL;
                }
                if (m_loaderSandbag != NULL) {
                    static_cast<gfTask*>(m_loaderSandbag)->exit();
                    m_loaderSandbag = NULL;
                }
                if (m_loaderStageAdvCommon != NULL) {
                    static_cast<gfTask*>(m_loaderStageAdvCommon)->exit();
                    m_loaderStageAdvCommon = NULL;
                }
            }
            if (m_stageEvent != NULL) {
                (*(void (***)(void*))m_stageEvent)[0xB0 / 4](m_stageEvent);
            }
            if (g_HeapInfos[0xD].m_name != NULL) {
                phInterface::s_instance->removeHavokSystem();
                phInterface::s_instance->deleteInstance();
            }
            m_handles[1].m_id = states[0x5CC / 4];
            m_handles[1].m_val = 0xD33;
            goto wait;
        case 0xD33:
            m_handles[1].m_id = states[0x5D0 / 4];
            m_handles[1].m_val = 0xD34;
            goto wait;
        case 0xD34:
            if (m_operatorBgm != NULL) {
                static_cast<gfTask*>(m_operatorBgm)->exit();
                m_operatorBgm = NULL;
            }
            if (m_operatorAppearanceFighter != NULL) {
                static_cast<gfTask*>(m_operatorAppearanceFighter)->exit();
                m_operatorAppearanceFighter = NULL;
            }
            if (m_operatorReadyGo != NULL) {
                static_cast<gfTask*>(m_operatorReadyGo)->exit();
                m_operatorReadyGo = NULL;
            }
            if (m_operatorDropItem != NULL) {
                m_operatorDropItem->exit();
                m_operatorDropItem = NULL;
            }
            if (m_operatorRuleGameMode != NULL) {
                m_operatorRuleGameMode->exit();
                m_operatorRuleGameMode = NULL;
            }
            if (m_operatorRuleMelee != NULL) {
                m_operatorRuleMelee->exit();
                m_operatorRuleMelee = NULL;
            }
            if (m_operatorReadyGoSuddenDeath != NULL) {
                static_cast<gfTask*>(m_operatorReadyGoSuddenDeath)->exit();
                m_operatorReadyGoSuddenDeath = NULL;
            }
            if (m_operatorFighterChange != NULL) {
                static_cast<gfTask*>(m_operatorFighterChange)->exit();
                m_operatorFighterChange = NULL;
            }
            if (m_operatorDefeatBoss != NULL) {
                static_cast<gfTask*>(m_operatorDefeatBoss)->exit();
                m_operatorDefeatBoss = NULL;
            }
            if (m_operatorAppearanceHelper != NULL) {
                static_cast<gfTask*>(m_operatorAppearanceHelper)->exit();
                m_operatorAppearanceHelper = NULL;
            }
            if (m_operatorUploader != NULL) {
                static_cast<gfTask*>(m_operatorUploader)->exit();
                m_operatorUploader = NULL;
            }
            if (m_operatorEndProduction != NULL) {
                static_cast<gfTask*>(m_operatorEndProduction)->exit();
                m_operatorEndProduction = NULL;
            }
            if (m_eventRule != NULL) {
                delete static_cast<stEventRule*>(m_eventRule);
                m_eventRule = NULL;
            }
            for (int i = 0; i < MAX_PLAYERS; i++) {
                if (m_operatorFighterRebirths[i] != NULL) {
                    static_cast<gfTask*>(m_operatorFighterRebirths[i])->exit();
                    m_operatorFighterRebirths[i] = NULL;
                }
            }
            if (m_operatorDebugIntrusions[0] != NULL) {
                static_cast<gfTask*>(m_operatorDebugIntrusions[0])->exit();
                m_operatorDebugIntrusions[0] = NULL;
            }
            if (m_operatorDebugIntrusions[1] != NULL) {
                static_cast<gfTask*>(m_operatorDebugIntrusions[1])->exit();
                m_operatorDebugIntrusions[1] = NULL;
            }
            if (m_operatorDebugFighterReset != NULL) {
                static_cast<gfTask*>(m_operatorDebugFighterReset)->exit();
                m_operatorDebugFighterReset = NULL;
            }
            if (m_operatorDebugStagePause != NULL) {
                static_cast<gfTask*>(m_operatorDebugStagePause)->exit();
                m_operatorDebugStagePause = NULL;
            }
            if (m_operatorNoContest != NULL) {
                static_cast<gfTask*>(m_operatorNoContest)->exit();
                m_operatorNoContest = NULL;
            }
            if (m_operatorNetwork != NULL) {
                static_cast<gfTask*>(m_operatorNetwork)->exit();
                m_operatorNetwork = NULL;
            }
            if (m_operatorController != NULL) {
                static_cast<gfTask*>(m_operatorController)->exit();
                m_operatorController = NULL;
            }
            if (m_operatorInfo != NULL) {
                m_operatorInfo->exit();
                m_operatorInfo = NULL;
            }
            m_handles[1].m_id = states[0x5D4 / 4];
            m_handles[1].m_val = 0xD56;
            goto wait;
        case 0xD56:
            m_handles[1].m_id = states[0x5D8 / 4];
            m_handles[1].m_val = 0xD57;
            goto wait;
        case 0xD57:
            m_handles[1].m_id = states[0x5DC / 4];
            m_handles[1].m_val = 0xD58;
            goto wait;
        case 0xD58:
            m_handles[1].m_id = states[0x5E0 / 4];
            m_handles[1].m_val = 0xD59;
            goto wait;
        case 0xD59:
            first = (scMeleeBootParam*)&states[2];
            for (int k = 0; k < 5; k++) {
                s_currentBootParam.m_unk[k] = first->m_unk[k];
            }
            if (ipSwitch::getInstance() != NULL && ipSwitch::getInstance()->m_keyRecorder != NULL) {
                ipSwitch::getInstance()->m_keyRecorder->removeCallBack((ipKeyRecorder::CallBack*)&s_noContest);
            }
            if (fn_8009D2DC() != NULL) {
                *(float*)((u8*)fn_8009D2DC() + 0xC) = lbl_1_rodata_898;
                cmQuake* quake = fn_8009D2DC();
                *(float*)((u8*)quake + 0x8) = *(float*)((u8*)quake + 0xC) * lbl_1_rodata_898;
            }
            ((scMeleeFileIOFlags*)g_gfFileIOManager)->m_unk98_b4 = 1;
            m_handles[1].m_id = states[0x5E4 / 4];
            m_handles[1].m_val = 0xD70;
            break;
        }
    wait:
        if (unk) {
            gfTaskScheduler::getInstance()->updateStatus();
        }
    } while (unk && (int)m_handles[1].m_id != 2);
}

void scMelee::fixSubcolor() {
    gmGlobalModeMelee* mode = g_GameGlobal->m_modeMelee;
    gmPlayerInitData* player = mode->m_playersInitData;
    gmPlayerInitData* other;
    for (int i = 0; i < MAX_PLAYERS - 3; i++) {
        player->m_0xA = 0;
        if (player->m_state != 3) {
            int kind = stOperatorRule::exchangeGmCharacterKindToMuCharKind(static_cast<gmCharacterKind>(player->m_characterKind));
            if (kind != 0x23) {
                other = mode->m_playersInitData;
                for (int j = 0; j < i; j++) {
                    if (other->m_state != 3) {
                        if (kind == (int)stOperatorRule::exchangeGmCharacterKindToMuCharKind(static_cast<gmCharacterKind>(other->m_characterKind))) {
                            if ((u8)player->m_colorNo == (u8)other->m_colorNo) {
                                player->m_0xA++;
                            }
                        }
                    }
                    other++;
                }
            }
        }
        player++;
    }
}

void scMelee::setCurrentBootParam(void* param) {
    scMeleeBootParam* entry = getBootParam(static_cast<scMeleeBootInfo*>(param)->m_index);
    if (entry != NULL) {
        for (int k = 0; k < 5; k++) {
            s_currentBootParam.m_unk[k] = entry->m_unk[k];
        }
    } else {
        for (int k = 0; k < 5; k++) {
            s_currentBootParam.m_unk[k] = s_bootParams[0].m_unk[k];
        }
    }
}

bool NoContest_IKeyRecord_SyncCommandCallback::notify_SyncCommand(u8 command, u16 value) {
    if (command != 6) {
        return false;
    }
    m_unk4 = 1;
    return true;
}
