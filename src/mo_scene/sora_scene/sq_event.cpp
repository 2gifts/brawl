#include <gf/gf_application.h>
#include <gf/gf_scene.h>
#include <gm/gm_global.h>
#include <sq/sq_event.h>
#include <sr/sr_common.h>
#include <types.h>
#include <gf/gf_boot_task.h>
#include <sc/sc_sel_event.h>
#include <ut/ut_relocate.h>

// HYPOTHESIS: the layout of an event of the table follows how the fighters are read from it.
struct EventFighterEntry {
    u8 m_kind;
    u8 m_pad01[0x12];
    u8 m_costume[0x25];
};
struct EventEntry {
    u32 m_unk00;
    u8 m_pad04[0x1A];
    u16 m_unk1E;
    u8 m_unk20;
    u8 m_count : 3;
    u8 m_unk21 : 5;
    u8 m_pad22[0x2E];
    EventFighterEntry m_fighters[4];
};

extern s8 lbl_1_data_8000[0x34];
extern s8 lbl_1_data_8034[0x34];
static EventEntry* lbl_1_bss_1A64[0x29];
static EventEntry* lbl_1_bss_1B08[0x15];

static u8* lbl_1_bss_1B5C;
static u32 lbl_1_bss_1B60[2];

namespace {
void setupData(u8* data, u32 size);
}

sqEvent* sqEvent::create() {
    sqEvent* sequence = new (Heaps::GlobalMode) sqEvent("sqEvent");
    if (lbl_1_bss_1B5C == 0) {
        gfBootTask::PreLoadDataBuffer buffer = gfBootTask::getPreLoadDataBuffer(2);
        u8* data = buffer.addr;
        u32 size = buffer.size;
        lbl_1_bss_1B5C = data;
        lbl_1_bss_1B60[0] = size;
        setupData(data, size);
    }
    return sequence;
}


void sqEvent::start() {
    if (gfSceneManager::getInstance()->unk31C == 0xff) {
        unk8 = 0xa;
    } else {
        unk8 = 0;
        g_GameGlobal->initSelCharData();
        unk18 = g_gfApplication->unk110[0] != 0;
    }
}

void sqEvent::exit() { }

void sqEvent::checkEventSetting(int eventNo, int level, int playerCount, scEventFighters* fighters) {
    EventEntry* entry;
    if (playerCount == 1) {
        entry = lbl_1_bss_1A64[lbl_1_data_8000[eventNo]];
    } else {
        entry = lbl_1_bss_1B08[lbl_1_data_8034[eventNo]];
    }
    fighters->m_unk00 = entry->m_unk00;
    fighters->m_unk04 = entry->m_unk1E;
    fighters->m_unk06 = entry->m_unk20;
    fighters->m_count = entry->m_count;
    for (int i = 0; i < 4; i++) {
        if (i < entry->m_count) {
            fighters->m_fighters[i].m_kind = entry->m_fighters[i].m_kind;
            fighters->m_fighters[i].m_costume = entry->m_fighters[i].m_costume[level * 14];
        } else {
            fighters->m_fighters[i].m_kind = 0x3E;
            fighters->m_fighters[i].m_costume = 0;
        }
    }
}

