#define MU_WIFI_NETCOND_OUTLINE
#define MU_WIFI_INTERFACE_TASK_INTERNAL
#define MU_SELCHAR_UNIT_DECLS
#include <types.h>

#include <mu/wifi/mu_wifi_interface.h>
#include <gf/gf_scene.h>
#include <revolution/OS/OSError.h>
#include <revolution/OS/OSMutex.h>
#include <stdio.h>
#include <nt/nt_net_report.h>
#include <nt/network.h>
#include <nt/nt_offline.h>
#include <nt/nt_tr.h>
#include <nt/nt_report.h>
#include <string.h>
#include <nt/nt_match.h>
#include <nt/nt_etc_global.h>
#include <ip/ip_switch.h>
#include <gm/gm_global.h>
#include <gm/gm_common.h>
#include <mt/mt_prng.h>

extern u32 g_NtAIDBitmap;

extern "C" void fn_800CF22C(muWifiInterfaceTask* self);

struct muWifiInterfaceTaskFields {
    char pad0[0x44];
    s32 unk44;
    s8 unk48;
    char pad49[0x27];
    char unk70[0xF5A];
    u8 unkFCA;
    char padFCB[0x7D];
    s32 unk1048;
    s32 unk104C;
};

struct NetworkFields {
    char pad0[0x38];
    s32 unk38;
};

struct ntFriendInfoFields {
    char pad0[0x608];
    u8 unk608;
};

void muWifiInterfaceTask::connect(bool arg0) {
    // BYTES: declaration order picks the register assignment
    s32 offset;
    Network* network;
    s32 i;
    muWifiInterfaceTaskFields* fields = reinterpret_cast<muWifiInterfaceTaskFields*>(this);
    fields->unk48 = arg0;
    fields->unk44 = 1;
    fields->unk1048 = 0;
    fields->unk104C = 0;
    reinterpret_cast<NtBase*>(this)->clearAppErrorStatus();
    network = &g_Network;
    fields->unkFCA &= 0xFFFFFFEF;
    network->create(true);
    i = 0;
    offset = 0;
    do {
        // MATCH-ONLY: char* arithmetic keeps the loaded value as the left add operand
        ntFriendInfoFields* entry = reinterpret_cast<ntFriendInfoFields*>(reinterpret_cast<char*>(*reinterpret_cast<s32*>(ntFriendInfo::getInstance())) + offset);
        if (entry->unk608 != 0) {
            entry->unk608 = 2;
        }
        i += 1;
        offset += 0x89;
    } while (i < 0x40);
    reinterpret_cast<NtTr*>(reinterpret_cast<NetworkFields*>(network)->unk38)->defineBroadcastArea(fields->unk70, 0x218, 0x138, 4);
    fn_800CF22C(this);
}

void netReport(const char* fmt, ...) {
}

// Function bodies below are taken from https://github.com/jj-link/brawl.

s32 muWifiInterfaceTask::exchangeDWCErrorCode(u32 arg0) {
    if ((arg0 >= 0x4E86U && arg0 <= 0x4E8DU) || (arg0 >= 0x4E8FU && arg0 <= 0x5207U)) {
        return 1;
    }
    if (arg0 == 0x4E85U || (arg0 >= 0x59D8U && arg0 <= 0x5DBFU)) {
        return 2;
    }
    if (arg0 == 0x4E8EU) {
        return 3;
    }
    if (arg0 == 0x7148U) {
        return 7;
    }
    if (arg0 == 0x7149U) {
        return 8;
    }
    if (arg0 == 0x4E84U || (arg0 >= 0xC350U && arg0 <= 0xEA5FU)) {
        return 4;
    }
    if ((arg0 - 0x10000U) == 0x3A2EU) {
        return 5;
    }
    return 6;
}

extern "C" void fn_80146574(Network* network);
extern "C" bool fn_800CCF30(muWifiInterfaceTask* self, int arg1, int arg2, int arg3, int arg4);
extern "C" bool fn_8014592C(void* tr);
extern "C" u64 fn_80052250();

extern void* lbl_805A02A0;
extern const muWifiErrorMsg lbl_80408488[];

extern u8 lbl_805A02A8;

// MATCH-ONLY: the unit's string pool is not reproduced in the source yet; create and the constructor inlined into
// it read their strings from the original's data label.
extern "C" char lbl_80457158[];

// Inlined into create.
inline muWifiInterfaceTask::muWifiInterfaceTask() : gfTask(lbl_80457158 + 0x40, Category_Menu, 2, 6, true) {
    unk40 = 1;
    unk44Data = 0;
    unk48 = 0;
    unkFCB_b7 = false;
    m_appNetworkError[0] = 0;
    m_appNetworkError[1] = 0;
    unk1050Data = 70;
    unk2C_b1 = false;
    unk1052Data = 0;
    netReport(lbl_80457158 + 0x50); // "muWifiInterfaceTaskのコンストラクタが呼ばれました。\n"
}

muWifiInterfaceTask* muWifiInterfaceTask::create() {
    char* base = lbl_80457158;
    g_muWifiInterfaceTask = new (Heaps::Network) muWifiInterfaceTask();
    lbl_805A02A0 = g_muWifiInterfaceTask;
    netReport(base + 0x88); // "muWifiInterfaceTaskを作りました。\n"
    lbl_805A02A8 = 0;
    return g_muWifiInterfaceTask;
}

void muWifiInterfaceTask::destroy() {
    if (g_muWifiInterfaceTask != NULL) {
        fn_80146574(&g_Network);
        g_muWifiInterfaceTask->unlink();
        delete g_muWifiInterfaceTask;
        g_muWifiInterfaceTask = NULL;
        lbl_805A02A0 = NULL;
    }
}

void muWifiInterfaceTask::exit() {
    exit();
}

muWifiInterfaceTask::~muWifiInterfaceTask() { }

u32 muWifiInterfaceTask::getErrorMsgID(int index) {
    return lbl_80408488[index].m_msgId;
}

bool muWifiInterfaceTask::haveErrorCode(int index) {
    return lbl_80408488[index].m_haveErrorCode;
}

u32 muWifiInterfaceTask::getBadNameErrorMsgID() {
    return 0xC;
}

u64 muWifiInterfaceTask::getUserID() {
    NetworkUserData* userData = g_Network.m_userData;
    if (userData != NULL) {
        return userData->m_userId;
    }
    return 0;
}

bool muWifiInterfaceTask::disconnect() {
    bool connected;
    if (g_muWifiInterfaceTask != NULL && g_muWifiInterfaceTask->unk40 == 0) {
        connected = true;
    } else {
        connected = false;
    }
    if (!connected) {
        return false;
    }
    netReport("muWifiInterfaceTask::disconnect\n");
    g_Network.shutdown();
    unk40 = 1;
    return true;
}

bool muWifiInterfaceTask::isMyPlayerArea(int index) {
    if (index < 0 || index >= 4) {
        return false;
    }
    u8 aid = Network::getMyAID();
    if (aid == 0xFF) {
        aid = 4;
    }
    muWifiPlayerArea* area = &m_playerAreas[index];
    return area->m_aid == aid && !area->unk5_b7;
}

u8 muWifiInterfaceTask::getTeamColor(int index) {
    int localPlayer = m_playerAreas[index].m_localPlayer;
    u8 aid = Network::getMyAID();
    if (aid == 0xFF) {
        aid = 4;
    }
    return m_aidInfos[aid].m_localPlayers[localPlayer].m_teamColor;
}

u8 muWifiInterfaceTask::getAssignedTeamColor(int index) {
    muWifiAIDInfo* info;
    u8 aid = Network::getParentAID();
    if (aid == 0xFF) {
        info = NULL;
    } else {
        info = &m_aidInfos[aid];
    }
    if (info == NULL) {
        return 0;
    }
    return info->m_assignedPlayers[index].m_teamColor;
}

u8 muWifiInterfaceTask::getAssignedHomerunRule() {
    return m_assignedHomerunRule;
}

u8 muWifiInterfaceTask::getAssignedKumiteType() {
    return m_assignedKumiteType;
}

u8* muWifiInterfaceTask::getAssignedMeleeRule() {
    return m_assignedMeleeRule;
}

u8 muWifiInterfaceTask::getAssignedDragoon() {
    muWifiAIDInfo* info;
    u8 aid = Network::getParentAID();
    if (aid == 0xFF) {
        info = NULL;
    } else {
        info = &m_aidInfos[aid];
    }
    if (info == NULL) {
        return 0;
    }
    return info->unk78_b2;
}

void muWifiInterfaceTask::setAppNetworkError(int error, int detail) {
    if (!unkFCB_b7) {
        m_appNetworkError[0] = error;
        m_appNetworkError[1] = detail;
    }
}

void muWifiInterfaceTask::connectMatchingDaiRantou(int arg) {
    netReport("大乱闘のクライアントとしてマッチングを開始しました。\n");
    fn_800CCF30(this, 4, 0, 3, arg);
}

void muWifiInterfaceTask::startMatchingBattle100(int arg) {
    netReport("百人組み手のサーバとしてマッチングを開始しました。\n");
    fn_800CCF30(this, arg, 1, 2, -1);
}

void muWifiInterfaceTask::connectMatchingBattle100(int arg) {
    netReport("百人組み手のクライアントとしてマッチングを開始しました。\n");
    fn_800CCF30(this, 4, 1, 3, arg);
}

void muWifiInterfaceTask::startMatchingHomerun(int arg) {
    netReport("ホームランコンテストのサーバとしてマッチングを開始しました。\n");
    fn_800CCF30(this, arg, 2, 2, -1);
}

void muWifiInterfaceTask::connectMatchingHomerun(int arg) {
    netReport("ホームランコンテストのクライアントとしてマッチングを開始しました。\n");
    fn_800CCF30(this, 4, 2, 3, arg);
}

void muWifiInterfaceTask::startMatchingBossBattle(int arg) {
    netReport("ボスバトルのサーバとしてマッチングを開始しました。\n");
    fn_800CCF30(this, arg, 3, 2, -1);
}

void muWifiInterfaceTask::connectMatchingBossBattle(int arg) {
    netReport("ボスバトルのクライアントとしてマッチングを開始しました。\n");
    fn_800CCF30(this, 4, 3, 3, arg);
}

void muWifiInterfaceTask::clearAppError() {
    m_appNetworkError[0] = 0;
    m_appNetworkError[1] = 0;
    reinterpret_cast<NtBase*>(this)->clearAppErrorStatus();
}

bool muWifiInterfaceTask::isEndMatchingEnd() {
    return gUnk805a03d8 == 3;
}

void muWifiInterfaceTask::resetLimitTime(int seconds) {
    m_limitTime = seconds * 60;
    netReport("制限時間を%d秒に再設定しました\n", seconds);
}

bool muWifiInterfaceTask::testSendAIDInfoDone() {
    return fn_8014592C(lbl_805A03A8);
}

void muWifiInterfaceTask::clearPrepareLoadStage() {
    for (int i = 0; i < 4; i++) {
        m_aidInfos[i].unk56_b6 = false;
    }
    netReport("ステージ準備完了の通知をクリアしました。\n");
}

int muWifiInterfaceTask::getFriendAIDIndexAID(int aid) {
    return m_aidInfos[aid].m_friendAIDIndex;
}

void muWifiInterfaceTask::clearShortComment(int aid) {
    memset(m_aidInfos[aid].m_shortComment, 0, sizeof(m_aidInfos[aid].m_shortComment));
}

s32 muWifiInterfaceTask::getMeleeRestTime(u8* flag) {
    muWifiAIDInfo* info;
    u8 aid = Network::getParentAID();
    if (aid == 0xFF) {
        info = NULL;
    } else {
        info = &m_aidInfos[aid];
    }
    if (info == NULL || unkFCC_b24 < 3) {
        return -1;
    }
    if (flag != NULL) {
        *flag = info->unk56_b2;
    }
    return info->unk8;
}

u8 muWifiInterfaceTask::getRuleType() {
    muWifiAIDInfo* info;
    u8 aid = Network::getParentAID();
    if (aid == 0xFF) {
        info = NULL;
    } else {
        info = &m_aidInfos[aid];
    }
    if (info == NULL || unkFCC_b24 < 3) {
        return 0xFF;
    }
    return info->unk3;
}

u8 muWifiInterfaceTask::getPlayerArea(int index, u8* localPlayer) {
    *localPlayer = m_playerAreas[index].m_localPlayer;
    return m_playerAreas[index].m_aid;
}

int muWifiInterfaceTask::getSelCharMeleeKind() {
    muWifiAIDInfo* info;
    u8 aid = Network::getParentAID();
    if (aid == 0xFF) {
        info = NULL;
    } else {
        info = &m_aidInfos[aid];
    }
    if (info == NULL) {
        return 0;
    }
    return info->unk7D_b2;
}

bool muWifiInterfaceTask::getPlayerLive(int index) {
    muWifiAIDInfo* info;
    u8 aid = Network::getParentAID();
    if (aid == 0xFF) {
        info = NULL;
    } else {
        info = &m_aidInfos[aid];
    }
    if (info == NULL) {
        return true;
    }
    return m_playerLive[index] != 0xFF;
}

void muWifiInterfaceTask::initPlayerLive() {
    muWifiAIDInfo* info;
    u8 aid = Network::getParentAID();
    if (aid == 0xFF) {
        info = NULL;
    } else {
        info = &m_aidInfos[aid];
    }
    for (int i = 0; i < 4; i++) {
        m_playerLive[i] = info->m_assignedPlayers[i].m_aid;
    }
}

void muWifiInterfaceTask::clearPlayerLive(u8 aid, u16 time) {
    for (int i = 0; i < 4; i++) {
        if (aid == m_playerLive[i]) {
            m_playerLive[i] = 0xFF;
            m_playerLiveTime[i] = time;
        }
    }
}

u64 muWifiInterfaceTask::getComposedCharaAcceptFlag() {
    muWifiAIDInfo* info;
    u8 aid = Network::getParentAID();
    if (aid == 0xFF) {
        info = NULL;
    } else {
        info = &m_aidInfos[aid];
    }
    if (info == NULL) {
        netReport("getComposedCharaAcceptFlag: 親がいません\n");
        return fn_80052250();
    }
    return info->unk30;
}

muWifiAIDInfo* muWifiInterfaceTask::getSafeParentAIDInfo() {
    u8 parentAID = Network::getParentAID();
    if (parentAID == 0xFF) {
        u8 aid = Network::getMyAID();
        if (aid == 0xFF) {
            aid = 4;
        }
        return &m_aidInfos[aid];
    }
    muWifiAIDInfo* info = &m_aidInfos[parentAID];
    if (!info->unk78_b7) {
        u8 aid = Network::getMyAID();
        if (aid == 0xFF) {
            aid = 4;
        }
        return &m_aidInfos[aid];
    }
    return info;
}

u8 muWifiInterfaceTask::getMyFriendStatusIcon() {
    return ntFriendInfo::getInstance()->unk0->unk450[0xDA];
}

u8 muWifiInterfaceTask::getFriendStatusIcon(int index) {
    return ntFriendInfo::getInstance()->unk0->unk5B3[index].unk8[0];
}

u8 muWifiInterfaceTask::getFriendStatusWiFiStatus(int index) {
    return ntFriendInfo::getInstance()->unk0->unk5B3[index].unk8[0x4D];
}

u8 muWifiInterfaceTask::getFriendStatusRoundTripTime(int index) {
    return ntFriendInfo::getInstance()->unk0->unk350[index].unk2[1];
}

u64 muWifiInterfaceTask::getMyRFLID() {
    u64 id;
    ntFriendInfo* info = ntFriendInfo::getInstance();
    memcpy(&id, &info->unk0->unk450[0x129], 8);
    return id;
}

void muWifiInterfaceTask::setMyRFLID(u64 id) {
    memcpy(&ntFriendInfo::getInstance()->unk0->unk450[0x129], &id, 8);
    ntFriendInfo::getInstance()->setDirtyFlag(true);
}

u8 muWifiInterfaceTask::getFriendStatusEntryPlayers(int index) {
    u8 players = ntFriendInfo::getInstance()->unk0->unk5B3[index].unk8[0x4E];
    if (players == 0) {
        players++;
    }
    return players;
}

int muWifiInterfaceTask::getNetcond() {
    int condition = gUnk805a03d8;
    if (condition < 3) {
        return 0;
    }
    if (condition == 3) {
        return 1;
    }
    if (condition == 4) {
        return 2;
    }
    if (condition == 7) {
        return 3;
    }
    netReport("Unknown Network::Netcond %d\n", condition);
    return 0;
}

void muWifiInterfaceTask::setFriendFlag(int index, bool flag) {
    u8 aid = Network::getMyAID();
    if (aid == 0xFF) {
        aid = 4;
    }
    muWifiAIDInfo* info = &m_aidInfos[aid];
    info->unk59_b4 = (info->unk59_b4 & ~(1 << index)) | (flag << index);
}


int muWifiInterfaceTask::getNumNode() {
    muWifiAIDInfo* info;
    u8 aid = Network::getParentAID();
    if (aid == 0xFF) {
        info = NULL;
    } else {
        info = &m_aidInfos[aid];
    }
    if (info == NULL) {
        return 1;
    }
    int count = 0;
    for (int i = 0; i < 4; i++) {
        if ((int)info->unk68[i] == 1) {
            count++;
        }
    }
    return count;
}

wchar_t* muWifiInterfaceTask::getMyFriendStatusName(wchar_t* name) {
    u8* destination;
    const u8* source = &ntFriendInfo::getInstance()->unk0->unk450[0xA0];
    destination = (u8*)name;
    int count = 5;
    memset(name, 0, 12);
    while (--count >= 0) {
        int character = source[0];
        destination[0] = character;
        character |= source[1];
        destination[1] = source[1];
        source += 2;
        destination += 2;
        if (character == 0) {
            break;
        }
    }
    return name;
}

wchar_t* muWifiInterfaceTask::getMyFriendStatusComment(wchar_t* name) {
    u8* destination;
    const u8* source = &ntFriendInfo::getInstance()->unk0->unk450[0xAA];
    destination = (u8*)name;
    int count = 20;
    memset(name, 0, 42);
    while (--count >= 0) {
        int character = source[0];
        destination[0] = character;
        character |= source[1];
        destination[1] = source[1];
        source += 2;
        destination += 2;
        if (character == 0) {
            break;
        }
    }
    return name;
}

wchar_t* muWifiInterfaceTask::getMyShortComment(int index, wchar_t* name) {
    u8* destination;
    const u8* source = &ntFriendInfo::getInstance()->unk0->unk450[index * 0x28];
    destination = (u8*)name;
    int count = 20;
    memset(name, 0, 42);
    while (--count >= 0) {
        int character = source[0];
        destination[0] = character;
        character |= source[1];
        destination[1] = source[1];
        source += 2;
        destination += 2;
        if (character == 0) {
            break;
        }
    }
    return name;
}

extern const char lbl_80457A10[0x38];

bool muWifiInterfaceTask::isPlayerAssignRecieved() {
    if (!((unkFC9 >> 4) & 1)) {
        return false;
    }
    muWifiAIDInfo* info;
    u8 aid = Network::getParentAID();
    if (aid == 0xFF) {
        info = NULL;
    } else {
        info = &m_aidInfos[aid];
    }
    if (info == NULL) {
        netReport(lbl_80457A10);
        NtMatching::setErrorStatus(12);
        return false;
    }
    if ((info->unk78_b3 >> 2) & 1) {
        u8 ownAid = Network::getMyAID();
        if (ownAid == 0xFF) { ownAid = 4; }
        m_aidInfos[ownAid].unk3 = info->unk3;
    }
    return (info->unk78_b3 >> 2) & 1;
}

bool muWifiInterfaceTask::isEqualServerGameMode() {
    u8 index = unkFD8;
    if (index >= 0x40) { return false; }
    u8 status = getFriendStatusWiFiStatus(index);
    switch (status) {
    case 19:
    case 23:
    case 25:
        return unk6CData == 0;
    case 20:
    case 26:
        return unk6CData == 1;
    case 21:
    case 27:
        return unk6CData == 2;
    default:
        netReport("isEqualServerGameMode:gameMode:%d  wifiStatus:%d\n", unk6CData, status);
        return false;
    }
}

bool muWifiInterfaceTask::needKeepAlive() {
    if (ipSwitch::getInstance()->m_source == 1) {
        return false;
    }
    if (g_GameGlobal->m_selCharData->unk6 != 0) {
        muWifiAIDInfo* info;
        u8 aid = Network::getParentAID();
        if (aid == 0xFF) {
            info = NULL;
        } else {
            info = &m_aidInfos[aid];
        }
        if (info == NULL) {
            return false;
        }
        if (info->unk55 == 4) {
            return false;
        }
    }
    return true;
}

extern const char lbl_80457AB0[0x64];
extern const char lbl_80457A48[0x2C];
extern const char lbl_80457A74[0x3C];

u8 muWifiInterfaceTask::getAssignedStageKind(u8* substage, u32* music) {
    muWifiAIDInfo* info;
    u8 aid = Network::getParentAID();
    if (aid == 0xFF) {
        info = NULL;
    } else {
        info = &m_aidInfos[aid];
    }
    if (info == NULL) {
        return 0xFF;
    }
    if (!((info->unk78_b3 >> 2) & 1)) {
        return 0xFF;
    }
    *substage = info->unk10DData;
    *music = info->unk110;
    netReport(lbl_80457AB0, info->unk10C, *substage, *music);
    return info->unk10C;
}

// BYTES: the report strings of the functions below are addressed as `texts + offset` from the base of the text table
// (lbl_80457158) held in a local: the original keeps that base in one register for the whole function.
// The slot of an assigned player in the parent's info (NULL without a parent or before the assignment arrived).
static inline u8* findAssignedPlayerSlot(muWifiInterfaceTask* task, const char* texts, int index) {
    muWifiAIDInfo* info;
    u8 aid = Network::getParentAID();
    if (aid == 0xFF) {
        info = NULL;
    } else {
        info = &task->m_aidInfos[aid];
    }
    u8* slot;
    if (info == NULL) {
        netReport(texts + 0x8F0);
        slot = NULL;
    } else if (!((info->unk78_b3 >> 2) & 1)) {
        netReport(texts + 0x91C);
        slot = NULL;
    } else {
        slot = &info->unkE4[index].unk0;
    }
    return slot;
}

static inline u8 getAssignedPlayerKindAt(muWifiInterfaceTask* task, const char* texts, int index) {
    u8* slot = findAssignedPlayerSlot(task, texts, index);
    if (slot == NULL) {
        return 3;
    }
    return *slot;
}

// HYPOTHESIS: muWifiInterfaceTask::getAssignedPlayerAreaNo (map name; kept fn_ because sq_net_* call it through the symbol).
// The player area (0 to 3) of an assigned player, 4 when none is left, -1 for a computer or an empty slot.
extern "C" int fn_800CB8F0(muWifiInterfaceTask* self, int index) {
    const char* texts = lbl_80457158;
    int area;
    switch (getAssignedPlayerKindAt(self, texts, index)) {
    case 0: {
        u8* slot = findAssignedPlayerSlot(self, texts, index);
        area = 0;
        if (slot[1] != self->m_playerAreas[0].m_aid || slot[2] != self->m_playerAreas[0].m_localPlayer) {
            area = 1;
            if (slot[1] != self->m_playerAreas[1].m_aid || slot[2] != self->m_playerAreas[1].m_localPlayer) {
                area = 2;
                if (slot[1] != self->m_playerAreas[2].m_aid || slot[2] != self->m_playerAreas[2].m_localPlayer) {
                    area = 3;
                    if (slot[1] != self->m_playerAreas[3].m_aid || slot[2] != self->m_playerAreas[3].m_localPlayer) {
                        area = 4;
                    }
                }
            }
        }
        if (area >= 4) {
            netReport(texts + 0x98C, index);
            area = -1;
        }
        break;
    }
    case 1: {
        int humansBefore = 0;
        for (int i = 0; i < index; i++) {
            if (getAssignedPlayerKindAt(self, texts, i) == 1) {
                humansBefore++;
            }
        }
        area = 0;
        if (((!((self->unkFC9 >> 1) & 1) && self->m_playerAreas[0].unk4_b24 == 1) || humansBefore-- > 0)
            && ((area = 1, !((self->unkFC9 >> 1) & 1) && self->m_playerAreas[1].unk4_b24 == 1) || humansBefore-- > 0)
            && ((area = 2, !((self->unkFC9 >> 1) & 1) && self->m_playerAreas[2].unk4_b24 == 1) || humansBefore-- > 0)
            && ((area = 3, !((self->unkFC9 >> 1) & 1) && self->m_playerAreas[3].unk4_b24 == 1) || humansBefore > 0)) {
            area = 4;
        }
        break;
    }
    default:
    case 2:
    case 3:
        area = -1;
        break;
    }
    return area;
}

void muWifiInterfaceTask::clearGlobalAIDStatusLive() {
    muWifiAIDInfo* info;
    Network::getMyAID();
    for (u8 aid = 0; aid < 5; aid++) {
        info = &m_aidInfos[aid];
        for (int player = 0; player < 4; player++) {
            info->unk68[player] = 0;
        }
    }
}

u8 muWifiInterfaceTask::getAssignedPlayerKind(int index) {
    muWifiAIDInfo* info;
    u8 aid = Network::getParentAID();
    if (aid == 0xFF) {
        info = NULL;
    } else {
        info = &m_aidInfos[aid];
    }
    u8* kind;
    if (info == NULL) {
        netReport(lbl_80457A48);
        kind = NULL;
    } else if (!((info->unk78_b3 >> 2) & 1)) {
        netReport(lbl_80457A74);
        kind = NULL;
    } else {
        kind = &info->unkE4[index].unk0;
    }
    if (kind == NULL) {
        return 3;
    }
    return *kind;
}

