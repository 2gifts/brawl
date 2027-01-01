#include <gm/gm_common.h>
#include <gm/gm_global.h>
#include <gm/gm_hide_lib.h>
#include <types.h>
#include <gm/gm_lib.h>

// gmAddFigure (the map name); src/sora/gm/gm_common.cpp calls it by this stand-in name.
extern "C" void fn_80052704(int id, int num);
// gmAddSeal (the map name); src/sora/gm/gm_common.cpp calls it by this stand-in name.
extern "C" void fn_80052AC0(int id, int num);
// gmSetBGMIDUseEnable (the map name); src/sora/ad/ad_keep_manager.cpp calls it by this stand-in name.
extern "C" void gmSetBGMIDUseEnable__FUl(u32 id);

// MATCH-ONLY: the unit's first three constant tables are defined here, in the original's order, so that the local
// arrays of fn_8005925C sit at the original's offsets from the unit's rodata base.
extern const struct {
    struct {
        u32 unk0;
        int unk4;
    } unk0[14];
} lbl_80406E28 = {{{5, 0}, {10, 1}, {22, 2}, {50, 3}, {70, 4}, {100, 5}, {130, 6}, {160, 7}, {200, 8}, {250, 9}, {300, 10}, {350, 11}, {400, 12}, {450, 13}}};

extern const struct {
    struct {
        u16 unk0[5];
    } unk0;
    u16 unkA[3];
} lbl_80406E98 = {{{0x78, 0x28E, 0xB7, 0x209, 0x2A5}}};

namespace jj_80058C48 {
struct OriginalIds { int values[10]; };
extern "C" const OriginalIds lbl_80406EA8 = {{0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2F, 0x31, 0x32, 0x30, 0x2E}};
}

// Seal and figure unlock tables (clear-get list id, seal/figure id), at the head of the unit's .data.
namespace jj_80056B70 {
struct FigureEntry {
    u16 key;
    u16 value;
};
extern "C" FigureEntry lbl_8042DC18[40] = {{0x190, 0xE9}, {0x198, 0x1B}, {0x18D, 0x18}, {0x11, 0x1FE}, {0x7, 0x26A}, {0x13, 0x74}, {0x2, 0x1E9}, {0xD, 0x135}, {0x2C, 0x27E}, {0x2F, 0x80}, {0x23, 0x1F1}, {0x3C, 0x14}, {0x40, 0xF4}, {0x67, 0x13B}, {0x68, 0x1A1}, {0x6F, 0x26}, {0x74, 0x6D}, {0x78, 0x260}, {0x84, 0xB1}, {0x86, 0x279}, {0x93, 0x1C0}, {0x96, 0x277}, {0x9D, 0x2B6}, {0xA5, 0x19}, {0xAA, 0x2B9}, {0xCD, 0x263}, {0x112, 0x3D}, {0x12C, 0x14D}, {0x12D, 0xD6}, {0x12E, 0xAB}, {0x138, 0xF5}, {0x139, 0x96}, {0x148, 0x16E}, {0x151, 0xDE}, {0x143, 0x21}, {0x15C, 0x165}, {0x156, 0x2A2}, {0x173, 0x263}, {0x17B, 0x1}, {0x17F, 0x290}};
extern "C" FigureEntry lbl_8042DCB8[145] = {{0x196, 0x6D}, {0x18A, 0xA6}, {0x18C, 0x8B}, {0x191, 0xBF}, {0x1A1, 0x8B}, {0x14, 0xA6}, {0x16, 0x8B}, {0x18, 0xBF}, {0x5, 0x91}, {0x8, 0x102}, {0xB, 0xBD}, {0x12, 0x81}, {0xF, 0x9F}, {0x21, 0x10C}, {0x26, 0x1A7}, {0x37, 0x9D}, {0x20, 0x9E}, {0x20, 0x9E}, {0xF, 0x9F}, {0x1B, 0x105}, {0x1F, 0x227}, {0x3D, 0xAD}, {0x3B, 0xFD}, {0x3E, 0x106}, {0x43, 0x83}, {0x46, 0x20F}, {0x44, 0xAB}, {0x45, 0xAB}, {0x49, 0xAB}, {0x4C, 0x184}, {0x56, 0x181}, {0x50, 0x1BC}, {0x57, 0x1A5}, {0x5B, 0xA7}, {0x58, 0x1B9}, {0x5C, 0xFE}, {0x5D, 0x1B0}, {0x5E, 0xC6}, {0x5F, 0x1A2}, {0x63, 0x80}, {0x64, 0x10B}, {0x5F, 0x1A2}, {0x6B, 0x224}, {0x77, 0x1B8}, {0x7B, 0xC6}, {0x7D, 0xB2}, {0x7A, 0x102}, {0x7C, 0xFF}, {0x85, 0xCD}, {0x8C, 0xF0}, {0x8B, 0x19F}, {0x8D, 0x210}, {0x91, 0x1E3}, {0x8F, 0x186}, {0x95, 0x93}, {0x94, 0x225}, {0x98, 0x1A8}, {0xA1, 0x5E}, {0x9E, 0x1E1}, {0xA0, 0x231}, {0xA2, 0x199}, {0xA3, 0xFF}, {0xA7, 0x1BE}, {0xA6, 0xD2}, {0xAD, 0x22F}, {0xA4, 0x1E6}, {0xB1, 0x243}, {0xAB, 0x10D}, {0xB0, 0x92}, {0xB4, 0x1C5}, {0xB8, 0x26D}, {0xC6, 0x7F}, {0xCE, 0xA6}, {0xD1, 0xA1}, {0xE7, 0x97}, {0xF1, 0x131}, {0xF2, 0x132}, {0x128, 0x1B0}, {0xE4, 0x9F}, {0xF7, 0xC7}, {0xF4, 0xFF}, {0xF8, 0x12B}, {0xF0, 0x1B2}, {0xF5, 0x1D5}, {0xF6, 0x1D6}, {0xFC, 0xB1}, {0xFE, 0x113}, {0x109, 0x113}, {0x105, 0x9D}, {0x106, 0x121}, {0x107, 0x122}, {0x103, 0x1E7}, {0x10A, 0xC9}, {0x110, 0x10A}, {0x10D, 0x124}, {0x111, 0x19D}, {0x118, 0x9F}, {0x115, 0xA6}, {0x117, 0xBD}, {0x116, 0x102}, {0x119, 0x9E}, {0x124, 0x189}, {0x118, 0xBF}, {0x128, 0x1B9}, {0x126, 0x105}, {0x12B, 0x180}, {0x129, 0x55}, {0xFD, 0x10D}, {0x10C, 0x10D}, {0x12F, 0x1B4}, {0x132, 0xFF}, {0x133, 0x115}, {0x130, 0x1B0}, {0x137, 0x1A2}, {0x13A, 0x118}, {0x142, 0x258}, {0x13C, 0xC7}, {0x13F, 0x101}, {0x140, 0x101}, {0x13E, 0x101}, {0x141, 0x10D}, {0x14B, 0x1A3}, {0x147, 0xE6}, {0x145, 0xB1}, {0x146, 0x1A6}, {0x159, 0x143}, {0x14F, 0x1A4}, {0x14D, 0x26C}, {0x158, 0x23B}, {0x153, 0xD3}, {0x162, 0xE2}, {0x161, 0xE1}, {0x160, 0x112}, {0x15D, 0x257}, {0x15B, 0x1A5}, {0x167, 0x1DA}, {0x168, 0x243}, {0x166, 0x256}, {0x17A, 0x1C4}, {0x180, 0x146}, {0x179, 0x255}, {0x185, 0x22D}, {0x17D, 0x19C}, {0x17E, 0x270}, {0x181, 0x26F}};
}

namespace {
void gmCheckClearGetCondition();
void gmCheckInfoCondition();
void gmCheckRareUP();
}

// (checkEvent, checkHomerun, checkKumite, checkStage, checkTarget) keep their int stand-in signatures; the image
// compares their results unsigned, as with the bool checks, hence the 1U.
extern "C" int fn_8005925C(int condition);
extern "C" int fn_80058320(int condition);
extern "C" int fn_80058544(int condition);
extern "C" int fn_800589C8(int condition);
extern "C" int fn_80058C48(int condition);
extern "C" int fn_80058F64(int condition);
extern "C" s32 fn_800596EC(s32 condition);
extern "C" s32 fn_80059890(s32 condition);
extern "C" s32 fn_80059C00(s32 condition);
extern "C" s32 fn_80059F94(s32 condition);
bool checkAllstar(int condition);
bool checkBossBattle(int condition);
bool checkSimple(int condition);
bool checkMeleeEtc(int condition);
bool checkTraining(int condition);
bool checkInfo_advFigure(int condition);

int gmCheckChallengerToVsMelee() {
    u32* flags = g_GameGlobal->getCharaAppFlag();
    u32 count = gmGetOfflineVsMeleeTotalCount();
    __typeof__(lbl_80406E28) entries = lbl_80406E28;
    for (int i = 13; i >= 0; --i) {
        if (count >= entries.unk0[i].unk0) {
            int kind = entries.unk0[i].unk4;
            int bit = kind * 3 + 1;
            if (!(flags[bit / 32] & (1 << (bit % 32)))) {
                bit = kind * 3;
                flags[bit / 32] |= 1 << (bit % 32);
                return kind;
            }
        }
    }
    return -1;
}

