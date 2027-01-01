#define GF_SEQUENCE_PURE_VIRTUALS // opt-in: see include/gf/gf_scene.h
#include <gf/gf_scene.h>
#include <gm/gm_global.h>
#include <mu/menu.h>
#include <sq/sq_lib.h>
#include <sq/sq_training.h>
#include <sq/sq_setup.h>
#include <sq/sq_global.h>
#include <gm/gm_common.h>
#include <sc/sc_sel_stage.h>
#include <sr/sr_common.h>
#include <types.h>


sqTraining* sqTraining::create() {
    return new (Heaps::GlobalMode) sqTraining("sqTraining");
}

void sqTraining::start() {
    if (gfSceneManager::getInstance()->unk31C == 0xff) {
        m_step = 10;
    } else {
        m_step = 0;
        g_GameGlobal->initSelCharData();
    }
}

extern "C" {
void gmSetStageExSetting__FUsUc(u16 stageKind, u8 subStageKind);
void fn_1_363F4(sqTraining* self, int stage);
}

void sqTraining::setNext() {
    gmSelCharData* selChar;
    gfSceneManager* sceneManager = gfSceneManager::getInstance();
    int advance = 1;
    while (advance) {
        advance = 0;
        switch (m_step) {
        default:
            m_step = 0;
            advance = 1;
            break;
        case 0:
            m_step = 1;
            advance = 1;
            m_nextStep = 3;
            m_memoryLayout = 13;
            break;
        case 1:
            sceneManager->setNextScene("scMemoryChange", m_memoryLayout);
            m_step = 2;
            break;
        case 2:
            advance = 1;
            m_step = m_nextStep;
            break;
        case 3: {
            fn_1_3D2D8();
            sceneManager->setNextScene("scSelctCharacter", 0);
            g_GameGlobal->m_selCharData->_5[3] = 0;
            g_GameGlobal->m_selCharData->m_selCharType = 10;
            selChar = g_GameGlobal->m_selCharData;
            selChar->_0[0] = gmGetMenuDecisionPad() + 1;
            m_step = 4;
            break;
        }
        case 4:
            switch (sceneManager->unk1) {
            case 0:
                m_step = 11;
                break;
            case 1:
                m_step = 5;
                break;
            }
            advance = 1;
            break;
        case 5:
            sceneManager->setNextScene("scSelStage", 0);
            g_GameGlobal->m_selCharData->m_selCharType = 10;
            m_step = 6;
            break;
        case 6: {
            int result = sceneManager->unk1;
            switch (result) {
            case 0:
                m_step = 3;
                break;
            case 1:
            case 3: {
                int stage = 0;
                if (result == 3) {
                    stage = Stages::Edit;
                }
                m_step = 1;
                m_nextStep = 7;
                m_memoryLayout = 0;
                fn_1_363F4(this, stage);
                break;
            }
            }
            advance = 1;
            break;
        }
        case 7:
            sceneManager->setNextScene("scMelee", 0);
            m_step = 8;
            break;
        case 8:
            gmAddSingleTimeAll((u32)g_GameGlobal->m_resultInfo->m_framesElapsed / 60,
                               g_GameGlobal->m_modeMelee->m_playersInitData[1].m_state == 1 ? 1 : 2);
            advance = 1;
            m_step = 9;
            break;
        case 9: {
            // HYPOTHESIS: the fighter that sqPrizeCheck gives the prizes to.
            *g_GameGlobal->unkC = g_GameGlobal->m_modeMelee->m_playersInitData[0];
            g_GameGlobal->m_setRule->m_ctrlNamePlayerNo = (u8)g_GameGlobal->m_selCharData->m_playersInitData[0].m_controllerNo - 1;
            sceneManager->setNextSequence("sqPrizeCheck", 21);
            m_step = 10;
            break;
        }
        case 10:
            m_step = 1;
            advance = 1;
            m_nextStep = 3;
            m_memoryLayout = 13;
            break;
        case 11:
            sceneManager->setNextSequence("sqMenuMain", 12);
            m_step = 12;
            break;
        }
    }
}

void sqTraining::exit() { }

// The item switch as words of single bits.
// BYTES: gmItSwitch declares the switches as bool bit fields, which MWCC clears byte by byte; the original clears them in
// the whole words. The names are those of gmItSwitch (ItemSwitch::ex and PokemonSwitch) at the same bits.
struct sqTrainingItemBits {
    u32 : 12;
    u32 m_cd : 1;
    u32 m_trophy : 1;
    u32 m_sticker : 1;
    u32 : 17;
    u32 m_itemsLow;
    u32 : 10;
    u32 m_mew : 1;
    u32 : 3;
    u32 m_manaphy : 1;
    u32 : 5;
    u32 m_jirachi : 1;
    u32 : 9;
    u32 m_celebi : 1;
    u32 : 1;
    u32 m_assist;
};
static_assert(sizeof(sqTrainingItemBits) == sizeof(gmItSwitch), "Class is wrong size!");