bool muWifiInterfaceTask::getSelCharGameRule(void* rule, bool force) {
    muWifiAIDInfo* info = getSafeParentAIDInfo();
    bool changed = memcmp(unkFFCData, info->unk7DData, 4) != 0;
    if (force || changed) {
        for (int i = 0; i < 4; i++) { unkFFCData[i] = info->unk7DData[i]; }
        u8* output = (u8*)rule;
        for (int i = 0; i < 4; i++) { output[i] = info->unk7DData[i]; }
        u8 aid = Network::getMyAID();
        if (aid == 0xFF) { aid = 4; }
        muWifiAIDInfo* own = &m_aidInfos[aid];
        for (int i = 0; i < 4; i++) { own->unk64[i] = info->unk7DData[i]; }
        for (int i = 0; i < 4; i++) { own->unk7DData[i] = own->unk64[i]; }
        return true;
    }
    return false;
}

bool muWifiInterfaceTask::isEnoughRoomForFriendList(int player) {
    u8 aid = Network::getMyAID();
    if (aid == 0xFF) { aid = 4; }
    if (aid == 4) { return false; }
    aid = Network::getMyAID();
    if (aid == 0xFF) { aid = 4; }
    if ((m_aidInfos[aid].unk56_b3 >> 1) & 1) { return false; }
    u8 other = m_playerAreas[player].m_aid;
    bool live;
    if (other >= 4) { live = false; }
    else { live = getSafeParentAIDInfo()->unk68[other] == 1; }
    if (!live) { return false; }
    muWifiAIDInfo* info = &m_aidInfos[other];
    aid = Network::getMyAID();
    if (aid == 0xFF) { aid = 4; }
    if (info->unk59_b4 & (1 << aid)) { return true; }
    return (info->unk57Data >> 6) & 1;
}


bool muWifiInterfaceTask::isExchangingFriendKey(int index) {
    u8 ownAid = Network::getMyAID();
    if (ownAid == 0xFF) { ownAid = 4; }
    if (ownAid == 4) { return false; }
    u8 aid = m_playerAreas[index].m_aid;
    bool live;
    if (aid >= 4) { live = false; }
    else { live = getSafeParentAIDInfo()->unk68[aid] == 1; }
    if (!live) { return false; }
    ownAid = Network::getMyAID();
    if (ownAid == 0xFF) { ownAid = 4; }
    int flags = m_aidInfos[ownAid].unk58_b0;
    if (flags & (1 << aid)) { return true; }
    return false;
}

u8 muWifiInterfaceTask::getLocalPlayerContNum(int index) {
    muWifiAIDInfo* info;
    u8 aid = Network::getParentAID();
    if (aid == 0xFF) { info = NULL; }
    else { info = &m_aidInfos[aid]; }
    __typeof__(info->unkE4[0])* player;
    if (info == NULL) { netReport(lbl_80457A48); player = NULL; }
    else if (!((info->unk78_b3 >> 2) & 1)) {
        netReport(lbl_80457A74); player = NULL;
    } else { player = &info->unkE4[index]; }
    if (player == NULL) { return 0; }
    aid = Network::getMyAID();
    if (aid == 0xFF) { aid = 4; }
    u8 localPlayer = player->unk2Data;
    for (int area = 0; area < 4; area++) {
        if (aid == m_playerAreas[area].m_aid && localPlayer == m_playerAreas[area].m_localPlayer) {
            return m_playerAreas[area].unk2Data;
        }
    }
    return 0;
}

bool muWifiInterfaceTask::isWifiPreloadCharacter() {
    u8 ownAid = Network::getMyAID();
    if (ownAid == 0xFF) { ownAid = 4; }
    if (ownAid == 4) { return false; }
    if (Network::getParentAID() == 0xFF) { return false; }
    bool ready = true;
    for (u8 aid = 0; aid < 4; aid++) {
        muWifiAIDInfo* info = &m_aidInfos[aid];
        bool live;
        if (aid >= 4) { live = false; }
        else { live = getSafeParentAIDInfo()->unk68[aid] == 1; }
        if (live && !info->unk57_b7) {
            ready = false;
            break;
        }
    }
    return ready;
}

extern u32 g_NtAIDBitmap;

wchar_t* muWifiInterfaceTask::getLocalPlayersOnamae(int index, wchar_t* name, u8* nameNo) {
    u8* destination;
    const u8* source;
    int count;
    muWifiAIDInfo* info;
    u8 player;
    u8 aid = m_playerAreas[index].m_aid;
    player = m_playerAreas[index].m_localPlayer;
    if (!(g_NtAIDBitmap & (1 << aid)) || !((unkFC9 >> 7) & 1)) {
        if (name != NULL) { *name = 0; }
        if (nameNo != NULL) {
            u8 ownAid = Network::getMyAID();
            if (ownAid == 0xFF) { ownAid = 4; }
            *nameNo = aid == ownAid ? m_aidInfos[aid].unk208[player] : 0x78;
        }
        return name;
    }
    info = &m_aidInfos[aid];
    if (name != NULL) {
        source = info->unk1EA[player];
        destination = (u8*)name;
        count = 5;
        memset(destination, 0, 12);
        while (--count >= 0) {
            int character = source[0];
            destination[0] = character;
            character |= source[1];
            destination[1] = source[1];
            source += 2;
            destination += 2;
            if (character == 0) { break; }
        }
    }
    if (nameNo != NULL) {
        u8 ownAid = Network::getMyAID();
        if (ownAid == 0xFF) { ownAid = 4; }
        *nameNo = aid == ownAid ? info->unk208[player] : 0x78;
    }
    return name;
}

wchar_t* muWifiInterfaceTask::getGlobalPlayersOnamae(int index, wchar_t* name, u8* nameNo) {
    int count;
    const u8* source;
    u8* destination;
    muWifiAIDInfo* info;
    u8 aid = m_playerAreas[index].m_aid;
    u8 player = m_playerAreas[index].m_localPlayer;
    if (!(g_NtAIDBitmap & (1 << aid)) || !((unkFC9 >> 7) & 1)) {
        if (name != NULL) { *name = 0; }
        if (nameNo != NULL) {
            u8 ownAid = Network::getMyAID();
            if (ownAid == 0xFF) { ownAid = 4; }
            *nameNo = aid == ownAid ? m_aidInfos[aid].unk208[player] : 0x78;
        }
    } else {
        info = &m_aidInfos[aid];
        if (name != NULL) {
            source = info->unk1EA[player];
            destination = (u8*)name;
            count = 5;
            memset(destination, 0, 12);
            while (--count >= 0) {
                int character = source[0];
                destination[0] = character;
                character |= source[1];
                destination[1] = source[1];
                source += 2;
                destination += 2;
                if (character == 0) { break; }
            }
        }
        if (nameNo != NULL) {
            u8 ownAid = Network::getMyAID();
            if (ownAid == 0xFF) { ownAid = 4; }
            *nameNo = aid == ownAid ? info->unk208[player] : 0x78;
        }
    }
    return name;
}

extern u8 lbl_805A0415;

bool NtBase::isParentInit() {
    u8 initialized = lbl_805A0415;
    lbl_805A0415 = 0;
    return initialized != 0;
}

bool NtBase::isParent() {
    return lbl_8059E742 == lbl_8059E745 && lbl_8059E742 != 0xFF;
}

s32 NtBase::isNetCondOnline() {
    s32 status = gUnk805a03d8;
    s32 online = 0;
    if (status >= 3 && status <= 6) {
        online = 1;
    }
    return online;
}

bool muWifiInterfaceTask::isStageSyncFlagSet(u32 flags) {
    if (!testSendAIDInfoDone()) {
        return false;
    }
    u8 combinedFlags = 0xFF;
    for (u32 aid = 0; aid < 4; aid++) {
        bool live;
        if ((u8)aid >= 4) {
            live = false;
        } else {
            live = getSafeParentAIDInfo()->unk68[(u8)aid] == 1;
        }
        u8 nodeFlags;
        if (live) {
            nodeFlags = m_aidInfos[(u8)aid].unk5A;
        } else {
            nodeFlags = 0xFF;
        }
        combinedFlags &= nodeFlags;
    }
    return (combinedFlags & flags) == flags;
}

extern const char lbl_80457C84[0x19];
extern const char lbl_80457CA0[0x20];
extern const char lbl_80459984[0x34];
extern int lbl_805A03E8;
extern int lbl_805A03F4;
extern mtRand lbl_805A0420;

int muWifiInterfaceTask::getNetworkErrorLevel() {
    int level = _getNetworkErrorLevel();
    if (level == 0) { return level; }
    if (!unkFCB_b7) {
        flushLogToSDCard();
        if (level != 1) {
            netReport(lbl_80457C84, level);
            return level;
        }
        unkFCB_b7 = true;
        if (NtBase::isNetCondOnline() && ntFriendInfoSave::isNotSaving()) {
            ntFriendInfoSave* save = new ((Heaps::HeapType)6) ntFriendInfoSave;
            if (save != NULL) { save->startSave((Heaps::HeapType)6, true); }
        }
    }
    if (!ntFriendInfoSave::isNotSaving()) {
        netReport(lbl_80457CA0);
        return 0;
    }
    netReport(lbl_80457C84, level);
    return level;
}

int muWifiInterfaceTask::_getNetworkErrorLevel() {
    int level = m_appNetworkError[1];
    if (level != 0) { return level; }
    if (&g_Network == NULL) { return 0; }
    int error = lbl_805A03E8;
    if (error == 0) { return 0; }
    switch (error) {
    case 1: case 2: case 3: return 1;
    case 4: return 2;
    case 6: return 1;
    case 7:
        switch (lbl_805A03F4) {
        case 0: return 0;
        case 1: return 2;
        case 2: case 3: case 6: return 1;
        case 7: return 3;
        default: return 1;
        }
    case 8: return 2;
    case 9: return 2;
    case 10: return 2;
    case 11: return 2;
    case 12: return 2;
    case 13: return 2;
    case 14: return 1;
    default: return 0;
    }
}

u8 muWifiInterfaceTask::getGlobalLiveAIDBitmap() {
    muWifiAIDInfo* info;
    u8 aid = Network::getParentAID();
    if (aid == 0xFF) {
        info = NULL;
    } else {
        info = &m_aidInfos[aid];
    }
    if (info == NULL) {
        return 0;
    }
    u8 bitmap = 0;
    for (u32 index = 0; index < 4; index++) {
        if ((int)getSafeParentAIDInfo()->unk68[(u8)index] == 1) {
            bitmap |= 1 << (u8)index;
        }
    }
    return bitmap;
}

u8 muWifiInterfaceTask::getGlobalConnectAIDBitmap() {
    muWifiAIDInfo* info;
    u8 aid = Network::getParentAID();
    if (aid == 0xFF) {
        info = NULL;
    } else {
        info = &m_aidInfos[aid];
    }
    if (info == NULL) {
        return 0;
    }
    u8 bitmap = 0;
    for (u32 index = 0; index < 4; index++) {
        if (getSafeParentAIDInfo()->unk68[(u8)index] != 0) {
            bitmap |= 1 << (u8)index;
        }
    }
    return bitmap;
}

u8 muWifiInterfaceTask::getRuleMasterAID() {
    muWifiAIDInfo* info;
    u8 aid = Network::getParentAID();
    if (aid == 0xFF) {
        info = NULL;
    } else {
        info = &m_aidInfos[aid];
    }
    if (info == NULL) {
        aid = Network::getMyAID();
        if (aid == 0xFF) {
            aid = 4;
        }
        info = &m_aidInfos[aid];
    }
    u8 master = info->unk79Data;
    bool live;
    if (master >= 4) {
        live = false;
    } else {
        live = getSafeParentAIDInfo()->unk68[master] == 1;
    }
    if (!live) {
        return 0xFF;
    }
    return info->unk79Data;
}

// HYPOTHESIS: these one-argument calls use the same exported names as sq_lib.cpp.
extern "C" int exchangeGmCharacterKind2MuSelchkind__6muMenuFiii(int kind);
extern "C" int getNumCharColor__6muMenuFiii(int kind);
extern const char lbl_804599B8[0x20];
extern const char lbl_804599D8[0x38];

u8 muWifiInterfaceTask::getFreeCharColor(int character, int count) {
    muWifiAIDInfo* info;
    u8 aid = Network::getParentAID();
    if (aid == 0xFF) {
        info = NULL;
    } else {
        info = &m_aidInfos[aid];
    }
    if (info == NULL) {
        netReport(lbl_804599B8);
        return 0;
    }
    __typeof__(info->unkE4[0])* players = info->unkE4;
    int selection;
    for (u32 color = 0; (int)(u8)color <
         ((selection = exchangeGmCharacterKind2MuSelchkind__6muMenuFiii(character)) == 0x28 ?
          1 : getNumCharColor__6muMenuFiii(selection)); color++) {
        int player;
        for (player = 0; player < count; player++) {
            if (character == players[player].unk3 && (u8)color == players[player].unk4) {
                break;
            }
        }
        if (player == count) {
            return color;
        }
    }
    netReport(lbl_804599D8, character);
    return 0;
}

extern s32 lbl_805A03F0;

int muWifiInterfaceTask::_getNetworkError(int* code) {
    *code = 0;
    if (m_appNetworkError[0] != 0) {
        return m_appNetworkError[0];
    }
    if (&g_Network == NULL) {
        return 0;
    }
    int error = lbl_805A03E8;
    if (error == 0) {
        return 0;
    }
    if (error == 1) {
        *code = lbl_805A03F0;
        return exchangeDWCErrorCode(*code);
    }
    if (!unkFCB_b7) {
        NtBase::setMatchingStatus(10);
    }
    if (error == 7) {
        *code = lbl_805A03F0;
        return exchangeDWCErrorCode(*code);
    }
    switch (error) {
    case 2:
    case 3: return 13;
    case 8: return 9;
    case 4: return 10;
    case 5: return 10;
    case 6: return 13;
    case 9: return 11;
    case 10: return 12;
    case 11: return 11;
    case 12: return 11;
    case 13: return 11;
    case 14: return 13;
    default: return 0;
    }
}

int muWifiInterfaceTask::selectRandomNetCharKind(u64 accepted) {
    int count = 0;
    for (int kind = 0; kind < 35; kind++) {
        if (accepted & (1ULL << kind)) { count++; }
    }
    if (count == 0) {
        netReport(lbl_80459984);
        count = 1;
    }
    int selected = (int)(count * lbl_805A0420.randf());
    for (int kind = 0; kind < 35; kind++) {
        if (accepted & (1ULL << kind)) {
            if (--selected < 0) { return kind; }
        }
    }
    return 0;
}

bool muWifiInterfaceTask::isCompleteCloseMatchingAllNode() {
    if (!fn_8014592C(lbl_805A03A8)) { return false; }
    for (u8 aid = 0; aid < 4; aid++) {
        bool live;
        if (aid >= 4) {
            live = false;
        } else {
            live = getSafeParentAIDInfo()->unk68[aid] == 1;
        }
        if (live && !(m_aidInfos[aid].unk56_b3 & 1)) { return false; }
    }
    return true;
}

bool muWifiInterfaceTask::isPreparedLoadAllStage() {
    if (!fn_8014592C(lbl_805A03A8)) { return false; }
    for (u8 aid = 0; aid < 4; aid++) {
        bool live;
        if (aid >= 4) {
            live = false;
        } else {
            live = getSafeParentAIDInfo()->unk68[aid] == 1;
        }
        if (live && !m_aidInfos[aid].unk56_b6) { return false; }
    }
    return true;
}


u16 muWifiInterfaceTask::getAssignedPlayerHandicap(int index) {
    muWifiAIDInfo* info;
    u8 aid = Network::getParentAID();
    if (aid == 0xFF) { info = NULL; }
    else { info = &m_aidInfos[aid]; }
    __typeof__(info->unkE4[0])* player;
    if (info == NULL) {
        netReport(lbl_80457A48);
        player = NULL;
    } else if (!((info->unk78_b3 >> 2) & 1)) {
        netReport(lbl_80457A74);
        player = NULL;
    } else {
        player = &info->unkE4[index];
    }
    if (player == NULL) { return 0; }
    if (m_assignedMeleeRule[4] == 0) { return 0; }
    return player->unk8;
}

extern const char lbl_80459884[0x3B];
extern const char lbl_804598C0[0xC4];

u64* muWifiInterfaceTask::takeItemSwitch(s8* appearance) {
    muWifiAIDInfo* info;
    u8 aid = Network::getParentAID();
    if (aid == 0xFF) { info = NULL; }
    else { info = &m_aidInfos[aid]; }
    if (info == NULL) {
        aid = Network::getMyAID();
        if (aid == 0xFF) { aid = 4; }
        info = &m_aidInfos[aid];
    }
    u64* items = info->unk120;
    s8 frequency = info->unk10F;
    netReport(lbl_80459884, items[0], items[1]);
    netReport(lbl_804598C0, frequency);
    *appearance = frequency;
    return items;
}

extern u32 g_NtAIDBitmap;
extern const char lbl_80458808[0x12];

wchar_t* muWifiInterfaceTask::getAIDName(u32 aid, wchar_t* name) {
    if (aid != 4 && (!(g_NtAIDBitmap & (1 << aid)) || !((unkFC9 >> 7) & 1))) {
        *name = 0;
        return name;
    }
    u8* destination;
    const u8* source = m_aidInfos[aid].unk1E0;
    destination = (u8*)name;
    int count = 5;
    memset(name, 0, 12);
    while (--count >= 0) {
        int character = source[0];
        destination[0] = character;
        character |= source[1];
        destination[1] = source[1];
        source += 2;
        destination += 2;
        if (character == 0) { break; }
    }
    netReport(lbl_80458808, aid);
    return name;
}

extern "C" void srand(unsigned int seed);

extern const char lbl_804588C0[0x44];
extern const char lbl_80458904[0x370];

u32 muWifiInterfaceTask::setGlobalRandSeed() {
    muWifiAIDInfo* info;
    u8 aid = Network::getParentAID();
    if (aid == 0xFF) { info = NULL; }
    else { info = &m_aidInfos[aid]; }
    if (info == NULL) {
        aid = Network::getMyAID();
        if (aid == 0xFF) { aid = 4; }
        info = &m_aidInfos[aid];
        netReport(lbl_804588C0);
    }
    u32 seed = (info->unk130[0] << 24) + (info->unk130[1] << 16) +
               (info->unk130[2] << 8) + info->unk130[3];
    srand(seed);
    srandi(seed);
    netReport(lbl_80458904, seed);
    return seed;
}

// muWifiInterfaceTask::startMatchingCommon (the map name); src/sora/mu/mu_wifi_interface_task.cpp calls it by this stand-in name.
extern "C" bool fn_800CCF30(muWifiInterfaceTask* self, int arg1, int arg2, int arg3, int arg4);

extern const char lbl_80457DC8[0x30];

void muWifiInterfaceTask::startMatchingDaiRantou(int arg) {
    netReport(lbl_80457DC8);
    __typeof__(unk1000[0])* rule = &unk1000[1];
    memset(rule, 0, sizeof(*rule));
    rule->unk1 = 0;
    rule->unk2 = 2;
    rule->unk3 = 2;
    rule->unk4 = 0;
    rule->unk5 = 10;
    rule->unk6 = 1;
    rule->unk7 = 0;
    rule->unk9 = 0;
    rule->unk8 = 0;
    rule->unkC = 0;
    rule->unkA = 0;
    unk1000[0] = unk1000[1];
    fn_800CCF30(this, arg, 0, 2, -1);
}

int muWifiInterfaceTask::getFriendAIDIndex(int index) {
    u8 aid = m_playerAreas[index].m_aid;
    bool live;
    if (aid >= 4) {
        live = false;
    } else {
        live = getSafeParentAIDInfo()->unk68[aid] == 1;
    }
    if (!live) {
        return -1;
    }
    return m_aidInfos[aid].m_friendAIDIndex;
}

wchar_t* muWifiInterfaceTask::getShortComment(unsigned int aid, int index, wchar_t* comment) {
    if (!(g_NtAIDBitmap & (1 << aid))) {
        *comment = 0;
        return comment;
    }
    muWifiAIDInfo* info = &m_aidInfos[aid];
    u8 ownAid = Network::getMyAID();
    if (ownAid == 0xFF) {
        ownAid = 4;
    }
    const void* comments;
    if (aid == ownAid) {
        comments = ntFriendInfo::getInstance()->unk0->unk450;
    } else {
        comments = info->m_shortComment;
    }
    u8* destination = (u8*)comment;
    const u8* source = (const u8*)comments + index * 0x28;
    int count = 20;
    memset(comment, 0, 42);
    while (--count >= 0) {
        int character = source[0];
        destination[0] = character;
        character |= source[1];
        destination[1] = source[1];
        source += 2;
        destination += 2;
        if (character == 0) {
            break;
        }
    }
    return comment;
}

u8 muWifiInterfaceTask::getAssignedPlayerContNum(int index) {
    muWifiAIDInfo* info = getSafeParentAIDInfo();
    int count;
    for (count = 0; count < 4; count++) {
        if (info->unkE4[count].unk0 != 0) {
            break;
        }
    }
    if (index >= count) {
        return 0;
    }
    return index + 1;
}

bool muWifiInterfaceTask::isRequestedExchangeFriendKey(int index) {
    u8 aid = Network::getMyAID();
    if (aid == 0xFF) { aid = 4; }
    if (aid == 4) { return false; }
    muWifiAIDInfo* info;
    aid = Network::getParentAID();
    if (aid == 0xFF) { info = NULL; }
    else { info = &m_aidInfos[aid]; }
    if (info == NULL) { return false; }
    if (!(info->unk78_b3 & 1)) { return false; }
    u8 playerAid = m_playerAreas[index].m_aid;
    if (playerAid == 0xFF) { return false; }
    aid = Network::getMyAID();
    if (aid == 0xFF) { aid = 4; }
    if (playerAid == aid) { return false; }
    bool live;
    if (playerAid >= 4) { live = false; }
    else { live = getSafeParentAIDInfo()->unk68[playerAid] == 1; }
    if (!live) { return false; }
    info = &m_aidInfos[playerAid];
    if (info->m_friendAIDIndex >= 0) { return false; }
    aid = Network::getMyAID();
    if (aid == 0xFF) { aid = 4; }
    if (info->unk58_b4 & (1 << aid)) { return true; }
    return false;
}

bool muWifiInterfaceTask::getWifiPlayerInfo(int index, int* character, u8* color, bool* connected) {
    muWifiAIDInfo* info = getSafeParentAIDInfo();
    __typeof__(info->unkE4[0])* player = &info->unkE4[index];
    *character = player->unk3;
    *color = player->unk4;
    u8 aid = Network::getMyAID();
    if (aid == 0xFF) { aid = 4; }
    int kind = player->unk0;
    bool own = player->unk1Data == aid;
    if (kind != 0) { own = false; }
    *connected = kind != 3;
    if (*character == 0x3E) { *connected = false; }
    if (!NtBase::isNetCondOnline()) { *connected = false; }
    aid = Network::getMyAID();
    if (aid == 0xFF) { aid = 4; }
    if (aid == 4) { *connected = false; }
    if (Network::getParentAID() == 0xFF) { *connected = false; }
    muWifiAIDInfo* parentInfo;
    int count;
    aid = Network::getParentAID();
    if (aid == 0xFF) { parentInfo = NULL; }
    else { parentInfo = &m_aidInfos[aid]; }
    if (parentInfo == NULL) { count = 1; }
    else {
        count = 0;
        for (int node = 0; node < 4; node++) {
            if ((int)parentInfo->unk68[node] == 1) { count++; }
        }
    }
    if (count < 2) { *connected = false; }
    return own;
}

extern NtMatching* lbl_805A0434;
extern "C" bool fn_801474A0(NtMatching* matching, int index);

// HYPOTHESIS: testFriendKey forwards its argument to the matching manager.
extern "C" bool fn_800D1F04(muWifiInterfaceTask* self, int index) {
    return fn_801474A0(lbl_805A0434, index);
}

// HYPOTHESIS: getFriendStatusFriendCode forwards the friend index to the matching manager.
extern "C" u64 fn_800D2120(muWifiInterfaceTask* self, int index) {
    return lbl_805A0434->getRegisterFriendCode(index);
}

// HYPOTHESIS: isCloseMatching reads the close flag of the matching manager.
extern "C" u8 fn_800CCEB8(muWifiInterfaceTask* self) {
    return lbl_805A0434->unk33F6;
}

// HYPOTHESIS: endMatching stays under its fn_ name; it is not a member in the map.
extern "C" void fn_800CCEC4(muWifiInterfaceTask* self) {
    // HYPOTHESIS: the original passes the result register of disconnectAll on to clearAppErrorStatus.
    NtBase* base = reinterpret_cast<NtBase*>(g_Network.disconnectAll(false));
    muWifiInterfaceTaskFields* fields = reinterpret_cast<muWifiInterfaceTaskFields*>(self);
    fields->unk1048 = 0;
    fields->unk104C = 0;
    base->clearAppErrorStatus();
}

// HYPOTHESIS: putMyFriendStatusIcon stores the icon in the own friend record.
extern "C" void fn_800D24CC(muWifiInterfaceTask* self, u8 icon) {
    ntFriendInfo::getInstance()->unk0->unk450[0xDA] = icon;
    g_Network.m_userData->unk0[0x33F4] = 1;
    ntFriendInfo::getInstance()->setDirtyFlag(true);
}

extern "C" const u8* fn_800D2088(muWifiInterfaceTask* self, int index, u8* out) {
    ntFriendInfo* info = ntFriendInfo::getInstance();
    memcpy(out, &info->unk0->unk5B3[index].unk8[1], 0x4C);
    return out;
}

extern "C" void fn_800D2520(muWifiInterfaceTask* self, const u8* mii) {
    memcpy(&ntFriendInfo::getInstance()->unk0->unk450[0xDB], mii, 0x4C);
    g_Network.m_userData->unk0[0x33F4] = 1;
    ntFriendInfo::getInstance()->setDirtyFlag(true);
}

extern "C" void fn_800D2164(muWifiInterfaceTask* self, int index, u8 time) {
    ntFriendInfo::getInstance()->unk0->unk350[index].unk2[1] = time;
    ntFriendInfo::getInstance()->setDirtyFlag(true);
    netReport("友達%dの通信状態:%d\n", index, time);
}

