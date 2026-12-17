#pragma once

#include <StaticAssert.h>
#include <types.h>

// Local shadow of BrawlHeaders' gf/gf_homemenu.h: adds loadResource and releaseResource (names from the sora map), the home menu lifecycle and status declarations and layout.
class gfHomeMenu {
public:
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
    bool returnStatus();

    // HYPOTHESIS: remaining layout and bitfield meanings are unclassified.
    u8 unk0[0x9C];
    s32 unk9C; // HYPOTHESIS: nonzero blocks the HOME Menu (setBan)
    u32 m_fadeStartTick; // 0xA0 OSGetTick() when the volume fade of loadResourceCore started
    float m_bgmVolume;   // 0xA4 sndSystem BGM volume saved when the HOME Menu opens
    float m_seVolume;    // 0xA8 sndSystem SE volume saved when the HOME Menu opens
    u32 unkAC; // HYPOTHESIS: a gfFileIOHandle (only its destructor uses it)
    union {
        struct {
            s32 unkB0Hi : 4;
            s32 unkB0Mode : 4;
            u32 unkB0Lo : 24;
        } unkB0;
        struct {
            u8 unkB0Byte;
            u8 unkB1Hi : 2;
            u8 unkB1_20 : 1;
            u8 unkB1_10 : 1;
            u8 unkB1Lo : 4;
            u8 unkB2[2];
        };
        struct {
            u32 : 13;
            u32 m_banFlags : 7; // one bit per reason the HOME Menu is banned (setBan)
            u32 : 12;
        } unkB0Ban;
    };
    s32 unkB4; // HYPOTHESIS: a frame countdown (nonzero blocks the HOME Menu in setBan)
    u8 unkB8[0xC];
};
// TODO size assertion

extern gfHomeMenu* g_gfHomeMenu;
