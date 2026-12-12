// The score display flag of the melee rules is read as a plain unsigned bit (see gm_global_mode_melee.h).
#define GM_MELEE_SCORE_DISPLAY_U8
#include <st/loader/st_loader_player.h>
#include <gm/gm_global.h>
#include <gm/gm_global_mode_melee.h>
#include <ft/ft_manager.h>
#include <ft/ft_owner.h>
#include <if/if_mngr.h>
#include <if/if_adv_mngr.h>
#include <if/if_player.h>
#include <mu/wifi/mu_wifi_interface.h>
#include <st/loader/st_loader_sand_bag.h>
#include <gm/gm_result_info.h>
#include <gm/gm_stage_data.h>
#include <revolution/OS.h>
#include <types.h>

// stLoaderPlayer pieces from the middle text range of the original unit (sora_melee 0x23B5F0..0x23E614); the rest of the
// range (entryEntity, entryInfo, entryEntityResult and the rebirth / sudden death entries) is not decompiled yet.

// TODO: clean up - placeholder fn_ names: the ftManager method at 0x10995C (takes the entry id) and the report format
// of the unit (its data is not split yet).
extern "C" void fn_27_10995C(ftManager* manager, int entryId, int);
extern "C" const char lbl_27_data_4D330[];

// TODO: clean up - placeholder fn_ name; the entity removal: records the current fighter number, appends the items the
// fighter collected to the player's collection of the stage data (adventure only), writes back the result kind and
// releases the entry.
extern "C" void fn_27_23E45C(stLoaderPlayer* loader) {
    if (loader->isEntity()) {
        u8 fighterNo = g_ftManager->getCurrentFighterNo(loader->m_entryId);
        loader->m_56 = fighterNo;
        loader->_0x54[1] = fighterNo;
        u32 flag = ((u8)loader->_0x5b[2] >> 6) & 1;
        if (flag == 1 && loader->getWatchPlayerInitData()->m_state == 0) {
            ftOwner* owner = g_ftManager->getOwner(loader->m_entryId);
            for (u8 i = 0; i < owner->getCollectionItemNum(); i++) {
                gmStageData::ItemCollection* collection;
                u32 variation = owner->getCollectionItemVariation(i);
                u32 kind = owner->getCollectionItemKind(i);
                // TODO: clean up - one item collection per player follows the first one in gmStageData.
                collection = &(&g_GameGlobal->m_stageData->m_itemCollection)[loader->m_playerId];
                if (collection->m_num < 0x100) {
                    collection->m_kinds[collection->m_num] = kind;
                    collection->m_variations[collection->m_num] = variation;
                    OSReport(lbl_27_data_4D330, collection->m_num, kind, variation);
                    collection->m_num++;
                }
            }
        }
        gmResultInfo* resultInfo = g_GameGlobal->m_resultInfo;
        gmPlayerResultInfo* playerResult = &resultInfo->m_playersResultInfo[loader->getWatchPlayerInitData()->m_playerNo];
        if (playerResult->m_characterKind != g_ftManager->getResultFighterGmKind(loader->m_entryId)) {
            playerResult->m_characterKind = g_ftManager->getResultFighterGmKind(loader->m_entryId);
        }
        fn_27_10995C(g_ftManager, loader->m_entryId, 0);
        loader->m_entryId = -1;
    }
    loader->stLoader::removeEntity();
}

void stLoaderPlayer::removeInfo() {
    if (m_mode != Mode_Result) {
        if (g_IfMngr != NULL) {
            u8 id = getWatchPlayerInitData()->m_playerId;
            g_IfMngr->m_ifPlayers[id]->disappear();
        }
        if (g_IfAdvMngr != NULL) {
            u8 id = getWatchPlayerInitData()->m_playerId;
            g_IfAdvMngr->m_players[id]->disappear();
        }
    }
}

// TODO: clean up - placeholder fn_ name; removes the info when the entity is entered.
extern "C" void fn_27_23E34C(stLoaderPlayer* loader) {
    if (loader->isEntity()) {
        loader->removeInfo();
    }
}

