#define GF_SEQUENCE_PURE_VIRTUALS // opt-in: see include/gf/gf_scene.h
#include <gf/gf_scene.h>
#include <gm/gm_common.h>
#include <gm/gm_global.h>
#include <sq/sq_button.h>
// After sq_button.h: MWCC emits the RTTI of a unit in reverse order of class completion, and the original has the
// scButton / scMelee type information (dynamic_cast target) before the sqButton vtable.
#include <sc/sc_button.h>
#include <sr/sr_common.h>
#include <types.h>

sqButton* sqButton::create() {
    return new (Heaps::GlobalMode) sqButton("sqButton");
}

void sqButton::start() {
    unk8 = 0;
}

// The sequence of the button settings: memory change, then the practice melee of scButton for the name that was chosen
// in the options, then back to the main menu (sqMenuMain with the options layout).
void sqButton::setNext() {
    u8 nameNo;
    int padNo;
    gmGlobalModeMelee* melee;
    gfSceneManager* manager = gfSceneManager::getInstance();
    gmSetRule* setRule = g_GameGlobal->m_setRule;
    int repeat = 1;
    while (repeat) {
        repeat = 0;
        switch (unk8) {
        case 0:
            unk8 = 1;
            repeat = 1;
            m_nextState = 3;
            m_memoryLayout = 14;
            break;
        case 1:
            manager->setNextScene("scMemoryChange", m_memoryLayout);
            unk8 = 2;
            break;
        case 2:
            repeat = 1;
            unk8 = m_nextState;
            break;
        case 3: {
            melee = g_GameGlobal->m_modeMelee;
            gmInitGlobalModeMelee(melee);
            melee->m_meleeInitData.m_gameMode = 31;
            melee->m_meleeInitData.m_gameRule = 0;
            melee->m_meleeInitData.m_stageKind = 0x26;
            melee->m_meleeInitData.m_0x1_1 = false;
            melee->m_meleeInitData.m_timeLimitFrames = 0;
            melee->m_meleeInitData.m_0x2_7 = false;
            melee->m_meleeInitData.m_numPlayers = 1;
            melee->m_playersInitData[0].m_characterKind = 0;
            melee->m_playersInitData[0].m_state = 0;
            melee->m_playersInitData[0].m_controllerNo = 1;
            padNo = setRule->m_ctrlNamePlayerNo;
            nameNo = setRule->m_ctrlNameNo;
            scButton* scene = dynamic_cast<scButton*>(gfSceneManager::getInstance()->searchScene("scButton"));
            scene->m_buttonConfigNo = nameNo;
            scene->m_padNo = padNo;
            manager->setNextScene("scButton", 0);
            unk8 = 4;
            break;
        }
        case 4:
            unk8 = 5;
            repeat = 1;
            break;
        case 5:
            manager->setNextSequence("sqMenuMain", 22);
            unk8 = 6;
            break;
        }
    }
}

void sqButton::exit() { }
