#pragma once

#include <StaticAssert.h>
#include <types.h>

// Local shadow of BrawlHeaders' gf/gf_homemenu.h: adds loadResource and releaseResource (names from the sora map), the home menu lifecycle and status declarations and layout.
#ifdef GF_HOMEMENU_LAYOUT
#include <gf/gf_callback.h>
#include <gf/gf_file_io_handle.h>
#include <gf/gf_system_callback.h>
#include <mt/mt_vector.h>
#include <revolution/TPL.h>

// The two structures the HOME Menu library takes (names from its public HBMTypes.h).
struct HBMDataInfo {
    void* layoutBuf;
    void* spkSeBuf;
    void* msgBuf;
    void* configBuf;
    void* mem;
    int (*sound_callback)(int event, int arg);
    BOOL backFlag;
    int region;
    BOOL cursor;
    int messageFlag;
    u32 configBufSize;
    u32 memSize;
    float frameDelta;
    Vec2f adjust;
    void* pAllocator;
};

struct HBMKPadData {
    void* kpad;
    Vec2f pos;
    u32 use_devtype;
};

struct HBMControllerData {
    HBMKPadData wiiCon[4];
};

// The layout with its two bases (the vtable has a second part at 0x10), for gf_homemenu.cpp only: the other units
// would get the inline destructors of the bases.
class gfHomeMenu : public gfCallBack, public gfReturnStatusCallback {
public:
    gfHomeMenu();
#else
class gfHomeMenu {
public:
#endif
    bool setBan(u32 p1, u32 p2);
    void kill();
    void start();
    // HYPOTHESIS: loads the files of the HOME Menu again after releaseResource.
    void loadResource();
    // HYPOTHESIS: frees the memory of the HOME Menu (the Wi-Fi interface needs it); false while it cannot.
    bool releaseResource();
    void userProc();
    // Fades the game sound out (state 1-3) and back in (state 4-5) around the HOME Menu (map name).
    void loadResourceCore();
#ifdef GF_HOMEMENU_LAYOUT
    bool returnStatus() const;

    HBMDataInfo m_dataInfo;         // 0x10
    HBMControllerData m_controller; // 0x50
    void* unk90;
    TPLPalette* m_iconPalette; // 0x94 HomeBtnIcon, the icon shown while the HOME Menu is banned
    void* m_soundBuffer;       // 0x98 the work memory of HBMCreateMemorySound
#else
    bool returnStatus();

    // HYPOTHESIS: remaining layout and bitfield meanings are unclassified.
    u8 unk0[0x9C];
#endif
    s32 unk9C; // HYPOTHESIS: nonzero blocks the HOME Menu (setBan)
    u32 m_fadeStartTick; // 0xA0 OSGetTick() when the volume fade of loadResourceCore started
    float m_bgmVolume;   // 0xA4 sndSystem BGM volume saved when the HOME Menu opens
    float m_seVolume;    // 0xA8 sndSystem SE volume saved when the HOME Menu opens
#ifdef GF_HOMEMENU_LAYOUT
    gfFileIOHandle m_fileHandle; // 0xAC
#else
    u32 unkAC; // HYPOTHESIS: a gfFileIOHandle (only its destructor uses it)
#endif
    union {
        struct {
            s32 unkB0Hi : 4;
            s32 unkB0Mode : 4;
            u32 unkB0Lo : 24;
        } unkB0;
        struct {
            u8 unkB0Byte;
            u8 unkB1Wide : 1; // the screen is wider than 4:3
            u8 unkB1_40 : 1; // HYPOTHESIS: the frame buffer flag saved while the menu is open
            u8 unkB1_20 : 1;
            u8 unkB1_10 : 1;
            u8 m_isBanIconShown : 1; // set when HOME is pressed while it is banned
            u8 unkB1Lo : 3;
            u8 unkB2[2];
        };
        struct {
            u32 : 13;
            u32 m_banFlags : 7; // one bit per reason the HOME Menu is banned (setBan)
            u32 : 12;
        } unkB0Ban;
    };
    s32 unkB4; // HYPOTHESIS: a frame countdown (nonzero blocks the HOME Menu in setBan)
    u8 unkB8;
    u32 m_banIconStartTick; // 0xBC OSGetTick() when HOME was pressed while it is banned
    u8 unkC0;
    bool m_isMoviePaused; // 0xC1 the HOME Menu paused the movie player
};
// TODO size assertion

extern gfHomeMenu* g_gfHomeMenu;