// HYPOTHESIS: putMyFriendStatusComment copies a 20 character comment into the own friend record.
extern "C" void fn_800D2428(muWifiInterfaceTask* self, const u8* source) {
    u8* destination = &ntFriendInfo::getInstance()->unk0->unk450[0xAA];
    int count = 20;
    memset(destination, 0, 40);
    while (--count >= 0) {
        int character = source[0];
        destination[0] = character;
        character |= source[1];
        destination[1] = source[1];
        source += 2;
        destination += 2;
        if (character == 0) {
            break;
        }
    }
    g_Network.m_userData->unk0[0x33F4] = 1;
    ntFriendInfo::getInstance()->setDirtyFlag(true);
}

// HYPOTHESIS: getAssignedPlayerAID reads one byte of the assigned player entry of the parent.
extern "C" u8 fn_800CB194(muWifiInterfaceTask* self, int index) {
    muWifiAIDInfo* info;
    u8 aid = Network::getParentAID();
    if (aid == 0xFF) {
        info = NULL;
    } else {
        info = &self->m_aidInfos[aid];
    }
    u8* entry;
    if (info == NULL) {
        netReport(lbl_80457A48);
        entry = NULL;
    } else if (!((info->unk78_b3 >> 2) & 1)) {
        netReport(lbl_80457A74);
        entry = NULL;
    } else {
        entry = &info->unkE4[index].unk0;
    }
    if (entry == NULL) {
        return 0xFF;
    }
    return entry[1];
}

// HYPOTHESIS: getAssignedPlayerCharKind reads one byte of the assigned player entry of the parent.
extern "C" u8 fn_800CB4AC(muWifiInterfaceTask* self, int index) {
    muWifiAIDInfo* info;
    u8 aid = Network::getParentAID();
    if (aid == 0xFF) {
        info = NULL;
    } else {
        info = &self->m_aidInfos[aid];
    }
    u8* entry;
    if (info == NULL) {
        netReport(lbl_80457A48);
        entry = NULL;
    } else if (!((info->unk78_b3 >> 2) & 1)) {
        netReport(lbl_80457A74);
        entry = NULL;
    } else {
        entry = &info->unkE4[index].unk0;
    }
    return entry != NULL ? entry[3] : 0x3E;
}

// HYPOTHESIS: getAssignedPlayerColor reads one byte of the assigned player entry of the parent.
extern "C" u8 fn_800CB568(muWifiInterfaceTask* self, int index) {
    muWifiAIDInfo* info;
    u8 aid = Network::getParentAID();
    if (aid == 0xFF) {
        info = NULL;
    } else {
        info = &self->m_aidInfos[aid];
    }
    u8* entry;
    if (info == NULL) {
        netReport(lbl_80457A48);
        entry = NULL;
    } else if (!((info->unk78_b3 >> 2) & 1)) {
        netReport(lbl_80457A74);
        entry = NULL;
    } else {
        entry = &info->unkE4[index].unk0;
    }
    return entry != NULL ? entry[4] : 0;
}

extern "C" void fn_8010F960(u8 stage, u8* arg1, u8* arg2, int arg3);
extern "C" void fn_80145B98(NtTr* tr, int arg1);
extern "C" bool fn_800D0AE0(muWifiInterfaceTask* self);
extern "C" void fn_800D0398(muWifiInterfaceTask* self);

extern "C" void netMinReport__FPCce(const char* fmt, ...);

// HYPOTHESIS: muWifiInterfaceTask::assignTeamBattleAnybody (map name; its caller assignPlayerNo is not recovered).
// Picks the team colors of an anybody team battle: the two strongest and weakest players (by winning percentage) are
// split up, then one of the three splits is chosen and mirrored at random.
extern "C" void fn_800C9014(muWifiInterfaceTask* self, int isFinal) {
    const char* texts = lbl_80457158;
    // The three ways to split four players into two teams, one row per split (a set flag is the first team).
    u8 splits[12] = {1, 1, 0, 0, 1, 0, 1, 0, 1, 0, 0, 1};
    u8 parentAid = Network::getParentAID();
    muWifiAIDInfo* parent;
    if (parentAid == 0xFF) {
        parent = NULL;
    } else {
        parent = &self->m_aidInfos[parentAid];
    }
    if (isFinal == 0 || self->unkFD5 == 4) {
        if (parent != NULL) {
            int sameTeamAsFirst = 1;
            if (parent->unkE4[0].unk5 == parent->unkE4[1].unk5) {
                sameTeamAsFirst = 2;
            }
            if (parent->unkE4[0].unk5 == parent->unkE4[2].unk5) {
                sameTeamAsFirst++;
            }
            if (parent->unkE4[0].unk5 == parent->unkE4[3].unk5) {
                sameTeamAsFirst++;
            }
            if (sameTeamAsFirst == 4) {
                self->unkFCA_b0 = 0;
            }
        }
        if (!self->unkFCA_b0) {
            if (isFinal != 0) {
                netReport(texts + 0x460);
                netMinReport__FPCce(texts + 0x490);
            } else {
                netReport(texts + 0x4A8);
                netMinReport__FPCce(texts + 0x4D4);
            }
            if (self->unkFCA_b7) {
                self->unkFCA_b7 = 0;
                netReport(texts + 0x4E8);
                int weakestRate = 999;
                int strongestRate = 0;
                int weakest = 0;
                int strongest = 0;
                for (u8 aid = 0; aid < 4; aid++) {
                    int rate = self->m_aidInfos[aid].unk54;
                    if (weakestRate > rate) {
                        weakest = aid;
                        weakestRate = rate;
                    }
                    if (strongestRate < rate) {
                        strongest = aid;
                        strongestRate = rate;
                    }
                }
                int low = weakest;
                int high = strongest;
                if (low > high) {
                    low = strongest;
                    high = weakest;
                }
                if ((low == 0 && high == 1) || (low == 2 && high == 3)) {
                    self->unkFD1 = 0;
                } else if ((low == 0 && high == 2) || (low == 1 && high == 3)) {
                    self->unkFD1 = 1;
                } else if ((low == 0 && high == 3) || (low == 1 && high == 2)) {
                    self->unkFD1 = 2;
                } else {
                    self->unkFD1 = (s32)(3.0f * lbl_805A0420.randf());
                }
            }
            int step = (s32)(2.0f * lbl_805A0420.randf());
            if (step == 0) {
                step = -1;
            }
            self->unkFD1 = (step + self->unkFD1 + 3) % 3;
            lbl_805A0420.randf();
            int row = self->unkFD1 * 4;
            parent->unkE4[0].unk5 = !splits[row];
            parent->unkE4[1].unk5 = !splits[row + 1];
            parent->unkE4[2].unk5 = !splits[row + 2];
            parent->unkE4[3].unk5 = !splits[row + 3];
            self->unkFCA_b0 = 1;
            netReport(texts + 0x510, parent->unkE4[0].unk5, parent->unkE4[1].unk5, parent->unkE4[2].unk5,
                      parent->unkE4[3].unk5);
        }
    }
}

// HYPOTHESIS: the low bit of the byte at 0x56 of the AID info marks the stage as not yet sent.
struct FlagByte {
    u8 unk0_b7 : 7;
    u8 unk0_b0 : 1;
};

// HYPOTHESIS: setStageKind stores the stage of the own AID and flags the info for sending.
extern "C" void fn_800CA73C(muWifiInterfaceTask* self, int stage) {
    u8 aid = Network::getMyAID();
    if (aid == 0xFF) {
        aid = 4;
    }
    u8* info = reinterpret_cast<u8*>(&self->m_aidInfos[aid]);
    info[0x52] = stage;
    fn_8010F960(stage, info + 0x53, info + 0xC, 0);
    aid = Network::getMyAID();
    if (aid == 0xFF) {
        aid = 4;
    }
    info = reinterpret_cast<u8*>(&self->m_aidInfos[aid]);
    reinterpret_cast<FlagByte*>(&info[0x56])->unk0_b0 = 0;
    fn_800D0AE0(self);
    fn_80145B98(lbl_805A03A8, 0xFE);
}

// HYPOTHESIS: setRuleMastersRule stores the rule master's rule as both the cached and the current rule.
extern "C" void fn_800CA7E8(muWifiInterfaceTask* self, muWifiInterfaceTask::Unk1000Rule* rule) {
    self->unk1000[0] = *rule;
    self->unk1000[1] = *rule;
    self->unkFC9 |= 0x40;
}

// HYPOTHESIS: setGameRule stores the current rule and flags it as set.
extern "C" void fn_800CA988(muWifiInterfaceTask* self, muWifiInterfaceTask::Unk1000Rule* rule) {
    self->unk1000[1] = *rule;
    self->unkFC9 |= 0x10;
}

extern const char lbl_804596A8[];
extern const char lbl_804596FC[];

// HYPOTHESIS: clearApprovalPlayers drops the own players still waiting for approval in areas 1-3.
extern "C" void fn_800D78C0(muWifiInterfaceTask* self) {
    int i;
    u8 myAid = Network::getMyAID();
    if (myAid == 0xFF) {
        myAid = 4;
    }
    muWifiAIDInfo* myInfo = &self->m_aidInfos[myAid];
    bool cleared = false;
    for (i = 1; i < 4; i++) {
        u8 aid = self->m_playerAreas[i].m_aid;
        s32 kind = self->m_playerAreas[i].unk4_b24;
        u8 local = self->m_playerAreas[i].m_localPlayer;
        u8 unk3 = self->m_playerAreas[i].unk2[1];
        u8 mine = Network::getMyAID();
        if (mine == 0xFF) {
            mine = 4;
        }
        if (aid == mine && kind == 3) {
            muWifiAIDInfo::UnkPlayerSlot* slot = &myInfo->unk38Slots[local];
            slot->unk0_b24 = 0;
            slot->unk2 = 0x3E;
            slot->unk3 = 0;
            slot->m_teamColor = 0;
            slot->unk6 = 0;
            slot->unk1 = unk3;
            self->m_playerAreas[i].m_aid = 0xFF;
            self->m_playerAreas[i].m_localPlayer = 0;
            muWifiPlayerArea* area = &self->m_playerAreas[i];
            area->unk4_b24 = 0;
            self->m_playerAreas[i].unk2[0] = 0;
            self->m_playerAreas[i].unk2[1] = 0;
            area->unk5_b7 = 0;
            u8 reportAid = Network::getMyAID();
            if (reportAid == 0xFF) {
                reportAid = 4;
            }
            netReport(lbl_804596A8, reportAid, local);
            cleared = true;
        }
    }
    if (cleared) {
        u8 pAid = Network::getParentAID();
        if (pAid == 0xFF) {
            netReport(lbl_804596FC);
        } else {
            u8 myAid2 = Network::getMyAID();
            if (myAid2 == 0xFF) {
                myAid2 = 4;
            }
            self->m_aidInfos[myAid2].unk56_b0_1 = 0;
            fn_800D0AE0(self);
            fn_80145B98(lbl_805A03A8, pAid);
        }
    }
}

extern const char lbl_804587CC[0x28];

// HYPOTHESIS: setStageSyncFlag stores the stage sync flag of the own AID and flags the info for sending.
extern "C" void fn_800D1E58(muWifiInterfaceTask* self, int flag) {
    u8 aid = Network::getMyAID();
    if (aid == 0xFF) {
        aid = 4;
    }
    u8* info = reinterpret_cast<u8*>(&self->m_aidInfos[aid]);
    info[0x5A] = flag;
    netReport(lbl_804587CC, flag);
    aid = Network::getMyAID();
    if (aid == 0xFF) {
        aid = 4;
    }
    info = reinterpret_cast<u8*>(&self->m_aidInfos[aid]);
    reinterpret_cast<FlagByte*>(&info[0x56])->unk0_b0 = 0;
    fn_800D0AE0(self);
    fn_80145B98(lbl_805A03A8, 0xFE);
}

extern const char lbl_80457928[0x2C];

int muWifiInterfaceTask::getDisconnectResult(int* errorIndex) {
    bool connected;
    *errorIndex = 0;
    if (g_muWifiInterfaceTask != NULL && g_muWifiInterfaceTask->unk40 == 0) {
        connected = true;
    } else {
        connected = false;
    }
    if (!connected) {
        netReport(lbl_80457928);
        return 2;
    }
    if (&g_Network != NULL && gUnk805a03d8 != 0) {
        return 1;
    }
    unk40 = 1;
    return 2;
}

extern "C" int fn_800CBCB0(muWifiInterfaceTask* task, int* detail);

int muWifiInterfaceTask::getConnectResult(int* errorIndex, int* errorCode, bool* isNewUser) {
    if (errorCode) { *errorCode = 0; }
    if (errorIndex) { *errorIndex = 0; }
    if (isNewUser) {
        *reinterpret_cast<u8*>(isNewUser) = *(reinterpret_cast<u8*>(lbl_805A0434) + 0x343C);
    }
    if (gUnk805a03d8 == 0) {
        return 0;
    }
    int error = fn_800CBCB0(this, errorCode);
    if (error != 0) {
        *errorIndex = error;
        return 3;
    }
    int status = gUnk805a03d8;
    int connecting = 0;
    if (status >= 1 && status < 3) {
        connecting = 1;
    }
    if (connecting) {
        return 1;
    }
    if (lbl_805A03F0 != 0) {
        if (errorCode) { *errorCode = lbl_805A03F0; }
        if (errorIndex) { *errorIndex = exchangeDWCErrorCode(*errorCode); }
        return 3;
    }
    if (isNewUser) {
        *reinterpret_cast<u8*>(isNewUser) = *(reinterpret_cast<u8*>(lbl_805A0434) + 0x343C);
    }
    unk40 = 0;
    fn_800CF22C(this);
    return 2;
}

// HYPOTHESIS: muWifiInterfaceTask::noticeUpdatePlayerRankingList (map name; kept fn_, scMelee::process calls it by the symbol).
// Picks the rule master (the human player with the best ranking value), tells everyone when this node is the parent and
// counts a finished game in the friend save data.
extern "C" void fn_800D9558(muWifiInterfaceTask* self) {
    const char* texts = lbl_80457158;
    u8 bestRank = 0;
    u8 masterAid = Network::getMyAID();
    if (masterAid == 0xFF) {
        masterAid = 4;
    }
    for (int i = 0; i < 4; i++) {
        if (getAssignedPlayerKindAt(self, texts, i) == 0) {
            u8 rank = self->unkFDC[3 + i];
            if (bestRank < rank) {
                u8* slot = findAssignedPlayerSlot(self, texts, i);
                bestRank = rank;
                if (slot == NULL) {
                    masterAid = 0xFF;
                } else {
                    masterAid = slot[1];
                }
            }
        }
    }
    self->unkFDC[2] = masterAid;
    if (NtBase::isParent()) {
        u8 aid = Network::getMyAID();
        if (aid == 0xFF) {
            aid = 4;
        }
        muWifiAIDInfo* own = &self->m_aidInfos[aid];
        u8 newMaster;
        if ((((u8*)texts)[self->unk6CData * 8] >> 5) & 1) {
            newMaster = self->unkFDC[2];
            if (newMaster >= 4) {
                newMaster = Network::getMyAID();
                if (newMaster == 0xFF) {
                    newMaster = 4;
                }
            }
        } else {
            newMaster = Network::getMyAID();
            if (newMaster == 0xFF) {
                newMaster = 4;
            }
        }
        netReport(texts + 0x18B8, own->unk79Data, newMaster);
        own->unk79Data = newMaster;
        aid = Network::getMyAID();
        if (aid == 0xFF) {
            aid = 4;
        }
        self->m_aidInfos[aid].unk56_b0_1 = 0;
        fn_800D0AE0(self);
        fn_80145B98(lbl_805A03A8, 0xFE);
    }
    if (self->unk6CData == 5 || self->unk6CData == 7) {
        UnkFriendInfo* played = ntFriendInfo::getInstance()->unk0;
        UnkFriendInfo* won = ntFriendInfo::getInstance()->unk0;
        for (int i = 0; i < 4; i++) {
            if (getAssignedPlayerKindAt(self, texts, i) == 0) {
                u8* slot = findAssignedPlayerSlot(self, texts, i);
                s8 slotAid;
                if (slot == NULL) {
                    slotAid = -1;
                } else {
                    slotAid = slot[1];
                }
                s8 myAid = Network::getMyAID();
                if (myAid == -1) {
                    myAid = 4;
                }
                if (slotAid == myAid) {
                    if (played->unk8 != -1) {
                        played->unk8++;
                        if (self->unkFDC[3 + i] == 0 && won->unkC != -1) {
                            won->unkC++;
                        }
                    }
                    ntFriendInfo::getInstance()->setDirtyFlag(true);
                    break;
                }
            }
        }
    }
}

// HYPOTHESIS: muWifiInterfaceTask::testMatchingFriendGroupInfo (map name; handleRecvBroadcast calls it by the symbol).
// Checks the group info that the parent of a friend match sent: when every live player agrees, the match is accepted
// (state 2), or the group is split up (6, and 7 when the parent's game mode differs or too few players take part).
extern "C" void fn_800D55E8(muWifiInterfaceTask* self) {
    const char* texts = lbl_80457158;
    if (self->unkFCC_b24 == 1 && !NtBase::isParent()) {
        u8 parentAid = Network::getParentAID();
        muWifiAIDInfo* parent;
        if (parentAid == 0xFF) {
            parent = NULL;
        } else {
            parent = &self->m_aidInfos[parentAid];
        }
        if (parent != NULL && parent->unk210_b7) {
            if (parent->unk7B_8 != self->unk6CData) {
                netReport(texts + 0x1BE0);
                netReport(texts + 0x1C24, parent->unk7B_8, self->unk6CData);
                self->unkFCC_b24 = 7;
            } else {
                u32 liveBits = 0;
                u32 flagBits = 0;
                u32 myAid = Network::getMyAID();
                if ((myAid & 0xFF) == 0xFF) {
                    myAid = 4;
                }
                for (u32 aid = 0; aid < 4; aid++) {
                    if ((aid & 0xFF) != (myAid & 0xFF)) {
                        bool live = false;
                        if ((aid & 0xFF) < 4) {
                            live = self->getSafeParentAIDInfo()->unk68[aid & 0xFF] == 1;
                        }
                        if (live) {
                            liveBits |= 1 << (aid & 0xFF);
                            flagBits |= self->m_aidInfos[aid & 0xFF].unk210_b7 << (aid & 0xFF);
                        }
                    }
                }
                if (liveBits == flagBits) {
                    u8 count = 0;
                    for (u8 node = 0; node < 4; node++) {
                        for (int slot = 0; slot < 3; slot++) {
                            if (parent->unk84[node][slot].unk0_b24 != 0) {
                                count = count + 1;
                            }
                        }
                    }
                    for (u8 node = 0; node < 4; node++) {
                        u32 own = Network::getMyAID();
                        if ((own & 0xFF) == 0xFF) {
                            own = 4;
                        }
                        if (node != (own & 0xFF) && (u8)(parent->unk68[node] - 2) <= 1) {
                            count = count + 1;
                        }
                    }
                    netReport(texts + 0x1C50, count);
                    if (count < ((u8*)texts)[self->unk6CData * 8 + 1]) {
                        u8 ownAid = Network::getMyAID();
                        if (ownAid == 0xFF) {
                            ownAid = 4;
                        }
                        u32 readyBits = 0;
                        bool allAgree = true;
                        u8 ownReady = self->m_aidInfos[ownAid].unk59_b4;
                        for (u8 aid = 0; aid < 4; aid++) {
                            if (aid != (myAid & 0xFF)) {
                                bool live = false;
                                if (aid < 4) {
                                    live = self->getSafeParentAIDInfo()->unk68[aid] == 1;
                                }
                                if (live) {
                                    muWifiAIDInfo* info = &self->m_aidInfos[aid];
                                    readyBits |= info->unk56_b4 << aid;
                                    if (((info->unk59_b4 >> (myAid & 0x3F)) & 1) == 0) {
                                        netReport(texts + 0x1CD8);
                                        allAgree = false;
                                    }
                                    if ((ownReady & (1 << aid)) == 0) {
                                        netReport(texts + 0x1D08, myAid & 0xFF);
                                        allAgree = false;
                                    }
                                }
                            }
                        }
                        if (readyBits == 0 || allAgree) {
                            self->unkFCC_b24 = 2;
                        } else {
                            netReport(texts + 0x1D38);
                            self->unkFCC_b24 = 6;
                        }
                    } else {
                        netReport(texts + 0x1C98);
                        self->unkFCC_b24 = 7;
                    }
                }
            }
        }
    }
}

extern const char lbl_8045879C[0x30];

extern "C" void fn_800C856C(muWifiInterfaceTask* self, int flag);

// HYPOTHESIS: muWifiInterfaceTask::resetShareInfo (map name; kept fn_ like its neighbours).
// Resets the shared state of the own AID and the player areas, then shuffles a new global random seed for everyone.
extern "C" void fn_800CFA64(muWifiInterfaceTask* self) {
    const char* texts = lbl_80457158;
    u8 myAid = Network::getMyAID();
    if (myAid == 0xFF) {
        myAid = 4;
    }
    muWifiAIDInfo* own = &self->m_aidInfos[myAid];
    own->unk52 = 0xFF;
    own->unk56_b6 = 0;
    own->unk56_b2_2 = 0;
    own->unk56_b5 = 0;
    own->unk58_b4 = 0;
    own->unk5A = 0;
    own->unk54 = lbl_805A0434->calcWinningPercentage();
    self->m_aidInfos[0].unk78_b6 = 0;
    self->m_aidInfos[1].unk78_b6 = 0;
    self->m_aidInfos[2].unk78_b6 = 0;
    self->m_aidInfos[3].unk78_b6 = 0;
    for (int i = 0; i < 4; i++) {
        muWifiPlayerArea* area = &self->m_playerAreas[i];
        if (area->unk5_b7) {
            area->m_aid = 0xFF;
            area->m_localPlayer = 0;
            area->unk4_b24 = 0;
            area->unk2[0] = 0;
            area->unk2[1] = 0;
            area->unk5_b7 = 0;
        }
    }
    for (u8 aid = 0; aid < 4; aid++) {
        muWifiAIDInfo* info = &self->m_aidInfos[aid];
        bool live = false;
        if (aid < 4) {
            live = self->getSafeParentAIDInfo()->unk68[aid] == 1;
        }
        if (live) {
            netReport(texts + 0x10B0, aid, info->unk55, (s8)info->unk38Slots[0].unk2, (s8)info->unk52, info->unk56_b6,
                      info->unk5A, self->m_limitTime / 60);
        }
    }
    u8 parentAid = Network::getParentAID();
    muWifiAIDInfo* parent;
    if (parentAid == 0xFF) {
        parent = NULL;
    } else {
        parent = &self->m_aidInfos[parentAid];
    }
    if (parent != NULL) {
        for (u8 node = 0; node < 4; node++) {
            if (parent->unk68[node] == 1) {
                netReport(texts + 0x10D8, node, (s8)parent->unk84[node][0].unk2);
            }
        }
    }
    lbl_805A0420.init(OSGetTick());
    u32 seed = lbl_805A0420.generate();
    srand(seed);
    srandi(seed);
    netReport(texts + 0xF5C, seed);
    myAid = Network::getMyAID();
    if (myAid == 0xFF) {
        myAid = 4;
    }
    own = &self->m_aidInfos[myAid];
    own->unk130[0] = seed >> 24;
    own->unk130[1] = seed >> 16;
    own->unk130[2] = seed >> 8;
    own->unk130[3] = seed;
    if (NtBase::isParent()) {
        self->m_aidInfos[(u8)Network::getParentAID()].unk210_b6 = 1;
    }
    fn_800D0398(self);
    myAid = Network::getMyAID();
    if (myAid == 0xFF) {
        myAid = 4;
    }
    self->m_aidInfos[myAid].unk56_b0_1 = 1;
    fn_800D0AE0(self);
    fn_80145B98(lbl_805A03A8, 0xFE);
}

// HYPOTHESIS: muWifiInterfaceTask::pickupGlobalItems (map name; kept fn_ like its callers).
// Takes over the player states the parent broadcast into the own AID info and reports every change.
extern "C" bool fn_800D0AE0(muWifiInterfaceTask* self) {
    const char* texts = lbl_80457158;
    u8 myAid = Network::getMyAID();
    if (myAid == 0xFF) {
        myAid = 4;
    }
    muWifiAIDInfo* own = &self->m_aidInfos[myAid];
    u8 aid = Network::getMyAID();
    if (aid == 0xFF) {
        aid = 4;
    }
    if (aid != 4) {
        if (!NtBase::isParent()) {
            return false;
        }
        own->unk78_b7 = 1;
    }
    aid = Network::getMyAID();
    if (aid == 0xFF) {
        aid = 4;
    }
    if (aid < 4) {
        self->getSafeParentAIDInfo()->unk68[aid] = 1;
    }
    for (u8 node = 0; node < 4; node++) {
        muWifiAIDInfo* info = &self->m_aidInfos[node];
        for (int slot = 0; slot < 3; slot++) {
            if (info->unk38Slots[slot].unk0_b24 < 2) {
                if (info->unk38Slots[slot].unk0_b24 == 0 && own->unk84[node][slot].unk0_b24 != 0) {
                    netReport(texts + 0x13D0, node, slot);
                }
                if (info->unk38Slots[slot].unk0_b24 == 1 && own->unk84[node][slot].unk0_b24 != 1) {
                    netReport(texts + 0x1410, node, slot);
                }
                own->unk84[node][slot].unk0_word = info->unk38Slots[slot].unk0_word;
                own->unk84[node][slot].m_teamColor = info->unk38Slots[slot].m_teamColor;
                own->unk84[node][slot].unk6 = info->unk38Slots[slot].unk6;
            }
        }
    }
    u8 parentAid = Network::getParentAID();
    muWifiAIDInfo* parent;
    if (parentAid == 0xFF) {
        parent = NULL;
    } else {
        parent = &self->m_aidInfos[parentAid];
    }
    if (parent == NULL) {
        aid = Network::getMyAID();
        if (aid == 0xFF) {
            aid = 4;
        }
        parent = &self->m_aidInfos[aid];
    }
    u8 candidate = parent->unk79Data;
    bool live = false;
    if (candidate < 4) {
        live = self->getSafeParentAIDInfo()->unk68[candidate] == 1;
    }
    u32 assigned = 0xFF;
    if (live) {
        assigned = parent->unk79Data;
    }
    if (assigned != 0xFF) {
        muWifiAIDInfo* source = &self->m_aidInfos[assigned];
        own->unk7DData[0] = source->unk64[0];
        own->unk7DData[1] = source->unk64[1];
        own->unk7DData[2] = source->unk64[2];
        own->unk7DData[3] = source->unk64[3];
    }
    if (self->unkFCA_b1) {
        self->unkFCA_b1 = 0;
        netReport(texts + 0x1450);
        fn_800C856C(self, 1);
    }
    return true;
}

