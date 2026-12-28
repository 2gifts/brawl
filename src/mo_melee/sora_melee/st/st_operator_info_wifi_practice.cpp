#include <gf/gf_application.h>
#include <if/if_wifipr_mngr.h>
#include <snd/snd_system.h>
#include <nt/nt_offline.h>
#include <sc/sc_memory_change.h>
#include <snd/snd_bgm.h>
#include <st/operator/st_operator_info_wifi_practice.h>
#define MU_WIFI_INTERFACE_TASK_INTERNAL
#include <mu/wifi/mu_wifi_interface.h>
#include <nt/network.h>
#include <revolution/OS.h>
#include <types.h>

// BYTES: as in st_operator_info_wifi_melee.cpp, the derived destructor inlines
// the empty stOperatorInfo destructor and calls ~stOperator directly.
inline stOperatorInfo::~stOperatorInfo() { }

#pragma explicit_zero_data on
static u32 sNoTag = 0;
#pragma explicit_zero_data reset

stOperatorInfoWifiPractice::stOperatorInfoWifiPractice() : stOperatorInfo("StOperatorInfoWifiPractice") {
    m_mainSequence.m_tag = sNoTag;
    m_mainSequence.m_line = 0;
    m_matchSequence.m_tag = sNoTag;
    m_matchSequence.m_line = 0;
    m_menuSequence.m_tag = sNoTag;
    m_menuSequence.m_line = 0;
    m_closeSequence.m_tag = sNoTag;
    m_closeSequence.m_line = 0;
    m_isError = false;
    m_isEnd = false;
    m_endType = 0;
    m_isEnableOperation = false;
    m_isStopRequest = false;
    m_151 = 0;
    m_errorLevel = 0;
    m_trigger = 0;
    m_allowsFriends = false;
    m_joinRequested = false;
    m_entryPermitted = false;
    m_playerAreaNum = 4;
    m_minPlayers = 2;
    m_nextBeep = 0x12e;
    m_remaining = -1;
    m_lastTime = -1;
    m_11c[0] = 0;
    m_11c[1] = 0;
    m_11c[2] = 0;
    m_11c[3] = 0;
    switch (m_condition->m_meleeInitData.m_gameMode) {
    case Game_Mode_Net_Friend_Practice:
        m_15c = 0;
        m_allowsFriends = true;
        break;
    case Game_Mode_Net_Kumite_Practice:
        m_playerAreaNum = 2;
        m_allowsFriends = true;
        m_15c = 1;
        break;
    case Game_Mode_Net_Homerun_Practice:
        m_15c = 2;
        m_allowsFriends = true;
        m_playerAreaNum = 2;
        break;
    case Game_Mode_Net_Okiraku_Practice:
        m_15c = 5;
        m_151 = 1;
        m_entryPermitted = true;
        break;
    case Game_Mode_Net_Team_Practice:
        m_15c = 7;
        m_entryPermitted = true;
        m_minPlayers = 4;
        break;
    }
}

stOperatorInfoWifiPractice::~stOperatorInfoWifiPractice() { }

static inline muWifiInterfaceTask* getWifiTask() {
    return g_muWifiInterfaceTask;
}

static inline IfWifiprMngr* getWifiManager() {
    return g_IfWifiprMngr;
}

// HYPOTHESIS: parameter types of the unnamed Wi-Fi and menu routines, based on their callers.
extern "C" {
extern u8 lbl_27_bss_59D8;
void fn_800CCEC4(muWifiInterfaceTask*, int);
int fn_800FCC84(IfWifiprMngr*);
void fn_800FCC7C(IfWifiprMngr*, int);
void fn_800FCDF8(IfWifiprMngr*, bool);
bool fn_800D4EF0(muWifiInterfaceTask*, wchar_t*, u8*, u32*);
int fn_80110310(int*, int*);
void fn_800FD0F0(IfWifiprMngr*, int);
bool fn_800FD0FC(IfWifiprMngr*);
void fn_800FD108(IfWifiprMngr*);
int fn_800CAA60(muWifiInterfaceTask*, u32);
void fn_800CCCE8(muWifiInterfaceTask*);
void fn_800C856C(muWifiInterfaceTask*, u8);
void fn_800D1E58(muWifiInterfaceTask*, int);
void fn_800FCE00(IfWifiprMngr*);
void fn_800790FC(sndBgmRateSystem*, int);
bool fn_800FCE08(IfWifiprMngr*);
int fn_800CBCB0(muWifiInterfaceTask*, int*);
}