void stLoaderPlayer::removeEntity() {
    if (m_globalModeMelee->m_meleeInitData.m_gameMode == 6 && isEntity() && m_playerId < 2) {
        int value = g_ftManager->getOwner(m_entryId)->getLog().m_logDataAccesser.getInt(0x1f, 0);
        // TODO: clean up - raw offset into the adventure data (a per-player counter at 0x4918).
        *(int*)((char*)g_GameGlobal->m_advData + m_playerId * 4 + 0x4918) += value;
    }
    if (isEntity()) {
        removeInfo();
    }
    fn_27_23E45C(this);
}

// TODO: clean up - the flag byte at 0x1D of gmPlayerInitData is read through this overlay; name its bits in
// gm_global_mode_melee.h (left alone here because nearly every unit includes it).
struct gmPlayerInitDataFlags1D {
    bool m_0x1D_7 : 1;
    bool m_0x1D_6 : 1;
    bool m_0x1D_5 : 1;
    bool m_0x1D_4 : 1; // HYPOTHESIS: forces colour file 0xC
    bool m_0x1D_3 : 1; // HYPOTHESIS: forces colour file 0xD
    bool m_0x1D_2 : 1;
    bool m_0x1D_1 : 1;
    bool m_0x1D_0 : 1;
};

// TODO: clean up - placeholder fn_ name; checks whether the loaded fighter still fits the player init data (kind and
// colour file) and moves the loader state to 5 (reload) or 7.
extern "C" void fn_27_23BB10(stLoaderPlayer* loader) {
    u8 state = loader->m_state;
    if (state == 3 || (u8)(state + 0xf8) <= 1) {
        gmPlayerInitData* initData = loader->getWatchPlayerInitData();
        if (initData->m_state == 3 || initData->m_characterKind != loader->m_characterKind) {
            goto reload;
        }
        initData = loader->getWatchPlayerInitData();
        u8 color = initData->m_colorFileNo;
        if (reinterpret_cast<gmPlayerInitDataFlags1D*>(initData->_0x1D)->m_0x1D_4) {
            color = 0xc;
        } else if (reinterpret_cast<gmPlayerInitDataFlags1D*>(initData->_0x1D)->m_0x1D_3) {
            color = 0xd;
        }
        if (initData->m_isSpycloak) {
            color |= 0x80;
        }
        if ((u8)loader->_0x5b[0] != color || (u8)loader->_0x54[1] != loader->m_56 || (u8)loader->_0x45[2] == 1) {
        reload:
            loader->m_state = 5;
        } else {
            loader->m_state = 7;
        }
    }
}

// HYPOTHESIS: the current boot parameter of the melee scene (sora_scene bss 0x1738, s_currentBootParam of
// sc_melee.cpp); bit 0x40 of its byte 0x10 marks a Wi-Fi match.
struct scMeleeCurrentBootParam {
    int m_unk0[4];
    u8 m_unk10_7 : 1;
    u8 m_isWifi : 1;
    u8 : 6;
};
extern scMeleeCurrentBootParam lbl_1_bss_1738;

// HYPOTHESIS: an IfPlayer method that sets up the HUD entry before the fighter appears (main.dol 0x800E0DCC, unnamed
// in the map); it takes the same appear info as IfPlayer::appear (fn_800E08A0, see st_loader_sand_bag.cpp).
extern "C" void fn_800E0DCC(IfPlayer* player, stLoaderSandBagAppearInfo* info);