// Sets the live flag of a player (HYPOTHESIS: a live-wait broadcast of the node `aid`) in the parent's AID info.
// HYPOTHESIS: muWifiInterfaceTask::setAIDStatusLiveWait (map name; kept fn_ like its neighbours).
// Once enough players are ready (or the own node is flagged), the player is marked as not waiting; otherwise as waiting.
extern "C" void fn_800D1314(muWifiInterfaceTask* self, u32 aid) {
    const char* texts = lbl_80457158;
    if ((self->unkFC9 >> 3) & 1) {
        fn_800D0398(self);
        u8 myAid = Network::getMyAID();
        if (myAid == 0xFF) {
            myAid = 4;
        }
        self->m_aidInfos[myAid].unk56_b0_1 = 0;
        fn_800D0AE0(self);
        fn_80145B98(lbl_805A03A8, 0xFE);
    } else {
        u8 myAid = Network::getMyAID();
        if (myAid == 0xFF) {
            myAid = 4;
        }
        muWifiAIDInfo* own = &self->m_aidInfos[myAid];
        int ready = 0;
        for (u8 node = 0; node < 4; node++) {
            for (int slot = 0; slot < 3; slot++) {
                if (own->unk84[node][slot].unk0_b24 != 0) {
                    ready++;
                }
            }
        }
        u8 needed = ((u8*)texts)[self->unk6CData * 8 + 1];
        if (needed <= ready) {
            netReport(texts + 0x14C4);
        }
        bool ownFlag = (own->unk78_b3 >> 1) & 1;
        if (ownFlag) {
            netReport(texts + 0x14FC);
        }
        if (ownFlag || needed <= ready) {
            Network::getParentAID();
            if (aid < 4) {
                self->getSafeParentAIDInfo()->unk68[aid] = 0;
            }
            netReport(texts + 0x149C, aid);
            fn_800D0398(self);
            myAid = Network::getMyAID();
            if (myAid == 0xFF) {
                myAid = 4;
            }
            self->m_aidInfos[myAid].unk56_b0_1 = 0;
            fn_800D0AE0(self);
            fn_80145B98(lbl_805A03A8, 0xFE);
            netReport(texts + 0x154C, aid);
        } else {
            Network::getParentAID();
            if (aid < 4) {
                self->getSafeParentAIDInfo()->unk68[aid] = 1;
            }
            netReport(texts + 0x1474, aid);
            fn_800D0398(self);
            myAid = Network::getMyAID();
            if (myAid == 0xFF) {
                myAid = 4;
            }
            self->m_aidInfos[myAid].unk56_b0_1 = 0;
            fn_800D0AE0(self);
            fn_80145B98(lbl_805A03A8, 0xFE);
            netReport(texts + 0x1524, aid);
        }
    }
}

extern "C" void fn_800D1ADC(muWifiInterfaceTask* self, bool next) {
    if (!next) {
        // HYPOTHESIS: the original passes the result register of disconnectAll on to clearAppErrorStatus.
        NtBase* base = reinterpret_cast<NtBase*>(g_Network.disconnectAll(false));
        muWifiInterfaceTaskFields* fields = reinterpret_cast<muWifiInterfaceTaskFields*>(self);
        fields->unk1048 = 0;
        fields->unk104C = 0;
        base->clearAppErrorStatus();
    } else {
        u8 aid = Network::getMyAID();
        if (aid == 0xFF) {
            aid = 4;
        }
        u8* info = reinterpret_cast<u8*>(&self->m_aidInfos[aid]);
        info[0x56] |= 0x20;
        aid = Network::getMyAID();
        if (aid == 0xFF) {
            aid = 4;
        }
        info = reinterpret_cast<u8*>(&self->m_aidInfos[aid]);
        reinterpret_cast<FlagByte*>(&info[0x56])->unk0_b0 = 0;
        fn_800D0AE0(self);
        fn_80145B98(lbl_805A03A8, 0xFE);
        aid = Network::getMyAID();
        if (aid == 0xFF) {
            aid = 4;
        }
        netReport(lbl_8045879C, aid);
    }
}

extern const char lbl_8045726C[0x14];
extern "C" void netMinReport__FPCce(const char* fmt, ...);

// HYPOTHESIS: the top five bits of the word at 0x7C of the AID info hold the wifi status.
struct WifiStatusWord {
    u32 unk0_b27 : 5;
    u32 unk0_b0 : 27;
};

// HYPOTHESIS: putMyWifiStatus sends the given wifi status of the own AID.
extern "C" void fn_800D221C(muWifiInterfaceTask* self, u8 status) {
    ntFriendInfo::getInstance()->unk0->unk450[0x127] = status;
    g_Network.m_userData->unk0[0x33F4] = 1;
    netReport(lbl_8045726C, status);
    netMinReport__FPCce(lbl_8045726C, status);
    if (NtBase::isParent()) {
        muWifiAIDInfo* info;
        u8 aid = Network::getParentAID();
        if (aid == 0xFF) {
            info = NULL;
        } else {
            info = &self->m_aidInfos[aid];
        }
        if (info != NULL) {
            reinterpret_cast<WifiStatusWord*>(reinterpret_cast<u8*>(info) + 0x7C)->unk0_b27 = status;
            aid = Network::getMyAID();
            if (aid == 0xFF) {
                aid = 4;
            }
            u8* own = reinterpret_cast<u8*>(&self->m_aidInfos[aid]);
            reinterpret_cast<FlagByte*>(&own[0x56])->unk0_b0 = 0;
            fn_800D0AE0(self);
            fn_80145B98(lbl_805A03A8, 0xFE);
        }
    }
}

// HYPOTHESIS: sendAIDInfo sets the sent flag of the own AID info and asks for a send.
void muWifiInterfaceTask::sendAIDInfo(bool flag, u8 mask) {
    u8 aid = Network::getMyAID();
    if (aid == 0xFF) {
        aid = 4;
    }
    u8* info = reinterpret_cast<u8*>(&m_aidInfos[aid]);
    reinterpret_cast<FlagByte*>(&info[0x56])->unk0_b0 = flag;
    fn_800D0AE0(this);
    fn_80145B98(lbl_805A03A8, mask);
}


// HYPOTHESIS: updatePreloadCharacterStatus stores its argument in a global status byte; stays under its fn_ name.
extern "C" void fn_800DA0B4(u8 status) {
    lbl_805A02A8 = status;
}

// HYPOTHESIS: bit 1 of the byte at 0x56 of the AID info is a homerun-share flag.
struct FlagByteHomerun {
    u8 unk0_b7 : 1;
    u8 unk0_b6 : 1;
    u8 unk0_b0 : 6;
};

// HYPOTHESIS: resetShareInfoForHomerun clears the homerun flag and the byte at 0x5A of the own AID info, then flags it for sending.
extern "C" void fn_800CFE1C(muWifiInterfaceTask* self) {
    u8 aid = Network::getMyAID();
    if (aid == 0xFF) {
        aid = 4;
    }
    u8* info = reinterpret_cast<u8*>(&self->m_aidInfos[aid]);
    reinterpret_cast<FlagByteHomerun*>(&info[0x56])->unk0_b6 = 0;
    info[0x5A] = 0;
    aid = Network::getMyAID();
    if (aid == 0xFF) {
        aid = 4;
    }
    info = reinterpret_cast<u8*>(&self->m_aidInfos[aid]);
    reinterpret_cast<FlagByte*>(&info[0x56])->unk0_b0 = 1;
    fn_800D0AE0(self);
    fn_80145B98(lbl_805A03A8, 0xFE);
}

struct Slot8 {
    u8 unk0;
    u8 pad1[7];
};

// HYPOTHESIS: setTeamColor looks up the slot owned by the own AID in the table at 0x4C and stores the color in the own AID info.
extern "C" void fn_800CA5F8(muWifiInterfaceTask* self, int slot, u8 color) {
    u8 aid = Network::getMyAID();
    if (aid == 0xFF) {
        aid = 4;
    }
    u8* entry = reinterpret_cast<u8*>(self) + slot * 8;
    if (entry[0x4C] == aid) {
        int index = entry[0x4D];
        aid = Network::getMyAID();
        if (aid == 0xFF) {
            aid = 4;
        }
        reinterpret_cast<Slot8*>(reinterpret_cast<u8*>(&self->m_aidInfos[aid]) + 0x3C)[index].unk0 = color;
        aid = Network::getMyAID();
        if (aid == 0xFF) {
            aid = 4;
        }
        u8* info = reinterpret_cast<u8*>(&self->m_aidInfos[aid]);
        reinterpret_cast<FlagByte*>(&info[0x56])->unk0_b0 = 1;
        fn_800D0AE0(self);
        fn_80145B98(lbl_805A03A8, 0xFE);
    }
}

// HYPOTHESIS: putFriendStatusName clears a friend record and copies a 5 character name into it; returns the source.
extern "C" const u8* fn_800D26D0(muWifiInterfaceTask* self, int index, const u8* name) {
    const u8* source;
    int count;
    u8* destination = &ntFriendInfo::getInstance()->unk0->unk450[0x131] + index * 0x89;
    memset(destination, 0, 0x89);
    source = name;
    count = 5;
    memset(destination, 0, 10);
    while (--count >= 0) {
        int character = source[0];
        destination[0] = character;
        character |= source[1];
        destination[1] = source[1];
        source += 2;
        destination += 2;
        if (character == 0) {
            break;
        }
    }
    ntFriendInfo::getInstance()->setDirtyFlag(true);
    return name;
}

u8 muWifiInterfaceTask::getAssignedCpuLevel(int index) {
    muWifiAIDInfo* info;
    u8 aid = Network::getParentAID();
    if (aid == 0xFF) {
        info = NULL;
    } else {
        info = &m_aidInfos[aid];
    }
    u8* level;
    if (info == NULL) {
        netReport(lbl_80457A48);
        level = NULL;
    } else if (!((info->unk78_b3 >> 2) & 1)) {
        netReport(lbl_80457A74);
        level = NULL;
    } else {
        level = &info->unkE4[index].unk0;
    }
    return level != NULL ? level[6] : 0;
}

wchar_t* muWifiInterfaceTask::getFriendStatusName(int index, wchar_t* name) {
    u8* destination;
    const u8* source = &ntFriendInfo::getInstance()->unk0->unk450[0x131] + index * 0x89;
    destination = (u8*)name;
    int count = 5;
    memset(name, 0, 12);
    while (--count >= 0) {
        int character = source[0];
        destination[0] = character;
        character |= source[1];
        destination[1] = source[1];
        source += 2;
        destination += 2;
        if (character == 0) {
            break;
        }
    }
    return name;
}

wchar_t* muWifiInterfaceTask::getFriendStatusComment(int index, wchar_t* name) {
    u8* destination;
    const u8* source = &ntFriendInfo::getInstance()->unk0->unk450[0x13B] + index * 0x89;
    destination = (u8*)name;
    int count = 20;
    memset(name, 0, 42);
    while (--count >= 0) {
        int character = source[0];
        destination[0] = character;
        character |= source[1];
        destination[1] = source[1];
        source += 2;
        destination += 2;
        if (character == 0) {
            break;
        }
    }
    return name;
}

void muWifiInterfaceTask::putShortComment(int aid, int index, const wchar_t* comment) {
    u8* destination = reinterpret_cast<u8*>(m_aidInfos[aid].m_shortComment) + index * 0x28;
    const u8* source = reinterpret_cast<const u8*>(comment);
    int count = 20;
    memset(destination, 0, 0x28);
    while (--count >= 0) {
        int character = source[0];
        destination[0] = character;
        character |= source[1];
        destination[1] = source[1];
        source += 2;
        destination += 2;
        if (character == 0) {
            break;
        }
    }
}

void muWifiInterfaceTask::putMyFriendStatusName(const wchar_t* name) {
    int count;
    const u8* source;
    u8* destination = &ntFriendInfo::getInstance()->unk0->unk450[0xA0];
    source = reinterpret_cast<const u8*>(name);
    count = 5;
    memset(destination, 0, 10);
    while (--count >= 0) {
        int character = source[0];
        destination[0] = character;
        character |= source[1];
        destination[1] = source[1];
        source += 2;
        destination += 2;
        if (character == 0) {
            break;
        }
    }
    u8 aid = Network::getMyAID();
    if (aid == 0xFF) {
        aid = 4;
    }
    source = reinterpret_cast<const u8*>(name);
    destination = m_aidInfos[aid].unk1E0;
    count = 5;
    memset(destination, 0, 10);
    while (--count >= 0) {
        int character = source[0];
        destination[0] = character;
        character |= source[1];
        destination[1] = source[1];
        source += 2;
        destination += 2;
        if (character == 0) {
            break;
        }
    }
    g_Network.m_userData->unk0[0x33F4] = 1;
    ntFriendInfo::getInstance()->setDirtyFlag(true);
}

extern "C" char lbl_80457158[];

bool muWifiInterfaceTask::startMatchingAnybody(int arg) {
    char* base = lbl_80457158;
    const char* sequenceName = gfSceneManager::getInstance()->m_currentSequence->m_sequenceName;
    if (strcmp(sequenceName, base + 0xBC8) == 0) {
        netReport(base + 0xBD8);
        fn_800CCF30(this, 4, 5, 1, -1);
    } else if (strcmp(sequenceName, base + 0xC04) == 0) {
        netReport(base + 0xC18);
        fn_800CCF30(this, 4, 7, 1, -1);
    }
    (void)arg;
    return true;
}

extern const char lbl_8045881C[];

void muWifiInterfaceTask::setLocalPlayersOnamae(int player, const wchar_t* name, u8 nameNo) {
    u8 local = m_playerAreas[player].m_localPlayer;
    if (m_playerAreas[player].unk5_b7) {
        return;
    }
    u8 aid = Network::getMyAID();
    if (aid == 0xFF) {
        aid = 4;
    }
    muWifiAIDInfo* info = &m_aidInfos[aid];
    if (name != NULL) {
        u8* destination = info->unk1EA[local];
        const u8* source = reinterpret_cast<const u8*>(name);
        int count = 5;
        memset(destination, 0, 10);
        while (--count >= 0) {
            int character = source[0];
            destination[0] = character;
            character |= source[1];
            destination[1] = source[1];
            source += 2;
            destination += 2;
            if (character == 0) {
                break;
            }
        }
    } else {
        *reinterpret_cast<u16*>(info->unk1EA[local]) = 0;
    }
    info->unk208[local] = nameNo;
    lbl_805A03A8->broadcastMyName();
}

void muWifiInterfaceTask::requestExchangeFriendKey(int playerArea) {
    u8 areaAid = m_playerAreas[playerArea].m_aid;
    u8 myAid = Network::getMyAID();
    if (myAid == 0xFF) {
        myAid = 4;
    }
    if (areaAid == myAid) {
        netReport(lbl_8045881C);
        return;
    }
    myAid = Network::getMyAID();
    if (myAid == 0xFF) {
        myAid = 4;
    }
    m_aidInfos[myAid].unk58_b4 |= 1 << areaAid;
    myAid = Network::getMyAID();
    if (myAid == 0xFF) {
        myAid = 4;
    }
    u8* info = reinterpret_cast<u8*>(&m_aidInfos[myAid]);
    reinterpret_cast<FlagByte*>(&info[0x56])->unk0_b0 = 0;
    fn_800D0AE0(this);
    fn_80145B98(lbl_805A03A8, areaAid);
}

// HYPOTHESIS: bit 6 of the own AID status tracks whether the matching word is below 0x40.
struct WifiRoomByte {
    u8 hi : 1;
    u8 room : 1;
    u8 lo : 6;
};

struct NtMatchingWord {
    char pad[0x3408];
    s32 value;
};

extern "C" void fn_800D353C(muWifiInterfaceTask* self) {
    u8 aid = Network::getMyAID();
    if (aid == 0xFF) {
        aid = 4;
    }
    u8* info = reinterpret_cast<u8*>(&self->m_aidInfos[aid]);
    WifiRoomByte* bits = reinterpret_cast<WifiRoomByte*>(info + 0x57);
    unsigned oldRoom = bits->room;
    unsigned room = reinterpret_cast<NtMatchingWord*>(lbl_805A0434)->value < 0x40;
    bits->room = room;
    if (oldRoom != room) {
        aid = Network::getMyAID();
        if (aid == 0xFF) {
            aid = 4;
        }
        u8* info = reinterpret_cast<u8*>(&self->m_aidInfos[aid]);
        reinterpret_cast<FlagByte*>(info + 0x56)->unk0_b0 = 0;
        fn_800D0AE0(self);
        fn_80145B98(lbl_805A03A8, 0xFE);
    }
}

// HYPOTHESIS: the melee kind is the two-bit field shared with getSelCharMeleeKind.
struct MeleeKindBits {
    u8 unk4 : 4;
    u8 kind : 2;
    u8 unk0 : 2;
};

extern "C" void fn_800D846C(muWifiInterfaceTask* self, int kind) {
    u8 aid = Network::getMyAID();
    if (aid == 0xFF) {
        aid = 4;
    }
    reinterpret_cast<MeleeKindBits*>(&self->m_aidInfos[aid].unk64[0])->kind = kind;
    muWifiAIDInfo* parent;
    aid = Network::getParentAID();
    if (aid == 0xFF) {
        parent = NULL;
    } else {
        parent = &self->m_aidInfos[aid];
    }
    if (parent != NULL) {
        reinterpret_cast<MeleeKindBits*>(&parent->unk7DData[0])->kind = kind;
    }
    aid = Network::getMyAID();
    if (aid == 0xFF) {
        aid = 4;
    }
    reinterpret_cast<u8*>(&self->m_aidInfos[aid])[0x56] |= 1;
    fn_800D0AE0(self);
    fn_80145B98(lbl_805A03A8, 0xFE);
}

// HYPOTHESIS: startWatching publishes wifi status 7, the same update as putMyWifiStatus.
extern "C" void fn_800CC440(muWifiInterfaceTask* self) {
    ntFriendInfo* friendInfo = ntFriendInfo::getInstance();
    friendInfo->unk0->unk450[0x127] = 7;
    g_Network.m_userData->unk0[0x33F4] = 1;
    netReport(lbl_8045726C, 7);
    netMinReport__FPCce(lbl_8045726C, 7);
    if (NtBase::isParent()) {
        muWifiAIDInfo* info;
        u8 aid = Network::getParentAID();
        if (aid == 0xFF) {
            info = NULL;
        } else {
            info = &self->m_aidInfos[aid];
        }
        if (info != NULL) {
            reinterpret_cast<WifiStatusWord*>(reinterpret_cast<u8*>(info) + 0x7C)->unk0_b27 = 7;
            aid = Network::getMyAID();
            if (aid == 0xFF) {
                aid = 4;
            }
            u8* own = reinterpret_cast<u8*>(&self->m_aidInfos[aid]);
            reinterpret_cast<FlagByte*>(&own[0x56])->unk0_b0 = 0;
            fn_800D0AE0(self);
            fn_80145B98(lbl_805A03A8, 0xFE);
        }
    }
}

extern const char lbl_80459830[];
extern const char lbl_8045986C[];

extern const char lbl_80459818[];

// HYPOTHESIS: the six-byte player entry of the rule packet (see Unk1000Rule::unkE); the field meaning follows the
// source fields in the select screen data.
struct RulePlayerEntry {
    u8 cpuRank;
    u8 characterKind;
    u8 colorFileNo;
    u8 teamNo;
    u16 handicap;
};

// Takes the finished character selection over: the rule packet (current and cached copy) is built from the select
// screen rule and players, and the own AID info learns the players' teams.
void muWifiInterfaceTask::noticeEndOfCharSelect() {
    fn_800D78C0(this);
    gmSetRule* setRule = g_GameGlobal->m_setRule;
    gmSelCharData* selChar = g_GameGlobal->m_selCharData;
    Unk1000Rule* current = &unk1000[1];
    memset(current, 0, sizeof(Unk1000Rule));
    current->unk1 = 0;
    current->unk2 = 2;
    current->unk3 = 2;
    current->unk4 = 0;
    current->unk5 = 10;
    current->unk6 = 1;
    current->unk7 = 0;
    current->unk9 = 0;
    current->unk8 = 0;
    current->unkC = 0;
    current->unkA = 0;
    unk1000[0] = unk1000[1];
    current->unk1 = setRule->m_ruleByte;
    current->unk2 = setRule->m_timeMinutes;
    current->unk3 = setRule->m_stockCount;
    current->unk4 = setRule->m_handicap;
    current->unk5 = setRule->m_damageRatio;
    current->unk6 = setRule->m_stockTimeMinutes;
    current->unk7 = setRule->m_isTeamAttack;
    current->unk8 = setRule->m_showScoreDisplay;
    current->unk9 = setRule->m_showDamageGauge;
    current->unk0 = selChar->unk33;
    current->unkA = selChar->_0[1];
    current->unkB = selChar->_0[2];
    unk1000[0] = unk1000[1];
    u8 myAid = Network::getMyAID();
    if (myAid == 0xFF) {
        myAid = 4;
    }
    muWifiAIDInfo* own = &m_aidInfos[myAid];
    own->unk3 = current->unk1;
    current->unkC = 0;
    RulePlayerEntry* entry = (RulePlayerEntry*)current->unkE;
    for (int i = 0; i < 4; i++) {
        gmPlayerInitData* player = &selChar->m_playersInitData[i];
        if (player->m_state == 1) {
            current->unkC++;
            entry->cpuRank = player->m_cpuRank;
            entry->characterKind = player->m_characterKind;
            entry->colorFileNo = player->m_colorFileNo;
            entry->teamNo = player->m_teamNo;
            entry->handicap = player->m_handicap;
            entry++;
        }
        m_playerAreas[i].unk2[0] = player->m_controllerNo;
        netReport(lbl_80459818, i, (u8)player->m_controllerNo);
    }
    own->unk50 = gmGetRecFigureRareBit();
    own->unk51 = gmGetRecSealRareBit();
    for (int i = 0; i < 4; i++) {
        gmPlayerInitData* player = &selChar->m_playersInitData[i];
        u8 areaAid = m_playerAreas[i].m_aid;
        u8 areaPlayer = m_playerAreas[i].m_localPlayer;
        if (!m_playerAreas[i].unk5_b7) {
            u8 aid = Network::getMyAID();
            if (aid == 0xFF) {
                aid = 4;
            }
            if (areaAid == aid) {
                muWifiAIDInfo::UnkPlayerSlot* slot = &own->unk38Slots[areaPlayer];
                slot->unk3 = player->m_colorFileNo;
                slot->m_teamColor = player->m_teamNo;
                slot->unk6 = player->m_handicap;
            }
        }
    }
}

// HYPOTHESIS: the own node stores two item masks at offset 0x18 and a signed appearance at offset 2.
extern "C" void fn_800D88E0(muWifiInterfaceTask* self, const u64* items, s8 appearance) {
    u8 aid = Network::getMyAID();
    if (aid == 0xFF) {
        aid = 4;
    }
    muWifiAIDInfo* info = &self->m_aidInfos[aid];
    u64* stored = reinterpret_cast<u64*>(info->unkC + 0x0C);
    stored[0] = items[0];
    stored[1] = items[1];
    reinterpret_cast<s8*>(info->unk0)[2] = appearance;
    netReport(lbl_80459830, (u32)items[0], items[0], items[1]);
    netReport(lbl_8045986C, reinterpret_cast<s8*>(info->unk0)[2]);
    aid = Network::getMyAID();
    if (aid == 0xFF) {
        aid = 4;
    }
    reinterpret_cast<FlagByte*>(reinterpret_cast<u8*>(&self->m_aidInfos[aid]) + 0x56)->unk0_b0 = 0;
    fn_800D0AE0(self);
    fn_80145B98(lbl_805A03A8, 0xFE);
}

void netMinReport(const char* fmt, ...) {
    va_list args;
    OSLockMutex(&NtReport::s_ReportMutex);
    va_start(args, fmt);
    OSVReport(fmt, args);
    OSUnlockMutex(&NtReport::s_ReportMutex);
}

// HYPOTHESIS: isPermitUploadWatching takes no arguments
extern "C" bool fn_800D99D8() {
    char* base = lbl_80457158;
    if (!NtBase::isParent()) {
        return false;
    }
    if (!nteGlobal::isWatchingEnableTime()) {
        netReport(base + 0x28E4);
        return false;
    }
    if (!nteGlobal::isPermitWatchingGlobal()) {
        netReport(base + 0x290C);
        return false;
    }
    netReport(base + 0x294C);
    return true;
}

// muWifiInterfaceTask::isReadyNextGame (the map name); kept under the stand-in name.
extern "C" bool fn_800D1BC8(muWifiInterfaceTask* self) {
    int detail;
    if (fn_800CBCB0(self, &detail)) { return true; }
    if (!fn_8014592C(lbl_805A03A8)) { return false; }
    for (u8 aid = 0; aid < 4; aid++) {
        bool live;
        if (aid >= 4) {
            live = false;
        } else {
            live = self->getSafeParentAIDInfo()->unk68[aid] == 1;
        }
        if (live && (s8)self->m_aidInfos[aid].unk55 == 4 && !((self->m_aidInfos[aid].unk56_b3 >> 2) & 1)) { return false; }
    }
    return true;
}