void gmCheckHideCondition() {
    gmCheckSoftList();
    gmCheckClearGetCondition();
    gmCheckInfoCondition();
    gmCheckRareUP();
}

// TODO: clean up, give variables real names
extern "C" void fn_800569F8(void) {}

void gmActionOpenClearGet(int condition, int kind, int reward) {
    switch (kind) {
    case 5: {
        u32* flags = (u32*)g_GameGlobal->getHideEtcAppFlag();
        int bit = (reward - 1) * 2;
        flags[bit / 32] |= 1 << (bit % 32);
        break;
    }
    case 3: {
        u32* flags = (u32*)g_GameGlobal->getHideEtcAppFlag();
        int bit = (reward + 2) * 2;
        flags[bit / 32] |= 1 << (bit % 32);
        break;
    }
    case 1:
        fn_80052704((u16)reward, 1);
        gmSetFlagInfoFigure((u16)reward, 1);
        break;
    case 0: {
        __typeof__(lbl_80406E98.unk0) seals = lbl_80406E98.unk0;
        int seal = seals.unk0[reward - 1];
        fn_80052AC0(seal, 1);
        gmSetFlagInfoSeal(seal, 1);
        break;
    }
    case 2:
        gmSetBGMIDUseEnable__FUl(reward);
        break;
    case 4:
        gmSetStageUseEnable((srStageKind)reward);
        break;
    }
}

// TODO: clean up, give variables real names
namespace jj_80056B70 {

extern "C" {
u32 gmCheckExistSeal__Fi(u16 value);
}

extern "C" void gmCheckSoftList__Fv(void) {
    s32 j;
    s32 jn;
    u32 mask;
    s32 wo;
    s32 i;
    s32 found;
    s32 k;

    for (i = 0, j = 0; i < 0x214; i++, j += 2) {
        wo = (j / 32) * 4;
        mask = 1 << (j % 32);
        jn = j + 1;
        if ((*(u32*)((char*)g_GameGlobal->m_record + 0x15AC + wo) & mask) == 0) {
            found = 0;
            for (k = 0; k < 0x28; k++) {
                if (i == (s32)(lbl_8042DC18[k].key - 1)) {
                    found = 1;
                    if (gmCheckExistSeal__Fi(lbl_8042DC18[k].value) == 1) {
                        *(u32*)((char*)g_GameGlobal->m_record + 0x15AC + wo) |= mask;
                        *(u32*)((char*)g_GameGlobal->m_record + 0x15AC + (jn / 32) * 4) |= 1 << (jn % 32);
                    }
                    break;
                }
            }
            if (found == 0) {
                for (k = 0; k < 0x91; k++) {
                    if (i == (s32)(lbl_8042DCB8[k].key - 1)) {
                        found = 1;
                        if (gmCheckExistFigure(lbl_8042DCB8[k].value) == true) {
                            *(u32*)((char*)g_GameGlobal->m_record + 0x15AC + wo) |= mask;
                            *(u32*)((char*)g_GameGlobal->m_record + 0x15AC + (jn / 32) * 4) |= 1 << (jn % 32);
                        }
                        break;
                    }
                }
            }
            if (found == 0) {
                *(u32*)((char*)g_GameGlobal->m_record + 0x15AC + wo) |= mask;
                *(u32*)((char*)g_GameGlobal->m_record + 0x15AC + (jn / 32) * 4) &= ~(1 << (jn % 32));
            }
        }
    }
}
}

// TODO: clean up, give variables real names
namespace jj_80056DB0 {
extern "C" unsigned int* getInfoAppFlag__10GameGlobalFv(void*);
inline bool testBit(unsigned int* bits, int idx) {
    int n = idx * 2;
    return bits[n / 32] & (1 << (n % 32));
}
inline void setBit(unsigned int* bits, int idx) {
    int n = idx * 2;
    bits[n / 32] |= (1 << (n % 32));
}
// TODO: clean up, give variables real names
extern "C" void fn_80056DB0(int arg0) {
    int idx;
    switch (arg0) {
    case 0: idx = 30; break;
    case 1: idx = 31; break;
    case 2: idx = 32; break;
    }
    if (!testBit(getInfoAppFlag__10GameGlobalFv(g_GameGlobal), idx)) {
        setBit(getInfoAppFlag__10GameGlobalFv(g_GameGlobal), idx);
    }
}
}

namespace jj_80056E68 {
extern "C" u32* getCharaAppFlag__10GameGlobalFv(void*);
extern "C" u32* getGlobalRecordVsMeleeTimeTotalDatap__10GameGlobalFv(void*);
extern "C" u8* getGlobalRecordGetStagePlayCountDatap__10GameGlobalFi(void*, int);
extern "C" u32 gmGetKindCountFigureExist__Fv();
extern "C" void* g_GameGlobal;
// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
extern "C" void fn_80056E68() {
    if (!(*getCharaAppFlag__10GameGlobalFv(g_GameGlobal) & 0x80000000) && *getGlobalRecordVsMeleeTimeTotalDatap__10GameGlobalFv(g_GameGlobal) / 60 / 60 >= 10) {
        *getCharaAppFlag__10GameGlobalFv(g_GameGlobal) |= 0x40000000;
    } else if (!(*getCharaAppFlag__10GameGlobalFv(g_GameGlobal) & 0x400000) && gmGetKindCountFigureExist__Fv() >= 250) {
        *getCharaAppFlag__10GameGlobalFv(g_GameGlobal) |= 0x200000;
    } else if (!(*getCharaAppFlag__10GameGlobalFv(g_GameGlobal) & 0x80000) && (int)*getGlobalRecordGetStagePlayCountDatap__10GameGlobalFi(g_GameGlobal, 0x22) >= 15) {
        *getCharaAppFlag__10GameGlobalFv(g_GameGlobal) |= 0x40000;
    } else if (!(*getCharaAppFlag__10GameGlobalFv(g_GameGlobal) & 2)) {
        u8* p = *(u8**)((u8*)g_GameGlobal + 0x18);
        u32 total = 0;
        if (!p[0x25]) total = *(u32*)(p + 0x254);
        if (!p[0x2d1]) total += *(u32*)(p + 0x500);
        if (!p[0x57d]) total += *(u32*)(p + 0x7ac);
        if (!p[0x829]) total += *(u32*)(p + 0xa58);
        if (total >= 10) *getCharaAppFlag__10GameGlobalFv(g_GameGlobal) |= 1;
    }
}
}

bool gmCheckTargetBreakHideElement() {
    if (!(g_GameGlobal->getCharaAppFlag()[0] & 0x10000000)) {
        for (int level = 0; level < 5; ++level) {
            u32 count = 0;
            for (int character = 0; character < 35; ++character) {
                if (g_GameGlobal->getGlobalRecordCharaNumDatap(character)->unkCC[level].unk0_30 == 1) {
                    ++count;
                    if (count >= 30) break;
                }
            }
            if (count >= 30) {
                g_GameGlobal->getCharaAppFlag()[0] |= 0x8000000;
                return true;
            }
        }
    }
    if (!(g_GameGlobal->getCharaAppFlag()[0] & 0x10000)) {
        u32 cleared = 0;
        for (int level = 0; level < 5; ++level) {
            cleared = 0;
            for (int character = 0; character < 35; ++character) {
                if (g_GameGlobal->getGlobalRecordCharaNumDatap(character)->unkCC[level].unk0_30 == 1) {
                    cleared = 1;
                    break;
                }
            }
            if (((g_GameGlobal->m_record->unk34FC[level].unk0 >> 30) & 1) == 1) cleared = 1;
            if (!cleared) break;
        }
        if (cleared == 1) {
            g_GameGlobal->getCharaAppFlag()[0] |= 0x8000;
            return true;
        }
    }
    return false;
}

