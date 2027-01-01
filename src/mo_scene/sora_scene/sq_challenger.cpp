#define GF_SEQUENCE_PURE_VIRTUALS // opt-in: see include/gf/gf_scene.h
#include <gf/gf_scene.h>
#include <gm/gm_common.h>
#include <gm/gm_global.h>
#include <gm/gm_result_info.h>
#include <sr/sr_common.h>
#include <types.h>

// The sequence of a new challenger (sora_scene): the challenger approach scene, the fight and the result.
// HYPOTHESIS: the member names follow how start/setNext use them.
class sqChallenger : public gfSequence {
public:
    int m_step;           // 0x08
    int m_nextStep;       // 0x0C
    u8 m_memoryLayout;    // 0x10 the memory layout of the next scene
    u8 m_challenger;      // 0x11 HYPOTHESIS: the challenger the sequence was started for (setNext marks its bits in the
                          // fighter unlock flags, three per challenger)
    u8 m_unk12[2];

    sqChallenger(const char* name) : gfSequence(name), m_step(0) { }
    static sqChallenger* create();
    virtual void start();
    virtual void setNext();
    virtual void exit();
    void setupChallenger();
};
static_assert(sizeof(sqChallenger) == 0x14, "Class is wrong size!");

// HYPOTHESIS: one row per challenger (the hidden fighter number): the stage of the fight, a value setupChallenger passes
// on with the stage (fn_8010F960), and the CPU rank of the challenger by how often it was fought already (0-4).
struct sqChallengerData {
    u32 m_stageKind;
    u32 m_stageParam;
    u32 m_cpuRank[5];
};

static sqChallengerData s_challengerData[14] = {
    { 0x2C, 0x280A, { 0x1E, 0x1C, 0x1A, 0x18, 0x16 } },
    { 0x19, 0x280F, { 0x28, 0x24, 0x20, 0x1C, 0x18 } },
    { 0x04, 0x271C, { 0x28, 0x24, 0x20, 0x1C, 0x18 } },
    { 0x13, 0x2766, { 0x32, 0x2E, 0x28, 0x22, 0x1C } },
    { 0x16, 0x2778, { 0x32, 0x2E, 0x28, 0x22, 0x1C } },
    { 0x15, 0x2773, { 0x3C, 0x36, 0x30, 0x2A, 0x22 } },
    { 0x22, 0x27E3, { 0x3C, 0x36, 0x30, 0x2A, 0x22 } },
    { 0x1F, 0x2724, { 0x46, 0x40, 0x3A, 0x32, 0x2A } },
    { 0x02, 0x2737, { 0x46, 0x40, 0x3A, 0x32, 0x2A } },
    { 0x18, 0x27D4, { 0x50, 0x4A, 0x42, 0x3A, 0x34 } },
    { 0x23, 0x27FB, { 0x50, 0x4A, 0x42, 0x3A, 0x34 } },
    { 0x14, 0x276F, { 0x5A, 0x55, 0x4E, 0x46, 0x41 } },
    { 0x09, 0x2741, { 0x5A, 0x55, 0x4E, 0x46, 0x41 } },
    { 0x13, 0x2767, { 0x5A, 0x55, 0x4E, 0x46, 0x41 } },
};

sqChallenger* sqChallenger::create() {
    return new (Heaps::GlobalMode) sqChallenger("sqChallenger");
}

void sqChallenger::start() {
    m_challenger = gfSceneManager::getInstance()->unk31C;
    m_step = 0;
}


// HYPOTHESIS: the three flag bits of a challenger in the unlock flags (GameGlobal::getCharaAppFlag); the first is
// cleared for every challenger after the fight, the second set when the challenger was beaten.
static inline void setChallengerFlag(int challenger, int flag) {
    u32* flags = g_GameGlobal->getCharaAppFlag();
    int bit = challenger * 3 + flag;
    flags[bit / 32] |= 1 << (bit % 32);
}

static inline void clearChallengerFlag(int challenger, int flag) {
    u32* flags = g_GameGlobal->getCharaAppFlag();
    int bit = challenger * 3 + flag;
    flags[bit / 32] &= ~(1 << (bit % 32));
}