void muWifiInterfaceTask::setSelCharGameRule(const void* rule, bool send) {
    const u8* bytes = static_cast<const u8*>(rule);
    u8 aid = Network::getMyAID();
    if (aid == 0xFF) {
        aid = 4;
    }
    muWifiAIDInfo* own = &m_aidInfos[aid];
    own->unk64[0] = bytes[0];
    own->unk64[1] = bytes[1];
    own->unk64[2] = bytes[2];
    own->unk64[3] = bytes[3];
    own->unk7DData[0] = bytes[0];
    own->unk7DData[1] = bytes[1];
    own->unk7DData[2] = bytes[2];
    own->unk7DData[3] = bytes[3];
    muWifiAIDInfo* parent;
    aid = Network::getParentAID();
    if (aid == 0xFF) {
        parent = NULL;
    } else {
        parent = &m_aidInfos[aid];
    }
    if (parent != NULL) {
        parent->unk7DData[0] = bytes[0];
        parent->unk7DData[1] = bytes[1];
        parent->unk7DData[2] = bytes[2];
        parent->unk7DData[3] = bytes[3];
    }
    if (send) {
        aid = Network::getMyAID();
        if (aid == 0xFF) {
            aid = 4;
        }
        reinterpret_cast<u8*>(&m_aidInfos[aid])[0x56] |= 1;
        fn_800D0AE0(this);
        fn_80145B98(lbl_805A03A8, 0xFE);
    }
}

extern const char lbl_80458C74[];
extern const char lbl_80458CA0[];

void muWifiInterfaceTask::sendInitialAIDInfo(u32 aid) {
    if (unkFCC_b24 == 4) {
        if (NtBase::isParent()) {
            netReport(lbl_80458C74);
            if (aid < 4) {
                u8 parentAid = Network::getParentAID();
                muWifiAIDInfo* parent;
                if (parentAid == 0xFF) {
                    u8 myAid = Network::getMyAID();
                    if (myAid == 0xFF) {
                        myAid = 4;
                    }
                    parent = &m_aidInfos[myAid];
                } else {
                    parent = &m_aidInfos[parentAid];
                    if (!parent->unk78_b7) {
                        u8 myAid = Network::getMyAID();
                        if (myAid == 0xFF) {
                            myAid = 4;
                        }
                        parent = &m_aidInfos[myAid];
                    }
                }
                parent->unk68[aid] = 3;
            }
        } else {
            netReport(lbl_80458CA0);
        }
        fn_80145B98(lbl_805A03A8, aid);
    }
}

// muWifiInterfaceTask::requestConnection (the map name); kept under the stand-in name.
extern "C" bool fn_800D54DC(muWifiInterfaceTask* self) {
    char* base = lbl_80457158;
    u8 aid = Network::getMyAID();
    if (aid == 0xFF) {
        aid = 4;
    }
    if (aid == 4) {
        netReport(base + 0x1B78);
        return false;
    }
    muWifiAIDInfo* parent;
    aid = Network::getParentAID();
    if (aid == 0xFF) {
        parent = NULL;
    } else {
        parent = &self->m_aidInfos[aid];
    }
    if (parent == NULL) {
        netReport(base + 0x1B90);
        return false;
    }
    self->unkFCC_b24 = 1;
    netReport(base + 0x1BB0);
    aid = Network::getMyAID();
    if (aid == 0xFF) {
        aid = 4;
    }
    reinterpret_cast<u8*>(&self->m_aidInfos[aid])[0x56] |= 1;
    fn_800D0AE0(self);
    fn_80145B98(lbl_805A03A8, 0xFE);
    return true;
}

bool muWifiInterfaceTask::isCancelApprovalCalled(u8* aid, int* player) {
    muWifiAIDInfo* parent;
    u8 parentAID = Network::getParentAID();
    if (parentAID == 0xFF) {
        parent = NULL;
    } else {
        parent = &m_aidInfos[parentAID];
    }
    if (parent == NULL) {
        return true;
    }
    u8 myAID = Network::getMyAID();
    if (myAID == 0xFF) {
        myAID = 4;
    }
    u8* self = reinterpret_cast<u8*>(this);
    u8* mine;
    mine = self + myAID * 0x218;
    if (mine[0xD2] == 0xFF) {
        return false;
    }
    u8* p = reinterpret_cast<u8*>(parent);
    u8 a = p[0x6C];
    u8 b = p[0x6D];
    u8 cur;
    u8 c = p[0x6E];
    if (a == 0xFF || ((cur = self[0xFCD]), cur != a) || self[0xFCE] != b) {
        if (*reinterpret_cast<s32*>(mine + 0xCC) != 0) {
            *reinterpret_cast<s32*>(mine + 0xCC) = 0;
            mine[0xD0] = 0xFF;
            mine[0xD1] = 0;
            mine[0xD2] = 0;
            myAID = Network::getMyAID();
            if (myAID == 0xFF) {
                myAID = 4;
            }
            mine = reinterpret_cast<u8*>(this) + myAID * 0x218;
            reinterpret_cast<s8*>(mine)[0xC6] &= ~1;
            fn_800D0AE0(this);
            fn_80145B98(lbl_805A03A8, 0xFE);
        }
        *aid = self[0xFCD];
        *player = self[0xFCE];
        self[0xFCD] = a;
        self[0xFCE] = b;
        return true;
    }
    if (mine[0xD0] == a && mine[0xD1] == b && mine[0xD2] == c) {
        return false;
    }
    *aid = cur;
    *player = self[0xFCE];
    self[0xFCD] = a;
    self[0xFCE] = b;
    return true;
}

extern const char lbl_80457954[];
extern const char lbl_80457978[];

extern "C" void fn_800CA498(muWifiInterfaceTask* self, int playerAreaNo, u8 charKind, int color) {
    if (playerAreaNo < 0 || playerAreaNo >= 4) {
        netReport(lbl_80457954, playerAreaNo);
        return;
    }
    u8 myAid = Network::getMyAID();
    if (myAid == 0xFF) {
        myAid = 4;
    }
    muWifiPlayerArea* area = &self->m_playerAreas[playerAreaNo];
    if (area->m_aid != myAid) {
        myAid = Network::getMyAID();
        if (myAid == 0xFF) {
            myAid = 4;
        }
        netReport(lbl_80457978, myAid, playerAreaNo, area->m_aid);
        return;
    }
    if (area->unk5_b7) {
        return;
    }
    int local = area->m_localPlayer;
    myAid = Network::getMyAID();
    if (myAid == 0xFF) {
        myAid = 4;
    }
    u8* infoPtr = reinterpret_cast<u8*>(&self->m_aidInfos[myAid]);
    *(infoPtr + local * 8 + 0x3A) = charKind;
    if (color >= 0) {
        *(infoPtr + local * 8 + 0x3B) = color;
    }
    reinterpret_cast<u8*>(self)[0xFCA] |= 2;
    myAid = Network::getMyAID();
    if (myAid == 0xFF) {
        myAid = 4;
    }
    reinterpret_cast<u8*>(&self->m_aidInfos[myAid])[0x56] |= 1;
    fn_800D0AE0(self);
    fn_80145B98(lbl_805A03A8, 0xFE);
}

extern "C" u64 fn_800D9190(muWifiInterfaceTask* self) {
    char* base = lbl_80457158;
    u64 mask2 = ~0ULL;
    u64 mask1 = ~0ULL;
    netReport(base + 0x27F0);
    for (u8 aid = 0; aid < 4; aid++) {
        bool live;
        if (aid >= 4) {
            live = false;
        } else {
            live = self->getSafeParentAIDInfo()->unk68[aid] == 1;
        }
        if (live) {
            muWifiAIDInfo* info = &self->m_aidInfos[aid];
            u64 a = *reinterpret_cast<u64*>(&info->unkC[0x1C]);
            netReport(base + 0x2808, aid, a);
            mask1 &= a;
            mask2 &= info->unk30;
        }
    }
    netReport(base + 0x2818, mask1);
    u8 myAid = Network::getMyAID();
    if (myAid == 0xFF) {
        myAid = 4;
    }
    *reinterpret_cast<u64*>(reinterpret_cast<u8*>(&self->m_aidInfos[myAid]) + 0x118) = mask2;
    return mask1;
}

extern const char lbl_8045803C[];

extern "C" void fn_800CCCE8(muWifiInterfaceTask* self) {
    if (!NtBase::isParent()) {
        return;
    }
    muWifiAIDInfo* parent;
    u8 parentAid = Network::getParentAID();
    if (parentAid == 0xFF) {
        parent = NULL;
    } else {
        parent = &self->m_aidInfos[parentAid];
    }
    parent->unk78_b4 = 1;
    u8 myAid = Network::getMyAID();
    if (myAid == 0xFF) {
        myAid = 4;
    }
    reinterpret_cast<FlagByte*>(reinterpret_cast<u8*>(&self->m_aidInfos[myAid]) + 0x56)->unk0_b0 = 0;
    fn_800D0AE0(self);
    fn_80145B98(lbl_805A03A8, 0xFE);
    union {
        u8 u;
        bool b;
    } liveBitmap;
    liveBitmap.u = self->getGlobalLiveAIDBitmap();
    u8 pAid = Network::getParentAID();
    netReport(lbl_8045803C, pAid, liveBitmap.u);
    lbl_805A0434->requestSuspendMatching(true, liveBitmap.b);
}

extern s32 g_NtMatchingStatus;
static inline s32 isNtMatchingConnecting() {
    s32 ret = 1;
    if (g_NtMatchingStatus != 7 && g_NtMatchingStatus > 8) {
        ret = 0;
    }
    return ret;
}
extern const char lbl_80457FEC[];

extern "C" int fn_800CCA9C(muWifiInterfaceTask* self, int* errorIndex, int* errorCode) {
    if (errorCode != NULL) {
        *errorCode = 0;
    }
    if (errorIndex != NULL) {
        *errorIndex = 0;
    }
    if (gUnk805a03d8 == 0) {
        return 0;
    }
    if (lbl_805A03F0 != 0) {
        if (errorCode != NULL) {
            *errorCode = lbl_805A03F0;
        }
        if (errorIndex != NULL) {
            *errorIndex = self->exchangeDWCErrorCode(*errorCode);
        }
        return 3;
    }
    if (self->unkFCC_b24 == 6) {
        NtBase* base = reinterpret_cast<NtBase*>(g_Network.disconnectAll(false));
        self->m_appNetworkError[0] = 0;
        self->m_appNetworkError[1] = 0;
        base->clearAppErrorStatus();
        return 7;
    }
    if (self->unkFCC_b24 == 7) {
        NtBase* base = reinterpret_cast<NtBase*>(g_Network.disconnectAll(false));
        self->m_appNetworkError[0] = 0;
        self->m_appNetworkError[1] = 0;
        base->clearAppErrorStatus();
        return 6;
    }
    if (self->unkFCC_b24 == 5) {
        NtBase* base = reinterpret_cast<NtBase*>(g_Network.disconnectAll(false));
        self->m_appNetworkError[0] = 0;
        self->m_appNetworkError[1] = 0;
        base->clearAppErrorStatus();
        return 6;
    }
    if (self->unkFCC_b24 != 4 && !self->isEqualServerGameMode()) {
        netReport(lbl_80457FEC, self->unkFCC_b24);
        NtBase* base = reinterpret_cast<NtBase*>(g_Network.disconnectAll(false));
        self->m_appNetworkError[0] = 0;
        self->m_appNetworkError[1] = 0;
        base->clearAppErrorStatus();
        return 6;
    }
    s32 connecting = isNtMatchingConnecting();
    s32 res = 2;
    if (connecting) {
        res = 1;
    }
    return res;
}

static inline muWifiAIDInfo* getParentOrMyAIDInfo(muWifiInterfaceTask* self) {
    muWifiAIDInfo* p;
    u8 pAid = Network::getParentAID();
    if (pAid == 0xFF) {
        p = NULL;
    } else {
        p = &self->m_aidInfos[pAid];
    }
    if (p == NULL) {
        u8 myAid = Network::getMyAID();
        if (myAid == 0xFF) {
            myAid = 4;
        }
        p = &self->m_aidInfos[myAid];
    }
    return p;
}

static inline u8 getGameMasterAID(muWifiInterfaceTask* self) {
    muWifiAIDInfo* p = getParentOrMyAIDInfo(self);
    u8 cand = p->unk79Data;
    bool ok;
    if (cand >= 4) {
        ok = false;
    } else {
        ok = self->getSafeParentAIDInfo()->unk68[cand] == 1;
    }
    if (ok) {
        return p->unk79Data;
    }
    return 0xFF;
}

static inline bool isMyGameMasterHelper(muWifiInterfaceTask* self) {
    u8 master = getGameMasterAID(self);
    u8 myAid = Network::getMyAID();
    if (myAid == 0xFF) {
        myAid = 4;
    }
    return master == myAid;
}

static inline bool isMyGameMaster(muWifiInterfaceTask* self) {
    return self->unkFCA_b5_bool || isMyGameMasterHelper(self);
}

static inline bool isPlayerSlotLive(muWifiInterfaceTask* self, u8 aid, int localPlayer) {
    muWifiAIDInfo* safeParent = self->getSafeParentAIDInfo();
    if (safeParent->unk68[aid] != 1) {
        return false;
    }
    return safeParent->unk84[aid][localPlayer].unk0_b24 == 1;
}

extern "C" u8 fn_800C9F14(muWifiInterfaceTask* self, int playerAreaNo) {
    u8 aid = self->m_playerAreas[playerAreaNo].m_aid;
    int localPlayer = self->m_playerAreas[playerAreaNo].m_localPlayer;
    if (isMyGameMaster(self) && self->m_playerAreas[playerAreaNo].unk5_b7) {
        return 0;
    }
    if (aid == 4) {
        return 0;
    }
    if (aid > 4) {
        return 0;
    }
    if (!isPlayerSlotLive(self, aid, localPlayer)) {
        return 0;
    }
    return self->m_aidInfos[aid].unk55;
}

extern "C" void fn_800CF770(muWifiInterfaceTask* self, u8 aid) {
    muWifiAIDInfo* info = &self->m_aidInfos[aid];
    memset(info, 0, sizeof(muWifiAIDInfo));
    info->unk5C = 0;
    info->unk60[0] = 0xFF;
    info->unk60[1] = 0;
    info->unk60[2] = 0;
    for (int i = 0; i < 4; i++) {
        info->unk6C[i][0] = 0xFF;
        info->unk6C[i][1] = 0;
        info->unk6C[i][2] = 0;
    }
    info->unk0Data[0] = 0;
    self->unkFD2 = 0;
    info->unk1D8Data[1] = 0;
    info->unk1D8Data[0] = 0;
    memset(info->unk1E0, 0, 0xA);
    memset(info->unk1EA, 0, 0x1E);
    memset(info->unk208, 0x78, 3);
    memset(info->m_shortComment, 0, 0xA0);
    info->unk0Data[1] = 0;
    info->unk10 = 0;
    for (int i = 0; i < 3; i++) {
        muWifiAIDInfo::UnkPlayerSlot* slot = &info->unk38Slots[i];
        slot->unk0_b24 = 0;
        slot->unk1 = 0;
        slot->unk2 = 0x3E;
        slot->unk3 = 0;
        slot->m_teamColor = 0;
        slot->unk6 = 0;
    }
    info->unk52 = 0xFF;
    info->unk55 = 0;
    info->unk56_b6 = 0;
    info->unk56_b2_2 = 0;
    info->unk56_b5 = 0;
    info->unk57_b6 = 0;
    info->unk58_b4 = 0;
    info->unk58_b0 = 0;
    info->unk59_b4 = 0;
    info->unk5A = 0;
    info->unk6 = 0;
    info->unk56_b7 = 0;
    info->unk54 = lbl_805A0434->calcWinningPercentage();
    info->unk78_b7 = 0;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 3; j++) {
            info->unk84[i][j].unk0_b24 = 0;
            info->unk84[i][j].unk1 = 0;
            info->unk84[i][j].unk2 = 0x3E;
            info->unk84[i][j].unk3 = 0;
            info->unk84[i][j].m_teamColor = 0;
            info->unk84[i][j].unk6 = 0;
        }
    }
    info->unk64_b2 = 0;
    info->unk65_b1 = 0;
    info->unk66 = 2;
    info->unk67 = 1;
    info->unk7D_b2_6 = 0;
    info->unk7E_b1 = 0;
    info->unk7F = 2;
    info->unk80 = 1;
}

extern "C" bool fn_800D051C(muWifiInterfaceTask* self, u32 aid, int localPlayer);
extern "C" bool fn_800D0908(muWifiInterfaceTask* self, u32 aid, int localPlayer);
extern const char lbl_804582C0[];
extern const char lbl_804582EC[];

extern "C" void fn_800D0398(muWifiInterfaceTask* self) {
    fn_800D0AE0(self);
    u8 parentAid = Network::getParentAID();
    muWifiAIDInfo* parent = parentAid == 0xFF ? NULL : &self->m_aidInfos[parentAid];
    if (parent == NULL) {
        return;
    }
    if (!((self->unkFC9 >> 7) & 1) && self->unkFCC_b24 != 4) {
        return;
    }
    u8 liveCount = 0;
    for (u32 aid = 0; aid < 4; aid++) {
        for (int j = 0; j < 3; j++) {
            s32 status = parent->unk84[(u8)aid][j].unk0_b24;
            if (status == 1) {
                liveCount++;
            }
            if (status <= 1) {
                u8 oldStatus = self->unkFE3[(u8)aid][j];
                if (status != oldStatus) {
                    netReport(lbl_804582C0, (u8)aid, j, oldStatus, status);
                    self->unkFE3[(u8)aid][j] = status;
                    if (status == 1) {
                        fn_800D051C(self, (u8)aid, j);
                    } else {
                        fn_800D0908(self, (u8)aid, j);
                    }
                    if (j == 0) {
                        self->unkFCA_b7 = 1;
                    }
                }
            }
        }
    }
    if (self->unkFD5 != liveCount) {
        netReport(lbl_804582EC, self->unkFD5, liveCount);
        self->unkFD5 = liveCount;
        self->unkFCA_b2 = 1;
        self->unkFCA_b0 = 0;
    }
}

extern "C" int fn_800C95C4(muWifiInterfaceTask* self, int count, int* kinds) {
    char* base = lbl_80457158;
    if (count <= 2) {
        int r = (s32)(count * lbl_805A0420.randf());
        netReport(base + 0x58C, r);
        return r;
    }
    u8 matches[4];
    memset(matches, 0, sizeof(matches));
    for (int i = 0; i < count; i++) {
        matches[i] = 0;
        for (int j = 0; j < count; j++) {
            if (kinds[i] == kinds[j]) {
                matches[i]++;
            }
        }
    }
    if (count == 3) {
        netReport(base + 0x5A8, kinds[0], kinds[1], kinds[2], matches[0], matches[1], matches[2]);
    } else {
        netReport(base + 0x5D8, kinds[0], kinds[1], kinds[2], kinds[3],
                  matches[0], matches[1], matches[2], matches[3]);
    }
    if (matches[0] == 1 && matches[1] == 1) {
        if (count == 3) {
            netReport(base + 0x60C);
            return (s32)(count * lbl_805A0420.randf());
        }
        if (matches[2] == 1) {
            netReport(base + 0x638);
            return (s32)(count * lbl_805A0420.randf());
        }
    }
    if (matches[0] == count) {
        netReport(base + 0x668);
        return (s32)(count * lbl_805A0420.randf());
    }
    if (matches[0] == 2 && matches[1] == 2 && matches[2] == 2 && matches[3] == 2) {
        netReport(base + 0x6A0);
        return (s32)(count * lbl_805A0420.randf());
    }
    int maj = count - 1;
    if (matches[0] == maj || matches[1] == maj || matches[2] == maj || matches[3] == maj) {
        netReport(base + 0x6C8);
        int pick = (s32)(maj * lbl_805A0420.randf());
        int i;
        for (i = 0; i < count; i++) {
            if (matches[i] == maj) {
                pick--;
                if (pick < 0) {
                    break;
                }
            }
        }
        if (i >= count) {
            netReport(base + 0x6FC);
            i = 0;
        }
        return i;
    }
    if (count == 3) {
        netReport(base + 0x71C);
        return (s32)(count * lbl_805A0420.randf());
    }
    if (matches[0] == 2 || matches[1] == 2 || matches[2] == 2 || matches[3] == 2) {
        netReport(base + 0x744);
        int pick = (s32)(2.0f * lbl_805A0420.randf());
        int i;
        for (i = 0; i < count; i++) {
            if (matches[i] == 2) {
                pick--;
                if (pick < 0) {
                    break;
                }
            }
        }
        if (i >= count) {
            netReport(base + 0x76C);
            i = 0;
        }
        return i;
    }
    netReport(base + 0x78C);
    return (s32)(count * lbl_805A0420.randf());
}

extern "C" bool fn_800D4EF0(muWifiInterfaceTask* self, wchar_t* outName, u8* outAid, u32* outLocal) {
    if (!((self->unkFC9 >> 3) & 1)) {
        return false;
    }
    u8 pAid = Network::getParentAID();
    muWifiAIDInfo* parent = (pAid == 0xFF) ? NULL : &self->m_aidInfos[pAid];
    if (parent == NULL) {
        return false;
    }
    u8 myAid = Network::getMyAID();
    if (myAid == 0xFF) {
        myAid = 4;
    }
    muWifiAIDInfo* myInfo = &self->m_aidInfos[myAid];
    if (myInfo->unk38Slots[0].unk0_b24 != 1) {
        return false;
    }
    u8 aid = parent->unk6C[0][0];
    u8 slot = parent->unk6C[0][1];
    u8 unk2 = parent->unk6C[0][2];
    if (aid == 0xFF) {
        if (myInfo->unk5C != 0) {
            myInfo->unk5C = 0;
            myInfo->unk60[0] = 0xFF;
            myInfo->unk60[1] = 0;
            myInfo->unk60[2] = 0;
            u8 myAid2 = Network::getMyAID();
            if (myAid2 == 0xFF) {
                myAid2 = 4;
            }
            self->m_aidInfos[myAid2].unk56_b0_1 = 0;
            fn_800D0AE0(self);
            fn_80145B98(lbl_805A03A8, 0xFE);
        }
        return false;
    }
    if (self->getSafeParentAIDInfo()->unk68[aid] == 0) {
        return false;
    }
    u8 myAid2 = Network::getMyAID();
    if (myAid2 == 0xFF) {
        myAid2 = 4;
    }
    if (aid == myAid2) {
        u8 myAid3 = Network::getMyAID();
        if (myAid3 == 0xFF) {
            myAid3 = 4;
        }
        muWifiAIDInfo* myInfo3 = &self->m_aidInfos[myAid3];
        myInfo3->unk5C = 1;
        myInfo3->unk60[0] = aid;
        myInfo3->unk60[1] = slot;
        myInfo3->unk60[2] = unk2;
        return false;
    }
    if (myInfo->unk60[0] == aid && myInfo->unk60[1] == slot && myInfo->unk60[2] == unk2 && myInfo->unk5C != 0) {
        return false;
    }
    myInfo->unk60[0] = aid;
    myInfo->unk60[1] = slot;
    myInfo->unk60[2] = unk2;
    myInfo->unk5C = 0;
    u8 myAid3 = Network::getMyAID();
    if (myAid3 == 0xFF) {
        myAid3 = 4;
    }
    self->m_aidInfos[myAid3].unk56_b0_1 = 0;
    fn_800D0AE0(self);
    fn_80145B98(lbl_805A03A8, 0xFE);
    if (outAid != NULL) {
        *outAid = aid;
    }
    if (outLocal != NULL) {
        *outLocal = slot;
    }
    if (aid != 4 && (!(g_NtAIDBitmap & (1 << aid)) || !((self->unkFC9 >> 7) & 1))) {
        *outName = 0;
    } else {
        int count = 5;
        const u8* source = self->m_aidInfos[aid].unk1E0;
        u8* destination = (u8*)outName;
        memset(outName, 0, 12);
        while (--count >= 0) {
            int character = source[0];
            destination[0] = character;
            character |= source[1];
            destination[1] = source[1];
            source += 2;
            destination += 2;
            if (character == 0) { break; }
        }
        netReport(lbl_80458808, aid);
    }
    if (*outName == 0) {
        return false;
    }
    return true;
}

extern "C" void fn_800C9430(muWifiInterfaceTask* self, int arg1) {
    char* base = lbl_80457158;
    if (arg1 != 0 && self->unkFD5 != 4) {
        return;
    }
    u8 pAid = Network::getParentAID();
    muWifiAIDInfo* parent = (pAid == 0xFF) ? NULL : &self->m_aidInfos[pAid];
    u8 counts[3];
    memset(counts, 0, sizeof(counts));
    int numTeams = 0;
    bool ok = true;
    for (int i = 0; i < 4; i++) {
        if (parent->unkE4[i].unk0 != 3) {
            counts[parent->unkE4[i].unk5]++;
        }
    }
    for (int i = 0; i < 3; i++) {
        if (counts[i] != 0) {
            numTeams++;
        }
    }
    if (numTeams < 2) {
        ok = false;
    }
    u8 t0 = parent->unkE4[0].unk5;
    u8 t1 = parent->unkE4[1].unk5;
    const char* fmt = base + 0x53C;
    u8 t2 = parent->unkE4[2].unk5;
    u8 t3 = parent->unkE4[3].unk5;
    const char* okStr = base + 0x580;
    if (ok) {
        okStr = base + 0x574;
    }
    netReport(fmt, t0, t1, t2, t3, okStr);
    if (!ok) {
        self->unk1000[1].unk0 = 0;
        for (int i = 0; i < 4; i++) {
            parent->unkE4[i].unk5 = 0;
        }
    }
}

// TODO: clean up, give variables real names
namespace jj_800D2AD0 {
struct FriendInfo;
extern "C" FriendInfo* getInstance__12ntFriendInfoFv();
extern "C" void setDirtyFlag__12ntFriendInfoFb(void*, int);
extern "C" u8 getMyAID__7NetworkFv();
struct Copy160 { u8 bytes[160]; };
struct FriendData { u8 pad[0x450]; u8 names[4][40]; };
struct FriendInfo { FriendData* data; };
// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
extern "C" void fn_800D2AD0(u8* self, const u8* src, int index) {
    u8* dst = getInstance__12ntFriendInfoFv()->data->names[index];
    int count = 20;
    memset(dst, 0, 40);
    while (--count >= 0) {
        u32 value = (dst[0] = src[0]) | (dst[1] = src[1]);
        src += 2;
        dst += 2;
        if (value == 0) break;
    }
    setDirtyFlag__12ntFriendInfoFb(getInstance__12ntFriendInfoFv(), 1);
    u8 slot = getMyAID__7NetworkFv();
    if (slot == 255) slot = 4;
    *(Copy160*)(self + slot * 0x218 + 0x1A8) = *(Copy160*)(getInstance__12ntFriendInfoFv()->data->names);
}
}