void stLoaderPlayer::entryInfoBefore() {
    if (m_globalModeMelee->m_meleeInitData.m_gameMode == 0x1f) {
        return;
    }
    if (m_mode == Mode_Result) {
        return;
    }
    if (g_IfMngr == NULL) {
        return;
    }
    gmPlayerInitData* initData = getWatchPlayerInitData();
    stLoaderSandBagAppearInfo info;
    info.m_state = initData->m_state;
    info.unkC = m_playerId;
    info.m_teamNo = (u8)initData->m_teamNo;
    if (m_globalModeMelee->m_meleeInitData.m_gameMode == 0x21 && info.m_state == 1) {
        info.m_state = 0;
    }
    info.m_name = initData->m_name[0] != 0 ? initData->m_name : NULL;
    scMeleeCurrentBootParam* bootParam = &lbl_1_bss_1738;
    if (bootParam != NULL && bootParam->m_isWifi && initData->m_state == 0) {
        muWifiInterfaceTask* wifi = g_muWifiInterfaceTask;
        u8 localPlayer;
        u8 area = wifi->getPlayerArea(initData->m_playerId, &localPlayer);
        wchar_t comments[4][0x15];
        for (int i = 0; i < 4; i++) {
            wifi->getShortComment(area, i, comments[i]);
            info.m_comments[i] = comments[i];
        }
    }
    gmMeleeInitData* meleeInitData = &m_globalModeMelee->m_meleeInitData;
    if (meleeInitData->m_0x5_2 &&
        (meleeInitData->m_gameMode != 0x12 || meleeInitData->m_isHomerunSingle || meleeInitData->m_isHomerunCombi)) {
        info.unk40 = 1;
    }
    fn_800E0DCC(g_IfMngr->m_ifPlayers[initData->m_playerId], &info);
}

// HYPOTHESIS: IfPlayer::appear (main.dol 0x800E08A0); see st_loader_sand_bag.cpp.
extern "C" void fn_800E08A0(IfPlayer* player, stLoaderSandBagAppearInfo* info, u8 unk);

