#include <ai/ai_mgr.h>
#include <cm/cm_camera_controller.h>
#include <ft/ft_manager.h>
#include <gf/gf_application.h>
#include <gf/gf_scene.h>
#include <gm/gm_global.h>
#include <gm/gm_global_mode_melee.h>
#include <sc/sc_melee.h>
#include <sc/sc_melee_local.h>
#include <snd/snd_bgm.h>
#include <sr/sr_common.h>
#include <st/loader/st_loader_manager.h>
#include <st/loader/st_loader_player.h>
#include <st/operator/st_operator_appearance_fighter_result.h>
#include <st/operator/st_operator_controller.h>
#include <st/operator/st_operator_info.h>
#include <st/operator/st_operator_network.h>
#include <st/operator/st_operator_null_go.h>
#include <st/operator/st_operator_rule_vsresult.h>
#include <st/operator/st_operator_uploader.h>
#include <types.h>

// More helpers of the scene module and the main module that have no names yet.
// TODO: clean up - name them.
extern "C" void fn_1_1A5A0(scMelee* scene, gmGlobalModeMelee* melee);
extern "C" void fn_800790FC(sndBgmRateSystem* system, int fade);
extern "C" void* fn_27_27F0A8();
extern "C" void fn_80110410(gmGlobalModeMelee* melee);

// The result of the fight as stOperatorRuleVsResult keeps it (sora_melee).
// HYPOTHESIS: the names; only the two bytes this scene copies are known.
struct scVsResultData {
    u8 m_unk0[0x668];
    u8 m_unk668;                        // 0x668 written from the uploader operator
    u8 m_unk669;                        // 0x669 the scene's end number depends on it
};

// What the scene reads of the result rule operator and the uploader operator.
// TODO: clean up - use the real stOperatorRuleVsResult / stOperatorUploader classes.
struct scVsResultRule {
    u8 m_unk0[0xCC];
    scVsResultData* m_result;           // 0xCC
};
struct scVsResultUploader {
    u8 m_unk0[0x50];
    u8 m_unk50;                         // 0x50
};

// A static pair of the module that its initializer function fills in (the same shape as the one of scButton).
// HYPOTHESIS: the names; the pairs are not read in this unit.
struct scVsResultEntry {
    int m_id;
    int m_shown;
    scVsResultEntry(int id, int shown) : m_id(id), m_shown(shown) { }
};
static scVsResultEntry s_entryHidden(0xFF, 0);
static scVsResultEntry s_entryShown(0xFF, 1);

// The scene of the result screen of a versus fight (module sora_scene): a melee scene whose stage shows the fighters
// with the result rule operator.
class scVsResult : public scMelee {
public:
    scVsResultData* m_result;           // 0x100
    u8 m_unk104;                        // 0x104 HYPOTHESIS: the next scene is the character select (end number 1, else 3)

    scVsResult() : scMelee("scVsResult"), m_result(NULL), m_unk104(1) { fn_1_139E0(this); }
    static scVsResult* create();
    virtual void start();
    virtual s32 process();
    virtual s32 exit();
    virtual ~scVsResult();
    virtual int getEndNum();
};
static_assert(sizeof(scVsResult) == 0x108, "Class is wrong size!");

scVsResult* scVsResult::create() {
    return new (Heaps::GlobalMode) scVsResult();
}

// Starts the result screen of a fight: the melee data is copied for the stage and the operators of the result are made
// (the rule of the result, the appearance of the fighters on the stage and the uploader of the record).
static inline void setStamina(ftManager* manager, bool isStamina) {
    manager->m_isStamina = isStamina;
}

static inline void setTeams(ftManager* manager, bool isTeams, bool isTeamAttack) {
    manager->m_isTeams = isTeams;
    manager->m_isTeamAttack = isTeamAttack;
}

