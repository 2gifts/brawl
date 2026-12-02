#pragma once
// Local BrawlHeaders shadow: adds the sticker menu task's pad handling and its window classes.

#include <StaticAssert.h>
#include <gf/gf_archive.h>
#include <gf/gf_task.h>
#include <types.h>
#ifdef MU_ADV_SEAL_IMPL
#include <mu/mu_object.h>
#endif

class gfPadStatus;

struct muAdvSealTaskParam {
    u32 unk0;
    u32 unk4;
};
static_assert(sizeof(muAdvSealTaskParam) == 0x8, "Size is the wrong size!");

#ifdef MU_ADV_SEAL_IMPL
// The sticker list window (owned sticker kinds and counts).
class muAdvSealWinList {
public:
    struct Item {
        const u32* m_data;  // 0x0 HYPOTHESIS: the sticker record (its id first)
        s16 m_count;        // 0x4
    };

    Item m_items[0x500];        // 0x0
    int m_numItems;             // 0x2800
    char _2804[0x3C09 - 0x2804];
    u8 m_flags;                 // 0x3C09 0x8 | 0x4: the list must be redrawn
    char _3C0A[0x3CB0 - 0x3C0A];
    int m_sortKind;             // 0x3CB0
    int m_sortOrder;            // 0x3CB4
    char _3CB8[0x3CC4 - 0x3CB8];
    int unk3CC4;                // 0x3CC4
    char _3CC8[0x3DA4 - 0x3CC8];

    void list_sort(int kind, int order);
    void list_sort_kind(int kind, int order);
    bool add_seal_num(u32 id, int num);
};
static_assert(sizeof(muAdvSealWinList) == 0x3DA4, "Class is wrong size!");

class muAdvSealWinMount {
public:
    char _0[0xC];
    s32 m_curIdx;               // 0xC
    char _10[0x1693C - 0x10];
    bool m_isFinish;            // 0x1693C
    char _1693D[3];
    u32 m_effect16940;          // 0x16940
    char _16944[0x16A60 - 0x16944];
};
static_assert(sizeof(muAdvSealWinMount) == 0x16A60, "Class is wrong size!");

struct muAdvSealTask : public gfTask {
    u32 unk40;                  // 0x40
    u8 m_padKind;               // 0x44 HYPOTHESIS: 1 when the menu is driven by the Wii Remote held sideways
    char _45[0x6A6 - 0x45];
    u8 unk6A6;                  // 0x6A6
    char _6A7[0x6D8 - 0x6A7];
    muAdvSealWinList m_winList; // 0x6D8
    muAdvSealWinMount m_winMount; // 0x447C
    char _1AEDC[0x1AF0C - 0x1AEDC];
    MuObject** m_modelPtr0;     // 0x1AF0C
    MuObject** m_modelPtr1;     // 0x1AF10
    MuObject** m_modelPtr2;     // 0x1AF14
    char _1AF18[0x1AF28 - 0x1AF18];
    s8 m_resultState;           // 0x1AF28
    char _1AF29[2];
    u8 m_resultTimer;           // 0x1AF2B
    char _1AF2C[0x1AF94 - 0x1AF2C];
    u32 m_effect1AF94;          // 0x1AF94
    u32 m_effect1AF98;          // 0x1AF98
    u32 m_effect1AF9C;          // 0x1AF9C
    u32 m_effect1AFA0;          // 0x1AFA0
    u32 m_effect1AFA4;          // 0x1AFA4
    char _1AFA8[0x1AFDC - 0x1AFA8];
    u32 m_effect1AFDC;          // 0x1AFDC
    char _1AFE0[0x1B000 - 0x1AFE0];
    s32 m_infoAnmState;         // 0x1B000
    char _1B004[0x1B00C - 0x1B004];
    s32 m_savedSortKind;        // 0x1B00C
    s32 m_savedSortOrder;       // 0x1B010
    gfArchive* m_archive;       // 0x1B014

    static void getResourcePackData(const char** ppath, u32* psize);
    static muAdvSealTask* create(const muAdvSealTaskParam* param, gfArchive* arc);
    static void set_info_anm(int idx);
    void end_result();
    void set_pad_type(const gfPadStatus* pad);
};
static_assert(sizeof(muAdvSealTask) == 0x1B018, "Size is the wrong size!");
#else
struct muAdvSealTask : public gfTask {
    u32 unk40;
    u8 m_padKind; // 0x44 HYPOTHESIS: 1 when the menu is driven by the Wii Remote held sideways

    static void getResourcePackData(const char** ppath, u32* psize);
    static muAdvSealTask* create(const muAdvSealTaskParam* param, gfArchive* arc);
    void set_pad_type(const gfPadStatus* pad);
};
// TODO size

// The sticker list window (owned sticker kinds and counts).
class muAdvSealWinList {
public:
    struct Item {
        const u32* m_data;  // 0x0 HYPOTHESIS: the sticker record (its id first)
        s16 m_count;        // 0x4
    };

    Item m_items[0x500];    // 0x0
    int m_numItems;         // 0x2800
    char _2804[0x3C09 - 0x2804];
    u8 m_flags;             // 0x3C09 0x8 | 0x4: the list must be redrawn
    char _3C0A[0x3CB0 - 0x3C0A];
    int m_sortKind;         // 0x3CB0
    int m_sortOrder;        // 0x3CB4

    void list_sort(int kind, int order);
    void list_sort_kind(int kind, int order);
    bool add_seal_num(u32 id, int num);
};
#endif