namespace {
// HYPOTHESIS: names. Opens the entries of the info list (InfoAppFlagData, two bits each) whose unlock condition is met: fighter and
// stage unlock bits, melee counts, assist figures, the hide-menu flags, figure/seal/BGM counts. Like the clear-get pass, it repeats
// up to three times while an entry opens, because opening one can satisfy another.

// TODO(wave10): 99%, the word-offset temporary of the flag test is numbered r27 instead of r21.
static inline u32 isInfoFlag(u32* f, int bit) { int w = bit / 32; u32 m = 1 << (bit % 32); u32 v = f[w]; return m & v; }
static inline void setInfoFlag(u32* f, int bit) { f[bit / 32] |= 1 << (bit % 32); }
#pragma push
#pragma opt_dead_assignments off
void gmCheckInfoCondition() {
    u32* infoFlags = (u32*)g_GameGlobal->getInfoAppFlag();
    u32* charaFlags = g_GameGlobal->getCharaAppFlag();
    u32* stageFlags = g_GameGlobal->getStageAppFlag();
    u32 meleeCount = gmGetVsMeleeTotalCount();
    for (int pass = 0; pass < 3; pass++) {
        bool opened = false;
        for (int index = 0; index < 128; index++) {
            int bit = index * 2;
            if (!isInfoFlag(infoFlags, bit)) {
                bool satisfied = false;
                switch (index) {
            case 0:
                if ((charaFlags[0] >> 1 & 1) == 1) {
                    satisfied = true;
                }
                break;
            case 1:
                if ((charaFlags[0] >> 4 & 1) == 1) {
                    satisfied = true;
                }
                break;
            case 2:
                if ((charaFlags[0] >> 7 & 1) == 1) {
                    satisfied = true;
                }
                break;
            case 3:
                if ((charaFlags[0] >> 10 & 1) == 1) {
                    satisfied = true;
                }
                break;
            case 4:
                if ((charaFlags[0] >> 13 & 1) == 1) {
                    satisfied = true;
                }
                break;
            case 5:
                if ((charaFlags[0] >> 16 & 1) == 1) {
                    satisfied = true;
                }
                break;
            case 6:
                if ((charaFlags[0] >> 19 & 1) == 1) {
                    satisfied = true;
                }
                break;
            case 7:
                if ((charaFlags[0] >> 22 & 1) == 1) {
                    satisfied = true;
                }
                break;
            case 8:
                if ((charaFlags[0] >> 25 & 1) == 1) {
                    satisfied = true;
                }
                break;
            case 9:
                if ((charaFlags[0] >> 28 & 1) == 1) {
                    satisfied = true;
                }
                break;
            case 10:
                if ((charaFlags[0] >> 31) == 1) {
                    satisfied = true;
                }
                break;
            case 11:
                if ((charaFlags[1] >> 2 & 1) == 1) {
                    satisfied = true;
                }
                break;
            case 12:
                if ((charaFlags[1] >> 5 & 1) == 1) {
                    satisfied = true;
                }
                break;
            case 13:
                if ((charaFlags[1] >> 8 & 1) == 1) {
                    satisfied = true;
                }
                break;
            case 14:
                if ((stageFlags[0] >> 0 & 1) == 1) {
                    satisfied = true;
                }
                break;
            case 15:
                if ((stageFlags[0] >> 1 & 1) == 1) {
                    satisfied = true;
                }
                break;
            case 16:
                if ((stageFlags[0] >> 2 & 1) == 1) {
                    satisfied = true;
                }
                break;
            case 17:
                if ((stageFlags[0] >> 3 & 1) == 1) {
                    satisfied = true;
                }
                break;
            case 18:
                if ((stageFlags[0] >> 4 & 1) == 1) {
                    satisfied = true;
                }
                break;
            case 19:
                if ((stageFlags[0] >> 5 & 1) == 1) {
                    satisfied = true;
                }
                break;
            case 20:
                if ((stageFlags[0] >> 6 & 1) == 1) {
                    satisfied = true;
                }
                break;
            case 21:
                if ((stageFlags[0] >> 7 & 1) == 1) {
                    satisfied = true;
                }
                break;
            case 22:
                if ((stageFlags[0] >> 8 & 1) == 1) {
                    satisfied = true;
                }
                break;
            case 23:
                if ((stageFlags[0] >> 9 & 1) == 1) {
                    satisfied = true;
                }
                break;
            case 24:
                if ((stageFlags[0] >> 10 & 1) == 1) {
                    satisfied = true;
                }
                break;
            case 25:
                if ((stageFlags[0] >> 11 & 1) == 1) {
                    satisfied = true;
                }
                break;
            case 26:
            case 98:
                satisfied = true;
                for (int fighter = 0; fighter < 14; ++fighter) {
                    int bit = fighter * 3 + 1;
                    u32* flags = g_GameGlobal->getCharaAppFlag();
                    if (!(flags[bit / 32] & (1 << (bit % 32)))) {
                        satisfied = false;
                        break;
                    }
                }
                if (satisfied == true) {
                    g_GameGlobal->unlockHideMenuAllstar();
                }
                break;
            case 27: {
                bool bossBeaten = false;
                bool classicCleared = false;
                if (g_GameGlobal->m_record->m_unk804_31) {
                    gmSetBGMIDUseEnable(0x2713);
                    gmSetBGMIDUseEnable(0x2825);
                    gmSetBGMIDUseEnable(0x2822);
                    gmSetBGMIDUseEnable(0x282c);
                    gmSetBGMIDUseEnable(0x282d);
                    bossBeaten = true;
                }
                for (int character = 0; character < 35; ++character) {
                    if (g_GameGlobal->getGlobalRecordCharaNumDatap(character)->unk9C_b10) {
                        classicCleared = true;
                        break;
                    }
                }
                if (bossBeaten == true && classicCleared == true) {
                    satisfied = true;
                    g_GameGlobal->unlockHideMenuBossBattle();
                    gmSetBGMIDUseEnable(0x270a);
                }
                break;
            }
            case 29:
            case 99:
                satisfied = true;
                for (int stage = 0; stage < 12; ++stage) {
                    u32* flags = g_GameGlobal->getStageAppFlag();
                    if (!(flags[stage / 32] & (1 << (stage % 32)))) {
                        satisfied = false;
                        break;
                    }
                }
                if (index == 29 && satisfied == true) {
                    if (g_GameGlobal->checkHideMenuAdditionalRule() == true) {
                        g_GameGlobal->unlockHideMenuRandomStageSW();
                    } else {
                        satisfied = false;
                    }
                }
                break;
            case 28:
                if (*g_GameGlobal->getGlobalRecordKillTotalCountDatap() >= 200) {
                    g_GameGlobal->unlockHideMenuAdditionalRule();
                    satisfied = true;
                }
                break;
            case 33:
                if (meleeCount >= 100) {
                    satisfied = true;
                    *g_GameGlobal->getAssistAppFlag() |= 1;
                }
                break;
            case 34:
                if (meleeCount >= 200) {
                    satisfied = true;
                    *g_GameGlobal->getAssistAppFlag() |= 2;
                }
                break;
            case 35:
                if (meleeCount >= 300) {
                    satisfied = true;
                    *g_GameGlobal->getAssistAppFlag() |= 4;
                }
                break;
            case 36:
                if (gmCountHideBGMOpend() >= 25) {
                    satisfied = true;
                    *g_GameGlobal->getAssistAppFlag() |= 8;
                }
                break;
            case 37:
                if ((g_GameGlobal->getCharaAppFlag()[0] >> 19 & 1) == 1) {
                    satisfied = true;
                    *g_GameGlobal->getAssistAppFlag() |= 16;
                }
                break;
            case 38:
                if ((g_GameGlobal->getCharaAppFlag()[0] >> 31) == 1) {
                    satisfied = true;
                    *g_GameGlobal->getAssistAppFlag() |= 32;
                }
                break;
            case 109:
                if (meleeCount >= 100) {
                    satisfied = true;
                }
                break;
            case 110:
                if (meleeCount >= 1000) {
                    satisfied = true;
                }
                break;
            case 111:
                if (meleeCount >= 10000) {
                    satisfied = true;
                }
                break;
            case 112:
                if (meleeCount >= 50000) {
                    satisfied = true;
                }
                break;
            case 113:
                if (meleeCount >= 100000) {
                    satisfied = true;
                }
                break;
            case 114:
                if (meleeCount >= 1000000) {
                    satisfied = true;
                }
                break;
            case 116:
                if (meleeCount >= 4999) {
                    satisfied = true;
                }
                break;
            case 39:
                if (*(u32*)g_GameGlobal->getHideEtcAppFlag() & 0x1) {
                    satisfied = true;
                }
                break;
            case 40:
                if (*(u32*)g_GameGlobal->getHideEtcAppFlag() & 0x4) {
                    satisfied = true;
                }
                break;
            case 41:
                if (*(u32*)g_GameGlobal->getHideEtcAppFlag() & 0x10) {
                    satisfied = true;
                }
                break;
            case 46:
                if (*(u32*)g_GameGlobal->getHideEtcAppFlag() & 0x40) {
                    satisfied = true;
                }
                break;
            case 45:
                if (*(u32*)g_GameGlobal->getHideEtcAppFlag() & 0x100) {
                    satisfied = true;
                }
                break;
            case 42:
                if (*(u32*)g_GameGlobal->getHideEtcAppFlag() & 0x400) {
                    satisfied = true;
                }
                break;
            case 44:
                if (*(u32*)g_GameGlobal->getHideEtcAppFlag() & 0x1000) {
                    satisfied = true;
                }
                break;
            case 43:
                if (*(u32*)g_GameGlobal->getHideEtcAppFlag() & 0x4000) {
                    satisfied = true;
                }
                break;
            case 106: {
                int opened = 0;
                if (*(u32*)g_GameGlobal->getHideEtcAppFlag() & 0x40) ++opened;
                if (*(u32*)g_GameGlobal->getHideEtcAppFlag() & 0x100) ++opened;
                if (*(u32*)g_GameGlobal->getHideEtcAppFlag() & 0x400) ++opened;
                if (*(u32*)g_GameGlobal->getHideEtcAppFlag() & 0x1000) ++opened;
                if (*(u32*)g_GameGlobal->getHideEtcAppFlag() & 0x4000) ++opened;
                if (opened >= 5) {
                    satisfied = true;
                }
                break;
            }
            case 47:
            case 48:
            case 50:
            case 51:
            case 52:
            case 53:
            case 54:
            case 55:
            case 56:
            case 57:
            case 107:
                if (fn_800596EC(index) == 1U) {
                    satisfied = true;
                }
                break;
            case 60:
                if ((u32)gmGetKindCountFigureExist() >= 100) {
                    satisfied = true;
                }
                break;
            case 61:
                if ((u32)gmGetKindCountFigureExist() >= 200) {
                    satisfied = true;
                }
                break;
            case 62:
                if ((u32)gmGetKindCountFigureExist() >= 300) {
                    satisfied = true;
                }
                break;
            case 63:
                if ((u32)gmGetKindCountFigureExist() >= 400) {
                    satisfied = true;
                }
                break;
            case 64:
                if ((u32)gmGetKindCountFigureExist() >= 500) {
                    satisfied = true;
                }
                break;
            case 65:
                if ((u32)gmGetKindCountSealExist() >= 100) {
                    satisfied = true;
                }
                break;
            case 66:
                if ((u32)gmGetKindCountSealExist() >= 200) {
                    satisfied = true;
                }
                break;
            case 67:
                if ((u32)gmGetKindCountSealExist() >= 300) {
                    satisfied = true;
                }
                break;
            case 68:
                if ((u32)gmGetKindCountSealExist() >= 400) {
                    satisfied = true;
                }
                break;
            case 69:
                if ((u32)gmGetKindCountSealExist() >= 500) {
                    satisfied = true;
                }
                break;
            case 70:
                if ((u32)gmGetKindCountSealExist() >= 600) {
                    satisfied = true;
                }
                break;
            case 75:
            case 76:
            case 78:
            case 79:
            case 80:
            case 81:
            case 82:
            case 83:
            case 84:
            case 85:
            case 86:
            case 87:
            case 88:
            case 89:
            case 90:
            case 92:
            case 93:
            case 94:
            case 95:
            case 96:
            case 97:
                if (fn_80059890(index) == 1U) {
                    satisfied = true;
                }
                break;
            case 58:
            case 59:
                if (checkInfo_advFigure(index) == 1U) {
                    satisfied = true;
                }
                break;
            case 101:
                satisfied = true;
                for (int slot = 0; slot < 6; ++slot) {
                    u32* flags = g_GameGlobal->getAssistAppFlag();
                    if (!(flags[slot / 32] & (1 << (slot % 32)))) {
                        satisfied = false;
                        break;
                    }
                }
                break;
            case 102: {
                u32 maximum = gmGetFigMaxCount();
                if ((u32)gmGetKindCountFigureExist() >= maximum) {
                    satisfied = true;
                }
                break;
            }
            case 103: {
                u32 maximum = gmGetSealMaxCount();
                if ((u32)gmGetKindCountSealExist() >= maximum) {
                    satisfied = true;
                }
                break;
            }
            case 104:
                if (*(u32*)g_GameGlobal->getHideEtcAppFlag() & 0x1) {
                    if (*(u32*)g_GameGlobal->getHideEtcAppFlag() & 0x4) {
                        if (*(u32*)g_GameGlobal->getHideEtcAppFlag() & 0x10) {
                            satisfied = true;
                        }
                    }
                }
                break;
            case 72:
                if (gmCountBGMOpend() >= 150) {
                    satisfied = true;
                }
                break;
            case 73:
                if (gmCountBGMOpend() >= 200) {
                    satisfied = true;
                }
                break;
            case 74:
                if (gmCountBGMOpend() >= 250) {
                    satisfied = true;
                }
                break;
            case 105:
                if (gmCountBGMOpend() >= 258) {
                    satisfied = true;
                }
                break;
            case 108:
                if (g_GameGlobal->m_record->m_unk804_31) {
                    satisfied = true;
                    for (int fighter = 0; fighter < 14; ++fighter) {
                        int bit = fighter * 3 + 1;
                        u32* flags = g_GameGlobal->getCharaAppFlag();
                        if (!(flags[bit / 32] & (1 << (bit % 32)))) {
                            satisfied = false;
                            break;
                        }
                    }
                }
                break;
            case 117:
            case 118:
            case 119:
            case 120:
            case 121:
            case 122:
            case 123:
                if (fn_80059C00(index)) {
                    satisfied = true;
                }
                break;
            case 124:
            case 125:
            case 126:
            case 127:
                if (fn_80059F94(index)) {
                    satisfied = true;
                }
                break;
                }
                if (satisfied) {
                    setInfoFlag(infoFlags, bit);
                    opened = true;
                }
            }
        }
        if (!opened) {
            break;
        }
    }
}

#pragma pop
}