static wchar_t sJoinName[8];

// Each saved line resumes in the switch belonging to its sequence.
ST_OPERATOR_TAG(147);
ST_OPERATOR_TAG(288);
ST_OPERATOR_TAG(298);
ST_OPERATOR_TAG(320);
ST_OPERATOR_TAG(341);
ST_OPERATOR_TAG(358);
ST_OPERATOR_TAG(359);
ST_OPERATOR_TAG(386);
ST_OPERATOR_TAG(396);
ST_OPERATOR_TAG(401);
ST_OPERATOR_TAG(423);
ST_OPERATOR_TAG(424);
ST_OPERATOR_TAG(430);
ST_OPERATOR_TAG(436);
ST_OPERATOR_TAG(453);
ST_OPERATOR_TAG(467);
ST_OPERATOR_TAG(472);
ST_OPERATOR_TAG(499);
ST_OPERATOR_TAG(601);
ST_OPERATOR_TAG(619);
ST_OPERATOR_TAG(629);
ST_OPERATOR_TAG(637);
ST_OPERATOR_TAG(658);
ST_OPERATOR_TAG(676);
ST_OPERATOR_TAG(700);
ST_OPERATOR_TAG(713);
ST_OPERATOR_TAG(743);
ST_OPERATOR_TAG(782);
ST_OPERATOR_TAG(807);
ST_OPERATOR_LAST_TAG(824);
static char sCloseMessage[] = "stOperatorInfoWifiPractice::checkNetworkError() isCloseMatching() && getNumNode()==1\n";

inline bool stOperatorInfoWifiPractice::checkNetworkError() {
    if (!lbl_27_bss_59D8) {
        return false;
    }
    if (m_errorLevel != 0) {
        return true;
    }
    muWifiInterfaceTask* task = g_muWifiInterfaceTask;
    m_errorLevel = task->getNetworkErrorLevel();
    if (m_errorLevel == 0 && task->isCloseMatching() && task->getNumNode() == 1) {
        OSReport(sCloseMessage);
        fn_800CCEC4(task, 0);
        m_errorLevel = 2;
        task->setAppNetworkError(14, 2);
    }
    return m_errorLevel != 0;
}

static inline void closePracticeMenus(IfWifiprMngr* mngr) {
    if (fn_800FD0FC(mngr)) {
        fn_800FD108(mngr);
    }
    if (mngr->getDlgState() != 0) {
        mngr->closeDlg();
    }
}

static inline bool isReady(muWifiInterfaceTask* task, int minPlayers) {
    bool ready = false;
    if (task->unkFD5 >= minPlayers && task->getNumNode() > 1) {
        ready = true;
    }
    return ready;
}

