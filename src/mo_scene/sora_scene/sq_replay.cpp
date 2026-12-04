#define GF_SEQUENCE_PURE_VIRTUALS // opt-in: see include/gf/gf_scene.h
#include <gf/gf_scene.h>
#include <ip/ip_switch.h>
#include <sq/sq_replay.h>
#include <sr/sr_common.h>
#include <types.h>
#include <gm/gm_global.h>

sqReplay* sqReplay::create() {
    return new (Heaps::GlobalMode) sqReplay("sqReplay");
}

void sqReplay::start() {
    m_state = 0;
}

extern "C" void fn_1_3D2D8();

// The sequence of the replays: memory change, the replay scene, then the melee of the replay and back to the main menu.
// The game mode of the replayed match picks the follow-up: Kumite (10, 16) sets up the corps, Home-Run Contest (9, 18)
// plays the versus variant again (checkHomerunVirsusReplay).
void sqReplay::setNext() {
    gfSceneManager* mgr = gfSceneManager::getInstance();
    int repeat = 1;
    while (repeat) {
        repeat = 0;
        switch (m_state) {
        default:
            m_state = 0;
        case 0:
            m_state = 1;
            repeat = 1;
            m_nextState = 3;
            m_flag = 0;
            m_memoryLayout = 13;
            break;
        case 1:
            mgr->setNextScene("scMemoryChange", m_memoryLayout);
            m_state = 2;
            break;
        case 2:
            repeat = 1;
            m_state = m_nextState;
            break;
        case 3:
            fn_1_3D2D8();
            mgr->setNextScene("scReplay", 0);
            m_state = 4;
            break;
        case 4:
            switch (mgr->unk1) {
            case 1:
                m_state = 7;
                break;
            case 0:
                m_state = 1;
                m_nextState = 5;
                switch (g_GameGlobal->m_modeMelee->m_meleeInitData.m_gameMode) {
                case 10:
                case 16:
                    setupKumiteReplay();
                    m_memoryLayout = 9;
                    break;
                case 9:
                case 18: {
                    gmGlobalModeMelee* melee = g_GameGlobal->m_modeMelee;
                    m_memoryLayout = 10;
                    if (!melee->m_meleeInitData.m_isHomerunSingle && !melee->m_meleeInitData.m_isHomerunCombi) {
                        melee->m_playersInitData[0].m_playerId = 0;
                        melee->m_playersInitData[1].m_playerId = 1;
                    }
                    break;
                }
                default:
                    m_memoryLayout = 0;
                    g_GameGlobal->m_modeMelee->m_meleeInitData.m_scoreDisplay = true;
                    break;
                }
                break;
            }
            repeat = 1;
            break;
        case 5:
            mgr->setNextScene("scMelee", 0);
            m_state = 6;
            break;
        case 6: {
            gmGlobalModeMelee* melee = g_GameGlobal->m_modeMelee;
            switch (mgr->unk1) {
            case 3:
                m_state = 1;
                m_nextState = 3;
                m_flag = 1;
                m_memoryLayout = 13;
                break;
            case 1:
                switch (melee->m_meleeInitData.m_gameMode) {
                case 9:
                case 18:
                    if (checkHomerunVirsusReplay()) {
                        *reinterpret_cast<u8*>(&ipSwitch::getInstance()->m_flags) |= 0x80; // BYTES: the byte is or'ed, not a bit-field store
                        m_state = 5;
                    } else {
                        m_state = 1;
                        m_nextState = 3;
                        m_flag = 1;
                        m_memoryLayout = 13;
                    }
                    break;
                default:
                    m_state = 1;
                    m_nextState = 3;
                    m_flag = 1;
                    m_memoryLayout = 13;
                    break;
                }
                break;
            }
            repeat = 1;
            break;
        }
        case 7:
            mgr->setNextSequence("sqMenuMain", 14);
            m_state = 8;
            break;
        }
    }
}

void sqReplay::exit() { }

void sqReplay::setupKumiteReplay() {
    GameGlobal* global = g_GameGlobal;
    gmMeleeInitData* melee = &global->m_modeMelee->m_meleeInitData;
    gmGlobalCorps* corps = global->m_corps;
    int count = 0;
    switch (melee->m_corpsKind) {
    case 5:
        count = 10;
        break;
    case 6:
        count = 100;
        break;
    }
    corps->_0 = melee->m_numPlayers;
    corps->m_numFightersToBeat = 0;
    corps->_1 = 5;
    corps->m_numFightersInCurrentStage = count;
    corps->m_isAllStarList = 2;
    corps->m_flags = (corps->m_flags & ~0x80) | 0x40;
}

bool sqReplay::checkHomerunVirsusReplay() {
    gmGlobalModeMelee* melee = g_GameGlobal->m_modeMelee;
    if (melee->m_meleeInitData.m_isHomerunSingle ||
        melee->m_meleeInitData.m_isHomerunCombi ||
        ((u32)melee->m_meleeInitData.m_homerunTeamA == 1 &&
         (u32)melee->m_meleeInitData.m_homerunTeamB == 1)) {
        return false;
    }
    if (melee->m_meleeInitData.m_homerunTeamA == 0) {
        melee->m_meleeInitData.m_homerunTeamA = 1;
        melee->m_playersInitData[0].m_stockCount = 0;
        melee->m_playersInitData[1].m_stockCount = -1;
    } else {
        melee->m_meleeInitData.m_homerunTeamA = 0;
        melee->m_meleeInitData.m_homerunTeamB = 1;
        melee->m_playersInitData[0].m_stockCount = -1;
        melee->m_playersInitData[1].m_stockCount = 0;
    }
    return true;
}