// Sets the melee data up for the training mode: the stage (0 takes the one that was chosen), the item switches
// without the items the mode takes away, the two fighters of the player and the two computer fighters.
extern "C" void fn_1_363F4(sqTraining* self, int stage) {
    gmGlobalModeMelee* mode = sqGetModeMelee(g_GameGlobal);
    gmSelCharData* selChar = sqGetSelCharData(g_GameGlobal);
    gmSelStageData* selStage = g_GameGlobal->m_selStageData;
    gmGlobalRecord::MenuData* menu = g_GameGlobal->getGlobalRecordMenuDatap();
    gmInitGlobalModeMelee(mode);
    mode->m_meleeInitData.m_gameMode = 13;
    mode->m_meleeInitData.m_gameRule = 0;
    mode->m_meleeInitData.m_isTeams = true;
    mode->m_meleeInitData.m_0x1_1 = false;
    mode->m_meleeInitData.m_timeLimitFrames = 0;
    mode->m_meleeInitData.m_0x2_7 = false;
    mode->m_meleeInitData.m_subStageKind = 0;
    mode->m_meleeInitData.m_scoreDisplay = false;
    mode->m_meleeInitData.m_0x3_2 = false;
    mode->m_meleeInitData.m_0x5_5 = false;
    mode->m_meleeInitData.m_0x10 = 15;
    u16 stageKind;
    if (stage == 0) {
        // BYTES: gmSelStageData declares the stage as a bit field of an enum, the original reads a halfword.
        stageKind = *reinterpret_cast<u16*>(reinterpret_cast<u8*>(selStage) + 0x22);
    } else {
        stageKind = mode->m_meleeInitData.m_stageKind = stage;
    }
    mode->m_meleeInitData.m_stageKind = stageKind;
    gmSetStageExSetting__FUsUc(stageKind, selStage->m_subStageKind);
    gmItSwitch* items = gmGetItemSwitchData_NormalStage__Fi(mode->m_meleeInitData.m_stageKind);
    sqTrainingItemBits* bits = reinterpret_cast<sqTrainingItemBits*>(items);
    bits->m_jirachi = 0;
    bits->m_mew = 0;
    bits->m_celebi = 0;
    bits->m_manaphy = 0;
    bits->m_cd = 0;
    bits->m_trophy = 0;
    bits->m_sticker = 0;
    mode->m_meleeInitData.m_itSwitch.m_item.m_mask = items->m_item.m_mask;
    mode->m_meleeInitData.m_itSwitch.m_pokemon.m_mask = items->m_pokemon.m_mask;
    mode->m_meleeInitData.m_itSwitch.m_assist.m_mask = items->m_assist.m_mask;
    mode->m_meleeInitData.m_itSwitch.m_item.m_mask &= menu->m_itemSwitch.m_mask;
    mode->m_meleeInitData.m_itemFrequency = 0;
    for (int i = 0; i < 2; i++) {
        if (selChar->m_playersInitData[i].m_state != 3) {
            mode->m_playersInitData[i].m_state = selChar->m_playersInitData[i].m_state;
            mode->m_playersInitData[i].m_characterKind = selChar->m_playersInitData[i].m_characterKind;
            mode->m_playersInitData[i].m_teamNo = i;
            mode->m_playersInitData[i].m_colorFileNo = sqGetColorFileNo(mode->m_playersInitData[i].m_characterKind, (u8)selChar->m_playersInitData[i].m_colorFileNo);
            mode->m_playersInitData[i].m_colorNo = selChar->m_playersInitData[i].m_colorFileNo;
            mode->m_playersInitData[i].m_cpuType = 1;
            if (mode->m_playersInitData[i].m_state == 1) {
                mode->m_playersInitData[i].m_controllerNo = 0;
            }
        } else {
            mode->m_playersInitData[i].m_state = 3;
        }
    }
    for (int i = 2; i < 4; i++) {
        mode->m_playersInitData[i].m_state = 1;
        mode->m_playersInitData[i].m_characterKind = mode->m_playersInitData[1].m_characterKind;
        mode->m_playersInitData[i].m_teamNo = mode->m_playersInitData[1].m_teamNo;
        mode->m_playersInitData[i].m_colorFileNo = mode->m_playersInitData[1].m_colorFileNo;
        mode->m_playersInitData[i].m_colorNo = mode->m_playersInitData[1].m_colorNo;
        mode->m_playersInitData[i].m_nameIndex = selChar->m_playersInitData[i].m_nameIndex;
        mode->m_playersInitData[i].m_controllerNo = 0;
        mode->m_playersInitData[i].m_playerId = i;
        mode->m_playersInitData[i].m_cpuType = 1;
        mode->m_playersInitData[i].m_cpuRank = mode->m_playersInitData[1].m_cpuRank;
        mode->m_playersInitData[i].m_teamNo = 1;
    }
    for (int i = 2; i < 4; i++) {
        mode->m_playersInitData[i].m_colorNo = sqGetPatchInfoColor((gmCharacterKind)mode->m_playersInitData[i].m_characterKind, (u8)mode->m_playersInitData[i].m_colorNo, i);
        mode->m_playersInitData[i].m_colorFileNo = sqGetColorFileNo(mode->m_playersInitData[i].m_characterKind, (u8)mode->m_playersInitData[i].m_colorNo);
    }
    mode->m_playersInitData[2].m_state = 3;
    mode->m_playersInitData[3].m_state = 3;
    mode->m_meleeInitData.m_numPlayers = 2;
    fn_8010F960(mode->m_meleeInitData.m_stageKind, &mode->m_meleeInitData.m_subStageKind, &mode->m_meleeInitData.unk54, 0);
}
