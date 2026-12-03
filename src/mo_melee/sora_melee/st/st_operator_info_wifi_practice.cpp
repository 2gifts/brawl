#include <st/operator/st_operator_info.h>
#define MU_WIFI_INTERFACE_TASK_INTERNAL
#include <mu/wifi/mu_wifi_interface.h>
#include <nt/network.h>
#include <revolution/OS.h>
#include <types.h>

// The Wi-Fi practice info operator (sora_melee 0x258FBC..0x25A62C; processBegin, the constructor and the network error check
// are not decompiled yet).
class stOperatorInfoWifiPractice : public stOperatorInfo {
public:
    char _11b;
    s32 m_11c[4];             // 0x11C HYPOTHESIS: four words cleared by the constructor
    struct Entry {
        u32 m_a;
        u32 m_b;
    } m_12c[4];               // 0x12C HYPOTHESIS: four (id, value) pairs, the id read from lbl_27_data_536E8
    bool m_isError;           // 0x14C
    bool m_isEnd;             // 0x14D HYPOTHESIS: getEndType answers 3 when set
    u8 m_endType;             // 0x14E
    bool m_isEnableOperation; // 0x14F
    bool m_isStopRequest;     // 0x150
    u8 m_151;                 // 0x151
    u32 m_errorLevel;         // 0x154
    u32 m_158;                // 0x158
    u32 m_15c;                // 0x15C HYPOTHESIS: set from the game mode
    bool m_160;               // 0x160
    bool m_161;               // 0x161
    bool m_162;               // 0x162
    u32 m_164;                // 0x164
    s32 m_playerAreaNum;      // 0x168 HYPOTHESIS: the number of player areas walked by startOperator
    s32 m_16c;                // 0x16C
    s32 m_170;                // 0x170
    s32 m_174;                // 0x174
    s32 m_178;                // 0x178

    stOperatorInfoWifiPractice();

    virtual void processBegin();
    virtual ~stOperatorInfoWifiPractice();
    virtual void startOperator();
    virtual void stopOperatorRequest();
    virtual bool isEnableOperation();
    virtual u32 getEndType();
    virtual u32 getErrorLevel();
    virtual bool isError();
};

// TODO: clean up - the report format of the unit, referenced by its label until the unit's data is split.
extern "C" const char lbl_27_data_53814[];

// TODO: clean up - MATCH-ONLY: the original inlines the (empty) stOperatorInfo destructor into the derived one, which
// then calls ~stOperator directly; the header declares it out of line, so this unit redeclares it inline.
inline stOperatorInfo::~stOperatorInfo() { }

stOperatorInfoWifiPractice::~stOperatorInfoWifiPractice() { }

extern "C" u32 lbl_27_data_536E8;

stOperatorInfoWifiPractice::stOperatorInfoWifiPractice() : stOperatorInfo("StOperatorInfoWifiPractice") {
    for (int i = 0; i < 4; i++) {
        m_12c[i].m_a = lbl_27_data_536E8;
        m_12c[i].m_b = 0;
    }
    m_isError = false;
    m_isEnd = false;
    m_endType = 0;
    m_isEnableOperation = false;
    m_isStopRequest = false;
    m_151 = 0;
    m_errorLevel = 0;
    m_158 = 0;
    m_160 = false;
    m_161 = false;
    m_162 = false;
    m_playerAreaNum = 4;
    m_16c = 2;
    m_170 = 0x12e;
    m_174 = -1;
    m_178 = -1;
    m_11c[0] = 0;
    m_11c[1] = 0;
    m_11c[2] = 0;
    m_11c[3] = 0;
    switch (m_condition->m_meleeInitData.m_gameMode) {
    case Game_Mode_Net_Friend_Practice:
        m_15c = 0;
        m_160 = true;
        break;
    case Game_Mode_Net_Kumite_Practice:
        m_playerAreaNum = 2;
        m_160 = true;
        m_15c = 1;
        break;
    case Game_Mode_Net_Homerun_Practice:
        m_15c = 2;
        m_160 = true;
        m_playerAreaNum = 2;
        break;
    case Game_Mode_Net_Okiraku_Practice:
        m_15c = 5;
        m_151 = 1;
        m_162 = true;
        break;
    case Game_Mode_Net_Team_Practice:
        m_15c = 7;
        m_162 = true;
        m_16c = 4;
        break;
    }
}

// The end type: on a network error it follows the error level (1: 4, 0 and 2: 5, 3: 6; anything else is reported and
// gives 5).
u32 stOperatorInfoWifiPractice::getEndType() {
    if (m_isError) {
        muWifiInterfaceTask* task = g_muWifiInterfaceTask;
        switch (task->getNetworkErrorLevel()) {
        case 1:
            return 4;
        default:
            OSReport(lbl_27_data_53814, task->getNetworkErrorLevel());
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

// TODO: clean up - placeholder fn_ name for the member at 0x25A3BC (sets up the Wi-Fi state of one player area).
extern "C" void fn_27_25A3BC(stOperatorInfoWifiPractice* self, int area, int);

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
            fn_27_25A3BC(this, i, 1);
        }
    }
    m_isEnableOperation = true;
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