// TODO: clean up, give variables real names
namespace jj_32C3C {
class gfSceneManager;


extern "C" {
void* getInstance__14gfSceneManagerFv();
void* searchScene__14gfSceneManagerFPCc(gfSceneManager*, const char*);
void setNextScene__14gfSceneManagerFv(gfSceneManager*, const char*, int);
void setNextSequence__14gfSceneManagerFv(gfSceneManager*, const char*, int);
void* __dynamic_cast(void*, long, const void*, const void*, long);

unsigned int fn_1_331DC(void*);
void fn_1_33B24(void*);
void fn_1_33C08(void*);
void fn_1_33EDC();
void fn_1_3422C();
void fn_1_3D2D8();
int gmGetMenuDecisionPad__Fv();
void gmAddSingleTimeAll__FUlUl(unsigned int, int);
char* getCharaAppFlag__10GameGlobalFv(void*);
char* getInfoAppFlag__10GameGlobalFv(void*);
int fn_80055888(int, int);

extern char lbl_1_data_8000[];
extern char __RTTI__10scSelEvent[];
extern char __RTTI__7gfScene[];
extern char* g_GameGlobal;
extern char* g_gfApplication;
extern int lbl_1_bss_1A60;
}

extern "C" void fn_1_32C3C(char* self) {
    const char* str = lbl_1_data_8000;
    gfSceneManager* mgr = (gfSceneManager*)getInstance__14gfSceneManagerFv();
    char* p;
    int count;
    unsigned char a;
    unsigned char b;
    int cont = 1;

    while (cont) {
        cont = 0;
        switch (*(unsigned int*)(self + 8)) {
        default:
            *(int*)(self + 8) = 0;
        case 0:
            g_gfApplication[0x110] = 0;
            *(int*)(self + 0x14) = 0;
            *(int*)(self + 8) = 1;
            *(int*)(self + 0xc) = 3;
            self[0x10] = 13;
            cont = 1;
            break;

        case 1:
            setNextScene__14gfSceneManagerFv(
                mgr, str + 0x70, *(unsigned char*)(self + 0x10));
            *(int*)(self + 8) = 2;
            break;

        case 2:
            cont = 1;
            *(int*)(self + 8) = *(int*)(self + 0xc);
            break;

        case 3: {
            setNextScene__14gfSceneManagerFv(
                mgr, str + 0x80, *(int*)(self + 0x14));
            char* p = *(char**)(g_GameGlobal + 0x10);
            int n = gmGetMenuDecisionPad__Fv();
            p[4] = 11;
            p[0] = n + 1;
            char* scene = (char*)__dynamic_cast(
                searchScene__14gfSceneManagerFPCc(mgr, str + 0x80),
                4, __RTTI__10scSelEvent, __RTTI__7gfScene, 0);
            *(int*)(scene + 0x394) = n;
            *(int*)(self + 8) = 4;
            break;
        }

        case 4:
            switch (*(int*)((char*)mgr + 0x284)) {
            case 1:
                if (fn_1_331DC(self) == 1) {
                    *(int*)(self + 8) = 1;
                    *(int*)(self + 0xc) = 5;
                    self[0x10] = 13;
                } else {
                    fn_1_33C08(self);
                    *(int*)(self + 8) = 1;
                    *(int*)(self + 0xc) = 7;
                    self[0x10] = 0;
                }
                break;
            case 0:
                *(int*)(self + 8) = 11;
                break;
            }
            cont = 1;
            *(int*)(self + 0x24) = gmGetMenuDecisionPad__Fv();
            break;

        case 5: {
            fn_1_3D2D8();
            p = *(char**)(g_GameGlobal + 0x10);
            char* scene = (char*)__dynamic_cast(
                searchScene__14gfSceneManagerFPCc(mgr, str + 0x80),
                4, __RTTI__10scSelEvent, __RTTI__7gfScene, 0);
            count = *(int*)(scene + 0x368);
            a = *(int*)(scene + 0x36c);
            if (count == 2)
                b = *(int*)(scene + 0x370);
            setNextScene__14gfSceneManagerFv(mgr, str + 0x8c, 0);
            p[4] = 11;
            p[0] = a + 1;
            p[8] = 1;
            p[0xbf] = a + 1;
            if (count == 2)
                p[0x11b] = b + 1;
            else
                p[0x11b] = 0;
            *(int*)(self + 8) = 6;
            break;
        }

        case 6: {
            char* p;
            char* scene = (char*)__dynamic_cast(
                searchScene__14gfSceneManagerFPCc(mgr, str + 0x80),
                4, __RTTI__10scSelEvent, __RTTI__7gfScene, 0);
            p = *(char**)(g_GameGlobal + 0x10);
            switch (*(int*)((char*)mgr + 0x284)) {
            case 0:
                *(int*)(self + 0x14) = 1;
                *(int*)(self + 8) = 3;
                break;
            case 1:
                fn_1_33B24(self);
                fn_1_33C08(self);
                *(int*)(self + 8) = 1;
                *(int*)(self + 0xc) = 7;
                self[0x10] = 0;
                {
                    char* dst = scene;
                    for (int i = 0; i < *(int*)(scene + 0x368); i++) {
                        int n = *(unsigned char*)(p + 0xd0);
                        if (n == 0x78)
                            n = -1;
                        *(int*)(dst + 0x374) = n;
                        p += 0x5c;
                        dst += 4;
                    }
                }
                break;
            }
            cont = 1;
            break;
        }

        case 7:
            g_gfApplication[0x110] = self[0x18];
            setNextScene__14gfSceneManagerFv(mgr, str + 0xa0, 0);
            *(int*)(self + 8) = 8;
            break;

        case 8: {
            g_gfApplication[0x110] = 0;
            fn_1_3422C();
            gmAddSingleTimeAll__FUlUl(
                *(unsigned int*)(*(char**)(g_GameGlobal + 0x18) + 0x1384) / 60,
                lbl_1_bss_1A60);
            unsigned int flag;
            if (!(*(int*)(getCharaAppFlag__10GameGlobalFv(g_GameGlobal) + 4) & 4) &&
                fn_80055888(1, 0) >= 20 &&
                ((*(unsigned int*)(getInfoAppFlag__10GameGlobalFv(g_GameGlobal) + 0x10) >> 26) & 1) == 1) {
                *(int*)(getCharaAppFlag__10GameGlobalFv(g_GameGlobal) + 4) |= 2;
                flag = 1;
            } else {
                flag = 0;
            }
            if (flag == 1)
                fn_1_33EDC();
            cont = 1;
            *(int*)(self + 8) = 9;
            break;
        }

        case 9:
            setNextSequence__14gfSceneManagerFv(mgr, str + 0xa8, 10);
            break;

        case 10: {
            *(int*)(*(char**)(g_GameGlobal + 0x1c) + 0x24) =
                *(int*)(self + 0x24);
            *(int*)(self + 0x14) = 1;
            *(int*)(self + 8) = 1;
            *(int*)(self + 0xc) = 3;
            self[0x10] = 13;
            unsigned char f = g_gfApplication[0xcc];
            unsigned int high = (f >> 7) & 1;
            unsigned int low = (f >> 6) & 1;
            if (!high && !low)
                g_gfApplication[0xcc] = f | 0xc0;
            cont = 1;
            break;
        }

        case 11:
            g_gfApplication[0x110] = self[0x18];
            setNextSequence__14gfSceneManagerFv(mgr, str + 0xb8, 8);
            *(int*)(self + 8) = 12;
            break;
        }
    }
}
}