// TODO: clean up, give variables real names
namespace jj_800D5A7C {
extern "C" u8 getMyAID__7NetworkFv();
extern "C" int isParent__6NtBaseFv();
extern "C" u8 getParentAID__7NetworkFv();
extern "C" void disconnectAll__7NetworkFb(void*, int);
extern "C" void netReport__FPCce(const char*, ...);
extern "C" char g_Network[];
extern "C" char lbl_80457158[];
struct FccWord { u32 top : 8; u32 rest : 24; };
struct Entry { char pad[0x218]; };
struct Parent { char pad[0x70]; Entry entries[5]; };
// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
static inline s32 getId(char* ent) {
    u32 w = *(u32*)(ent + 0x78);
    return (s32)((w << 24) | ((w >> 8) & 0x800000)) >> 24;
}
// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
extern "C" void fn_800D5A7C(char* self) {
    char* base = lbl_80457158;
    char* ent;
    u8 idx;
    u8 local;
    u8 raw;
    s32 st;
    if ((*(s32*)(self + 0xFCC) >> 24) != 1) return;
    if (isParent__6NtBaseFv() != 0) return;
    idx = getParentAID__7NetworkFv();
    if (idx == 0xFF) ent = 0;
    else ent = (char*)&((Parent*)self)->entries[idx];
    if (ent == 0) return;
    if (!((ent[0x210] >> 7) & 1)) return;
    s32 id = getId(ent);
    if (id != *(s32*)(self + 0x6C)) {
        netReport__FPCce(base + 0x1BE0);
        netReport__FPCce(base + 0x1C24, getId(ent), *(s32*)(self + 0x6C));
        disconnectAll__7NetworkFb(g_Network, 1);
        return;
    }
    local = getMyAID__7NetworkFv();
    if (local == 0xFF) local = 4;
    idx = getParentAID__7NetworkFv();
    if (idx == 0xFF) {
        u8 alt = getMyAID__7NetworkFv();
        if (alt == 0xFF) alt = 4;
        ent = self + alt * 0x218 + 0x70;
    } else {
        ent = (char*)&((Parent*)self)->entries[idx];
        if (!(((u8)ent[0x78] >> 7) & 1)) {
            u8 alt = getMyAID__7NetworkFv();
            if (alt == 0xFF) alt = 4;
            ent = self + alt * 0x218 + 0x70;
        }
    }
    raw = (ent + local)[0x68];
    st = raw;
    if (st == 1) {
        ((FccWord*)(self + 0xFCC))->top = 4;
        netReport__FPCce(base + 0x1D88, st);
        return;
    }
    if (st == 4) {
        netReport__FPCce(base + 0x1DC0, st);
        disconnectAll__7NetworkFb(g_Network, 1);
        return;
    }
    netReport__FPCce(base + 0x1DF8, st);
}
}

namespace jj_800D7C0C {
extern "C" u8 getParentAID__7NetworkFv();
extern "C" u8 getMyAID__7NetworkFv();

struct Entry {
    u8 pad0[0x68];
    u8 states[4];
    u8 pad1[0xC];
    u8 active : 1;
    u8 flags : 7;
    u8 player;
    u8 pad2[0x218 - 0x7A];
};

struct Parent {
    u8 pad[0x70];
    Entry entries[5];
};

// TODO: clean up, give variables real names
inline u8 localIdx() {
    u8 l = getMyAID__7NetworkFv();
    if (l == 0xFF)
        l = 4;
    return l;
}

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
extern "C" s32 fn_800D7C0C(void* self, s32 slot, s32 flag) {
    Parent* parent = (Parent*)self;
    Entry* e;
    u8* q;
    s32 cond = (*((u8*)self + 0xFCA) >> 5) & 1;
    u8 player;

    if (cond == 0) {
        u8 idx = getParentAID__7NetworkFv();
        if (idx == 0xFF)
            e = 0;
        else
            e = &parent->entries[idx];

        if (e == 0)
            e = &parent->entries[localIdx()];

        player = e->player;
        s32 v;
        if (player >= 4)
            v = 0;
        else {
            u8 s = getParentAID__7NetworkFv();
            Entry* t;
            if (s == 0xFF)
                t = &parent->entries[localIdx()];
            else {
                t = &parent->entries[s];
                if (!t->active)
                    t = &parent->entries[localIdx()];
            }
            v = (t->states[player] - 1) == 0;
        }

        u8 pick = v ? e->player : 0xFF;
        cond = (pick == localIdx());
    }

    if (!cond)
        return 0;

    int off;
    u8* p;
    if (flag != 0) {
        off = slot * 8;
        p = (u8*)self + off;
        q = p + 0x4C;
        if (p[0x4C] != 0xFF)
            return 0;
    } else {
        u8 local = localIdx();
        off = slot * 8;
        p = (u8*)self + off;
        q = p + 0x4C;
        if (p[0x4C] != local || !((p[0x51] >> 7) & 1))
            return 0;
    }

    ((u8*)self + off)[0x4C] = 0xFF;
    ((u8*)self + off)[0x4D] = 0;
    *(u32*)((u32)self + off + 0x50) &= 0xFFFFFF;
    ((u8*)self + off)[0x4E] = 0;
    ((u8*)self + off)[0x4F] = 0;
    ((u8*)self + off)[0x51] =
        (u8)((((u8*)self + off)[0x51] & ~0x80) | ((flag << 7) & 0x80));

    if (flag != 0)
        *q = localIdx();

    return 1;
}
}

namespace jj_800CA18C {
typedef unsigned char u8;
typedef signed int s32;

extern "C" u8 getParentAID__7NetworkFv();
extern "C" u8 getMyAID__7NetworkFv();

struct Entry {
    u8 pad0[0x68];
    u8 states[4];
    u8 pad1[0xC];
    u8 active : 1;
    u8 flags : 7;
    u8 unk79;
    u8 pad2[0x218 - 0x7A];

    bool isActive() const { return active != 0; }
};

struct Parent {
    u8 pad[0x70];
    Entry entries[5];
};

struct EntryView {
    u8 pad[0x70];
    u8 data[0x1A8];

    u8* getData() { return data; }
};

// TODO: clean up, give variables real names
inline u8 localIdx() {
    u8 l = getMyAID__7NetworkFv();
    if (l == 0xFF)
        l = 4;
    return l;
}

inline Entry* getLocal(void* self) {
    return (Entry*)((unsigned int)self + localIdx() * 0x218 + 0x70);
}

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
inline u8* getSelectedOrNull(u8* self) {
    unsigned int idx = getParentAID__7NetworkFv();
    if (idx == 0xFF)
        return 0;
    return (u8*)((unsigned int)self + idx * 0x218 + 0x70);
}

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
inline Entry* getSelectedA(u8* self) {
    u8 index = getParentAID__7NetworkFv();
    if (index == 0xFF)
        return getLocal(self);

    Entry* entry = (Entry*)((unsigned int)self + index * 0x218 + 0x70);
    u8 active = entry->active;
    if (active == 0)
        return getLocal(self);
    return entry;
}

// TODO: clean up, give variables real names
inline u8* getSelected(u8* self) {
    u8 idx = getParentAID__7NetworkFv();
    if (idx == 0xFF)
        return (u8*)getLocal(self);

    u8* p = self + idx * 0x218;
    u8* entry = p + 0x70;
    if (!((p[0xE8] >> 7) & 1))
        return (u8*)getLocal(self);
    return entry;
}

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
extern "C" int fn_800CA18C(void* self) {
    u8 r31;
    u8* e;
    int sub;
    u8 player;
    u8* slot;
    u8* flag;
    int i;
    int count;
    u8* base = (u8*)self;

    flag = base + 0x51;
    slot = base;
    count = 0;
    i = 0;

    do {
        int isLocal;
        if (i < 0 || i >= 4) {
            isLocal = 0;
        } else {
            u8 idx = localIdx();
            isLocal = 0;
            if (slot[0x4C] == idx && !((*flag >> 7) & 1))
                isLocal = 1;
        }

        if (isLocal) {
            if (!((*flag >> 7) & 1))
                count++;
        } else {
            player = slot[0x4C];
            sub = slot[0x4D];
            int cond = (base[0xFCA] >> 5) & 1;

            if (cond == 0) {
                e = getSelectedOrNull(base);

                if (e == 0)
                    e = (u8*)getLocal(base);

                r31 = e[0x79];
                int v;
                if (r31 >= 4) {
                    v = 0;
                } else {
                    Entry* t = getSelectedA(base);
                    v = (t->states[r31] == 1);
                }

                u8 pick = v ? e[0x79] : 0xFF;
                cond = (pick == localIdx());
            }

            u8 result;
            if (cond != 0 && ((*flag >> 7) & 1)) {
                result = 0;
            } else if (player == 4) {
                result = 0;
            } else if (player > 4) {
                result = 0;
            } else {
                u8* g = getSelected(base);
                int v2;
                if ((g + player)[0x68] != 1) {
                    v2 = 0;
                } else {
                    s32 w = *(s32*)(g + 0x84 + player * 0x18 + sub * 8);
                    v2 = ((w >> 24) == 1);
                }

                if (v2)
                    result = (base + player * 0x218)[0xC5];
                else
                    result = 0;
            }

            if (result)
                count++;
        }

        i++;
        slot += 8;
        flag += 8;
    } while (i < 4);

    return count;
}
}

// TODO: clean up, give variables real names
namespace jj_800CFEB8 {
struct CopyW_0x4E { u32 w[0x4E]; };
struct CopyB_0xA0 { u8  b[0xA0]; };
struct CopyW_0x0E { u32 w[0x0E]; };

struct Slot {
    u8 pad[0x4C];
    u8 player;  /* 0x4C */
    u8 index;   /* 0x4D */
    u8 pad4E;   /* 0x4E */
    u8 flag4F;  /* 0x4F */
};

struct Flag {
    u32 hi : 8; /* 0x50 */
    u32 lo : 24;
};

struct Entry {
    u8 pad[0xC6];
    u8 bit80 : 1;
    u8 padbits : 6;
    u8 bit0 : 1;
    u8 padbit2 : 1;
    u8 bit40 : 1;
    u8 padbit3 : 6;
    u8 pad2[0x218 - 0xC8];
};

extern "C" u8 getMyAID__7NetworkFv(void);
extern "C" u8 getParentAID__7NetworkFv(void);
extern "C" void netReport__FPCce(const char*, ...);
extern "C" void netMinReport__FPCce(const char*, ...);
extern "C" void setErrorStatus__10NtMatchingFl(int);
extern "C" void fn_800CF770(void*, u8);
extern "C" void** getInstance__12ntFriendInfoFv(void);
extern "C" int isPermitWatching__9nteGlobalFv(void);
extern "C" void fn_800D0398(void*);
extern "C" void fn_800D0AE0(void*, void*);
extern "C" void fn_80145B98(int, int);

extern "C" char lbl_80457158[];
extern "C" char g_Network[];
extern "C" int lbl_805A03A8;
extern "C" int lbl_805A0434;

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
extern "C" void fn_800CFEB8(u8* self) {
    u8* dst;
    u8* src;
    char* base = lbl_80457158;

    if (self[0xFD4] != 4) {
        u8 a = getMyAID__7NetworkFv();
        if (a == 0xFF)
            a = 4;
        if (self[0xFD4] != a) {
            u8 b = getMyAID__7NetworkFv();
            if (b == 0xFF)
                b = 4;
            if (b == 4) {
                u8 c = getMyAID__7NetworkFv();
                u8 d = c;
                if (c == 0xFF)
                    d = 4;
                netReport__FPCce(base + 0x10E4, self[0xFD4], d);
            } else {
                u8 c = getMyAID__7NetworkFv();
                u8 d = c;
                if (c == 0xFF)
                    d = 4;
                netReport__FPCce(base + 0x111C, self[0xFD4], d);
            }
            u8 e = getMyAID__7NetworkFv();
            u8 f = e;
            if (e == 0xFF)
                f = 4;
            netMinReport__FPCce(base + 0x1150, self[0xFD4], f);
            setErrorStatus__10NtMatchingFl(0xD);
        }
    } else {
        src = self + self[0xFD4] * 0x218;
        u8 loc = getMyAID__7NetworkFv();
        if (loc == 0xFF)
            loc = 4;
        dst = self + loc * 0x218;

        *(CopyW_0x4E*)(dst + 0x70) = *(CopyW_0x4E*)(src + 0x70);
        *(CopyB_0xA0*)(dst + 0x1A8) = *(CopyB_0xA0*)(src + 0x1A8);
        *(CopyW_0x0E*)(dst + 0x248) = *(CopyW_0x0E*)(src + 0x248);
        dst[0x280] = src[0x280];
        dst[0x281] = src[0x281];
        fn_800CF770(self, self[0xFD4]);

        Slot* slot = (Slot*)self;
        for (s32 i = 0; i < 4; i++) {
            if (self[0xFD4] == slot->player) {
                u8 l = getMyAID__7NetworkFv();
                if (l == 0xFF)
                    l = 4;
                slot->player = l;
            }
            slot = (Slot*)((u8*)slot + 8);
        }

        u8 sel = getMyAID__7NetworkFv();
        if (sel == 0xFF)
            sel = 4;
        char* fr = *(char**)getInstance__12ntFriendInfoFv();
        *(CopyB_0xA0*)(self + sel * 0x218 + 0x1A8) = *(CopyB_0xA0*)(fr + 0x450);

        void* net = *(void**)(g_Network + 0x30);
        u64 value;
        if (net != 0) {
            value = *(u64*)((char*)net + 0x3440);
        } else {
            value = 0;
        }
        *(u64*)(dst + 0x80) = value;

        s32 ret = isPermitWatching__9nteGlobalFv();
        ((Entry*)dst)->bit80 = ret;

        u8 t = getMyAID__7NetworkFv();
        if (t == 0xFF)
            t = 4;

        s32 off;
        Slot* s27;
        Flag* f26;
        s32 off18;
        s32 cnt = 0;
        if (t != 4) {
            s27 = (Slot*)self;
            f26 = (Flag*)(self + 0x50);
            off18 = t * 0x18;
            s32 k = 0;
            off = 0;
            do {
                u8* e;
                u8 g = getParentAID__7NetworkFv();
                if (g == 0xFF) {
                    u8 l = getMyAID__7NetworkFv();
                    if (l == 0xFF)
                        l = 4;
                    e = (u8*)((u32)self + l * 0x218 + 0x70);
                } else {
                    u8* p = self + g * 0x218;
                    e = p + 0x70;
                    if (!((p[0xE8] >> 7) & 1)) {
                        u8 l = getMyAID__7NetworkFv();
                        if (l == 0xFF)
                            l = 4;
                        e = (u8*)((u32)self + l * 0x218 + 0x70);
                    }
                }

                s32 ok;
                if (e[t + 0x68] != 1) {
                    ok = 0;
                } else {
                    s32 w = *(s32*)(off + (u32)(e + off18) + 0x84);
                    ok = ((w >> 24) == 1);
                }

                if (ok != 0) {
                    s27->player = t;
                    s27->index = cnt;
                    cnt = cnt + 1;
                    f26->hi = 1;
                    f26 = (Flag*)((u8*)f26 + 8);
                    s27->flag4F = 0;
                    s27 = (Slot*)((u8*)s27 + 8);
                }
                k += 1;
                off += 8;
            } while (k < 3);
        }

        u8 n = getMyAID__7NetworkFv();
        if (n == 0xFF)
            n = 4;
        Entry* rec = (Entry*)(self + n * 0x218);
        u32 old = rec->bit40;
        u32 enabled = *(s32*)((char*)lbl_805A0434 + 0x3408) < 0x40;
        rec->bit40 = enabled;
        if (old != enabled) {
            u8 m = getMyAID__7NetworkFv();
            if (m == 0xFF)
                m = 4;
            u8* rec2 = self + m * 0x218;
            ((Entry*)rec2)->bit0 = 0;
            fn_800D0AE0(self, rec2);
            fn_80145B98(lbl_805A03A8, 0xFE);
        }

        fn_800D0398(self);
        u16 v1050 = *(u16*)(self + 0x1050);
        *(s16*)(self + 0xFDA) = (s16)(v1050 * 0x3C);
        netReport__FPCce(base + 0x1050, v1050);

        u8 z = getMyAID__7NetworkFv();
        if (z == 0xFF)
            z = 4;
        self[0xFD4] = z;
    }
}
}

namespace jj_800CAA60 {

extern "C" int isParent__6NtBaseFv(void);
extern "C" u8 getParentAID__7NetworkFv(void);
extern "C" u8 getMyAID__7NetworkFv(void);
extern "C" int fn_8014592C(int);
extern "C" void fn_800D0AE0(void*, void*);
extern "C" void fn_80145B98(int, int);
extern "C" void setSequenceWatch__10NtMatchingFii(int, int, int);

extern "C" int lbl_805A03A8;
extern "C" int lbl_805A0434;
extern "C" char lbl_804579AC[];
extern "C" char lbl_804579E8[];

struct Entry {
    u8 pad0[0x56];
    u8 localFlags : 7;
    u8 lowFlag : 1;
    u8 padBeforeActive[0x78 - 0x57];
    u8 active : 1;
    u8 flags : 7;
    u8 pad1[0x218 - 0x79];
};

struct Parent {
    u8 pad[0x70];
    Entry entries[5];
};

// TODO: clean up, give variables real names
inline u8* getInitial(u8* self) {
    u8 idx = getParentAID__7NetworkFv();
    if (idx == 0xFF)
        return 0;
    return (u8*)&((Parent*)self)->entries[idx];
}

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
inline u8* getSelectedForState(u8* self) {
    u8 idx = getParentAID__7NetworkFv();
    if (idx == 0xFF) {
        u8 local = getMyAID__7NetworkFv();
        if (local == 0xFF) local = 4;
        return self + local * 0x218 + 0x70;
    }
    u8* p = (u8*)((unsigned int)self + idx * 0x218 + 0x70);
    if (!((Entry*)p)->active) {
        u8 local = getMyAID__7NetworkFv();
        if (local == 0xFF) local = 4;
        return self + local * 0x218 + 0x70;
    }
    return p;
}

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
inline int countPlayers(u8* self) {
    u8 idx = getParentAID__7NetworkFv();
    s8* p;
    if (idx == 0xFF)
        p = 0;
    else
        p = (s8*)(self + idx * 0x218 + 0x70);
    int count;
    if (p == 0) {
        count = 1;
    } else {
        count = 0;
        if (p[0x68] == 1) count = 1;
        if (p[0x69] == 1) count++;
        if (p[0x6A] == 1) count++;
        if (p[0x6B] == 1) count++;
    }
    return count;
}

inline bool readyStatus(u8* self) {
    u8* p = getInitial(self);
    if (p == 0)
        return 0;
    u8 flags = p[0x78];
    if ((flags >> 7) & 1)
        return (flags >> 6) & 1;
    return 0;
}

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
extern "C" int fn_800CAA60(u8* self) {
    u8* initial;
    u8 slot;
    u8* owner;
    int sub;
    u8 player;
    u8* record;
    u8* flag;
    unsigned int i;
    int matches;
    int row;

    if (isParent__6NtBaseFv() != 0) {
        getParentAID__7NetworkFv();
        initial = getInitial(self);
        u8 idx;

        if ((self[0xFC9] >> 3) & 1) {
            if (initial[0x6C] != 0xFF)
                return 0;
            i = 0;
            do {
                u8* p = getSelectedForState(self);
                if ((u32)(p[(u8)i + 0x68] - 2) <= 1)
                    return 0;
                i++;
            } while (i < 4);
        }

        u8 countIdx = getParentAID__7NetworkFv();
        s8* countEntry;
        if (countIdx == 0xFF)
            countEntry = 0;
        else
            countEntry = (s8*)(self + countIdx * 0x218 + 0x70);
        int count;
        if (countEntry == 0) {
            count = 1;
        } else {
            count = 0;
            if (countEntry[0x68] == 1) count = 1;
            if (countEntry[0x69] == 1) count++;
            if (countEntry[0x6A] == 1) count++;
            if (countEntry[0x6B] == 1) count++;
        }
        if (count < 2)
            return 0;

        matches = 0;
        row = 0;
        record = self;
        flag = self + 0x51;
        do {
            player = record[0x4C];
            sub = record[0x4D];
            int cond = (self[0xFCA] >> 5) & 1;
            if (!cond) {
                idx = getParentAID__7NetworkFv();
                if (idx == 0xFF)
                    owner = 0;
                else
                    owner = (u8*)((unsigned int)self + idx * 0x218 + 0x70);
                if (owner == 0) {
                    u8 local = getMyAID__7NetworkFv();
                    if (local == 0xFF) local = 4;
                    owner = (u8*)((unsigned int)self + local * 0x218 + 0x70);
                }
                slot = owner[0x79];
                int valid;
                if (slot >= 4) {
                    valid = 0;
                } else {
                    u8* target;
                    idx = getParentAID__7NetworkFv();
                    if (idx == 0xFF) {
                        u8 local = getMyAID__7NetworkFv();
                        if (local == 0xFF) local = 4;
                        target = (u8*)((unsigned int)self + local * 0x218 + 0x70);
                    } else {
                        target = (u8*)((unsigned int)self + idx * 0x218 + 0x70);
                        if (!((target[0x78] >> 7) & 1)) {
                            u8 local = getMyAID__7NetworkFv();
                            if (local == 0xFF) local = 4;
                            target = (u8*)((unsigned int)self + local * 0x218 + 0x70);
                        }
                    }
                    valid = (target[slot + 0x68] == 1);
                }
                u8 pick = valid ? owner[0x79] : 0xFF;
                u8 local = getMyAID__7NetworkFv();
                if (local == 0xFF) local = 4;
                cond = (pick == local);
            }

            u8 value;
            if (cond && ((flag[0] >> 7) & 1)) {
                value = 0;
            } else if (player == 4) {
                value = 0;
            } else if (player > 4) {
                value = 0;
            } else {
                u8* target;
                idx = getParentAID__7NetworkFv();
                if (idx == 0xFF) {
                    u8 local = getMyAID__7NetworkFv();
                    if (local == 0xFF) local = 4;
                    target = (u8*)((unsigned int)self + local * 0x218 + 0x70);
                } else {
                    u8* base = self + idx * 0x218;
                    target = base + 0x70;
                    if (!((base[0xE8] >> 7) & 1)) {
                        u8 local = getMyAID__7NetworkFv();
                        if (local == 0xFF) local = 4;
                        target = (u8*)((unsigned int)self + local * 0x218 + 0x70);
                    }
                }
                int valid;
                if (target[player + 0x68] != 1) {
                    valid = 0;
                } else {
                    int word = *(int*)(target + 0x84 + player * 0x18 + sub * 8);
                    valid = ((word >> 24) == 1);
                }
                if (valid)
                    value = self[player * 0x218 + 0xC5];
                else
                    value = 0;
            }
            if ((int)value == 3)
                matches++;
            row++;
            record += 8;
            flag += 8;
        } while (row < 4);

        if (matches != self[0xFD5])
            return 0;
        int mode = *(int*)(self + 0x6C);
        if (mode == 5 && matches < 4 && *(u16*)(self + 0xFDA) != 0)
            return 0;
        if (mode == 7 && matches < 4)
            return 0;
        if (!fn_8014592C(lbl_805A03A8))
            return 0;

        if (!((initial[0x78] >> 6) & 1)) {
            initial[0x78] |= 0x40;
            idx = getMyAID__7NetworkFv();
            if (idx == 0xFF) idx = 4;
            u8* q = self + idx * 0x218;
            ((Entry*)(q + 0x70))->lowFlag = 0;
            fn_800D0AE0(self, q);
            fn_80145B98(lbl_805A03A8, 0xFE);
            netReport(lbl_804579AC, matches);
            setSequenceWatch__10NtMatchingFii(lbl_805A0434, 1, 0x3C);
        }
        return 1;
    }

    if ((*(int*)(self + 0xFCC) >> 24) != 4)
        return 0;
    int value = readyStatus(self);
    if (!((self[0xFC9] >> 5) & 1) && value != 0) {
        self[0xFC9] |= 0x20;
        netReport(lbl_804579E8);
        setSequenceWatch__10NtMatchingFii(lbl_805A0434, 1, 0x3C);
    }
    return value;
}
}

