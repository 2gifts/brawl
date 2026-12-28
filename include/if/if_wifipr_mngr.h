// Local BrawlHeaders shadow for the Wi-Fi practice HUD, countdown and dialogs.

#pragma once

#include <StaticAssert.h>
#include <nw4r/g3d/g3d_resfile.h>
#include <types.h>

class IfWifiprCenter;
class IfWifiprPlayer;
class IfWifiIntrMenu;
class ifWifiprTask;
class muWifiCntWndTask;
class muNoticeWndTask;
namespace nw4r { namespace g3d { class ScnGroup; } }

class IfWifiprMngr {
public:
    void main();
    static IfWifiprMngr* create();
    void createModel();
    void destroyModel();
    void startMelee();
    void setPlayerWiFiStateNone(int playerNo);
    void setPlayerWiFiStateAccept(int playerNo);
    void setPlayerWiFiStateSelChar(int playerNo);
    void setPlayerWiFiStateSelStage(int playerNo);
    void setPlayerWiFiStatePractice(int playerNo);
    void setPlayerWiFiStateEscape(int playerNo);
    void setPlayerWiFiStateMelee(int playerNo);
    void setCntWndTime(int frames);
    void setCntWndStyle(int style);
    void openDlg(int useSecondMsg, int msgId, int kind);
    void closeDlg();
    int getDlgState();
    void setDlgDWCErrorCode(int code);
    void openJoinFriendDlg(const wchar_t* name);

    // Layout from if_wifipr_mngr.cpp. The interrupt menu writes its result to unk50.
    u8 m_resLoaded : 1;
    u8 unk1[7];
    nw4r::g3d::ResFile unk8;
    nw4r::g3d::ResFile unkC;
    nw4r::g3d::ResFile unk10;
    nw4r::g3d::ScnGroup* unk14;
    IfWifiprCenter* m_center;
    IfWifiprPlayer* m_players[7];
    IfWifiIntrMenu* m_intrMenu;
    ifWifiprTask* m_task;
    muWifiCntWndTask* m_cntWnd;
    muNoticeWndTask* m_notice;
    void* unk48;
    void* unk4C;
    u8 unk50;
    u8 unk51[3];
    u32 m_files[5];
};
static_assert(sizeof(IfWifiprMngr) == 0x68, "IfWifiprMngr layout");

extern IfWifiprMngr* g_IfWifiprMngr;
