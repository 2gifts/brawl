#define GF_SEQUENCE_PURE_VIRTUALS // opt-in: see include/gf/gf_scene.h
#include <gf/gf_scene.h>
#include <gm/gm_global.h>
#include <mu/menu.h>
#include <sq/sq_lib.h>
#include <sq/sq_training.h>
#include <sr/sr_common.h>
#include <types.h>


sqTraining* sqTraining::create() {
    return new (Heaps::GlobalMode) sqTraining("sqTraining");
}

void sqTraining::start() {
    if (gfSceneManager::getInstance()->unk31C == 0xff) {
        unk8 = 0xa;
    } else {
        unk8 = 0;
        g_GameGlobal->initSelCharData();
    }
}

void sqTraining::exit() { }

// TODO: clean up, give variables real names
namespace jj_35FBC {

struct PInit {
    u8 m_characterKind;       // 0x00
    u8 m_state;               // 0x01
    u8 m_playerId;            // 0x02
    u8 m_playerNo;            // 0x03
    s8 m_stockCount;          // 0x04
    s8 m_colorFileNo;         // 0x05
    s8 m_colorNo;             // 0x06
    s8 m_controllerNo;        // 0x07
    s8 m_startPointIdx;       // 0x08
    char _0x9[0x02];          // 0x09
    s8 m_teamNo;              // 0x0B
    wchar_t m_name[5];        // 0x0c
    u16 m_0x16;               // 0x16
    u8 m_nameIndex;           // 0x18
    char _0x17;               // 0x19
    bool : 1;
    bool : 1;
    bool : 1;
    bool : 1;
    bool : 1;
    bool : 1;
    bool : 1;
    bool m_isNoVoice : 1;     // 0x1a
    bool : 1;
    bool : 1;
    bool : 1;
    bool m_isMetal : 1;
    bool : 1;
    bool m_isSpycloak : 1;
    bool : 1;
    bool : 1;                 // 0x1b
    bool m_isStamina : 1;
    bool : 1;
    bool : 1;
    bool m_isRebirthXlu : 1;
    bool m_isRabbitCap : 1;
    bool m_isFlower : 1;
    bool m_isCurry : 1;
    bool m_isReflector : 1;   // 0x1c
    char _0x1D[1];            // 0x1d
    u8 m_cpuType;             // 0x1e
    u8 m_cpuRank;             // 0x1f
    u16 m_0x20;               // 0x20
    u16 m_startDamage;        // 0x22
    u16 m_hitPointMax;        // 0x24
    u16 m_0x26;               // 0x26
    u16 m_glowAttack;         // 0x28
    u16 m_glowDefense;        // 0x2a
    float m_attackRatio;      // 0x2c
    float m_damageRatio;      // 0x30
    float m_attackReactionMul;// 0x34
    float m_damageReactionMul;// 0x38
    char _0x3C[0x04];         // 0x3c
    float m_scale;            // 0x40
    float m_visibilityScale;  // 0x44
    float m_gravity;          // 0x48
    u8 m_0x4C;                // 0x4c
    s32 m_0x50[3];            // 0x50
};

extern "C" {
extern const char lbl_1_data_8890[];
void setNextScene__14gfSceneManagerFv(gfSceneManager* mgr, const char* name, int arg);
void setNextSequence__14gfSceneManagerFv(gfSceneManager* mgr, const char* name, int arg);
void fn_1_3D2D8();
void fn_1_363F4(char* self, int arg);
s32 gmGetMenuDecisionPad__Fv(GameGlobal* gg);
void gmAddSingleTimeAll__FUlUl(u32 arg0, s32 arg1);
}

extern "C" void fn_1_35FBC(char* self) {
    const char* str = lbl_1_data_8890;
    char* p;
    gfSceneManager* mgr = gfSceneManager::getInstance();
    int cont = 1;
    while (cont) {
        cont = 0;
        switch (*(u32*)(self + 8)) {
        default:
            *(int*)(self + 8) = 0;
            cont = 1;
            break;
        case 0:
            *(int*)(self + 8) = 1;
            cont = 1;
            *(int*)(self + 0xc) = 3;
            *(u8*)(self + 0x10) = 0xd;
            break;
        case 1:
            setNextScene__14gfSceneManagerFv(mgr, str + 0xc, *(u8*)(self + 0x10));
            *(int*)(self + 8) = 2;
            break;
        case 2:
            cont = 1;
            *(int*)(self + 8) = *(int*)(self + 0xc);
            break;
        case 3: {
            fn_1_3D2D8();
            setNextScene__14gfSceneManagerFv(mgr, str + 0x1c, 0);
            *(u8*)((char*)g_GameGlobal->m_selCharData + 8) = 0;
            *(u8*)((char*)g_GameGlobal->m_selCharData + 4) = 0xa;
            p = (char*)g_GameGlobal->m_selCharData;
            *p = gmGetMenuDecisionPad__Fv(g_GameGlobal) + 1;
            *(int*)(self + 8) = 4;
            break;
        }
        case 4:
            switch (mgr->unk1) {
            case 0:
                *(int*)(self + 8) = 0xb;
                break;
            case 1:
                *(int*)(self + 8) = 5;
                break;
            }
            cont = 1;
            break;
        case 5:
            setNextScene__14gfSceneManagerFv(mgr, str + 0x30, 0);
            *(u8*)((char*)g_GameGlobal->m_selCharData + 4) = 0xa;
            *(int*)(self + 8) = 6;
            break;
        case 6: {
            int v = mgr->unk1;
            switch (v) {
            case 0:
                *(int*)(self + 8) = 3;
                break;
            case 1:
            case 3: {
                int a = 0;
                if (v == 3) {
                    a = 0x35;
                }
                *(int*)(self + 8) = 1;
                *(int*)(self + 0xc) = 7;
                *(u8*)(self + 0x10) = 0;
                fn_1_363F4(self, a);
                break;
            }
            }
            cont = 1;
            break;
        }
        case 7:
            setNextScene__14gfSceneManagerFv(mgr, str + 0x40, 0);
            *(int*)(self + 8) = 8;
            break;
        case 8: {
            gmAddSingleTimeAll__FUlUl(*(u32*)((char*)g_GameGlobal->m_resultInfo + 0x1384) / 60,
                        (*(u8*)((char*)g_GameGlobal->m_modeMelee + 0xf5) == 1) ? 1 : 2);
            cont = 1;
            *(int*)(self + 8) = 9;
            break;
        }
        case 9: {
            PInit* dst = *(PInit**)((char*)g_GameGlobal + 0xc);
            *dst = *(PInit*)((char*)g_GameGlobal->m_modeMelee + 0x98);
            *(s32*)((char*)g_GameGlobal->m_setRule + 0x24) = (s32)(*(u8*)((char*)g_GameGlobal->m_selCharData + 0xbf) - 1);
            setNextSequence__14gfSceneManagerFv(mgr, str + 0x48, 0x15);
            *(int*)(self + 8) = 0xa;
            break;
        }
        case 10:
            *(int*)(self + 8) = 1;
            cont = 1;
            *(int*)(self + 0xc) = 3;
            *(u8*)(self + 0x10) = 0xd;
            break;
        case 11:
            setNextSequence__14gfSceneManagerFv(mgr, str + 0x58, 0xc);
            *(int*)(self + 8) = 0xc;
            break;
        }
    }
}

extern "C" {
void gmInitGlobalModeMelee__FP17gmGlobalModeMelee(void*);
void fn_80055760(u16, u8);
u32* gmGetItemSwitchData_NormalStage__Fi(u16);
int exchangeGmCharacterKind2MuSelchkind__6muMenuFi(int);
s8 getFighterColorFileNo__6muMenuFii(int, int);
void fn_8010F960(u16, void*, void*, int);
}

// The bytes 8..0x13 of the melee data that the training mode clears.
struct MeleeRuleFlags {
    u8 pad0[8];
    u8 mode : 6, low : 2;                  // 0x08
    u8 rule : 3, count : 3, flagsE : 1, restB : 1; // 0x09
    u8 flagsA : 1, restC : 7;              // 0x0A
    u8 restD : 5, flagsB : 1, restE : 2;   // 0x0B
    u8 flagsC : 1, restF : 7;              // 0x0C
    u8 restG : 2, flagsD : 1, restH : 5;   // 0x0D
};

// The switches of the Pokemon and items the training mode takes away, as word bit fields: the original clears them with
// word accesses, the bool fields of gmItSwitch give byte accesses.
struct TrainingItemSwitch {
    u32 : 12;
    u32 m_cd : 1;
    u32 m_trophy : 1;
    u32 m_sticker : 1;
    u32 : 17;
    u32 m_items1;
    u32 : 10;
    u32 m_mew : 1;
    u32 : 3;
    u32 m_manaphy : 1;
    u32 : 5;
    u32 m_jirachi : 1;
    u32 : 9;
    u32 m_celebi : 1;
    u32 : 1;
    u32 m_assists;
};

// Sets the melee data up for the training mode: the stage (0 takes the one that was chosen), the item switches
// without the items the mode takes away, the two fighters of the player and the two computer fighters.
// The colour file of the character of a fighter.
static inline s8 getColorFile(int fighter, int color) {
    int kind = exchangeGmCharacterKind2MuSelchkind__6muMenuFi(fighter);
    if (kind == 0x28) {
        return 0;
    }
    return getFighterColorFileNo__6muMenuFii(kind, color);
}

extern "C" void fn_1_363F4(char* self, int stage) {
    u8* rec;
    u8* obj;
    u8* stg;
    MeleeRuleFlags* flags;
    u8* sel;
    u8* src;
    u8* dst;
    u16 chosen;
    obj = (u8*)g_GameGlobal->m_modeMelee;
    sel = (u8*)g_GameGlobal->m_selCharData;
    stg = (u8*)g_GameGlobal->m_selStageData;
    rec = (u8*)g_GameGlobal->getGlobalRecordMenuDatap();
    flags = (MeleeRuleFlags*)obj;
    gmInitGlobalModeMelee__FP17gmGlobalModeMelee(obj);
    flags->mode = 13;
    flags->rule = 0;
    obj[0x13] = 1;
    flags->flagsE = 0;
    *(s32*)(obj + 0x20) = 0;
    flags->flagsA = 0;
    obj[0x1c] = 0;
    flags->flagsC = 0;
    flags->flagsB = 0;
    flags->flagsD = 0;
    obj[0x18] = 0xf;
    if (stage == 0) {
        chosen = *(u16*)(stg + 0x22);
    } else {
        chosen = *(u16*)(obj + 0x1a) = stage;
    }
    *(s16*)(obj + 0x1a) = chosen;
    fn_80055760(chosen, stg[0x24]);
    u32* items = gmGetItemSwitchData_NormalStage__Fi(*(u16*)(obj + 0x1a));
    TrainingItemSwitch* off = (TrainingItemSwitch*)items;
    off->m_jirachi = 0;
    off->m_mew = 0;
    off->m_celebi = 0;
    off->m_manaphy = 0;
    off->m_cd = 0;
    off->m_trophy = 0;
    off->m_sticker = 0;
    *(u64*)(obj + 0x30) = *(u64*)items;
    *(u32*)(obj + 0x38) = items[2];
    *(u32*)(obj + 0x3c) = items[3];
    *(u64*)(obj + 0x30) &= *(u64*)(rec + 8);
    obj[0x16] = 0;
    src = sel;
    dst = obj;
    for (int i = 0; i < 2; i++) {
        if (src[0xb9] != 3) {
            dst[0x99] = src[0xb9];
            int fighter = src[0xb8];
            dst[0x98] = fighter;
            dst[0xa3] = i;
            dst[0x9d] = getColorFile(fighter, src[0xbd]);
            dst[0x9e] = src[0xbd];
            dst[0xb6] = 1;
            if (dst[0x99] == 1) {
                dst[0x9f] = 0;
            }
        } else {
            dst[0x99] = 3;
        }
        src += 0x5c;
        dst += 0x5c;
    }
    for (int i = 2; i < 4; i++) {
        u8* d = obj + i * 0x5c;
        d[0x99] = 1;
        d[0x98] = obj[0xf4];
        d[0xa3] = obj[0xff];
        d[0x9d] = obj[0xf9];
        d[0x9e] = obj[0xfa];
        d[0xb0] = sel[i * 0x5c + 0xd0];
        d[0x9f] = 0;
        d[0x9a] = i;
        d[0xb6] = 1;
        d[0xb7] = obj[0x113];
        d[0xa3] = 1;
    }
    u8* fighter = obj + 0xb8;
    for (int i = 2; i < 4; i++) {
        fighter[0x9e] = sqGetPatchInfoColor((gmCharacterKind)fighter[0x98], fighter[0x9e], i);
        fighter[0x9d] = getColorFile(fighter[0x98], fighter[0x9e]);
        fighter += 0x5c;
    }
    obj[0x151] = 3;
    obj[0x1ad] = 3;
    flags->count = 2;
    fn_8010F960(*(u16*)(obj + 0x1a), obj + 0x1c, obj + 0x5c, 0);
}
}