// TODO: clean up, give variables real names
namespace jj_33B24 {
extern "C" {
extern int lbl_1_bss_1A60;
struct Global { char pad[8]; char* dest; char pad2[4]; char* src; };
extern Global* g_GameGlobal;
int exchangeGmCharacterKind2MuSelchkind__6muMenuFiii(int);
int getFighterColorFileNo__6muMenuFii(int, int);
void getNameUTF16__10GameGlobalFiPw(Global*, int, void*);
void fn_1_33B24() {
    char* s;
    char* d;
    char* data;
    int i = 0;
    d = g_GameGlobal->dest;
    s = g_GameGlobal->src;
    data = d + 0xa4;
    for (; i < lbl_1_bss_1A60; s += 0x5c, d += 0x5c, data += 0x5c, ++i) {
        if (*(u8*)(s + 0xb9) == 0) {
            u8 kind = *(u8*)(s + 0xb8);
            u8 costume = *(u8*)(s + 0xbd);
            int character = exchangeGmCharacterKind2MuSelchkind__6muMenuFiii(kind);
            int color = character == 0x28 ? 0 : getFighterColorFileNo__6muMenuFii(character, costume);
            *(u8*)(d + 0x99) = 0;
            *(u8*)(d + 0x98) = kind;
            *(u8*)(d + 0xa3) = 0;
            *(u8*)(d + 0x9d) = color;
            *(u8*)(d + 0x9e) = costume;
            u8 stage = *(u8*)(s + 0xd0);
            *(u8*)(d + 0xb0) = stage;
            if (stage != 0x78)
                getNameUTF16__10GameGlobalFiPw(g_GameGlobal, stage, data);
            else
                *(u16*)(d + 0xa4) = 0;
            *(u8*)(d + 0x9f) = *(u8*)(s + 0xbf);
            *(u8*)(d + 0x9a) = i;
        }
    }
}
}
}

