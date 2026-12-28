#pragma once

#include <StaticAssert.h>
#include <st/operator/st_operator_info.h>
#include <st/operator/st_operator_sequence.h>
#include <types.h>

// The info operator of the Wi-Fi practice room (the class of st_operator_info_wifi_practice.cpp, for the scenes that make one).
class stOperatorInfoWifiPractice : public stOperatorInfo {
public:
    char _11b;
    s32 m_11c[4];                        // 0x11C HYPOTHESIS: four words cleared by the constructor
    stOperatorSequence m_mainSequence;   // 0x12C
    stOperatorSequence m_matchSequence;  // 0x134
    stOperatorSequence m_menuSequence;   // 0x13C
    stOperatorSequence m_closeSequence;  // 0x144
    bool m_isError;                      // 0x14C
    bool m_isEnd;                        // 0x14D HYPOTHESIS: getEndType answers 3 when set
    u8 m_endType;                        // 0x14E
    bool m_isEnableOperation;            // 0x14F
    bool m_isStopRequest;                // 0x150
    u8 m_151;                            // 0x151
    u32 m_errorLevel;                    // 0x154
    int m_trigger;                       // 0x158
    u32 m_15c;                           // 0x15C HYPOTHESIS: set from the game mode
    bool m_allowsFriends;                // 0x160
    bool m_joinRequested;                // 0x161
    bool m_entryPermitted;               // 0x162
    u32 m_164;                           // 0x164
    s32 m_playerAreaNum;                 // 0x168 HYPOTHESIS: the number of player areas walked by startOperator
    s32 m_minPlayers;                    // 0x16C
    s32 m_nextBeep;                      // 0x170
    s32 m_remaining;                     // 0x174
    u32 m_lastTime;                      // 0x178
    u8 m_requestAid;                     // 0x17C
    u32 m_requestPlayer;                 // 0x180

    stOperatorInfoWifiPractice();

    virtual void processBegin();
    virtual ~stOperatorInfoWifiPractice();
    virtual void startOperator();
    virtual void stopOperatorRequest();
    virtual bool isEnableOperation();
    virtual u32 getEndType() const;
    virtual u32 getErrorLevel();
    virtual bool isError();

    bool updateDispPlayerWifiMenuSeq(int area, bool isForced);
    bool checkNetworkError();
};
static_assert(sizeof(stOperatorInfoWifiPractice) == 0x184, "Class is wrong size!");
