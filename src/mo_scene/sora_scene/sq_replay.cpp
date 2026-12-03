#include <gf/gf_scene.h>
#include <sq/sq_replay.h>
#include <sr/sr_common.h>
#include <types.h>
#include <gm/gm_global.h>
#include <ip/ip_switch.h>

extern "C" void fn_1_3D2D8();

sqReplay* sqReplay::create() {
    return new (Heaps::GlobalMode) sqReplay("sqReplay");
}

void sqReplay::start() {
    unk8 = 0;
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

void sqReplay::setNext() {
    gfSceneManager* mgr = gfSceneManager::getInstance();
    bool loop = true;
    while (loop) {
        loop = false;
        switch (unk8) {
        default:
            unk8 = 0;
        case 0:
            unk8 = 1;
            loop = true;
            unkC = 3;
            unk11 = 0;
            unk10 = 0xD;
            break;
        case 1:
            mgr->setNextScene("scMemoryChange", unk10);
            unk8 = 2;
            break;
        case 2:
            unk8 = unkC;
            loop = true;
            break;
        case 3:
            fn_1_3D2D8();
            mgr->setNextScene("scReplay", 0);
            unk8 = 4;
            break;
        case 4:
            switch (mgr->unk1) {
            case 1:
                unk8 = 7;
                break;
            case 0:
                unk8 = 1;
                unkC = 5;
                switch (g_GameGlobal->m_modeMelee->m_meleeInitData.m_gameMode) {
                case 0x10:
                case 0xA:
                    setupKumiteReplay();
                    unk10 = 9;
                    break;
                case 9:
                case 0x12: {
                    gmGlobalModeMelee* melee = g_GameGlobal->m_modeMelee;
                    unk10 = 0xA;
                    if (!melee->m_meleeInitData.m_isHomerunSingle && !melee->m_meleeInitData.m_isHomerunCombi) {
                        melee->m_playersInitData[0].m_playerId = 0;
                        melee->m_playersInitData[1].m_playerId = 1;
                    }
                    break;
                }
                default:
                    unk10 = 0;
                    g_GameGlobal->m_modeMelee->m_meleeInitData.m_scoreDisplay = true;
                    break;
                }
                break;
            }
            loop = true;
            break;
        case 5:
            mgr->setNextScene("scMelee", 0);
            unk8 = 6;
            break;
        case 6: {
            int result = mgr->unk1;
            gmGlobalModeMelee* melee = g_GameGlobal->m_modeMelee;
            switch (result) {
            case 3:
                unk8 = 1;
                unkC = 3;
                unk11 = 1;
                unk10 = 0xD;
                break;
            case 1:
                switch (melee->m_meleeInitData.m_gameMode) {
                case 9:
                case 0x12:
                    if (checkHomerunVirsusReplay()) {
                        ipSwitch::getInstance()->m_boolFlags.unk7 |= 1;
                        unk8 = 5;
                    } else {
                        unk8 = 1;
                        unkC = 3;
                        unk11 = 1;
                        unk10 = 0xD;
                    }
                    break;
                default:
                    unk8 = 1;
                    unkC = 3;
                    unk11 = 1;
                    unk10 = 0xD;
                    break;
                }
                break;
            case 2:
                break;
            }
            loop = true;
            break;
        }
        case 7:
            mgr->setNextSequence("sqMenuMain", 0xE);
            unk8 = 8;
            break;
        }
    }
}