namespace {
void gmCheckClearGetCondition() {
    for (int pass = 0; pass < 3; pass++) {
        bool opened = false;
        for (int index = 0; index < 128; index++) {
            if (!isClearGetterOpen(index)) {
                bool satisfied = false;
                switch (index) {
            case 46:
                if (g_GameGlobal->getGlobalRecordCharaNumDatap(5)->unk98 >= 20) {
                    satisfied = true;
                }
                break;
            case 15:
                if (g_GameGlobal->getGlobalRecordCharaNumDatap(1)->unk98 >= 20) {
                    satisfied = true;
                }
                break;
            case 16:
                if (g_GameGlobal->getGlobalRecordCharaNumDatap(9)->unk98 >= 10) {
                    satisfied = true;
                }
                break;
            case 9:
                if (g_GameGlobal->getGlobalRecordCharaNumDatap(8)->unk98 >= 3) {
                    satisfied = true;
                }
                break;
            case 52:
                if (g_GameGlobal->getGlobalRecordCharaNumDatap(32)->unk98 >= 10) {
                    satisfied = true;
                }
                break;
            case 24:
            case 27:
            case 34:
            case 44:
            case 60:
            case 65:
            case 95:
            case 98:
                if (checkAllstar(index) == 1) {
                    satisfied = true;
                }
                break;
            case 0:
            case 23:
            case 36:
            case 61:
            case 90:
            case 101:
            case 103:
            case 127:
                if (checkBossBattle(index) == 1) {
                    satisfied = true;
                }
                break;
            case 5:
            case 7:
            case 37:
            case 41:
            case 45:
            case 62:
            case 120:
                if (checkSimple(index) == 1) {
                    satisfied = true;
                }
                break;
            case 14:
            case 40:
            case 43:
            case 47:
            case 69:
            case 71:
            case 76:
            case 80:
            case 85:
            case 86:
            case 94:
            case 109:
            case 114:
            case 118:
                if (fn_80058320(index) == 1U) {
                    satisfied = true;
                }
                break;
            case 12:
            case 13:
            case 38:
            case 75:
            case 87:
            case 93:
            case 105:
            case 123:
            case 124:
                if (fn_80058544(index) == 1U) {
                    satisfied = true;
                }
                break;
            case 2:
            case 26:
            case 39:
            case 72:
            case 79:
            case 81:
            case 91:
            case 115:
            case 119:
            case 122:
                if (checkMeleeEtc(index) == 1) {
                    satisfied = true;
                }
                break;
            case 6:
            case 20:
            case 63:
            case 68:
            case 82:
            case 84:
            case 96:
            case 116:
            case 121:
                if (fn_800589C8(index) == 1U) {
                    satisfied = true;
                }
                break;
            case 10:
            case 17:
            case 19:
            case 21:
            case 28:
            case 49:
            case 50:
            case 55:
            case 73:
            case 78:
            case 110:
            case 111:
            case 112:
            case 113:
                if (fn_80058C48(index) == 1U) {
                    satisfied = true;
                }
                break;
            case 4:
            case 8:
            case 11:
            case 18:
            case 22:
            case 29:
            case 31:
            case 35:
            case 42:
            case 56:
            case 58:
            case 67:
            case 70:
            case 74:
            case 77:
            case 88:
            case 97:
            case 99:
            case 104:
            case 106:
                if (fn_80058F64(index) == 1U) {
                    satisfied = true;
                }
                break;
            case 33:
            case 108:
                if (checkTraining(index) == 1) {
                    satisfied = true;
                }
                break;
            case 1:
            case 3:
            case 25:
            case 30:
            case 32:
            case 48:
            case 51:
            case 54:
            case 59:
            case 64:
            case 83:
            case 89:
            case 92:
            case 100:
            case 102:
            case 107:
            case 125:
            case 126:
                if (fn_8005925C(index) == 1U) {
                    satisfied = true;
                }
                break;
                }
                if (satisfied) {
                    setClearGetterOpen(index);
                    opened = true;
                }
            }
        }
        if (!opened) {
            break;
        }
    }
}
}

namespace {
void gmCheckRareUP() {
    if (!(gmGetRecFigureRareBit() & 4)) {
        bool ok = false;
        if (gmCheckAllFigureExistRare(1) == true) {
            ok = true;
        }
        if (gmCheckAllFigureExistRare(3) == true) {
            ok = true;
        }
        for (int i = 0; i < 35; i++) {
            if (g_GameGlobal->getGlobalRecordCharaNumDatap(i)->unk9C_b10) {
                ok = true;
                break;
            }
        }
        if (g_GameGlobal->m_record->m_unk804_31) {
            ok = true;
        }
        if (ok == true) {
            gmSetRecFigureRareBit(4);
        }
    }
    if (!(gmGetRecFigureRareBit() & 8)) {
        bool ok = false;
        if (gmCheckAllFigureExistRare(2) == true) {
            ok = true;
        }
        if (gmCheckAllFigureExistRare(4) == true) {
            ok = true;
        }
        if (gmGetVsMeleeTotalCount() >= 200) {
            ok = true;
        }
        if (ok == true) {
            gmSetRecFigureRareBit(8);
        }
    }
    if (!(gmGetRecFigureRareBit() & 0x10)) {
        bool ok = false;
        if (gmCheckAllFigureExistRare(3) == true) {
            ok = true;
        }
        int count = 0;
        int i = 0;
        while (i < 14) {
            u32* flags = g_GameGlobal->getCharaAppFlag();
            int bit = i * 3 + 1;
            if (flags[bit / 32] & (1 << (bit % 32))) {
                i++;
                count++;
            } else {
                break;
            }
        }
        if (count >= 14) {
            ok = true;
        }
        if (ok == true) {
            gmSetRecFigureRareBit(0x10);
        }
    }
    if (!(gmGetRecFigureRareBit() & 0x20)) {
        bool ok = false;
        if ((u32)gmGetKindCountFigureExist() >= 350) {
            ok = true;
        }
        if (ok == true) {
            gmSetRecFigureRareBit(0x20);
        }
    }
    if (!(gmGetRecSealRareBit() & 8)) {
        if (gmGetVsMeleeTotalCount() >= 200) {
            gmSetRecSealRareBit(8);
        }
    }
}
}