// The main sequence updates the player areas and countdown every frame. The other three
// sequences wait for menu input, the close-matching handshake and the start of the match.
void stOperatorInfoWifiPractice::processBegin() {
    if (!m_isEnableOperation) {
        return;
    }
    scMemoryChange::requestPreloadNetworkCharacter();
    muWifiInterfaceTask* task = getWifiTask();
    IfWifiprMngr* mngr = getWifiManager();
    switch (m_mainSequence.m_line) {
    case 0:
        ST_OPERATOR_SAVE(m_mainSequence, 147);
        // FALL-THROUGH
    case 147:
        checkOnamaeForcePut();
        setLocalPlayerPadMask();
        if (task->m_limitTime == 0) {
            task->m_limitTime = 420;
        }
        // FALL-THROUGH
    case 676:
        if (checkNetworkError()) {
            goto networkError;
        }
        {
            int areas[4];
            int count = 0;
            for (int i = 0; i < m_playerAreaNum; i++) {
                if (task->isMyPlayerArea(i)) {
                    areas[count++] = i;
                } else {
                    updateDispPlayerWifiMenuSeq(i, false);
                }
            }
            bool ready = isReady(task, m_minPlayers);
            if (!m_entryPermitted && m_allowsFriends) {
                m_entryPermitted = true;
                for (int i = 0; i < count; i++) {
                    switch (task->isPermittedEntry(areas[i])) {
                    case 0:
                        m_entryPermitted = false;
                        break;
                    case 1:
                        break;
                    case 2:
                        goto entryDenied;
                    default:
                        m_entryPermitted = false;
                        break;
                    }
                }
            }
            if (!m_entryPermitted) {
                u8 rule = task->getRuleType();
                int message = rule == 0xFF ? 1 : rule + 2;
                if (message != fn_800FCC84(mngr)) {
                    fn_800FCC7C(mngr, message);
                }
                u8 flag = 0;
                u32 time = task->getMeleeRestTime(&flag);
                if (time != m_lastTime) {
                    m_lastTime = time;
                    m_remaining = time;
                }
                if (flag || m_lastTime == -1) {
                    fn_800FCDF8(mngr, false);
                    m_nextBeep = 302;
                } else {
                    mngr->setCntWndStyle(1);
                    mngr->setCntWndTime(m_remaining);
                    if (m_remaining != 0) {
                        m_remaining--;
                    }
                    if (m_nextBeep >= m_remaining) {
                        m_nextBeep -= 60;
                        g_sndSystem->playSE(static_cast<SndID>(10), -1, 0, 0, -1);
                    }
                }
            } else {
                // BYTES: the message index is normalized separately from the countdown visibility.
                int message = static_cast<u32>(ready) != 0;
                if (message != fn_800FCC84(mngr)) {
                    fn_800FCC7C(mngr, message);
                }
                fn_800FCDF8(mngr, ready);
                if (ready) {
                    mngr->setCntWndStyle(0);
                    mngr->setCntWndTime(task->m_limitTime);
                    if (m_nextBeep >= task->m_limitTime) {
                        m_nextBeep -= 60;
                        g_sndSystem->playSE(static_cast<SndID>(10), -1, 0, 0, -1);
                    }
                } else {
                    m_nextBeep = 302;
                }
            }
        }
        switch (m_matchSequence.m_line) {
        case 0:
            ST_OPERATOR_SAVE(m_matchSequence, 288);
            // FALL-THROUGH
        case 288:
        case 472:
            if (m_allowsFriends && !m_joinRequested) {
                m_joinRequested = fn_800D4EF0(task, sJoinName, &m_requestAid, &m_requestPlayer);
            }
            // A join request can interrupt the pause menu. Wait two frames after closing
            // either dialog before restoring player control.
            switch (m_menuSequence.m_line) {
            case 0:
                ST_OPERATOR_SAVE(m_menuSequence, 298);
                // FALL-THROUGH
            case 298:
            case 386:
            case 430:
            checkMenu:
                if (m_bb) {
                    if (m_joinRequested) {
                        lockPlayer();
                        mngr->openJoinFriendDlg(sJoinName);
                        ST_OPERATOR_SAVE(m_menuSequence, 320);
                        break;

                        while (m_bb && mngr->getDlgState() == 1) {
                            if (checkNetworkError()) {
                                goto networkError;
                            }
                            u8 aid;
                            int player;
                            if (task->isCancelApprovalCalled(&aid, &player) && aid == m_requestAid &&
                                player == static_cast<int>(m_requestPlayer)) {
                                goto closeJoinDialog;
                            }
                            ST_OPERATOR_SAVE(m_menuSequence, 341);
                            goto menuDone;
            case 320:
            case 341:;
                        }
                        if (m_bb) {
                            task->answerRequestedEntry(mngr->getDlgState() == 2, m_requestAid, m_requestPlayer);
                        }
                    closeJoinDialog:
                        if (mngr->getDlgState() != 0) {
                            mngr->closeDlg();
                        }
                        ST_OPERATOR_SAVE(m_menuSequence, 358);
                        break;
            case 358:
                        ST_OPERATOR_SAVE(m_menuSequence, 359);
                        break;
            case 359:
                        unlockPlayer();
                        m_joinRequested = false;
                    }
                    int pad;
                    if (fn_80110310(&m_trigger, &pad) && pad >= 0) {
                        goto openInterrupt;
                    }
                } else if (m_isStopRequest) {
                    goto stop;
                }
                ST_OPERATOR_SAVE(m_menuSequence, 386);
                break;
            openInterrupt:
                lockPlayer();
                g_sndSystem->playSE(static_cast<SndID>(0x2054), -1, 0, 0, -1);
                fn_800FD0F0(mngr, m_trigger);
                ST_OPERATOR_SAVE(m_menuSequence, 396);
                break;

                while (m_bb && !m_joinRequested && fn_800FD0FC(mngr)) {
                    ST_OPERATOR_SAVE(m_menuSequence, 401);
                    goto menuDone;
            case 396:
            case 401:;
                }
                if (m_bb && !m_joinRequested && mngr->unk50 == 1) {
                    g_sndSystem->playSE(static_cast<SndID>(0x2052), 0x10000, 0, 0, -1);
                    m_isEnd = true;
                    goto stop;
                }
                if (m_joinRequested) {
                    if (fn_800FD0FC(mngr)) {
                        fn_800FD108(mngr);
                    }
                    goto checkMenu;
                }
                ST_OPERATOR_SAVE(m_menuSequence, 423);
                break;
            case 423:
                ST_OPERATOR_SAVE(m_menuSequence, 424);
                break;
            case 424:
                unlockPlayer();
                ST_OPERATOR_SAVE(m_menuSequence, 430);
                break;
            }
        menuDone:
            switch (m_closeSequence.m_line) {
            case 0:
                ST_OPERATOR_SAVE(m_closeSequence, 436);
                // FALL-THROUGH
            case 436:
            case 453:
                if (m_bb && fn_800CAA60(task, m_15c)) {
                    fn_800CCCE8(task);
                    u8 aid = Network::getMyAID();
                    if (aid == 0xff) {
                        aid = 4;
                    }
                    task->m_aidInfos[aid].unk55 = 4;
                    task->sendAIDInfo(false, 0xfe);
                } else {
                    ST_OPERATOR_SAVE(m_closeSequence, 453);
                    break;
                }
                // FALL-THROUGH
            case 467:
                if (m_bb && task->isCompleteCloseMatchingAllNode()) {
                    goto waitForPlayers;
                }
                ST_OPERATOR_SAVE(m_closeSequence, 467);
                break;
            }
            ST_OPERATOR_SAVE(m_matchSequence, 472);
            break;

        waitForPlayers:
            closePracticeMenus(mngr);
            while (!task->isWifiPreloadCharacter()) {
                if (checkNetworkError()) {
                    goto networkError;
                }
                ST_OPERATOR_SAVE(m_matchSequence, 499);
                goto matchDone;
        case 499:;
            }
            closePracticeMenus(mngr);
            while (!task->fn_800D8D60()) {
                if (checkNetworkError()) {
                    goto networkError;
                }
                ST_OPERATOR_SAVE(m_matchSequence, 601);
                goto matchDone;
        case 601:;
            }
            fn_800C856C(task, 0);
            while (!task->isPlayerAssignRecieved()) {
                if (checkNetworkError()) {
                    goto networkError;
                }
                ST_OPERATOR_SAVE(m_matchSequence, 619);
                goto matchDone;
        case 619:;
            }
            fn_800D1E58(task, 1);
            ST_OPERATOR_SAVE(m_matchSequence, 629);
            break;

            while (!task->isStageSyncFlagSet(1)) {
                if (checkNetworkError()) {
                    goto networkError;
                }
                ST_OPERATOR_SAVE(m_matchSequence, 637);
                goto matchDone;
        case 629:
        case 637:;
            }
            fn_800FCE00(mngr);
            fn_800790FC(lbl_805A01D8, 0);
            g_sndSystem->playSE(static_cast<SndID>(22), 0x10000, 0, 0, -1);
            lockPlayer();
            while (!fn_800FCE08(mngr)) {
                if (checkNetworkError()) {
                    goto networkError;
                }
                ST_OPERATOR_SAVE(m_matchSequence, 658);
                goto matchDone;
        case 658:;
            }
            m_endType = 1;
            goto stop;
        }
    matchDone:
        ST_OPERATOR_SAVE(m_mainSequence, 676);
        break;

    networkError:
        unk2C_b1 = false;
        while (g_gfApplication->unkD0.isActive()) {
            if (m_isStopRequest) {
                goto stop;
            }
            ST_OPERATOR_SAVE(m_mainSequence, 700);
            return;
    case 700:;
        }
        m_isError = true;
        g_sndSystem->playSE(static_cast<SndID>(34), 0x10000, 0, 0, -1);
        while (!ntFriendInfoSave::isNotSaving()) {
            ST_OPERATOR_SAVE(m_mainSequence, 713);
            return;
    case 713:;
        }
        int errorCode;
        int error;
        error = fn_800CBCB0(task, &errorCode);
        closePracticeMenus(mngr);
        mngr->openDlg(1, muWifiInterfaceTask::getErrorMsgID(error), 0);
        if (muWifiInterfaceTask::haveErrorCode(error)) {
            mngr->setDlgDWCErrorCode(errorCode);
        }
        while (mngr->getDlgState() == 1) {
            ST_OPERATOR_SAVE(m_mainSequence, 743);
            return;
    case 743:;
        }
        if (mngr->getDlgState() != 0) {
            mngr->closeDlg();
        }
        goto stop;

    entryDenied:
        m_entryPermitted = false;
        unk2C_b1 = false;
        m_isError = true;
        m_errorLevel = 2;
        while (g_gfApplication->unkD0.isActive()) {
            if (m_isStopRequest) {
                goto stop;
            }
            ST_OPERATOR_SAVE(m_mainSequence, 782);
            return;
    case 782:;
        }
        g_sndSystem->playSE(static_cast<SndID>(34), 0x10000, 0, 0, -1);
        closePracticeMenus(mngr);
        mngr->openDlg(1, 27, 0);
        while (mngr->getDlgState() == 1) {
            ST_OPERATOR_SAVE(m_mainSequence, 807);
            return;
    case 807:;
        }
        if (mngr->getDlgState() != 0) {
            mngr->closeDlg();
        }
    stop:
        m_isEnableOperation = false;
        ST_OPERATOR_SAVE(m_mainSequence, 824);
        break;
    }
}