void stLoaderPlayer::entryInfo(bool useStock) {
    if (m_globalModeMelee->m_meleeInitData.m_gameMode == 0x1f) {
        return;
    }
    if (m_mode == Mode_Result) {
        return;
    }
    if (g_IfMngr != NULL) {
        gmPlayerInitData* initData = getWatchPlayerInitData();
        stLoaderSandBagAppearInfo info;
        info.m_state = initData->m_state;
        info.m_characterKind = g_ftManager->getResultFighterGmKind(m_entryId);
        info.unkC = m_playerId;
        info.m_colorFileNo = initData->m_colorNo;
        if (m_globalModeMelee->m_meleeInitData.m_gameMode == 0x21 && info.m_state == 1) {
            info.m_state = 0;
        }
        if (m_globalModeMelee->m_meleeInitData.m_gameMode == 0) {
            info.unk10 = 0;
        } else if (initData->m_0x1B_3) {
            info.unk10 = 2;
        } else if (initData->m_isMetal) {
            info.unk10 = 1;
        } else {
            info.unk10 = 0;
        }
        if (initData->m_isStamina) {
            info.m_damage = (u16)initData->m_hitPointMax;
            info.m_isStamina = true;
            info.unk3C = false;
        } else {
            info.m_damage = (u16)initData->m_startDamage;
            info.m_isStamina = false;
            info.unk3C = m_globalModeMelee->m_meleeInitData.m_gameRule == 1 &&
                         m_globalModeMelee->m_meleeInitData.m_scoreDisplay == 1;
        }
        if (useStock) {
            info.unk1C = initData->m_stockCount < 0 ? (s8)0 : initData->m_stockCount;
        } else {
            info.unk1C = 0;
        }
        info.m_teamNo = (u8)initData->m_teamNo;
        info.m_name = initData->m_name[0] != 0 ? initData->m_name : NULL;
        scMeleeCurrentBootParam* bootParam = &lbl_1_bss_1738;
        if (bootParam != NULL && bootParam->m_isWifi && initData->m_state == 0) {
            muWifiInterfaceTask* wifi = g_muWifiInterfaceTask;
            u8 localPlayer;
            u8 area = wifi->getPlayerArea(initData->m_playerId, &localPlayer);
            wchar_t comments[4][0x15];
            for (int i = 0; i < 4; i++) {
                wifi->getShortComment(area, i, comments[i]);
                info.m_comments[i] = comments[i];
            }
        }
        if (initData->m_0x1C_5 && initData->m_state == 1 && (u8)initData->m_teamNo == 0) {
            info.unk25 = 1;
        }
        gmMeleeInitData* meleeInitData = &m_globalModeMelee->m_meleeInitData;
        if (meleeInitData->m_0x5_2 &&
            (meleeInitData->m_gameMode != 0x12 || meleeInitData->m_isHomerunSingle || meleeInitData->m_isHomerunCombi)) {
            info.unk40 = 1;
        }
        if (initData->m_state == 0) {
            meleeInitData = &m_globalModeMelee->m_meleeInitData;
            u32 gameMode = meleeInitData->m_gameMode;
            if ((gameMode == 0x12 || gameMode == 9) && !meleeInitData->m_isHomerunSingle &&
                !meleeInitData->m_isHomerunCombi) {
                info.unkE = 0;
            }
        }
        u32 gameMode = m_globalModeMelee->m_meleeInitData.m_gameMode;
        if (gameMode == 0 || gameMode == 1 || gameMode == 0x21) {
            info.unkE = 0;
            for (u32 i = 0; i < m_playerId; i++) {
                if (m_globalModeMelee->m_playersInitData[i].m_state != 3) {
                    info.unkE++;
                }
            }
        } else if (gameMode == 0xe || gameMode == 0x18 || gameMode == 0x1c) {
            info.unkE = 0;
            for (int i = 0; i < 4; i++) {
                if (m_globalModeMelee->m_playersInitData[i].m_state != 3 &&
                    m_globalModeMelee->m_playersInitData[i].m_playerId <
                        m_globalModeMelee->m_playersInitData[m_playerId].m_playerId) {
                    info.unkE++;
                }
            }
        }
        info.m_scoreDisplay = m_globalModeMelee->m_meleeInitData.m_scoreDisplay;
        if (m_globalModeMelee->m_meleeInitData.m_gameMode == 7 && initData->m_isSpycloak) {
            info.unk0 = 2;
        }
        fn_800E08A0(g_IfMngr->m_ifPlayers[initData->m_playerId], &info, g_IfMngr->unkA8);
        if (m_globalModeMelee->m_meleeInitData.m_hideDamageGauge == 1) {
            g_IfMngr->m_ifPlayers[g_IfMngr->unk68[initData->m_playerId]]->setDamageState(4);
        }
    }
    if (g_IfAdvMngr != NULL) {
        gmPlayerInitData* initData = getWatchPlayerInitData();
        stLoaderSandBagAppearInfo info;
        info.m_characterKind = initData->m_characterKind;
        info.m_state = initData->m_state;
        info.m_colorFileNo = initData->m_colorNo;
        if (reinterpret_cast<gmPlayerInitDataFlags1D*>(initData->_0x1D)->m_0x1D_3) {
            info.unk10 = 3;
        } else if (initData->m_0x1B_3) {
            info.unk10 = 2;
        } else if (initData->m_isMetal) {
            info.unk10 = 1;
        } else {
            info.unk10 = 0;
        }
        if (initData->m_0x1C_5 && initData->m_state == 1 && (u8)initData->m_teamNo == 0) {
            info.unk25 = 1;
        }
        info.unkC = m_playerId;
        if (initData->m_isStamina) {
            info.m_damage = (u16)initData->m_hitPointMax;
            info.m_isStamina = true;
        } else {
            info.m_damage = (u16)initData->m_startDamage;
            info.m_isStamina = false;
        }
        info.unk1C = initData->m_stockCount < 0 ? (s8)0 : initData->m_stockCount;
        info.m_teamNo = (u8)initData->m_teamNo;
        info.m_name = initData->m_name[0] != 0 ? initData->m_name : NULL;
        fn_800E08A0(g_IfAdvMngr->m_players[m_playerId], &info, 0);
    }
}