bool checkAllstar(int condition) {
    bool satisfied = false;
    switch (condition) {
    case 27:
    case 24:
        int count = 0;
        for (int character = 0; character < 35; ++character) {
            if (g_GameGlobal->getGlobalRecordCharaNumDatap(character)->unk9C_7) ++count;
        }
        switch (condition) {
        case 27:
            if (count >= 35) satisfied = true;
            break;
        case 24:
            if (count >= 10) satisfied = true;
            break;
        }
        break;
    }
    return satisfied;
}

bool checkBossBattle(int condition) {
    bool satisfied = false;
    switch (condition) {
    case 127:
    case 101:
    case 61:
        int count = 0;
        for (int character = 0; character < 35; ++character) {
            if (g_GameGlobal->getGlobalRecordCharaNumDatap(character)->unk9C_4) ++count;
        }
        switch (condition) {
        case 127:
            if (count >= 35) satisfied = true;
            break;
        case 101:
            if (count >= 10) satisfied = true;
            break;
        case 61:
            if (count >= 20) satisfied = true;
            break;
        }
        break;
    }
    return satisfied;
}

bool checkSimple(int condition) {
    bool satisfied = false;
    switch (condition) {
    case 5:
    case 120:
        int count = 0;
        for (int character = 0; character < 35; ++character) {
            if (g_GameGlobal->getGlobalRecordCharaNumDatap(character)->unk9C_b10) {
                ++count;
            }
        }
        switch (condition) {
        case 5:
            if (count >= 35) satisfied = true;
            break;
        case 120:
            if (count >= 20) satisfied = true;
            break;
        }
        break;
    }
    return satisfied;
}

namespace jj_80058320 {
extern "C" int gmCheckEventClearFlag__Fiii(int arg0, int arg1, int arg2);

// TODO: clean up, give variables real names
extern "C" int fn_80058320(int arg0) {
    int ret = 0;
    switch (arg0) {
    case 0x72:
        ret = gmCheckEventClearFlag__Fiii(1, 1, 0);
        break;
    case 0x2F:
        ret = gmCheckEventClearFlag__Fiii(1, 3, 0);
        break;
    case 0xE:
        ret = gmCheckEventClearFlag__Fiii(1, 0xD, 0);
        break;
    case 0x6D:
        ret = gmCheckEventClearFlag__Fiii(1, 6, 0);
        break;
    case 0x55:
        ret = gmCheckEventClearFlag__Fiii(1, 0x10, 0);
        break;
    case 0x50:
        ret = gmCheckEventClearFlag__Fiii(1, 0x14, 0);
        break;
    case 0x47:
        ret = gmCheckEventClearFlag__Fiii(1, 0x18, 2);
        break;
    case 0x28:
        ret = gmCheckEventClearFlag__Fiii(1, 0x1A, 0);
        break;
    case 0x56:
        ret = gmCheckEventClearFlag__Fiii(1, 0x1F, 0);
        break;
    case 0x76:
        ret = gmCheckEventClearFlag__Fiii(1, 0x20, 0);
        break;
    case 0x4C:
        ret = gmCheckEventClearFlag__Fiii(1, 0x24, 0);
        break;
    case 0x2B:
        ret = gmCheckEventClearFlag__Fiii(1, 0x2B, 2);
        break;
    case 0x45:
        ret = gmCheckEventClearFlag__Fiii(1, 0x27, 0);
        break;
    case 0x5E:
        ret = gmCheckEventClearFlag__Fiii(1, 0x2F, 2);
        break;
    }
    return ret;
}
}

namespace jj_80058544 {
extern "C" {
extern "C" void* g_GameGlobal;
void* getGlobalRecordCharaNumDatap__10GameGlobalFi(void*, void*);
}
// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
extern "C" s32 fn_80058544(s32 arg0) {
    s32 result = 0;
    switch (arg0) {
    case 0x26:
        result = 1;
        for (s32 i = 0; i < 0x23; i++) {
            if (*(u32*)((char*)getGlobalRecordCharaNumDatap__10GameGlobalFi(g_GameGlobal, (void*)i) + 0xac) == 0) {
                result = 0;
                break;
            }
        }
        break;
    case 0xd:
        for (s32 i = 0; i < 0x23; i++) {
            if (*(u32*)((char*)getGlobalRecordCharaNumDatap__10GameGlobalFi(g_GameGlobal, (void*)i) + 0xac) >= 0x2328U) {
                result = 1;
                break;
            }
        }
        break;
    case 0xc:
        for (s32 i = 0; i < 0x23; i++) {
            if (*(u32*)((char*)getGlobalRecordCharaNumDatap__10GameGlobalFi(g_GameGlobal, (void*)i) + 0xac) >= 0x2ee0U) {
                result = 1;
                break;
            }
        }
        break;
    case 0x69:
        for (s32 i = 0; i < 0x23; i++) {
            if (*(u32*)((char*)getGlobalRecordCharaNumDatap__10GameGlobalFi(g_GameGlobal, (void*)i) + 0xac) >= 0x3a98U) {
                result = 1;
                break;
            }
        }
        break;
    case 0x57: {
        u32 sum = 0;
        s32 i = 0;
        do {
            sum += *(u32*)((char*)getGlobalRecordCharaNumDatap__10GameGlobalFi(g_GameGlobal, (void*)i) + 0xac);
            i++;
        } while (i < 0x23);
        if (sum >= 0x493e0U) result = 1;
        break;
    }
    case 0x7b: {
        u32 sum = 0;
        s32 i = 0;
        do {
            sum += *(u32*)((char*)getGlobalRecordCharaNumDatap__10GameGlobalFi(g_GameGlobal, (void*)i) + 0xac);
            i++;
        } while (i < 0x23);
        if (sum >= 0x5b8d8U) result = 1;
        break;
    }
    case 0x7c: {
        u32 sum = 0;
        s32 i = 0;
        do {
            sum += *(u32*)((char*)getGlobalRecordCharaNumDatap__10GameGlobalFi(g_GameGlobal, (void*)i) + 0xac);
            i++;
        } while (i < 0x23);
        if (sum >= 0x6ddd0U) result = 1;
        break;
    }
    case 0x4b: {
        u32 sum = 0;
        s32 i = 0;
        do {
            sum += *(u32*)((char*)getGlobalRecordCharaNumDatap__10GameGlobalFi(g_GameGlobal, (void*)i) + 0xac);
            i++;
        } while (i < 0x23);
        if (sum >= 0x249f0U) result = 1;
        break;
    }
    case 0x5d: {
        u32 sum = 0;
        s32 i = 0;
        do {
            sum += *(u32*)((char*)getGlobalRecordCharaNumDatap__10GameGlobalFi(g_GameGlobal, (void*)i) + 0xac);
            i++;
        } while (i < 0x23);
        if (sum >= 0x3a980U) result = 1;
        break;
    }
    }
    return result;
}
}

bool checkMeleeEtc(int condition) {
    bool satisfied = false;
    u32 kills = *g_GameGlobal->getGlobalRecordKillTotalCountDatap();
    u32 hours = *g_GameGlobal->getGlobalRecordVsMeleeTimeTotalDatap() / 60 / 60;
    u32 coins = 0;
    for (int character = 0; character < 35; ++character) {
        coins += g_GameGlobal->getGlobalRecordCharaNumDatap(character)->m_diagram.m_getCoin;
    }
    switch (condition) {
    case 26:
        if (kills >= 1000) satisfied = true;
        break;
    case 2:
        if (kills >= 2000) satisfied = true;
        break;
    case 122:
        if (kills >= 500) satisfied = true;
        break;
    case 79:
        if (hours >= 30) satisfied = true;
        break;
    case 115:
        if (hours >= 50) satisfied = true;
        break;
    case 39:
        if (hours >= 100) satisfied = true;
        break;
    case 81:
        if (g_GameGlobal->getGlobalRecordCharaNumDatap(12)->m_diagram.m_champNum >= 5) satisfied = true;
        break;
    case 72:
        if (*g_GameGlobal->getGlobalRecordVsCoinMeleeCountDatap() >= 10) satisfied = true;
        break;
    case 119:
        if (coins >= 1000) satisfied = true;
        break;
    case 91:
        if (coins >= 5000) satisfied = true;
        break;
    case 80:
        break;
    }
    return satisfied;
}