// TODO: clean up, give variables real names
namespace jj_3422C {
struct SceneData {
    unsigned char pad0[0x250];
    int value;
    int pad254;
    int total;
    unsigned char pad25C[0x4FC - 0x25C];
    int extra;
    unsigned char pad500[0x1378 - 0x500];
    unsigned char mode;
};

struct GameGlobal {
    unsigned char pad0[0x18];
    SceneData* data;
};

extern "C" {
extern GameGlobal* g_GameGlobal;
extern int lbl_1_bss_1A60;

int gmCountMeleeCoin__Fii(int, int);
void fn_80051440(int);

void fn_1_3422C() {
    SceneData* data = g_GameGlobal->data;
    int type = 2;
    int value = data->value;

    if (lbl_1_bss_1A60 == 2) {
        type = 3;
        value += data->extra;
    }

    if (data->mode == 7) {
        type = 0;
        if (lbl_1_bss_1A60 == 2) {
            type = 1;
        }
    }

    int amount = gmCountMeleeCoin__Fii(type, value);
    if (amount < 1) {
        amount = 1;
    }

    data->total += amount;
    fn_80051440(data->total);
}
}
}

namespace {
// Looks up the event tables (one per stage, and the two player ones) in the loaded event data file.
void setupData(u8* data, u32 size) {
    utRelocate relocate(data, size);
    const char* names[41] = {
        "eventStage1Tbl",
        "eventStage2Tbl",
        "eventStage4Tbl",
        "eventStage5Tbl",
        "eventStage7Tbl",
        "eventStage9Tbl",
        "eventStage10Tbl",
        "eventStage12Tbl",
        "eventStage13Tbl",
        "eventStage14Tbl",
        "eventStage15Tbl",
        "eventStage17Tbl",
        "eventStage19Tbl",
        "eventStage20Tbl",
        "eventStage21Tbl",
        "eventStage22Tbl",
        "eventStage23Tbl",
        "eventStage25Tbl",
        "eventStage26Tbl",
        "eventStage27Tbl",
        "eventStage28Tbl",
        "eventStage29Tbl",
        "eventStage32Tbl",
        "eventStage33Tbl",
        "eventStage34Tbl",
        "eventStage35Tbl",
        "eventStage36Tbl",
        "eventStage37Tbl",
        "eventStage38Tbl",
        "eventStage39Tbl",
        "eventStage40Tbl",
        "eventStage42Tbl",
        "eventStage43Tbl",
        "eventStage44Tbl",
        "eventStage45Tbl",
        "eventStage46Tbl",
        "eventStage47Tbl",
        "eventStage48Tbl",
        "eventStage49Tbl",
        "eventStage50Tbl",
        "eventStage51Tbl"
    };
    const char* names2p[21] = {
        "eventStage1Tbl_2p",
        "eventStage5Tbl_2p",
        "eventStage8Tbl_2p",
        "eventStage12Tbl_2p",
        "eventStage13Tbl_2p",
        "eventStage22Tbl_2p",
        "eventStage25Tbl_2p",
        "eventStage27Tbl_2p",
        "eventStage28Tbl_2p",
        "eventStage30Tbl_2p",
        "eventStage31Tbl_2p",
        "eventStage32Tbl_2p",
        "eventStage36Tbl_2p",
        "eventStage39Tbl_2p",
        "eventStage40Tbl_2p",
        "eventStage41Tbl_2p",
        "eventStage45Tbl_2p",
        "eventStage46Tbl_2p",
        "eventStage48Tbl_2p",
        "eventStage50Tbl_2p",
        "eventStage51Tbl_2p"
    };
    for (int i = 0; i < 41; i++) {
        lbl_1_bss_1A64[i] = static_cast<EventEntry*>(relocate.getPublicAddress(names[i]));
    }
    for (int i = 0; i < 21; i++) {
        lbl_1_bss_1B08[i] = static_cast<EventEntry*>(relocate.getPublicAddress(names2p[i]));
    }
}
}

#include <gm/gm_global_corps.h>
#include <sq/sq_lib.h>
#include <mu/menu.h>

extern "C" int lbl_1_bss_1A60;
extern "C" int exchangeGmCharacterKind2MuSelchkind__6muMenuFiii(int kind);