// TODO(match): 99.78%. Only the registers of the first statements differ (the original makes the address of lbl_1_bss_90
// in r6 before the stores to the melee data; scCharacterRoll::start has the same difference).
void scVsResult::start() {
    fn_1_139E0(this);
    scMeleeModeCopy* copy = &lbl_1_bss_90;
    gmGlobalModeMelee* melee = g_GameGlobal->m_modeMelee;
    melee->m_meleeInitData.m_gameMode = 32;
    melee->m_meleeInitData.m_stageKind = 40;
    *copy = *reinterpret_cast<scMeleeModeCopy*>(melee);
    fn_1_1A5A0(this, melee);
    stOperatorController* controller = newOperatorController(Heaps::StageInstance);
    m_operatorController = controller;
    startController__20stOperatorControllerFv(controller, (lbl_1_bss_90.m_meleeInitData._0x82[0] >> 6) & 1);
    fn_800790FC(lbl_805A01D8, 0x3C);
    g_GameGlobal->initGameFrame();
    g_gfApplication->setPause(0, 0);
    stLoaderManager::create();
    fn_1_1A4DC(this);
    m_loaderPlayers[0] = g_stLoaderManager->m_loaderPlayers[0];
    m_loaderPlayers[1] = g_stLoaderManager->m_loaderPlayers[1];
    m_loaderPlayers[2] = g_stLoaderManager->m_loaderPlayers[2];
    m_loaderPlayers[3] = g_stLoaderManager->m_loaderPlayers[3];
    m_loaderStage = g_stLoaderManager->m_loaderStage;
    m_loaderStageStarFox = g_stLoaderManager->m_loaderStageAlt;
    m_loaderStageSe = g_stLoaderManager->m_loaderStageSe;
    m_loaderPokemonSe = g_stLoaderManager->m_loaderPokemonSe;
    m_loaderInfo = g_stLoaderManager->m_loaderInfo;
    m_loaderSandbag = g_stLoaderManager->m_loaderSandbag;
    m_loaderStageAdvCommon = g_stLoaderManager->m_loaderStageAdvCommon;
    g_ftManager->setMode(0);
    g_ftManager->m_gameRule = lbl_1_bss_90.m_meleeInitData.m_gameRule;
    setStamina(g_ftManager, (u8)lbl_1_bss_90.m_meleeInitData.m_isStamina);
    u8 isTeams = lbl_1_bss_90.m_meleeInitData.m_isTeams;
    bool isTeamAttack = false;
    if (isTeams == 1 && lbl_1_bss_90.m_meleeInitData.m_isTeamAttack) {
        isTeamAttack = true;
    }
    setTeams(g_ftManager, isTeams == 1, isTeamAttack);
    aiMgr::setAdventureMd(0);
    CameraController::getInstance()->changeInput(CameraController::AI);
    m_operatorAppearanceFighter = new (Heaps::StageInstance) stOperatorAppearanceFighterResult();
    m_operatorReadyGo = new (Heaps::StageInstance) stOperatorNullGo(false);
    m_operatorNetwork = new (Heaps::StageInstance) stOperatorNetworkNull();
    m_operatorRuleGameMode = new (Heaps::StageInstance) stOperatorRuleVsResult();
    m_stageEvent = fn_27_27F0A8();
    for (int i = 0; i < 7; i++) {
        if (m_loaderPlayers[i] != NULL) {
            static_cast<stLoaderPlayer*>(m_loaderPlayers[i])->m_mode = stLoaderPlayer::Mode_Result;
        }
        if (m_loaderPlayers[i] != NULL) {
            fn_27_23BB10(static_cast<stLoaderPlayer*>(m_loaderPlayers[i]));
        }
    }
    stOperatorInfo* info = m_operatorInfo;
    if (info != NULL) {
        for (int i = 0; i < MAX_PLAYERS; i++) {
            info->m_loaderPlayers[i] = static_cast<stLoaderPlayer*>(m_loaderPlayers[i]);
        }
    }
    if (m_operatorAppearanceFighter != NULL) {
        stOperatorAppearanceFighter* appearance = static_cast<stOperatorAppearanceFighter*>(m_operatorAppearanceFighter);
        for (int i = 0; i < MAX_PLAYERS; i++) {
            appearance->unk74[i] = m_loaderPlayers[i];
        }
    }
    if (m_operatorAppearanceFighter != NULL) {
        static_cast<stOperatorAppearanceFighter*>(m_operatorAppearanceFighter)->unk90 = m_operatorReadyGo;
    }
    stOperatorReadyGo* readyGo = static_cast<stOperatorReadyGo*>(m_operatorReadyGo);
    if (readyGo != NULL) {
        for (int i = 0; i < MAX_PLAYERS; i++) {
            (&readyGo->unk58)[i] = reinterpret_cast<u32>(m_loaderPlayers[i]);
        }
    }
    static_cast<stOperatorAppearanceFighterResult*>(m_operatorAppearanceFighter)->unk1B8 = m_operatorRuleGameMode;
    stOperatorUploader* uploader = new (Heaps::StageInstance) stOperatorUploader();
    m_operatorUploader = uploader;
    if (uploader != NULL) {
        uploader->requestStart();
    }
    fn_80110410(melee);
}

s32 scVsResult::process() {
    s32 result = scMelee::process();
    scVsResultRule* rule = reinterpret_cast<scVsResultRule*>(m_operatorRuleGameMode);
    if (rule != NULL) {
        m_result = rule->m_result;
        if (m_result != NULL) {
            scVsResultUploader* uploader = reinterpret_cast<scVsResultUploader*>(m_operatorUploader);
            if (uploader != NULL) {
                m_result->m_unk668 = uploader->m_unk50;
            }
            m_unk104 = m_result->m_unk669;
        }
    }
    return result;
}

s32 scVsResult::exit() {
    m_result = NULL;
    fn_1_194A4(this, 1);
    fn_1_19968(this, 1);
    return 0;
}

int scVsResult::getEndNum() {
    return m_unk104 ? 1 : 3;
}

scVsResult::~scVsResult() { }