namespace jj_800589C8 {
typedef unsigned short u16;
typedef unsigned int u32;

struct Rec {
    char pad[0x9c];
    u16 b15 : 1;
    u16 b14 : 1;
    u16 b13 : 1;
    u16 b12 : 1;
    u16 b11 : 1;
    u16 rest : 11;
    char pad2[0xb4 - 0x9e];
    u32 unkB4;
    char pad3[0xc0 - 0xb8];
    u32 unkC0;
    u32 unkC4;
};

struct Sub {
    char pad[0x34d4];
    u16 b15 : 1;
    u16 b14 : 1;
    u16 b13 : 1;
    u16 b12 : 1;
    u16 b11 : 1;
    u16 rest : 11;
};

struct GG {
    char pad[0x24];
    Sub* sub;
};

extern "C" Rec* getGlobalRecordCharaNumDatap__10GameGlobalFi(GG*, int);
extern "C" GG* g_GameGlobal;

// TODO: clean up, give variables real names
extern "C" int fn_800589C8(int arg0) {
    int result = 0;
    u32 count = 0;
    u32 minv = 0x4650;
    for (int i = 0; i < 0x23; i++) {
        if (getGlobalRecordCharaNumDatap__10GameGlobalFi(g_GameGlobal, i)->b13 == 1) {
            count++;
            u32 v = getGlobalRecordCharaNumDatap__10GameGlobalFi(g_GameGlobal, i)->unkB4;
            if (v < minv) {
                minv = v;
            }
        }
    }
    Sub* s = g_GameGlobal->sub;
    bool a = s->b13 == 1;
    bool b = s->b11 == 1;
    switch (arg0) {
    case 0x52:
        if (count != 0 || a == true) {
            result = 1;
        }
        break;
    case 0x6:
        if (count >= 0x23) {
            result = 1;
        }
        break;
    case 0x14:
        if (minv <= 0x3138) {
            result = 1;
        }
        break;
    case 0x60:
        if (minv <= 0x3840) {
            result = 1;
        }
        break;
    case 0x54:
        if (b == true) {
            result = 1;
        } else {
            for (int i = 0; i < 0x23; i++) {
                if (getGlobalRecordCharaNumDatap__10GameGlobalFi(g_GameGlobal, i)->b11 == 1) {
                    result = 1;
                    break;
                }
            }
        }
        break;
    case 0x3F:
        for (int i = 0; i < 0x23; i++) {
            if (getGlobalRecordCharaNumDatap__10GameGlobalFi(g_GameGlobal, i)->unkC4 >= 10) {
                result = 1;
                break;
            }
        }
        break;
    case 0x44:
        for (int i = 0; i < 0x23; i++) {
            if (getGlobalRecordCharaNumDatap__10GameGlobalFi(g_GameGlobal, i)->unkC4 >= 5) {
                result = 1;
                break;
            }
        }
        break;
    case 0x74:
        for (int i = 0; i < 0x23; i++) {
            if (getGlobalRecordCharaNumDatap__10GameGlobalFi(g_GameGlobal, i)->unkC0 >= 100) {
                result = 1;
                break;
            }
        }
        break;
    case 0x79:
        for (int i = 0; i < 0x23; i++) {
            if (getGlobalRecordCharaNumDatap__10GameGlobalFi(g_GameGlobal, i)->unkC0 >= 50) {
                result = 1;
                break;
            }
        }
        break;
    }
    return result;
}
}

namespace jj_80058C48 {
extern "C" {
extern "C" void* g_GameGlobal;
void* getGlobalRecordGameDatap__10GameGlobalFv(void*);
u8* getGlobalRecordGetStagePlayCountDatap__10GameGlobalFi(void*, int);
}
// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
extern "C" s32 fn_80058C48(s32 arg0) {
    s32 result = 0;
    switch (arg0) {
    case 0xA:
        if (*(u8*)((char*)getGlobalRecordGameDatap__10GameGlobalFv(g_GameGlobal) + 0x32A) >= 15U) result = 1;
        break;
    case 0x6F:
        if (*(u8*)((char*)getGlobalRecordGameDatap__10GameGlobalFv(g_GameGlobal) + 0x32A) >= 5U) result = 1;
        break;
    case 0x49: {
        OriginalIds ids = lbl_80406EA8;
        int* p = ids.values;
        u32 total = 0;
        int i = 0;
        do {
            total += *getGlobalRecordGetStagePlayCountDatap__10GameGlobalFi(g_GameGlobal, *p);
            if (total >= 10U) {
                result = 1;
                break;
            }
            i++;
            p++;
        } while (i < 10);
        break;
    }
    case 0x13:
        if ((int)*getGlobalRecordGetStagePlayCountDatap__10GameGlobalFi(g_GameGlobal, 0x2A) >= 3) result = 1;
        break;
    case 0x15:
        if ((int)*getGlobalRecordGetStagePlayCountDatap__10GameGlobalFi(g_GameGlobal, 0x35) >= 10) result = 1;
        break;
    case 0x37:
        if ((int)*getGlobalRecordGetStagePlayCountDatap__10GameGlobalFi(g_GameGlobal, 0x19) >= 10) result = 1;
        break;
    case 0x70:
        if ((int)*getGlobalRecordGetStagePlayCountDatap__10GameGlobalFi(g_GameGlobal, 0x16) >= 10) result = 1;
        break;
    case 0x1C:
        if ((int)*getGlobalRecordGetStagePlayCountDatap__10GameGlobalFi(g_GameGlobal, 0x23) >= 10) result = 1;
        break;
    case 0x6E:
        if ((int)*getGlobalRecordGetStagePlayCountDatap__10GameGlobalFi(g_GameGlobal, 0xE) >= 10) result = 1;
        break;
    case 0x4E:
        if ((int)*getGlobalRecordGetStagePlayCountDatap__10GameGlobalFi(g_GameGlobal, 5) >= 10) result = 1;
        break;
    case 0x32:
        if ((int)*getGlobalRecordGetStagePlayCountDatap__10GameGlobalFi(g_GameGlobal, 0xB) >= 10) result = 1;
        break;
    case 0x11:
        if ((int)*getGlobalRecordGetStagePlayCountDatap__10GameGlobalFi(g_GameGlobal, 0xC) >= 10) result = 1;
        break;
    case 0x31:
        if ((int)*getGlobalRecordGetStagePlayCountDatap__10GameGlobalFi(g_GameGlobal, 0x14) >= 10) result = 1;
        break;
    case 0x71:
        if ((int)*getGlobalRecordGetStagePlayCountDatap__10GameGlobalFi(g_GameGlobal, 0x22) >= 15) result = 1;
        break;
    }
    return result;
}
}

namespace jj_80058F64 {
extern "C" u8* getGlobalRecordCharaNumDatap__10GameGlobalFi(void*, int);
// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
extern "C" int fn_80058F64(int arg0) {
    int off;
    int result = 0;
    int index = 0;
    switch (arg0) {
    case 4: case 0x46: case 0x4a: case 0x4d: index = 0; break;
    case 0xb: case 0x12: case 0x16: case 0x2a: index = 1; break;
    case 0x23: case 0x3a: case 0x58: case 0x61: index = 2; break;
    case 8: case 0x38: case 0x43: case 0x6a: index = 3; break;
    case 0x1d: case 0x1f: case 0x63: case 0x68: index = 4; break;
    }
    off = index * 4;
    u32 count = 0;
    u32 minv = -1;
    for (int i = 0; i < 0x23; i++) {
        if (((*(u32*)(getGlobalRecordCharaNumDatap__10GameGlobalFi(g_GameGlobal, i) + off + 0xcc) >> 30) & 1) == 1) {
            count++;
            u32 value = *(u32*)(getGlobalRecordCharaNumDatap__10GameGlobalFi(g_GameGlobal, i) + off + 0xcc) & 0x3fffffff;
            if (value < minv) minv = value;
        }
    }
    switch (arg0) {
    case 0x4d: if (count != 0) result = 1; break;
    case 0x46: if (count >= 10) result = 1; break;
    case 0x4a: if (count >= 0x23) result = 1; break;
    case 4: if (minv <= 0x384) result = 1; break;
    case 0x12: if (count != 0) result = 1; break;
    case 0x16: if (count >= 10) result = 1; break;
    case 0x2a: if (count >= 0x23) result = 1; break;
    case 0xb: if (minv <= 0x474) result = 1; break;
    case 0x23: if (count != 0) result = 1; break;
    case 0x3a: if (count >= 10) result = 1; break;
    case 0x61: if (count >= 0x23) result = 1; break;
    case 0x58: if (minv <= 0x4b0) result = 1; break;
    case 0x6a: if (count != 0) result = 1; break;
    case 0x38: if (count >= 10) result = 1; break;
    case 0x43: if (count >= 0x23) result = 1; break;
    case 8: if (minv <= 0x780) result = 1; break;
    case 0x68: if (count != 0) result = 1; break;
    case 0x1d: if (count >= 10) result = 1; break;
    case 0x63: if (count >= 0x23) result = 1; break;
    case 0x1f: if (minv <= 0x708) result = 1; break;
    }
    return result;
}
}

bool checkTraining(int condition) {
    bool satisfied = false;
    u16 maximum = 0;
    u16 total = 0;
    for (int character = 0; character < 35; ++character) {
        u16 count = g_GameGlobal->getGlobalRecordCharaNumDatap(character)->unkC8;
        if (count > maximum) maximum = count;
        total += count;
    }
    switch (condition) {
    case 108:
        if (maximum >= 10) satisfied = true;
        break;
    case 33:
        if (total >= 400) satisfied = true;
        break;
    }
    return satisfied;
}

