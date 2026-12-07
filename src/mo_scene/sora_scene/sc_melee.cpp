#define SC_MELEE_FULL
#include <ef/ef_screen.h>
#include <ft/ft_manager.h>
#include <gf/gf_application.h>
#include <gf/gf_file_io_manager.h>
#include <gf/gf_pad_system.h>
#include <gf/gf_scene.h>
#include <gm/gm_global.h>
#include <gm/gm_global_mode_melee.h>
#include <gm/gm_stage_data.h>
#include <ip/ip_padrec.h>
#include <ip/ip_switch.h>
#include <gf/gf_3d_scene.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_memory_pool.h>
#include <gf/gf_slow_manager.h>
#include <cm/cm_camera_controller.h>
#include <mt/mt_prng.h>
#include <ph/ph_Interface.h>
#include <string.h>
#include <sc/sc_melee.h>
#include <sc/sc_melee_local.h>
#include <sr/sr_common.h>
#include <st/operator/st_operator.h>
#include <st/operator/st_operator_controller.h>
#include <st/operator/st_operator_info.h>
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