// sqEvent::setupFighterColor (sora_scene.map): moves the players' colors off the ones the event fighters use, recolors
// the corps fighters the same way, and gives every player without a start point the first free one.
extern "C" void fn_1_33C08(void* self) {
    gmGlobalModeMelee* melee = g_GameGlobal->m_modeMelee;
    // BYTES: the whole byte at 0x08 of the melee init data (play mode bit and event id) is compared with 20.
    if (reinterpret_cast<u8*>(&melee->m_meleeInitData)[8] != 20) {
        for (int i = lbl_1_bss_1A60; i < 4; i++) {
            if (melee->m_playersInitData[i].m_state == 1) {
                // BYTES: the color numbers are read as unsigned bytes here (lbz without extsb).
                int color = sqGetPatchInfoColor(static_cast<gmCharacterKind>(melee->m_playersInitData[i].m_characterKind),
                                                static_cast<u8>(melee->m_playersInitData[i].m_colorNo), i);
                if (color != static_cast<u8>(melee->m_playersInitData[i].m_colorNo)) {
                    melee->m_playersInitData[i].m_colorNo = color;
                    int selKind = exchangeGmCharacterKind2MuSelchkind__6muMenuFiii(melee->m_playersInitData[i].m_characterKind);
                    melee->m_playersInitData[i].m_colorFileNo =
                        selKind == 0x28 ? 0 : muMenu::getFighterColorFileNo(selKind, color);
                }
            }
        }
    }
    if (melee->m_meleeInitData.m_corpsKind == 4) {
        gmGlobalCorps* corps = g_GameGlobal->m_corps;
        gmPlayerCorpsInitData* fighter = corps->m_playersInitData;
        for (int i = 0; i < corps->m_numFightersToBeat; fighter++, i++) {
            fighter->m_costumeId = sqGetPatchInfoColor(static_cast<gmCharacterKind>(fighter->m_characterKind), fighter->m_costumeId, -1);
        }
    }
    int i;
    u32 usedPoints = 0;
    for (i = lbl_1_bss_1A60; i < 4; i++) {
        s8 point = melee->m_playersInitData[i].m_startPointIdx;
        if (point >= 0) {
            usedPoints |= 1 << point;
        }
    }
    for (i = lbl_1_bss_1A60; i < 4; i++) {
        if (melee->m_playersInitData[i].m_startPointIdx < 0) {
            for (int point = 0; point < 4; point++) {
                u32 bit = 1 << point;
                if (!(usedPoints & bit)) {
                    melee->m_playersInitData[i].m_startPointIdx = point;
                    usedPoints |= bit;
                    break;
                }
            }
        }
    }
}

#include <gm/gm_result_info.h>
#include <gm/gm_set_rule.h>

// sq_event.cpp's setupChallenger (sora_scene.map): in a two-player event the challenger is the player with the best
// rank; on a tie the second rank byte decides. The chosen player's init data becomes the challenger's.
extern "C" void fn_1_33EDC() {
    gmGlobalModeMelee* melee = g_GameGlobal->m_modeMelee;
    gmResultInfo* result = g_GameGlobal->m_resultInfo;
    int challenger = 0;
    if (lbl_1_bss_1A60 == 2) {
        int bestRank = -1;
        int bestSecond = -1;
        challenger = -1;
        for (int i = 0; i < 2; i++) {
            if (melee->m_playersInitData[i].m_state == 0) {
                if (bestRank == -1 || bestRank > result->m_playersResultInfo[i].m_rank) {
                    bestRank = result->m_playersResultInfo[i].m_rank;
                }
                // HYPOTHESIS: the second value is compared against the rank, not against itself (the compare reuses
                // the rank byte).
                if (bestSecond == -1 || bestSecond > result->m_playersResultInfo[i].m_rank) {
                    bestSecond = result->m_playersResultInfo[i].m_unkF;
                }
            }
        }
        int tied = 0;
        for (int i = 0; i < 4; i++) {
            if (melee->m_playersInitData[i].m_state == 0 && bestRank == result->m_playersResultInfo[i].m_rank) {
                challenger = i;
                tied++;
            }
        }
        if (tied >= 2) {
            for (int i = 0; i < 4; i++) {
                if (melee->m_playersInitData[i].m_state == 0 && bestSecond == result->m_playersResultInfo[i].m_unkF) {
                    challenger = i;
                    break;
                }
            }
        }
    }
    *g_GameGlobal->unkC = melee->m_playersInitData[challenger];
    g_GameGlobal->m_setRule->m_ctrlNamePlayerNo = melee->m_playersInitData[challenger].m_controllerNo - 1;
}