// checkSystem (gm_hide_lib.o): whether the condition of a clear-get entry that depends on the system records is
// satisfied (BGMs, play time, distance walked/swum, figures, seals, stages and fighter unlock flags).
extern "C" int fn_8005925C(int condition) {
    bool satisfied = false;
    switch (condition) {
    case 89:
        if (gmCountHideBGMOpend() >= 50) satisfied = true;
        break;
    case 1:
        if (gmCountHideBGMOpend() >= 75) satisfied = true;
        break;
    case 126:
        if (gmCountHideBGMOpend() >= 102) satisfied = true;
        break;
    case 83:
        if (*g_GameGlobal->getGlobalRecordWorkingTimeDatap() >= 36000) satisfied = true;
        break;
    case 107: {
        u32 distance = 0;
        for (int character = 0; character < 35; ++character) {
            distance += g_GameGlobal->getGlobalRecordCharaNumDatap(character)->m_diagram.m_walkDistance;
        }
        if ((double)distance / 3.04788 >= 30000.0) satisfied = true;
        break;
    }
    case 30: {
        u32 distance = 0;
        for (int character = 0; character < 35; ++character) {
            distance += g_GameGlobal->getGlobalRecordCharaNumDatap(character)->m_diagram.m_swimDistance;
        }
        if ((double)distance / 3.04788 >= 300.0) satisfied = true;
        break;
    }
    case 25: {
        const int stages[10] = {0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x2f, 0x31, 0x32, 0x30, 0x2e};
        satisfied = true;
        for (int index = 0; index < 10; ++index) {
            if (!gmCheckSrStageKind((srStageKind)stages[index])) {
                satisfied = false;
                break;
            }
        }
        break;
    }
    case 125:
        if ((u32)gmGetKindCountFigureExist() >= 500) satisfied = true;
        break;
    case 100: {
        const u16 figuresA[40] = {0x1, 0x3, 0x5, 0x7, 0x2f, 0x9, 0xb, 0xd, 0xf, 0x11, 0x13, 0x15, 0x17, 0x19, 0x1b, 0x1d, 0x1f, 0x21, 0x23, 0x25, 0x27, 0x29, 0x2b, 0x2d, 0x31, 0x3d, 0x3f, 0x43, 0x45, 0x47, 0x49, 0x4b, 0x4d, 0x4f, 0x53, 0x55, 0x57, 0x59, 0x5b, 0x41};
        satisfied = true;
        for (int index = 0; index < 40; ++index) {
            if (!gmCheckExistFigure(figuresA[index])) {
                satisfied = false;
                break;
            }
        }
        break;
    }
    case 59: {
        const u16 figuresB[37] = {0x5d, 0x5e, 0x5f, 0x60, 0x72, 0x61, 0x62, 0x63, 0x64, 0x65, 0x66, 0x67, 0x68, 0x69, 0x6a, 0x25e, 0x6b, 0x6c, 0x6d, 0x25f, 0x6e, 0x6f, 0x70, 0x71, 0x73, 0x261, 0x74, 0x75, 0x76, 0x77, 0x78, 0x79, 0x262, 0x274, 0x260, 0x7a, 0x7b};
        satisfied = true;
        for (int index = 0; index < 37; ++index) {
            if (!gmCheckExistFigure(figuresB[index])) {
                satisfied = false;
                break;
            }
        }
        break;
    }
    case 48:
        if ((u32)gmGetKindCountSealExist() >= 200) satisfied = true;
        break;
    case 54:
        if ((u32)gmGetKindCountSealExist() >= 500) satisfied = true;
        break;
    case 3: {
        u32 maximum = gmGetSealMaxCount();
        if ((u32)gmGetKindCountSealExist() >= maximum) satisfied = true;
        break;
    }
    case 92: {
        u32 opened = 0;
        if ((*(u32*)g_GameGlobal->getHideEtcAppFlag() >> 6 & 1) == 1) ++opened;
        if ((*(u32*)g_GameGlobal->getHideEtcAppFlag() >> 8 & 1) == 1) ++opened;
        if ((*(u32*)g_GameGlobal->getHideEtcAppFlag() >> 10 & 1) == 1) ++opened;
        if ((*(u32*)g_GameGlobal->getHideEtcAppFlag() >> 12 & 1) == 1) ++opened;
        if ((*(u32*)g_GameGlobal->getHideEtcAppFlag() >> 14 & 1) == 1) ++opened;
        if (opened >= 5) satisfied = true;
        break;
    }
    case 64:
        satisfied = true;
        for (int fighter = 0; fighter < 14; ++fighter) {
            int bit = fighter * 3 + 1;
            u32* flags = g_GameGlobal->getCharaAppFlag();
            if (!(flags[bit / 32] & (1 << (bit % 32)))) {
                satisfied = false;
                break;
            }
        }
        break;
    case 102:
        if ((g_GameGlobal->getCharaAppFlag()[0] >> 31) == 1) satisfied = true;
        break;
    case 32:
        if ((g_GameGlobal->getCharaAppFlag()[1] >> 5 & 1) == 1) satisfied = true;
        break;
    case 51:
        if ((g_GameGlobal->getCharaAppFlag()[0] >> 28 & 1) == 1) satisfied = true;
        break;
    }
    return satisfied;
}

// TODO: clean up, give variables real names
namespace jj_800596EC {

struct Pair { s32 a; s32 b; };
struct Blob { Pair p[10]; };
extern "C" const Blob lbl_80406F98 = {{{0x1, 0x3A}, {0x3B, 0x5D}, {0x5E, 0x83}, {0x84, 0xB3}, {0xB4, 0xF8}, {0xF9, 0x133}, {0x134, 0x16C}, {0x16D, 0x176}, {0x177, 0x188}, {0x189, 0x1A5}}};
struct Table { Blob b; s32 pad; };

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
inline s32 testRange(s32 r9, s32 r4) {
    s32 result = 1;
    for (s32 i = r9; i <= r4; i++) {
        s32 k = i - 1;
        s32 sh = (k * 2) % 32;
        void* base = g_GameGlobal->m_record;
        u32 word = *(u32*)((u8*)base + ((k * 2) / 32) * 4 + 0x15AC);
        if (!((1 << sh) & word)) {
            result = 0;
            break;
        }
    }
    return result;
}

// TODO: clean up, give variables real names
extern "C" s32 fn_800596EC(s32 arg0) {
    Table t;
    s32 r9 = 0;
    s32 r4 = 0;
    t.b = lbl_80406F98;
    switch (arg0) {
    case 0x30: r9 = t.b.p[0].a; r4 = t.b.p[0].b; break;
    case 0x33: r9 = t.b.p[1].a; r4 = t.b.p[1].b; break;
    case 0x35: r9 = t.b.p[2].a; r4 = t.b.p[2].b; break;
    case 0x37: r9 = t.b.p[3].a; r4 = t.b.p[3].b; break;
    case 0x32: r9 = t.b.p[4].a; r4 = t.b.p[4].b; break;
    case 0x36: r9 = t.b.p[5].a; r4 = t.b.p[5].b; break;
    case 0x38: r9 = t.b.p[6].a; r4 = t.b.p[6].b; break;
    case 0x34: r9 = t.b.p[7].a; r4 = t.b.p[7].b; break;
    case 0x39: r9 = t.b.p[8].a; r4 = t.b.p[8].b; break;
    case 0x2F: r9 = t.b.p[9].a; r4 = t.b.p[9].b; break;
    case 0x6B: r9 = 1; r4 = 0x1A5; break;
    default: r4 = 0; r9 = 0; break;
    }
    if (r9 == 0) return 0;
    return testRange(r9, r4);
}
}

namespace jj_80059890 {
extern "C" {
extern "C" void* g_GameGlobal;
void* getGlobalRecordCharaNumDatap__10GameGlobalFi(void*, void*);
int gmCheckEventClearCount__Fii(int, int);
}
// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
extern "C" s32 fn_80059890(s32 arg0) {
    s32 fourth;
    s32 third;
    s32 second;
    s32 first;
    s32 last;
    s32 result = 0;
    switch (arg0) {
    case 0x4B:
        for (first = 0; first < 0x23; first++) {
            u16 v = *(u16*)((char*)getGlobalRecordCharaNumDatap__10GameGlobalFi(g_GameGlobal, (void*)first) + 0x9c);
            if ((v >> 8) & 7) { result = 1; break; }
        }
        break;
    case 0x4C:
        result = 1;
        for (second = 0; second < 0x23; second++) {
            u16 v = *(u16*)((char*)getGlobalRecordCharaNumDatap__10GameGlobalFi(g_GameGlobal, (void*)second) + 0x9c);
            if (!((v >> 8) & 7)) { result = 0; break; }
        }
        break;
    case 0x59:
        for (third = 0; third < 0x23; third++) {
            u16 v = *(u16*)((char*)getGlobalRecordCharaNumDatap__10GameGlobalFi(g_GameGlobal, (void*)third) + 0x9c);
            if (((u32)(v >> 8) & 7) >= 5) { result = 1; break; }
        }
        break;
    case 0x4F:
        result = 1;
        for (fourth = 0; fourth < 0x23; fourth++) {
            u16 v = *(u16*)((char*)getGlobalRecordCharaNumDatap__10GameGlobalFi(g_GameGlobal, (void*)fourth) + 0x9c);
            if (!((v >> 5) & 7)) { result = 0; break; }
        }
        break;
    case 0x51:
        result = 1;
        for (fourth = 0; fourth < 0x23; fourth++) {
            u16 v = *(u16*)((char*)getGlobalRecordCharaNumDatap__10GameGlobalFi(g_GameGlobal, (void*)fourth) + 0x9c);
            if (!((v >> 2) & 7)) { result = 0; break; }
        }
        break;
    case 0x54: case 0x55: case 0x56: case 0x57: case 0x58:
        result = 1;
        for (last = 0; last < 0x23; last++) {
            u32 v = *(u32*)((char*)getGlobalRecordCharaNumDatap__10GameGlobalFi(g_GameGlobal, (void*)last) + 0xcc + (arg0 - 0x54) * 4);
            if (((v >> 30) & 1) != 1) { result = 0; break; }
        }
        break;
    case 0x5E:
        if (gmCheckEventClearCount__Fii(1, 0) >= 20) result = 1;
        break;
    case 0x5F:
        if (gmCheckEventClearCount__Fii(1, 0) >= 41) result = 1;
        break;
    case 0x60:
        if (gmCheckEventClearCount__Fii(2, 0) >= 10) result = 1;
        break;
    case 0x61:
        if (gmCheckEventClearCount__Fii(2, 0) >= 21) result = 1;
        break;
    }
    return result;
}
}