// Tells the other machines this one is ready (AID info state 3), then sets up every player area that is not local.
void stOperatorInfoWifiPractice::startOperator() {
    muWifiInterfaceTask* task = g_muWifiInterfaceTask;
    u8 aid = Network::getMyAID();
    if (aid == 0xff) {
        aid = 4;
    }
    task->m_aidInfos[aid].unk55 = 3;
    task->sendAIDInfo(false, 0xfe);
    for (int i = 0; i < m_playerAreaNum; i++) {
        if (!task->isMyPlayerArea(i)) {
            updateDispPlayerWifiMenuSeq(i, true);
        }
    }
    m_isEnableOperation = true;
}

// Shows the Wi-Fi state of one player area on the HUD when
// it changed (or always, when forced; a forced update is silent). True when the area has any state but "accept".
bool stOperatorInfoWifiPractice::updateDispPlayerWifiMenuSeq(int area, bool isForced) {
    muWifiInterfaceTask* task = g_muWifiInterfaceTask;
    IfWifiprMngr* mngr = getWifiManager();
    int state = task->getMeleeMenuSeq(area);
    if (state == 0 && task->isCloseMatching()) {
        state = 5;
    }
    if (isForced || state != m_11c[area]) {
        m_11c[area] = state;
        switch (state) {
        case 0:
            if (isForced) {
                mngr->setPlayerWiFiStateAccept(area);
            } else {
                mngr->setPlayerWiFiStateEscape(area);
                g_sndSystem->playSE(static_cast<SndID>(0x2052), -1, 0, 0, -1);
            }
            break;
        case 1:
            mngr->setPlayerWiFiStateSelChar(area);
            g_sndSystem->playSE(static_cast<SndID>(0x2051), -1, 0, 0, -1);
            break;
        case 2:
            mngr->setPlayerWiFiStateSelStage(area);
            break;
        case 3:
            mngr->setPlayerWiFiStatePractice(area);
            break;
        case 4:
            mngr->setPlayerWiFiStateMelee(area);
            break;
        case 5:
            mngr->setPlayerWiFiStateNone(area);
            break;
        }
    }
    return m_11c[area] != 0;
}

// The end type: on a network error it follows the error level (1: 4, 0 and 2: 5, 3: 6; anything else is reported and
// gives 5).
u32 stOperatorInfoWifiPractice::getEndType() const {
    if (m_isError) {
        muWifiInterfaceTask* task = g_muWifiInterfaceTask;
        switch (task->getNetworkErrorLevel()) {
        case 1:
            return 4;
        default:
            OSReport("stOperatorInfoWifiPractice:: unknown error code %d  and return MENU_PREVIOUS\n",
                     task->getNetworkErrorLevel());
        case 0:
        case 2:
            return 5;
        case 3:
            return 6;
        }
    }
    if (m_isEnd) {
        return 3;
    }
    return m_endType;
}

bool stOperatorInfoWifiPractice::isError() {
    return m_isError;
}

u32 stOperatorInfoWifiPractice::getErrorLevel() {
    return m_errorLevel;
}

bool stOperatorInfoWifiPractice::isEnableOperation() {
    return m_isEnableOperation;
}

void stOperatorInfoWifiPractice::stopOperatorRequest() {
    m_isStopRequest = true;
}