// The steps: memory change, the challenger approach scene, memory change, the melee, the result bookkeeping and the
// prize check sequence.
void sqChallenger::setNext() {
    gfSceneManager* sceneManager = gfSceneManager::getInstance();
    int repeat = 1;
    while (repeat) {
        repeat = 0;
        switch (m_step) {
        default:
            m_step = 0;
        case 0:
            m_step = 1;
            repeat = 1;
            m_nextStep = 3;
            m_memoryLayout = 13;
            break;
        case 1:
            sceneManager->setNextScene("scMemoryChange", m_memoryLayout);
            m_step = 2;
            break;
        case 2:
            repeat = 1;
            m_step = m_nextStep;
            break;
        case 3:
            setupChallenger();
            sceneManager->setNextScene("scChallenger", m_challenger);
            m_step = 4;
            break;
        case 4:
            m_step = 1;
            repeat = 1;
            m_nextStep = 5;
            m_memoryLayout = 0;
            break;
        case 5:
            sceneManager->setNextScene("scMelee", 0);
            m_step = 6;
            break;
        case 6: {
            gmAddVsMeleeTimeAll((u32)g_GameGlobal->m_resultInfo->m_framesElapsed / 60, 1);
            gmResultInfo* result = g_GameGlobal->m_resultInfo;
            if (result->m_decisionKind != gmResultInfo::Decision_NoContest && result->m_playersResultInfo[0].m_rank == 0) {
                setChallengerFlag(m_challenger, 1);
            }
            for (int i = 0; i < 14; i++) {
                clearChallengerFlag(i, 0);
            }
            m_step = 7;
            repeat = 1;
            break;
        }
        case 7:
            sceneManager->setNextSequence("sqPrizeCheck", 0x17);
            m_step = 8;
            break;
        }
    }
}

void sqChallenger::exit() { }

void gmInitMeleeDataDefault(gmMeleeInitData* melee);
extern "C" void fn_800515E8();
extern "C" void fn_80051680();
gmItSwitch* gmGetItemSwitchData_Challenger(int challenger);
extern "C" void fn_8010F960(u16 stageKind, u8* subStageKind, u32* stageData, u32 stageParam);

// HYPOTHESIS: the record behind GameGlobal::getCharaAppFlag as setNext and setupChallenger use it: the unlock flags
// (three per challenger), then how often each challenger was fought (capped at 4).
struct sqChallengerRecord {
    u32 m_flags[2];
    u8 m_fightCount[14];
};