namespace jj_800CD934 {
#pragma switch_tables on


typedef unsigned char u8;

extern "C" int gUnk805a03d8;
extern "C" int lbl_805A03A8;
extern "C" char lbl_8045726C[];

extern "C" u8 getMyAID__7NetworkFv();
extern "C" int isParent__6NtBaseFv();
extern "C" u8 getParentAID__7NetworkFv();
extern "C" void netReport__FPCce(const char*, ...);
extern "C" void netMinReport__FPCce(const char*, ...);
extern "C" void fn_800D0AE0(void*, void*);
extern "C" void fn_80145B98(int, int);
extern "C" void setDirtyFlag__12ntFriendInfoFb(void*, int);

struct NetworkData {
    char pad[0x33F4];
    u8 flag;
};

struct Network {
    char pad[0x30];
    NetworkData* data;
};

extern "C" Network g_Network;

struct Flags {
    u8 rest : 7;
    u8 flag : 1;
};

struct Entry {
    u8 pad0[0x68];
    u8 states[4];
    u8 pad1[0xC];
    u8 active : 1;
    u8 flags : 7;
    u8 unk79;
    u8 pad2[2];
    unsigned int state : 5;
    unsigned int rest : 27;
    u8 pad3[0x218 - 0x80];
};

struct Parent {
    u8 pad[0x70];
    Entry entries[5];
};

// TODO: clean up, give variables real names
inline u8 localIdx() {
    u8 index = getMyAID__7NetworkFv();
    if (index == 0xFF)
        index = 4;
    return index;
}

inline Entry* getLocal(void* self) {
    return &((Parent*)self)->entries[localIdx()];
}

// TODO: clean up, give variables real names
inline Entry* getSelectedA(u8* self) {
    u8 index = getParentAID__7NetworkFv();
    if (index == 0xFF)
        return getLocal(self);
    Entry* entry = &((Parent*)self)->entries[index];
    if (!entry->active)
        return getLocal(self);
    return entry;
}

// TODO: clean up, give variables real names
inline u8* getSelected(u8* self) {
    u8 index = getParentAID__7NetworkFv();
    if (index == 0xFF)
        return (u8*)getLocal(self);
    u8* p = self + index * 0x218;
    u8* entry = p + 0x70;
    if (!((p[0xE8] >> 7) & 1))
        return (u8*)getLocal(self);
    return entry;
}

#define SET_STATUS(value)                                                    \
    do {                                                                     \
        ntFriendInfo* info = ntFriendInfo::getInstance();                     \
        (*(u8**)info)[0x577] = (value);                                      \
        g_Network.data->flag = 1;                                            \
        netReport__FPCce(lbl_8045726C, (value));                            \
        netMinReport__FPCce(lbl_8045726C, (value));                                 \
        if (isParent__6NtBaseFv() != 0) {                                           \
            u8 index = getParentAID__7NetworkFv();                                       \
            Entry* entry;                                                    \
            if (index == 0xFF)                                              \
                entry = 0;                                                   \
            else                                                             \
                entry = &((Parent*)self)->entries[index];                    \
            if (entry != 0) {                                               \
                entry->state = (value);                                     \
                u8 local = getMyAID__7NetworkFv();                                   \
                if (local == 0xFF)                                          \
                    local = 4;                                               \
                u8* p = base + local * 0x218;                               \
                ((Flags*)(p + 0xC6))->flag = 0;                             \
                fn_800D0AE0(self, p);                                       \
                fn_80145B98(lbl_805A03A8, 0xFE);                            \
            }                                                                \
        }                                                                    \
    } while (0)

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
extern "C" void fn_800CD934(void* self, u8 count) {
    u8* base = (u8*)self;

    if (gUnk805a03d8 == 4) {
        u8 selected;
        Entry* entry;
        int sub;
        u8 player;

        player = base[0x4C];
        sub = base[0x4D];
        int cond = (base[0xFCA] >> 5) & 1;

        if (cond == 0) {
            u8 index = getParentAID__7NetworkFv();
            if (index == 0xFF)
                entry = 0;
            else
                entry = &((Parent*)base)->entries[index];

            if (entry == 0)
                entry = getLocal(base);

            selected = entry->unk79;
            int valid;
            if (selected >= 4) {
                valid = 0;
            } else {
                Entry* current = getSelectedA(base);
                valid = current->states[selected] == 1;
            }

            u8 pick = valid ? entry->unk79 : 0xFF;
            cond = pick == localIdx();
        }

        if (cond != 0 && ((base[0x51] >> 7) & 1)) {
            player = 0;
        } else if (player == 4) {
            player = 0;
        } else if (player > 4) {
            player = 0;
        } else {
            u8* current = getSelected(base);
            int valid;
            if ((current + player)[0x68] != 1) {
                valid = 0;
            } else {
                s32 word = *(s32*)(current + 0x84 + player * 0x18 + sub * 8);
                valid = (word >> 24) == 1;
            }

            if (valid)
                player = (base + player * 0x218)[0xC5];
            else
                player = 0;
        }

        if (player == 0)
            player = 1;

        int players = player;

        if (base[0xFD6] != count) {
            base[0xFD6] = count;
            u8* info = *(u8**)ntFriendInfo::getInstance();
            if (count > 4)
                count = 4;
            info[0x578] = count;

            if (isParent__6NtBaseFv() != 0) {
                switch (*(unsigned int*)(base + 0x6C)) {
                case 0:
                    if (base[0xFD6] >= 4) {
                        SET_STATUS(0x19);
                    } else if (players != 4) {
                        SET_STATUS(0x13);
                    } else {
                        SET_STATUS(0x17);
                    }
                    break;

                case 1:
                    if (players < 4) {
                        if (base[0xFD6] >= 2) {
                            SET_STATUS(0x1A);
                        } else {
                            SET_STATUS(0x14);
                        }
                    }
                    break;

                case 7:
                    if (players < 4) {
                        if (base[0xFD6] >= 4) {
                            SET_STATUS(0x0A);
                        } else {
                            SET_STATUS(0x0E);
                        }
                    }
                    break;

                case 2:
                    if (players < 4) {
                        if (base[0xFD6] >= 2) {
                            SET_STATUS(0x1B);
                        } else {
                            SET_STATUS(0x15);
                        }
                    }
                    break;

                case 3:
                case 5:
                case 6:
                    break;
                }
            }

            g_Network.data->flag = 1;
            setDirtyFlag__12ntFriendInfoFb(ntFriendInfo::getInstance(), 1);
        }
    }
}
}

// TODO: clean up, give variables real names
namespace jj_800CBCB0 {
struct NameTable { const char* names[15]; };
struct State { u8 padding[0xFCB]; u8 initialized : 1; u8 otherFlags : 7; };

extern "C" {
int _getNetworkError__19muWifiInterfaceTaskFPi(u8*, int*);
int _getNetworkErrorLevel__19muWifiInterfaceTaskFv(void*);
void flushLogToSDCard__Fv();
void netReport__FPCce(const char*, ...);
int isNetCondOnline__6NtBaseFv();
void* __nw__FUlQ25Heaps8HeapType(unsigned long, int);
void* __ct__16ntFriendInfoSaveFv(void*);
void startSave__16ntFriendInfoSaveFQ25Heaps8HeapTypeb(void*, int, int);
void netMinReport__FPCce(const char*, ...);
extern "C" NameTable lbl_80408500;
extern "C" char lbl_80457158[];
extern "C" int s_savingCount__16ntFriendInfoSave;
}

inline const char* errorName(int idx, const char* base) {
    NameTable table = lbl_80408500;
    if (idx < 0 || idx >= 15)
        return base + 0xA78;
    return table.names[idx];
}

extern "C" int fn_800CBCB0(void* self, int* arg1) {
    const char* base = lbl_80457158;
    int idx = _getNetworkError__19muWifiInterfaceTaskFPi((u8*)self, arg1);
    if (idx == 0)
        return idx;
    int r = _getNetworkErrorLevel__19muWifiInterfaceTaskFv(self);
    if (!((State*)self)->initialized) {
        flushLogToSDCard__Fv();
        if (r != 1) {
            netReport__FPCce(base + 0xA8C, errorName(idx, base), *arg1, r);
            netMinReport__FPCce(base + 0xAB4, errorName(idx, base), *arg1, r);
            return idx;
        }
        ((u8*)self)[0xFCB] |= 0x80;
        if (isNetCondOnline__6NtBaseFv() && s_savingCount__16ntFriendInfoSave == 0) {
            void* obj = __nw__FUlQ25Heaps8HeapType(0x48, 6);
            if (obj) obj = __ct__16ntFriendInfoSaveFv(obj);
            if (obj) startSave__16ntFriendInfoSaveFQ25Heaps8HeapTypeb(obj, 6, 1);
        }
    }
    if (s_savingCount__16ntFriendInfoSave != 0) {
        netReport__FPCce(base + 0xAD8);
        return 0;
    }
    netReport__FPCce(base + 0xA8C, errorName(idx, base), *arg1, r);
    netMinReport__FPCce(base + 0xAB4, errorName(idx, base), *arg1, r);
    return idx;
}
}

// TODO: clean up, give variables real names
namespace jj_800D051C {
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;

extern "C" u8 getParentAID__7NetworkFv();
extern "C" u8 getMyAID__7NetworkFv();
extern "C" void netReport__FPCce(const char*, ...);
extern "C" char lbl_80457158[];

struct Slot {
    u8 player;
    u8 sub;
    u8 padding[2];
    signed int state : 8;
    unsigned int reserved : 24;
};

struct FlagByte {
    u8 flag : 1;
    u8 rest : 7;
};

struct Entry {
    u8 data[0x68];
    u8 states[4];
    u8 padding[0xC];
    u8 active : 1;
    u8 flags : 7;
    u8 remaining[0x218 - 0x79];
};

struct Parent {
    u8 padding[0x70];
    Entry entries[5];
};

inline u8 localIdx() {
    u8 l = getMyAID__7NetworkFv();
    if (l == 0xFF)
        l = 4;
    return l;
}

inline u8* localEntry(u8* self) {
    return (u8*)&((Parent*)self)->entries[localIdx()];
}

inline Entry* selectedEntry(u8* self) {
    u8 idx = getParentAID__7NetworkFv();
    if (idx == 0xFF)
        return (Entry*)localEntry(self);
    Entry* entry = (Entry*)((unsigned int)self + idx * 0x218 + 0x70);
    if (!entry->active)
        return (Entry*)localEntry(self);
    return entry;
}

inline void markPlayer(u8* p, int value) {
    if (p[0xC5] == 0)
        p[0xC5] = value;
}

inline int perform(int sub, void* arg0, unsigned int player) {
    int i;
    Slot* slot;
    u8 pi;
    u8* e;
    char* text = lbl_80457158;
    u8* base = (u8*)arg0;
    slot = (Slot*)(base + 0x4C);

    for (i = 0; i < 4; ++i, ++slot) {
        if (slot->player == player && slot->sub == sub &&
            slot->state == 1) {
            netReport__FPCce(text + 0x11CC, i, player, sub);
            return 1;
        }
    }

    slot = (Slot*)(base + 0x4C);
    for (i = 0; i < 4; ++i, ++slot) {
        if (slot->player == player && slot->sub == sub &&
            slot->state == 3) {
            netReport__FPCce(text + 0x120C, i, player, sub);
            slot->state = 1;
            if (sub == 0) {
                u16 v = *(u16*)(base + 0x1050);
                *(u16*)(base + 0xFDA) = v * 0x3C;
                netReport__FPCce(text + 0x1050, v);
            }
            return 1;
        }
    }

    slot = (Slot*)(base + 0x4C);
    for (i = 0; i < 4; ++i, ++slot) {
        if (slot->player == 0xFF) {
            netReport__FPCce(text + 0x1254, i, player, sub);
            slot->player = player;
            slot->sub = sub;
            slot->state = 1;
            ((FlagByte*)((u8*)slot + 5))->flag = 0;
            if (sub == 0) {
                markPlayer(base + player * 0x218, 1);
                u16 v = *(u16*)(base + 0x1050);
                *(u16*)(base + 0xFDA) = v * 0x3C;
                netReport__FPCce(text + 0x1050, v);
            }
            return 1;
        }
    }

    int do4 = (base[0xFCA] >> 5) & 1;
    if (do4 == 0) {
        u8 idx = getParentAID__7NetworkFv();
        if (idx == 0xFF)
            e = 0;
        else
            e = (u8*)&((Parent*)base)->entries[idx];
        if (e == 0)
            e = localEntry(base);
        pi = e[0x79];
        int m;
        if (pi >= 4) {
            m = 0;
        } else {
            Entry* selected = selectedEntry(base);
            m = selected->states[pi] == 1;
        }
        u8 target = m ? e[0x79] : 0xFF;
        do4 = target == localIdx();
    }

    if (do4) {
        slot = (Slot*)(base + 0x4C);
        for (i = 0; i < 4; ++i, ++slot) {
            u8 loc = localIdx();
            if (slot->player == loc && ((FlagByte*)((u8*)slot + 5))->flag) {
                netReport__FPCce(text + 0x129C, i, player, sub);
                slot->player = player;
                slot->sub = sub;
                slot->state = 1;
                ((FlagByte*)((u8*)slot + 5))->flag = 0;
                if (sub == 0) {
                    markPlayer(base + player * 0x218, 1);
                    u16 v = *(u16*)(base + 0x1050);
                    *(u16*)(base + 0xFDA) = v * 0x3C;
                    netReport__FPCce(text + 0x1050, v);
                }
                return 1;
            }
        }
    }

    netReport__FPCce(text + 0x12EC, player, sub);
    return 0;
}

extern "C" int fn_800D051C(void* arg0, short arg1, int arg2) {
    return perform(arg2, arg0, arg1);
}
}

// TODO: clean up, give variables real names
namespace jj_800D5C58 {

extern "C" u8 getMyAID__7NetworkFv();
extern "C" int isParent__6NtBaseFv();
extern "C" u8 getParentAID__7NetworkFv();
extern "C" void fn_800CD934(void*, u8);
extern "C" void fn_800D0AE0(void*, void*);
extern "C" void fn_80145B98(int, u8);
extern "C" char lbl_80457158[];
extern "C" int lbl_805A03A8;
extern "C" signed char lbl_805A0414;

struct StatusWord {
    signed int state : 8;
    unsigned int rest : 24;
};
struct Slot {
    StatusWord w;
    u32 x;
};
struct Group {
    Slot s[3];
};
struct Entry {
    u8 pad[0x84];
    Group g[4];
};
inline u8 localIndex() {
    u8 index = getMyAID__7NetworkFv();
    if (index == 0xFF) index = 4;
    return index;
}
inline u8* selectedEntry(u8* self) {
    u8 index = getParentAID__7NetworkFv();
    if (index == 0xFF) return 0;
    return (u8*)((u32)self + 0x70 + index * 0x218);
}
inline int countSelected(u8* self) {
    int count;
    u8 i;
    Entry* entry = (Entry*)selectedEntry(self);
    if (entry == 0) {
        count = -1;
    } else {
        count = 0;
        for (i = 0; i < 4; i++) {
            for (u8 j = 0; j < 3; j++) {
                if (entry->g[i].s[j].w.state != 0) count++;
            }
        }
    }
    return count;
}
extern "C" int requestApproval__19muWifiInterfaceTaskFi(u8* self, int slotIndex) {
    u8* slot;
    const char* const base = lbl_80457158;
    u8* selected;
    int offset;
    u8 value;
    if ((isParent__6NtBaseFv() != 0 && lbl_805A0414 == 1) || localIndex() == 4) {
        if (slotIndex == 0 || slotIndex >= 4) return 0;
        u8* local = self + localIndex() * 0x218;
        u8* sel = self + localIndex() * 0x218;
        u8* slots = local + 0xA8;
        if (sel[0xDC] != 0xFF) {
            netReport(base + 0x1E30, sel[0xDC], sel[0xDD]);
            return 0;
        }
        if (countSelected(self) >= 4) {
            netReport(base + 0x1E6C);
            return 0;
        }
        int first = ((StatusWord*)(slots + 8))->state;
        int second;
        if (first > 1 || (second = ((StatusWord*)(slots + 0x10))->state) > 1) {
            netReport(base + 0x1E98);
            return 0;
        }
        u8 index = 0;
        if (first == 0) index = 1;
        else if (second == 0) index = 2;
        if (index == 0) {
            netReport(base + 0x1EDC);
            return 0;
        }
        ((StatusWord*)(slots + index * 8))->state = 1;
        slotIndex *= 8;
        ((StatusWord*)(self + slotIndex + 0x50))->state = 1;
        *(self + slotIndex + 0x4C) = localIndex();
        *(self + slotIndex + 0x4D) = index;
        netReport(base + 0x1F10, localIndex(), index);
        u8 count = 0;
        for (int i = 0; i < 4; i++) {
            if (((StatusWord*)(slots + i * 8))->state != 0) count++;
        }
        if (self[0xFD5] != count) {
            netReport(base + 0x1194, self[0xFD5], count);
            self[0xFD5] = count;
            self[0xFCA] |= 4;
            fn_800CD934(self, count);
        }
        return 1;
    }
    if (localIndex() == 4) {
        netReport(base + 0x1B78);
        return 0;
    }
    if (slotIndex != 0) {
        s8* e = (s8*)selectedEntry(self);
        int n;
        if (e == 0) n = 1;
        else {
            n = 0;
            if (e[0x68] == 1) n = 1;
            if (e[0x69] == 1) n++;
            if (e[0x6A] == 1) n++;
            if (e[0x6B] == 1) n++;
        }
        if (n < 2) {
            netReport(base + 0x1F50);
            return 0;
        }
    }
    {
        u8* local = self + localIndex() * 0x218;
        u8 host = getParentAID__7NetworkFv();
        if (host == 0xFF)
            selected = 0;
        else
            selected = (u8*)((u32)self + 0x70 + host * 0x218);
        if (selected == 0) {
            netReport(base + 0x1B90);
            return 0;
        }
        u8* slots = local + 0xA8;
        if (slotIndex == 0) {
            if ((self[0xFC9] >> 3) & 1) {
                u8* p = selected + localIndex() * 0x18;
                u8 hv = p[0x85];
                p[0x85] = 0x7B;
                *(selected + localIndex() + 0x68) = 2;
                hv = (hv + 1) % 255;
                ((StatusWord*)slots)->state = 2;
                slots[1] = hv;
                ((StatusWord*)(self + 0x50))->state = 3;
                self[0x4C] = localIndex();
                self[0x4D] = 0;
                self[0x4F] = hv;
                netReport(base + 0x1F70, localIndex(), hv);
            }
            u8 hostIndex = getParentAID__7NetworkFv();
            u8* q = self + localIndex() * 0x218;
            q[0xC6] |= 1;
            fn_800D0AE0(self, q);
            fn_80145B98(lbl_805A03A8, hostIndex);
            *(u16*)(self + 0xFDC) = 0x12C0;
            return 1;
        }
        if (selected[0x6C] != 0xFF) {
            netReport(base + 0x1FB8, selected[0x6C], selected[0x6D]);
            return 0;
        }
        offset = slotIndex * 8;
        slot = self + offset;
        if (slot[0x4C] != 0xFF) return 0;
        int state = ((StatusWord*)(slot + 0x50))->state;
        if (state == 1) {
            netReport(base + 0x1FF0, selected[0x6C], selected[0x6D]);
            return 0;
        }
        if (state == 3) {
            netReport(base + 0x2040);
            return 0;
        }
        if (countSelected(self) >= 4) {
            netReport(base + 0x1E6C);
            return 0;
        }
        int first = ((StatusWord*)(slots + 8))->state;
        int second;
        if (first > 1 || (second = ((StatusWord*)(slots + 0x10))->state) > 1) {
            netReport(base + 0x1E98);
            return 0;
        }
        u8 index = 0;
        if (first == 0) index = 1;
        else if (second == 0) index = 2;
        if (index == 0) {
            netReport(base + 0x1EDC);
            return 0;
        }
        Slot* remoteSlot = &((Entry*)selected)->g[localIndex()].s[index];
        value = (((u8*)remoteSlot)[1] + 1) % 255;
        ((StatusWord*)(slots + index * 8))->state = 2;
        ((u8*)&((Slot*)slots)[index])[1] = value;
        ((StatusWord*)(slot + 0x50))->state = 3;
        slot[0x4C] = localIndex();
        (self + offset)[0x4D] = index;
        (self + offset)[0x4F] = value;
        u8 selectedIndex = getParentAID__7NetworkFv();
        u8* q = self + localIndex() * 0x218;
        q[0xC6] |= 1;
        fn_800D0AE0(self, q);
        fn_80145B98(lbl_805A03A8, selectedIndex);
        netReport(base + 0x2068, localIndex(), index, value);
        return 1;
    }
}
}

// TODO: clean up, give variables real names
namespace jj_800D64A8 {
extern "C" {
u8 getMyAID__7NetworkFv();
u8 getParentAID__7NetworkFv();
void netReport__FPCce(const char*, ...);
extern "C" char lbl_80457158[];
extern "C" u8 lbl_805A0414;
}
inline void countPlayers(s32& count, u8& i, u8* p) {
    if (p == 0) count = -1;
    else {
        count = 0;
        for (i = 0; i < 4; i++) {
            u8* q = p + i * 0x18;
            for (int j = 0; j < 3; j++) {
                if ((*(s32*)(q + 0x84 + j * 8) >> 24) != 0) count++;
            }
        }
    }
}
extern "C" s32 testRequestApproval__19muWifiInterfaceTaskFi(u8* self, s32 slot) {
u8* gg;
u8 idx;
u8 l;
u32 ctr;
u8 kk;
u8 kkb;
u8* e;
u8* sub;
u8* p;
s32 r6;
s32 r6b;
s32 cnt;
s32 r;
s32 b0;
s32 b8;
s32 r3;
const char* base;
base = lbl_80457158;
gg = (u8*)g_GameGlobal->m_selCharData;
if (gg[6] != 0) return 0;
idx = getMyAID__7NetworkFv();
if (idx == 0xFF) idx = 4;
e = self + idx * 0x218;
if (!((e[0xE8] >> 7) & 1) || (s32)lbl_805A0414 > 1) {
    l = getMyAID__7NetworkFv();
    if (l == 0xFF) l = 4;
    if (l != 4) goto D;
}
if (slot == 0 && slot >= 4) return 0;
if ((*(s32*)(self + slot * 8 + 0x50) >> 24) == 1) return 0;
idx = getParentAID__7NetworkFv();
p = (idx == 0xFF) ? 0 : (u8*)((s32)self + idx * 0x218 + 0x70);
countPlayers(r6, kk, p);
if (r6 >= 4) return 0;
b0 = *(s32*)(e + 0xB0) >> 24;
r3 = 0;
if (b0 == 0) r3 = 1;
else {
    b8 = *(s32*)(e + 0xB8) >> 24;
    if (b8 == 0) r3 = 2;
}
return r3 != 0;
D:
l = getMyAID__7NetworkFv();
if (l == 0xFF) l = 4;
if (l == 4) return 0;
if (slot != 0) {
    idx = getParentAID__7NetworkFv();
    sub = (idx == 0xFF) ? 0 : self + idx * 0x218 + 0x70;
    if (sub == 0) cnt = 1;
    else {
        cnt = 0;
        if ((s32)sub[0x68] == 1) cnt = 1;
        if ((s32)sub[0x69] == 1) cnt++;
        if ((s32)sub[0x6A] == 1) cnt++;
        if ((s32)sub[0x6B] == 1) cnt++;
    }
    if (cnt < 2) return 0;
}
idx = getParentAID__7NetworkFv();
sub = (idx == 0xFF) ? 0 : (u8*)((s32)self + idx * 0x218 + 0x70);
if (sub == 0) return 0;
if (sub[0x6C] != 0xFF) return 0;
if ((self + slot * 8)[0x4C] != 0xFF) return 0;
r = *(s32*)(self + slot * 8 + 0x50) >> 24;
if (r == 1) {
    netReport__FPCce(base + 0x20B8, sub[0x6C], sub[0x6D]);
    return 0;
}
if (r == 3) {
    netReport__FPCce(base + 0x2100, sub[0x6C], sub);
    return 0;
}
idx = getParentAID__7NetworkFv();
p = (idx == 0xFF) ? 0 : (u8*)((s32)self + idx * 0x218 + 0x70);
countPlayers(r6b, kkb, p);
if (r6b >= 4) return 0;
b0 = *(s32*)(e + 0xB0) >> 24;
if (b0 > 1 || (b8 = *(s32*)(e + 0xB8) >> 24) > 1) {
    netReport__FPCce(base + 0x2120);
    return 0;
}
r3 = 0;
if (b0 == 0) r3 = 1;
else if (b8 == 0) r3 = 2;
return r3 != 0;
}
}


// TODO: clean up - names unknown: frees the player areas of a node (all of them for localPlayer -1); 98.5%, the
// string base takes r27 instead of r29 (retail addresses the strings from the .data pool anchor)
static inline void muWifiClearPlayerArea(muWifiPlayerArea* area) {
    area->m_aid = 0xFF;
    area->m_localPlayer = 0;
    area->unk4_b24 = 0;
    area->unk2[0] = 0;
    area->unk2[1] = 0;
    area->unk5_b7 = 0;
}

extern "C" bool fn_800D0908(muWifiInterfaceTask* self, u32 aid, int localPlayer) {
    char* base = lbl_80457158;
    for (int i = 0; i < 4; i++) {
        if (aid == self->m_playerAreas[i].m_aid && localPlayer == -1) {
            netReport(base + 0x132C, i, aid, self->m_playerAreas[i].m_localPlayer);
            muWifiClearPlayerArea(&self->m_playerAreas[i]);
        } else if (aid == self->m_playerAreas[i].m_aid && localPlayer == self->m_playerAreas[i].m_localPlayer) {
            netReport(base + 0x1360, aid, self->m_playerAreas[i].m_localPlayer);
            muWifiClearPlayerArea(&self->m_playerAreas[i]);
            return true;
        }
    }
    if (localPlayer == -1) {
        return true;
    }
    netReport(base + 0x1390, aid, localPlayer);
    return false;
}

static inline u8 muWifiGetMyAIDClamped() {
    u8 aid = Network::getMyAID();
    if (aid == 0xFF) {
        aid = 4;
    }
    return aid;
}

static inline muWifiAIDInfo* muWifiGetParentAIDInfo(muWifiInterfaceTask* task) {
    u8 aid = Network::getParentAID();
    if (aid == 0xFF) {
        return NULL;
    }
    return &task->m_aidInfos[aid];
}

static inline muWifiAIDInfo* muWifiGetSafeParentAIDInfo(muWifiInterfaceTask* task) {
    u8 parentAID = Network::getParentAID();
    if (parentAID == 0xFF) {
        return &task->m_aidInfos[muWifiGetMyAIDClamped()];
    }
    muWifiAIDInfo* info = &task->m_aidInfos[parentAID];
    if (!info->unk78_b7) {
        return &task->m_aidInfos[muWifiGetMyAIDClamped()];
    }
    return info;
}

static inline bool muWifiIsAIDLive(muWifiInterfaceTask* task, u8 aid) {
    if (aid >= 4) {
        return false;
    }
    return muWifiGetSafeParentAIDInfo(task)->unk68[aid] == 1;
}

static inline void muWifiSendAIDInfo(muWifiInterfaceTask* task, bool flag, u8 mask) {
    task->m_aidInfos[muWifiGetMyAIDClamped()].unk56_b0_1 = flag;
    fn_800D0AE0(task);
    fn_80145B98(lbl_805A03A8, mask);
}

extern "C" s32 fn_80147784(NtMatching* self, u64 id, s32 flag);