extern const struct {
    struct {
        u16 unk0[49];
    } unk0;
    u16 unk62;
} lbl_80406FE8 = {{{0x171, 0x172, 0x173, 0x174, 0x175, 0x176, 0x177, 0x14E, 0x14F, 0x150, 0x152, 0x153, 0x156, 0x157, 0x158, 0x159, 0x15A, 0x15C, 0x15D, 0x15E, 0x15F, 0x160, 0x161, 0x162, 0x163, 0x164, 0x165, 0x166, 0x167, 0x16A, 0x16C, 0x16D, 0x16E, 0x16F, 0x170, 0x179, 0x17A, 0x17C, 0x17D, 0x17E, 0x147, 0x148, 0x149, 0x14A, 0x14B, 0x14C, 0x14D, 0x103, 0x16B}}, 0x0};

extern const struct {
    u16 unk0[10];
} lbl_8040704C = {{0x182, 0x185, 0x187, 0x17F, 0x180, 0x181, 0x184, 0x186, 0x183, 0x188}};

bool checkInfo_advFigure(int condition) {
    bool satisfied = false;
    switch (condition) {
    case 58: {
        __typeof__(lbl_80406FE8.unk0) figures = lbl_80406FE8.unk0;
        satisfied = true;
        for (int index = 0; index < 49; ++index) {
            if (!gmCheckExistFigure(figures.unk0[index])) {
                satisfied = false;
                break;
            }
        }
        break;
    }
    case 59: {
        __typeof__(lbl_8040704C) figures = lbl_8040704C;
        satisfied = true;
        for (int index = 0; index < 10; ++index) {
            if (!gmCheckExistFigure(figures.unk0[index])) {
                satisfied = false;
                break;
            }
        }
        break;
    }
    }
    return satisfied;
}

namespace jj_80059C00 {
extern "C" {
extern "C" void* g_GameGlobal;
unsigned char* getGlobalRecordGetOpenedEventDatap__10GameGlobalFi(void*, int);
int gmCheckEventClearCount__Fii(int, int);
unsigned int gmCheckChKindUseEnable__F15gmCharacterKind(int);
// TODO: clean up, give variables real names
int fn_80059C00(int arg) {
    int result = 0;
    unsigned char* a = getGlobalRecordGetOpenedEventDatap__10GameGlobalFi(g_GameGlobal, 0);
    unsigned char* b = getGlobalRecordGetOpenedEventDatap__10GameGlobalFi(g_GameGlobal, 1);
    switch (arg) {
    case 0x75:
        if (*a < 0x14 && gmCheckEventClearCount__Fii(1, 0) >= 7) {
            result = 1;
            *a = 0x14;
        }
        break;
    case 0x76:
        if (*a >= 0x14 && *a < 0x1c && gmCheckEventClearCount__Fii(1, 0) >= 0x12 &&
            gmCheckChKindUseEnable__F15gmCharacterKind(0xb) == 1U && gmCheckChKindUseEnable__F15gmCharacterKind(0x13) == 1U &&
            gmCheckChKindUseEnable__F15gmCharacterKind(9) == 1U && gmCheckChKindUseEnable__F15gmCharacterKind(0xa) == 1U &&
            gmCheckChKindUseEnable__F15gmCharacterKind(0x24) == 1U && gmCheckChKindUseEnable__F15gmCharacterKind(0x26) == 1U) {
            result = 1;
            *a = 0x1c;
        }
        break;
    case 0x77:
        if (*a >= 0x1c && *a < 0x28 && gmCheckEventClearCount__Fii(1, 0) >= 0x14 &&
            gmCheckChKindUseEnable__F15gmCharacterKind(0x15) == 1U && gmCheckChKindUseEnable__F15gmCharacterKind(0x2a) == 1U &&
            gmCheckChKindUseEnable__F15gmCharacterKind(0x16) == 1U && gmCheckChKindUseEnable__F15gmCharacterKind(0x14) == 1U &&
            gmCheckChKindUseEnable__F15gmCharacterKind(0x2b) == 1U && gmCheckChKindUseEnable__F15gmCharacterKind(0x27) == 1U &&
            gmCheckChKindUseEnable__F15gmCharacterKind(0x28) == 1U && gmCheckChKindUseEnable__F15gmCharacterKind(0x29) == 1U) {
            result = 1;
            *a = 0x28;
        }
        break;
    case 0x78:
        if (*a == 0x28 && gmCheckEventClearCount__Fii(1, 0) >= 0x28) {
            result = 1;
            *a = 0x29;
        }
        break;
    case 0x79:
        if (*b < 0xd && gmCheckChKindUseEnable__F15gmCharacterKind(0xb) == 1U &&
            gmCheckChKindUseEnable__F15gmCharacterKind(0x13) == 1U && gmCheckChKindUseEnable__F15gmCharacterKind(9) == 1U &&
            gmCheckChKindUseEnable__F15gmCharacterKind(0xa) == 1U && gmCheckChKindUseEnable__F15gmCharacterKind(0x24) == 1U &&
            gmCheckChKindUseEnable__F15gmCharacterKind(0x26) == 1U) {
            result = 1;
            *b = 0xd;
        }
        break;
    case 0x7a:
        if (*b >= 0xd && *b < 0x14 && gmCheckEventClearCount__Fii(2, 0) >= 0xa &&
            gmCheckChKindUseEnable__F15gmCharacterKind(0x15) == 1U && gmCheckChKindUseEnable__F15gmCharacterKind(0x2a) == 1U &&
            gmCheckChKindUseEnable__F15gmCharacterKind(0x16) == 1U && gmCheckChKindUseEnable__F15gmCharacterKind(0x14) == 1U &&
            gmCheckChKindUseEnable__F15gmCharacterKind(0x2b) == 1U && gmCheckChKindUseEnable__F15gmCharacterKind(0x27) == 1U &&
            gmCheckChKindUseEnable__F15gmCharacterKind(0x28) == 1U && gmCheckChKindUseEnable__F15gmCharacterKind(0x29) == 1U) {
            result = 1;
            *b = 0x14;
        }
        break;
    case 0x7b:
        if (*b == 0x14 && gmCheckEventClearCount__Fii(2, 0) >= 0x14) {
            result = 1;
            *b = 0x15;
        }
        break;
    }
    return result;
}
}
}

// TODO: clean up, give variables real names
namespace jj_80059F94 {
typedef unsigned int u32;

extern "C" void* getHideEtcAppFlag__10GameGlobalFv(char*);
extern "C" char* g_GameGlobal;

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
extern "C" int fn_80059F94(int arg0) {
    int ret = 0;
    switch (arg0) {
    case 0x7C:
        if (*(u32*)getHideEtcAppFlag__10GameGlobalFv(g_GameGlobal) & 0x10000) {
            ret = 1;
        }
        if (*(u32*)getHideEtcAppFlag__10GameGlobalFv(g_GameGlobal) & 0x40000) {
            ret = 1;
        }
        if (*(u32*)getHideEtcAppFlag__10GameGlobalFv(g_GameGlobal) & 0x100000) {
            ret = 1;
        }
        if (*(u32*)getHideEtcAppFlag__10GameGlobalFv(g_GameGlobal) & 0x400000) {
            ret = 1;
        }
        break;
    case 0x7D:
        if (*(u32*)getHideEtcAppFlag__10GameGlobalFv(g_GameGlobal) & 0x40000) {
            ret = 1;
        }
        if (*(u32*)getHideEtcAppFlag__10GameGlobalFv(g_GameGlobal) & 0x100000) {
            ret = 1;
        }
        if (*(u32*)getHideEtcAppFlag__10GameGlobalFv(g_GameGlobal) & 0x400000) {
            ret = 1;
        }
        break;
    case 0x7E:
        if (*(u32*)getHideEtcAppFlag__10GameGlobalFv(g_GameGlobal) & 0x100000) {
            ret = 1;
        }
        if (*(u32*)getHideEtcAppFlag__10GameGlobalFv(g_GameGlobal) & 0x400000) {
            ret = 1;
        }
        break;
    case 0x7F:
        if (*(u32*)getHideEtcAppFlag__10GameGlobalFv(g_GameGlobal) & 0x400000) {
            ret = 1;
        }
        break;
    }
    return ret;
}
}