// Sets up the melee against the challenger: player 1 against the challenger as a CPU on the challenger's stage.
void sqChallenger::setupChallenger() {
    gmGlobalModeMelee* mode = g_GameGlobal->m_modeMelee;
    u32 count;
    gmPlayerInitData* player;
    sqChallengerRecord* record = reinterpret_cast<sqChallengerRecord*>(g_GameGlobal->getCharaAppFlag());
    gmInitMeleeDataDefault(&mode->m_meleeInitData);
    mode->m_meleeInitData.m_gameMode = 0;
    mode->m_meleeInitData.m_gameRule = 1;
    mode->m_meleeInitData.m_isTeams = false;
    mode->m_meleeInitData.m_0x1_1 = true;
    mode->m_meleeInitData.m_damageRatio = 1.0f;
    mode->m_meleeInitData.m_suicideScoreMultiplier = -1;
    mode->m_meleeInitData.m_gameSpeed = 1.0f;
    mode->m_meleeInitData.m_0x2_7 = false;
    mode->m_meleeInitData.m_timeLimitFrames = 0;
    mode->m_meleeInitData.m_numPlayers = 2;
    mode->m_meleeInitData.m_scoreDisplay = true;
    mode->m_meleeInitData.m_0x3_2 = false;
    mode->m_meleeInitData.m_allowPause = true;
    mode->m_meleeInitData.m_isTeamAttack = false;
    mode->m_meleeInitData.m_hideDamageGauge = false;
    mode->m_meleeInitData.m_0x5_5 = false;
    mode->m_meleeInitData.m_0x5_4 = false;
    mode->m_meleeInitData.m_0x5_3 = false;
    mode->m_meleeInitData.m_corpsKind = 0;
    mode->m_meleeInitData.m_0x10 = 0x78;
    mode->m_meleeInitData.m_cameraShakeScale = 1.0f;
    fn_800515E8();
    fn_80051680();
    // BYTES: the item switch is copied member by member (the item mask as one doubleword, its words loaded together
    // and the second stored first); a plain class assignment copies word by word.
    gmItSwitch* itSwitch = gmGetItemSwitchData_Challenger(m_challenger);
    mode->m_meleeInitData.m_itSwitch.m_item.m_mask = itSwitch->m_item.m_mask;
    mode->m_meleeInitData.m_itSwitch.m_pokemon.m_mask = itSwitch->m_pokemon.m_mask;
    mode->m_meleeInitData.m_itSwitch.m_assist.m_mask = itSwitch->m_assist.m_mask;
    mode->m_meleeInitData.m_itemFrequency = 2;

    player = &mode->m_playersInitData[0];
    gmInitPlayerDataDefault(player, 0);
    player->m_characterKind = g_GameGlobal->unkC->m_characterKind;
    mode->m_playersInitData[0].m_state = g_GameGlobal->unkC->m_state;
    mode->m_playersInitData[0].m_controllerNo = g_GameGlobal->unkC->m_controllerNo;
    mode->m_playersInitData[0].m_nameIndex = g_GameGlobal->unkC->m_nameIndex;
    if (mode->m_playersInitData[0].m_nameIndex != 0x78) {
        g_GameGlobal->getNameUTF16(mode->m_playersInitData[0].m_nameIndex, mode->m_playersInitData[0].m_name);
    }
    if (mode->m_playersInitData[0].m_state != 0) {
        player->m_characterKind = 0;
        mode->m_playersInitData[0].m_state = 0;
        mode->m_playersInitData[0].m_controllerNo = 1;
    }
    mode->m_playersInitData[0].m_teamNo = 0;
    mode->m_playersInitData[0].m_playerId = 0;
    mode->m_playersInitData[0].m_stockCount = 1;
    mode->m_playersInitData[0].m_startPointIdx = 0;
    mode->m_playersInitData[0].m_handicap = 0;
    mode->m_playersInitData[0].m_startDamage = 0;
    mode->m_playersInitData[0].m_damageRatio = 1.0f;
    mode->m_playersInitData[0].m_damageReactionMul = 1.0f;
    mode->m_playersInitData[0].m_isMetal = false;
    mode->m_playersInitData[0].m_isSpycloak = false;

    count = record->m_fightCount[m_challenger];
    if (count > 4) {
        count = 4;
    }
    gmPlayerInitData* cpu = &mode->m_playersInitData[1];
    gmInitPlayerDataDefault(cpu, 1);
    cpu->m_characterKind = gmRetHideKindToCharacterKind(m_challenger);
    mode->m_playersInitData[1].m_state = 1;
    mode->m_playersInitData[1].m_teamNo = 1;
    mode->m_playersInitData[1].m_controllerNo = 0;
    mode->m_playersInitData[1].m_colorFileNo = 0;
    mode->m_playersInitData[1].m_colorNo = 0;
    mode->m_playersInitData[1].m_playerId = 1;
    mode->m_playersInitData[1].m_stockCount = 1;
    mode->m_playersInitData[1].m_cpuType = 0;
    mode->m_playersInitData[1].m_cpuRank = s_challengerData[m_challenger].m_cpuRank[count];
    mode->m_playersInitData[1].m_startPointIdx = 1;
    mode->m_playersInitData[1].m_handicap = 0;
    mode->m_playersInitData[1].m_startDamage = 0;
    mode->m_playersInitData[1].m_damageRatio = 1.0f;
    mode->m_playersInitData[1].m_damageReactionMul = 1.0f;
    mode->m_playersInitData[1].m_nameIndex = 0x78;
    mode->m_playersInitData[1].m_isMetal = false;
    mode->m_playersInitData[1].m_isSpycloak = false;

    mode->m_meleeInitData.m_stageKind = s_challengerData[m_challenger].m_stageKind;
    mode->m_meleeInitData.m_subStageKind = 0;
    mode->m_meleeInitData.m_numPlayers = 2;
    for (int i = 2; i < 4; i++) {
        gmInitPlayerDataDefault(&mode->m_playersInitData[i], i);
        mode->m_playersInitData[i].m_state = 3;
    }
    fn_8010F960(mode->m_meleeInitData.m_stageKind, &mode->m_meleeInitData.m_subStageKind, &mode->m_meleeInitData.unk54, s_challengerData[m_challenger].m_stageParam);
    u8* fought = &record->m_fightCount[m_challenger];
    if (++*fought > 4) {
        *fought = 4;
    }
}