void muWifiInterfaceTask::exchangeFriendCode() {
    u8 myAid = muWifiGetMyAIDClamped();
    if (myAid == 4) {
        return;
    }
    muWifiAIDInfo* myInfo = &m_aidInfos[muWifiGetMyAIDClamped()];
    for (u8 aid = 0; aid < 4; aid++) {
        if (!muWifiIsAIDLive(this, aid)) {
            continue;
        }
        muWifiAIDInfo* other = &m_aidInfos[aid];
        if (myInfo->unk58_b0 & (1 << aid)) {
            continue;
        }
        if (!(other->unk58_b4 & (1 << myAid))) {
            continue;
        }
        if (other->m_friendAIDIndex >= 0) {
            netReport("既に友達のAID%dから友達登録が要求されたので自動的に交換要求を返答しました\n", aid);
            myInfo->unk58_b0 |= (1 << aid);
            myInfo->unk58_b4 |= (1 << aid);
            muWifiSendAIDInfo(this, false, aid);
        } else if (myInfo->unk58_b4 & (1 << aid)) {
            myInfo->unk58_b0 |= (1 << aid);
            netReport("自分のAID%dとAID%dが友達コードを交換します\n", myAid, aid);
            s32 friendIdx = fn_80147784(lbl_805A0434, other->unk10, 0);
            muWifiAIDInfo* cur = &m_aidInfos[muWifiGetMyAIDClamped()];
            unsigned oldRoom = cur->unk57_b6;
            unsigned room = static_cast<s32>(lbl_805A0434->unk3408) < 0x40;
            cur->unk57_b6 = room;
            if (oldRoom != room) {
                muWifiSendAIDInfo(this, false, 0xFE);
            }
            if (friendIdx >= 0) {
                memcpy(ntFriendInfo::getInstance()->unk0->unk581[friendIdx].unk0, other->unk1E0, 0xA);
            }
        }
    }
}

#define MU_WIFI_PUT_STATUS(task, statusVal)                                     \
    do {                                                                        \
        UnkFriendInfo* fi = ntFriendInfo::getInstance()->unk0;                  \
        fi->unk450[0x127] = (statusVal);                                        \
        g_Network.m_userData->unk0[0x33F4] = 1;                                 \
        netReport(lbl_8045726C, (statusVal));                                   \
        netMinReport__FPCce(lbl_8045726C, (statusVal));                         \
        if (NtBase::isParent()) {                                               \
            muWifiAIDInfo* info = muWifiGetParentAIDInfo((task));               \
            if (info != NULL) {                                                 \
                info->unk7C_b27 = (statusVal);                                  \
                muWifiSendAIDInfo((task), false, 0xFE);                         \
            }                                                                   \
        }                                                                       \
    } while (0)

void muWifiInterfaceTask::reOpenMatching() {
    if (!NtBase::isParent()) {
        return;
    }
    switch (unk6CData) {
    case 0:
        if (NtBase::isParent()) {
            muWifiAIDInfo* parent = muWifiGetParentAIDInfo(this);
            parent->unk78_b4 = 0;
            muWifiSendAIDInfo(this, false, 0xFE);
            union {
                u8 u;
                bool b;
            } liveBitmap;
            liveBitmap.u = getGlobalLiveAIDBitmap();
            u8 parentAid = Network::getParentAID();
            netReport("親AID%dがマッチングの再開を要求しました。\n", parentAid);
            lbl_805A0434->requestSuspendMatching(false, liveBitmap.b);
        }
        if (unkFD6 < 4) {
            MU_WIFI_PUT_STATUS(this, 0x17);
        } else {
            MU_WIFI_PUT_STATUS(this, 3);
        }
        break;
    default:
        break;
    }
}

extern "C" u8 lbl_805A0414;

// Same as MU_WIFI_PUT_STATUS, with the format string taken from the text table (restartMatching keeps the table in a register).
#define MU_WIFI_PUT_STATUS_AT(task, texts, statusVal)                           \
    do {                                                                        \
        UnkFriendInfo* fi = ntFriendInfo::getInstance()->unk0;                  \
        fi->unk450[0x127] = (statusVal);                                        \
        g_Network.m_userData->unk0[0x33F4] = 1;                                 \
        netReport((texts) + 0x114, (statusVal));                                \
        netMinReport__FPCce((texts) + 0x114, (statusVal));                      \
        if (NtBase::isParent()) {                                               \
            muWifiAIDInfo* info = muWifiGetParentAIDInfo((task));               \
            if (info != NULL) {                                                 \
                info->unk7C_b27 = (statusVal);                                  \
                muWifiSendAIDInfo((task), false, 0xFE);                         \
            }                                                                   \
        }                                                                       \
    } while (0)

extern "C" int fn_80146718(void* network, int type, int maxNodes, int extra);
extern "C" void fn_801466AC(void* network);

// HYPOTHESIS: muWifiInterfaceTask::startMatchingCommon (map name; the startMatching* wrappers above call it by this stand-in).
// Starts a matching of the given kind (type 1 anybody, 2 host, 3 client) for the rule in `mode`: resets the shared state,
// shuffles the global random seed, flags the own AID info and tells the others which Wi-Fi status is running.
// HYPOTHESIS: one 8-byte entry per mode in the text table (lbl_80457158): two flag bits, then the Wi-Fi status of a
// host/anybody match and the one of a client match (6-bit signed fields).
struct MuWifiModeEntry {
    u8 keepsInfo : 1;     // 0x80, copied to bit 7 of unkFC9
    u8 isHostMode : 1;    // 0x40, copied to bit 3 of unkFC9
    u8 pad0 : 6;
    u8 pad1;
    s8 hostStatus : 6;
    u8 pad2 : 2;
    u8 pad3;
    s32 clientStatus : 6;
    u32 pad4 : 26;
};

// HYPOTHESIS: the mode flags of the task (unkFC9): bit 7 comes from the mode table, bit 3 too.
struct MuWifiModeFlags {
    u8 bit7 : 1;
    u8 bit6 : 1;
    u8 bit5 : 1;
    u8 bit4 : 1;
    u8 bit3 : 1;
    u8 low : 3;
};

extern "C" bool fn_800CCF30(muWifiInterfaceTask* self, int maxNodes, int mode, int type, int extra) {
    const char* texts = lbl_80457158;
    Network* network = &g_Network;
    if (gUnk805a03d8 != 3) {
        netReport(texts + 0xF24, gUnk805a03d8);
        NtMatching::setErrorStatus(0xD);
    } else {
        fn_801466AC(network);
        fn_800CF22C(self);
        u8 myAid = Network::getMyAID();
        if (myAid == 0xFF) {
            myAid = 4;
        }
        muWifiAIDInfo* own = &self->m_aidInfos[myAid];
        lbl_805A0420.init(OSGetTick());
        u32 seed = lbl_805A0420.generate();
        srand(seed);
        srandi(seed);
        netReport(texts + 0xF5C, seed);
        myAid = Network::getMyAID();
        if (myAid == 0xFF) {
            myAid = 4;
        }
        muWifiAIDInfo* seeded = &self->m_aidInfos[myAid];
        seeded->unk130[0] = seed >> 24;
        seeded->unk130[1] = seed >> 16;
        seeded->unk130[2] = seed >> 8;
        seeded->unk130[3] = seed;
        if (NtBase::isParent()) {
            self->m_aidInfos[(u8)Network::getParentAID()].unk210_b6 = 1;
        }
        self->unk6CData = mode;
        own->unk7B_8 = mode;
        MuWifiModeEntry* entry = &((MuWifiModeEntry*)texts)[self->unk6CData];
        MuWifiModeFlags* modeFlags = (MuWifiModeFlags*)&self->unkFC9;
        modeFlags->bit3 = entry->isHostMode;
        self->unkFD8 = 0xFF;
        modeFlags->bit7 = entry->keepsInfo;
        modeFlags->bit6 = 0;
        modeFlags->bit5 = 0;
        modeFlags->bit4 = 0;
        self->unkFCA_b7 = 1;
        self->unkFCA_b6 = 0;
        self->unkFCA_b5 = 0;
        self->unkFCA_b2 = 1;
        self->unkFCA_b1 = 0;
        self->unkFCA_b0 = 0;
        if (type == 2) {
            own->unk78_b7 = 1;
        }
        int rule = 1;
        if (!modeFlags->bit7) {
            memset(own->unk1E0, 0, 10);
            memset(own->unk1EA, 0, 0x1E);
            memset(own->unk208, 0x78, 3);
            memset(self->m_aidInfos[muWifiGetMyAIDClamped()].m_shortComment, 0, 0xA0);
        }
        if (type == 1) {
            fn_80146718(network, 1, maxNodes, -1);
            self->unkFCC_b24 = 1;
            rule = entry->hostStatus;
        } else if (type == 2) {
            fn_80146718(network, 2, maxNodes, -1);
            self->unkFCA_b5 = 1;
            rule = entry->hostStatus;
            self->unkFCC_b24 = 4;
        } else if (type == 3) {
            netReport(texts + 0xF80, extra);
            self->unkFD8 = extra;
            fn_80146718(network, 3, maxNodes, extra);
            self->unkFCC_b24 = 1;
            rule = entry->clientStatus;
            own->unk38Slots[0].unk0_b24 = 0;
        }
        u8 areaAid = Network::getMyAID();
        if (areaAid == 0xFF) {
            areaAid = 4;
        }
        self->m_playerAreas[0].m_aid = areaAid;
        self->m_playerAreas[0].m_localPlayer = 0;
        self->m_playerAreas[0].unk4_b24 = 1;
        self->m_playerAreas[0].unk2[1] = 0;
        ntFriendInfo::getInstance()->unk0->unk450[0x128] = 1;
        MU_WIFI_PUT_STATUS_AT(self, texts, rule);
    }
    return true;
}

// HYPOTHESIS: the approval records at 0x6C of the AID info: three entries of (AID, local player, flag), see requestApproval.
struct MuWifiApprovalRecord {
    u8 aid;
    u8 localPlayer;
    u8 flag;
};

// Drops a node that closed (or was lost) from every table of the shared state; the parent re-assigns the player
// numbers and, in the Wi-Fi lobby, asks the others to suspend the matching.
void muWifiInterfaceTask::closeAIDWifi(int closingAid) {
    u32 aid = closingAid;
    const char* texts = lbl_80457158;
    muWifiAIDInfo* closing = &m_aidInfos[aid];
    closing->unk210_b7 = 0;
    closing->unk210_b6 = 0;
    unkFCA_b0 = 0;
    for (int node = 0; node < 4; node++) {
        muWifiAIDInfo* safe = muWifiGetSafeParentAIDInfo(this);
        if (safe->unkE4[node].unk1Data == aid) {
            safe->unkE4[node].unk0 = 3;
        }
    }
    if (aid == muWifiGetMyAIDClamped()) {
        fn_800CF770(this, aid);
        netReport(texts + 0x1830);
    } else {
        if (aid == Network::getParentAID()) {
            fn_800D165C();
        } else {
            fn_800CF770(this, aid);
        }
        muWifiAIDInfo* parent = muWifiGetParentAIDInfo(this);
        if (parent != NULL) {
            bool matchingLobby = false;
            parent->unk68[aid] = 0;
            if (g_Network.unk34->unkA8 == 6 && g_Network.unk34->unk1E0 == 0) {
                matchingLobby = true;
            }
            if (matchingLobby) {
                for (int node = 0; node < 4; node++) {
                    if (aid == parent->unkE4[node].unk1Data) {
                        parent->unkE4[node].unk1Data = 0xFF;
                        m_playerLive[node] = 0xFF;
                        m_playerLiveTime[node] = 0;
                    }
                }
            }
            muWifiAIDInfo* own = &m_aidInfos[muWifiGetMyAIDClamped()];
            if (own->unk60[0] == aid) {
                own->unk5C = 0;
                own->unk60[0] = 0xFF;
                own->unk60[1] = 0;
                own->unk60[2] = 0;
            }
            own->unk59_b4 = own->unk59_b4 & ~(1 << aid);
            MuWifiApprovalRecord* records = (MuWifiApprovalRecord*)((u8*)parent + 0x6C);
            for (int node = 0; node < 4; node++) {
                if (aid == records[node].aid) {
                    netReport(texts + 0x1858, aid, records[node].localPlayer);
                    muWifiAIDInfo* current = muWifiGetParentAIDInfo(this);
                    MuWifiApprovalRecord* currentRecords = (MuWifiApprovalRecord*)((u8*)current + 0x6C);
                    netReport(texts + 0x1804, node);
                    for (int i = node; i < 2; i++) {
                        currentRecords[i] = currentRecords[i + 1];
                    }
                    currentRecords[2].aid = 0xFF;
                    currentRecords[2].localPlayer = 0;
                    currentRecords[2].flag = 0;
                }
            }
            for (int area = 0; area < 4; area++) {
                if (aid == m_playerAreas[area].m_aid) {
                    muWifiClearPlayerArea(&m_playerAreas[area]);
                }
            }
            for (int slot = 0; slot < 3; slot++) {
                own->unk84[aid][slot].unk0_b24 = 0;
                own->unk84[aid][slot].unk1 = 0;
                own->unk84[aid][slot].unk2 = 0x3E;
                own->unk84[aid][slot].unk3 = 0;
                own->unk84[aid][slot].m_teamColor = 0;
                own->unk84[aid][slot].unk6 = 0;
            }
            if (NtBase::isParent() && _getNetworkErrorLevel() == 0) {
                muWifiAIDInfo* master = &m_aidInfos[muWifiGetMyAIDClamped()];
                if (master->unk79Data == aid) {
                    master->unk79Data = 0xFF;
                    netReport(texts + 0x1898);
                    unkFC9 |= 0x40;
                }
                fn_800C856C(this, 1);
                Network::getParentAID();
                if ((u32)aid < 4) {
                    muWifiGetSafeParentAIDInfo(this)->unk68[aid] = 0;
                }
                netReport(texts + 0x149C, aid);
                fn_800D0398(this);
                muWifiSendAIDInfo(this, false, 0xFE);
                if (lbl_805A0414 < 2) {
                    muWifiAIDInfo* safe = muWifiGetSafeParentAIDInfo(this);
                    if (safe->unk78_b4 && safe->unk55 != 4 && ipSwitch::getInstance()->m_source != 1 && NtBase::isParent()) {
                        muWifiGetParentAIDInfo(this)->unk78_b4 = 0;
                        muWifiSendAIDInfo(this, false, 0xFE);
                        u8 liveBits = 0;
                        if (muWifiGetParentAIDInfo(this) != NULL) {
                            for (u32 node = 0; node < 4; node++) {
                                if ((s8)muWifiGetSafeParentAIDInfo(this)->unk68[node & 0xFF] == 1) {
                                    liveBits = liveBits | (1 << (node & 0xFF));
                                }
                            }
                        }
                        u8 parentAid = Network::getParentAID();
                        netReport(texts + 0xE8, parentAid);
                        union {
                            u8 u;
                            bool b;
                        } liveBitmap;
                        liveBitmap.u = liveBits;
                        lbl_805A0434->requestSuspendMatching(false, liveBitmap.b);
                    }
                }
            }
        }
    }
}

// HYPOTHESIS: muWifiInterfaceTask::restartMatching (map name; muSelCharTask_initProc calls it by the symbol).
// Starts the matching again after a game: resets the shared info, lets the parent ask the others to suspend and publishes
// the wifi status for the rule that was played.
extern "C" void fn_800CE3F4(muWifiInterfaceTask* self) {
    const char* texts = lbl_80457158;
    self->m_limitTime = self->unk1050Data * 60;
    netReport(texts + 0x1050);
    fn_800CFA64(self);
    self->unkFC9 &= 0x8F;
    self->unkFCA_b5 = 0;
    self->unkFCA_b0 = 0;
    if (NtBase::isParent()) {
        if (NtBase::isParent()) {
            muWifiGetParentAIDInfo(self)->unk78_b4 = 0;
            muWifiSendAIDInfo(self, false, 0xFE);
            u8 liveBits = 0;
            muWifiAIDInfo* parent = muWifiGetParentAIDInfo(self);
            if (parent != NULL) {
                for (u32 node = 0; node < 4; node++) {
                    if ((s8)self->getSafeParentAIDInfo()->unk68[node & 0xFF] == 1) {
                        liveBits = liveBits | (1 << (node & 0xFF));
                    }
                }
            }
            u8 parentAid = Network::getParentAID();
            netReport(texts + 0xE8, parentAid);
            union {
                u8 u;
                bool b;
            } liveBitmap;
            liveBitmap.u = liveBits;
            lbl_805A0434->requestSuspendMatching(false, liveBitmap.b);
        }
    }
    switch (self->unk6CData) {
    case 5:
        MU_WIFI_PUT_STATUS_AT(self, texts, 0xC);
        break;
    case 0:
        if (self->unkFD6 < 4) {
            MU_WIFI_PUT_STATUS_AT(self, texts, 0x13);
        } else {
            MU_WIFI_PUT_STATUS_AT(self, texts, 3);
        }
        break;
    case 1:
        if (self->unkFD6 < 2) {
            MU_WIFI_PUT_STATUS_AT(self, texts, 0x14);
        } else {
            MU_WIFI_PUT_STATUS_AT(self, texts, 4);
        }
        break;
    case 7:
        if (self->unkFD6 < 4) {
            MU_WIFI_PUT_STATUS_AT(self, texts, 0xE);
        } else {
            MU_WIFI_PUT_STATUS_AT(self, texts, 10);
        }
        break;
    case 2:
        if (self->unkFD6 < 2) {
            MU_WIFI_PUT_STATUS_AT(self, texts, 0x15);
        } else {
            MU_WIFI_PUT_STATUS_AT(self, texts, 5);
        }
        break;
    }
}

// MATCH-ONLY: the unit's short strings are not reproduced in the source yet; they are read from the original's
// data labels.
extern const char lbl_8059E170[3]; // "OK"
extern const char lbl_8059E174[3]; // "NG"

void muWifiInterfaceTask::answerRequestedEntry(bool accepted, u8 aid, int player) {
    u8 requestAid;
    char* base = lbl_80457158;
    muWifiAIDInfo* parent = muWifiGetParentAIDInfo(this);
    if (parent == NULL || (requestAid = parent->unk6C[0][0]) == 0xFF) {
        netReport(base + 0x1A04, aid);
        return;
    }
    u8 requestPlayer = parent->unk6C[0][1];
    u8 requestArea = parent->unk6C[0][2];
    if (requestAid != aid) {
        netReport(base + 0x1A44, aid, player, requestAid, requestPlayer, requestArea);
        return;
    }
    netReport(base + 0x1AA4, accepted ? lbl_8059E170 : lbl_8059E174, aid, requestPlayer, requestArea);
    muWifiAIDInfo* own = &m_aidInfos[muWifiGetMyAIDClamped()];
    s32 answer = 2;
    if (accepted) {
        answer = 1;
    }
    own->unk5C = answer;
    own->unk60[0] = requestAid;
    own->unk60[1] = requestPlayer;
    own->unk60[2] = requestArea;
    muWifiSendAIDInfo(this, false, 0xFE);
}

// closeParentAID
void muWifiInterfaceTask::fn_800D165C() {
    const char* const base = lbl_80457158;
    m_aidInfos[muWifiGetMyAIDClamped()].unk56_b4 = 1;
    u8 parentAid = Network::getParentAID();
    muWifiAIDInfo* parent = muWifiGetParentAIDInfo(this);
    if (parent == NULL) {
        netReport(base + 0x1598);
        return;
    }
    netReport(base + 0x15B0, parentAid);
    for (int i = 0; i < 3; i++) {
        parent->unk84[parentAid][i].unk0_b24 = 0;
        parent->unk84[parentAid][i].unk1 = 0;
        parent->unk84[parentAid][i].unk2 = 0x3E;
        parent->unk84[parentAid][i].unk3 = 0;
        parent->unk84[parentAid][i].m_teamColor = 0;
        parent->unk84[parentAid][i].unk6 = 0;
    }
    parent->unk68[parentAid] = 0;
    parent->unk78_b3_lo = 0;
    parent->unk78_b7 = 0;
    if (((unkFC9 >> 7) & 1) && parent->unk79Data == parentAid) {
        parent->unk79Data = 0xFF;
        netReport(base + 0x15D8);
    }
    muWifiAIDInfo* parentInfo = &m_aidInfos[parentAid];
    for (u8 aid = 0; aid < 4; aid++) {
        if (aid != parentAid) {
            memcpy(m_aidInfos[aid].unk68, parentInfo->unk68, 0xC8);
        }
    }
    fn_800CF770(this, parentAid);
    u8 myAid = muWifiGetMyAIDClamped();
    if (parentAid != myAid) {
        memcpy(parentInfo->unk68, m_aidInfos[myAid].unk68, 0xC8);
    }
}

// shuffleItemswitch
void muWifiInterfaceTask::fn_800D8AAC() {
    s32 count = 0;
    bool permitWatching = true;
    muWifiAIDInfo* own = &m_aidInfos[muWifiGetMyAIDClamped()];
    u64 items[4];
    s8 appearances[4];
    u64* itemCursor = items;
    s8* appearanceCursor = appearances;
    own->unk120[1] = ~(u64)0;
    for (u8 aid = 0; aid < 4; aid++) {
        appearances[aid] = 0;
        items[aid] = 0;
        if (muWifiIsAIDLive(this, aid)) {
            muWifiAIDInfo* info = &m_aidInfos[aid];
            own->unk120[1] &= info->unk20;
            *itemCursor++ = info->unk18;
            *appearanceCursor++ = info->unk0[2];
            permitWatching &= info->unk56_b7_bool;
            count++;
        }
    }
    nteGlobal::setPermitWatchingGlobal(permitWatching);
    s8 appearance = appearances[(s32)(count * lbl_805A0420.randf())];
    u64 itemSwitch = 0;
    for (int bit = 0; bit < 64; bit++) {
        s32 index = count * lbl_805A0420.randf();
        itemSwitch |= ((u64)1 << bit) & items[index];
    }
    own->unk10F = appearance;
    own->unk120[0] = itemSwitch;
    muWifiSendAIDInfo(this, false, 0xFE);
}

// isReceivedRuleMasterRule
bool muWifiInterfaceTask::fn_800D8D60() {
    char* base = lbl_80457158;
    if (!NtBase::isParent()) {
        return true;
    }
    if (!((base[unk6CData * 8] >> 5) & 1)) {
        return true;
    }
    muWifiAIDInfo* info = muWifiGetParentAIDInfo(this);
    if (info == NULL) {
        info = &m_aidInfos[muWifiGetMyAIDClamped()];
    }
    u8 master = muWifiIsAIDLive(this, info->unk79Data) ? info->unk79Data : 0xFF;
    if (master == 0xFF) {
        netReport(base + 0x2780);
        return true;
    }
    bool isMaster;
    if (unkFCA_b5) {
        isMaster = false;
    } else {
        info = muWifiGetParentAIDInfo(this);
        if (info == NULL) {
            info = &m_aidInfos[muWifiGetMyAIDClamped()];
        }
        master = muWifiIsAIDLive(this, info->unk79Data) ? info->unk79Data : 0xFF;
        isMaster = master == muWifiGetMyAIDClamped();
    }
    if (isMaster) {
        netReport(base + 0x27B4);
        return true;
    }
    return (unkFC9 >> 6) & 1;
}

extern "C" u8 lbl_805A0414;
extern "C" void fn_800CD934(void* self, u8 count);

void muWifiInterfaceTask::exitNodePlayer(int playerArea) {
    char* base = lbl_80457158;
    muWifiAIDInfo* own = &m_aidInfos[muWifiGetMyAIDClamped()];
    if (muWifiGetParentAIDInfo(this) == NULL) {
        netReport(base + 0x25C8);
    }
    u8 aid = m_playerAreas[playerArea].m_aid;
    u8 local = m_playerAreas[playerArea].m_localPlayer;
    if (aid != muWifiGetMyAIDClamped()) {
        netReport(base + 0x25E8, playerArea, muWifiGetMyAIDClamped(), aid);
        return;
    }
    s32 kind = m_playerAreas[playerArea].unk4_b24;
    if (kind != 1 && kind != 3) {
        netReport(base + 0x262C, playerArea, aid, local);
        return;
    }
    if (own->unk38Slots[local].unk0_b24 == 0) {
        netReport(base + 0x262C, playerArea, aid, local);
        return;
    }
    u8 areaAid = m_playerAreas[playerArea].m_aid;
    u8 areaLocal = m_playerAreas[playerArea].m_localPlayer;
    m_playerAreas[playerArea].m_aid = 0xFF;
    m_playerAreas[playerArea].m_localPlayer = 0;
    m_playerAreas[playerArea].unk4_b24 = 0;
    m_playerAreas[playerArea].unk2[0] = 0;
    m_playerAreas[playerArea].unk2[1] = 0;
    m_playerAreas[playerArea].unk5_b7 = 0;
    if (areaAid == 0xFF) {
        netReport(base + 0x21A0);
    } else if (areaAid != muWifiGetMyAIDClamped()) {
        netReport(base + 0x21C4, areaAid);
    } else {
        muWifiAIDInfo* info = &m_aidInfos[muWifiGetMyAIDClamped()];
        muWifiAIDInfo::UnkPlayerSlot* slot = &info->unk38Slots[areaLocal];
        if (slot->unk0_b24 != 0) {
            slot->unk0_b24 = 0;
            slot->unk1 = 0;
            slot->unk2 = 0x3E;
            slot->unk3 = 0;
            slot->m_teamColor = 0;
            slot->unk6 = 0;
            muWifiSendAIDInfo(this, true, 0xFE);
        }
    }
    netReport(base + 0x2680, playerArea, aid, local);
    if ((NtBase::isParent() && lbl_805A0414 == 1) || muWifiGetMyAIDClamped() == 4) {
        u8 count = 0;
        for (int i = 0; i < 4; i++) {
            if (own->unk38Slots[i].unk0_b24 != 0) {
                count++;
            }
        }
        if (unkFD5 != count) {
            netReport(base + 0x1194, unkFD5, count);
            unkFD5 = count;
            unkFCA_b2 = 1;
            fn_800CD934(this, count);
        }
    }
}
