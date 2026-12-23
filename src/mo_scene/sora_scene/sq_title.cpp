#include <gf/gf_application.h>
#include <gf/gf_scene.h>
#include <gm/gm_global.h>
#include <mt/mt_prng.h>
#include <revolution/OS.h>
#include <sq/sq_title.h>
#include <sr/sr_common.h>
#include <types.h>


sqTitle* sqTitle::create() {
    return new (Heaps::GlobalMode) sqTitle("sqTitle");
}

void sqTitle::exit() { }

// TODO: clean up, give variables real names
namespace jj_22134 {
struct Scene {
    char pad0[8];
    int state;
    char padC[8];
    int mode;
    int value;
    bool flag;
};

struct Application {
    char pad0[0x110];
    unsigned char flag;
};

struct SceneManager {
    char pad0[0x31C];
    int layout;
};

extern "C" {
    unsigned long OSGetTick();
    void srandi__Fl(long);
    void initSelCharData__10GameGlobalFv(void*);
    SceneManager* getInstance__14gfSceneManagerFv();
    extern void* g_GameGlobal;
    extern Application* g_gfApplication;
    void fn_1_22134(Scene* self);
}

void fn_1_22134(Scene* self) {
    self->state = 2;
    self->value = 0;
    srandi__Fl(OSGetTick());
    initSelCharData__10GameGlobalFv(g_GameGlobal);
    self->flag = g_gfApplication->flag != 0;
    g_gfApplication->flag = 0;
    switch (getInstance__14gfSceneManagerFv()->layout) {
    case 0:
    default:
        self->mode = 0;
        break;
    case 1:
        self->mode = 1;
        break;
    }
}
}

// TODO: clean up, give variables real names
namespace jj_221D0 {
struct LObj {
    char pad[0x5D];
    unsigned char flags;
};
struct LMgr {
    LObj* o[4];
};

extern "C" {
void* getInstance__14gfSceneManagerFv();
void setNextScene__14gfSceneManagerFv(void* mgr, const char* name, int arg);
void setNextSequence__14gfSceneManagerFv(void* mgr, const char* name, int arg);
void fn_1_2268C(void*);
void gmInitGlobalModeMelee__FP17gmGlobalModeMelee(void*);
extern const char lbl_1_data_6D60[];
extern LMgr* g_stLoaderManager;
extern void** g_GameGlobal;
extern char* g_gfApplication;

#define SETF(i) do { LObj* p = g_stLoaderManager->o[i]; if (p != 0) p->flags |= 0x20; } while (0)
#define CLRF(i) do { LObj* p = g_stLoaderManager->o[i]; if (p != 0) p->flags &= ~0x20; } while (0)
#define SETALL() do { SETF(0); SETF(1); SETF(2); SETF(3); } while (0)
#define CLRALL() do { CLRF(0); CLRF(1); CLRF(2); CLRF(3); } while (0)

void fn_1_221D0(char* self) {
    const char* str = lbl_1_data_6D60;
    char* mgr = (char*)getInstance__14gfSceneManagerFv();
    int cont = 1;
    while (cont) {
        cont = 0;
        switch (*(unsigned int*)(self + 8)) {
        default:
            *(int*)(self + 8) = 2;
            *(int*)(self + 0x14) = 1;
        case 0:
            setNextScene__14gfSceneManagerFv(mgr, str + 0x10, *(unsigned char*)(self + 0x10));
            *(int*)(self + 8) = 1;
            break;
        case 1:
            cont = 1;
            *(int*)(self + 8) = *(int*)(self + 0xC);
            break;
        case 2:
            *(int*)(self + 8) = 0;
            cont = 1;
            *(int*)(self + 0xC) = 3;
            *(unsigned char*)(self + 0x10) = 0xD;
            break;
        case 3:
            fn_1_2268C(self);
            SETALL();
            setNextScene__14gfSceneManagerFv(mgr, str + 0x20, *(int*)(self + 0x14));
            *(int*)(self + 8) = 4;
            break;
        case 4:
            switch (*(int*)(mgr + 0x284)) {
            case 0:
                *(int*)(self + 0xC) = 0xC;
                *(unsigned char*)(self + 0x10) = 2;
                gmInitGlobalModeMelee__FP17gmGlobalModeMelee(g_GameGlobal[2]);
                break;
            case 1:
                switch (*(int*)(self + 0x18)) {
                case 0:
                    *(int*)(self + 0xC) = 5;
                    *(int*)(self + 0x18) = *(int*)(self + 0x18) + 1;
                    break;
                case 1:
                    *(int*)(self + 0xC) = 7;
                    *(int*)(self + 0x18) = 0;
                    break;
                }
                *(unsigned char*)(self + 0x10) = 0xD;
                break;
            }
            *(int*)(self + 8) = 0;
            cont = 1;
            CLRALL();
            break;
        case 5:
            setNextScene__14gfSceneManagerFv(mgr, str + 0x28, 1);
            *(int*)(self + 8) = 6;
            break;
        case 6:
            switch (*(int*)(mgr + 0x284)) {
            default:
                *(int*)(self + 8) = 9;
                break;
            case 0:
                *(int*)(self + 8) = 0xC;
                break;
            case 1:
                *(int*)(self + 8) = 2;
                *(int*)(self + 0x14) = 1;
                break;
            }
            cont = 1;
            break;
        case 7:
            setNextScene__14gfSceneManagerFv(mgr, str + 0x30, 0);
            *(int*)(self + 8) = 8;
            break;
        case 8:
            switch (*(int*)(mgr + 0x284)) {
            default:
                *(int*)(self + 8) = 9;
                break;
            case 0:
                *(int*)(self + 8) = 0xC;
                break;
            case 1:
                *(int*)(self + 8) = 2;
                *(int*)(self + 0x14) = 1;
                break;
            }
            cont = 1;
            break;
        case 9:
            *(int*)(self + 8) = 0;
            *(int*)(self + 0xC) = 0xA;
            *(unsigned char*)(self + 0x10) = 0;
            CLRALL();
            cont = 1;
            break;
        case 10:
            setNextScene__14gfSceneManagerFv(mgr, str + 0x40, 0);
            *(int*)(self + 8) = 0xB;
            break;
        case 11:
            switch (*(int*)(mgr + 0x284)) {
            case 2:
                break;
            case 3:
                *(int*)(self + 8) = 0xC;
                break;
            case 1:
                *(int*)(self + 8) = 2;
                *(int*)(self + 0x14) = 1;
                break;
            case 0:
                switch (*(int*)(self + 0x18)) {
                case 1:
                    *(int*)(self + 8) = 2;
                    *(int*)(self + 0x14) = 1;
                    break;
                default:
                    *(int*)(self + 8) = 2;
                    *(int*)(self + 0x14) = 0;
                    break;
                }
                break;
            }
            cont = 1;
            break;
        case 12:
            gmInitGlobalModeMelee__FP17gmGlobalModeMelee(g_GameGlobal[2]);
            CLRALL();
            g_gfApplication[0x110] = *(unsigned char*)(self + 0x1C);
            setNextSequence__14gfSceneManagerFv(mgr, str + 0x48, 0);
            *(int*)(self + 8) = 0xD;
            break;
        }
    }
}

extern int randi__Fl(long);
extern int fn_1_229A4();
extern int fn_1_22B28();
extern u8 gmGetMeleeCPULevel__FUc(u8);
extern unsigned int* gmGetItemSwitchData_NormalStage__Fi(int);
extern void fn_8010F960(unsigned short, void*, void*, int);
extern void fn_27_23BB10(void*);

// Sets up the melee of the title demo (the fight that plays when the title waits): the rule is time, stock or coin in
// turn (the last one is kept in lbl_1_data_6D60, the next is picked from it), the stage and the four fighters are random.
// The bytes 8..0xC of the melee data are flag fields (see the masks).
struct TitleMeleeFlags {
    u8 pad0[8];
    u8 mode : 6, low : 2;                          // 0x08
    u8 rule : 3, count : 3, flag9_2 : 1, flag9_1 : 1; // 0x09
    u8 flagA_80 : 1, flagA_40 : 1, flagA_20 : 1, restA : 5; // 0x0A
    u8 restB : 5, flagB_04 : 1, flagB_02 : 1, flagB_01 : 1; // 0x0B
    u8 flagC_80 : 1, restC : 7; // 0x0C
};

struct LoaderFlags {
    char pad[0x5D];
    u8 b7 : 1;
    u8 rest : 7;
};

#define LAST_RULE (*(int*)lbl_1_data_6D60)

// TODO(match): about 99%. Only the load of the byte at 0x0A is scheduled later than in the original (ours reuses r0
// after the store to 0x09; the original loads it into r4 first).
void fn_1_2268C(void*) {
    u8* mode = (u8*)g_GameGlobal[2];
    TitleMeleeFlags* flags = (TitleMeleeFlags*)mode;
    u8* fighter;
    int stock = 3;
    gmInitGlobalModeMelee__FP17gmGlobalModeMelee(mode);
    int rule;
    if (LAST_RULE == -1) {
        LAST_RULE = randi__Fl(3);
        rule = LAST_RULE;
    } else {
        LAST_RULE = (1 + randi__Fl(2) + LAST_RULE) % 3;
        rule = LAST_RULE;
    }
    switch (rule) {
    case 0:
    default:
        flags->rule = 0;
        *(int*)(mode + 0x20) = (randi__Fl(4) + 2) * 3600;
        flags->flagC_80 = 0;
        flags->flagB_04 = 1;
        break;
    case 1:
        flags->rule = 1;
        stock = (s8)(randi__Fl(8) + 2);
        flags->flagC_80 = 1;
        flags->flagB_04 = 0;
        break;
    case 2:
        flags->rule = 2;
        *(int*)(mode + 0x20) = (randi__Fl(4) + 2) * 3600;
        flags->flagC_80 = 1;
        flags->flagB_04 = 1;
        break;
    }
    int stage = fn_1_22B28();
    *(s16*)(mode + 0x1A) = stage;
    flags->mode = 0x21;
    int zero = 0;
    mode[0x14] = zero;
    mode[0x13] = zero;
    flags->flag9_2 = 1;
    flags->flagA_80 = 1;
    flags->flagA_20 = 1;
    *(float*)(mode + 0x4C) = 1.0f;
    flags->flagB_02 = 0;
    unsigned int* items = gmGetItemSwitchData_NormalStage__Fi((unsigned short)stage);
    items[2] &= ~0x800;
    items[2] &= ~0x200000;
    items[2] &= ~0x2;
    items[3] &= ~0x40000;
    items[0] &= ~0xE0000;
    *(u64*)(mode + 0x30) = *(u64*)items;
    *(unsigned int*)(mode + 0x38) = items[2];
    *(unsigned int*)(mode + 0x3C) = items[3];
    mode[0x16] = 2;
    fighter = mode;
    int count = 0;
    for (int i = 0; i < 4; i++) {
        fighter[0x98] = fn_1_229A4();
        fighter[0x99] = 1;
        fighter[0xB6] = zero;
        fighter[0xB7] = gmGetMeleeCPULevel__FUc(8);
        fighter[0x9E] = zero;
        fighter[0x9D] = zero;
        fighter[0x9A] = i;
        ((s8*)fighter)[0x9C] = -1;
        *(s16*)(fighter + 0xBE) = zero;
        *(s16*)(fighter + 0xBA) = zero;
        *(float*)(fighter + 0xC8) = *(float*)(mode + 0x4C);
        *(float*)(fighter + 0xD0) = *(float*)(mode + 0x4C);
        if (flags->rule == 1) {
            fighter[0x9C] = stock;
        }
        count++;
        fighter += 0x5C;
    }
    flags->count = count;
    fn_8010F960(*(unsigned short*)(mode + 0x1A), mode + 0x1C, mode + 0x5C, 0);
    for (int i = 0; i < 7; i++) {
        LObj* p = ((LObj**)g_stLoaderManager)[i];
        if (p != 0) *((u8*)p + 0x57) = 1;
        p = ((LObj**)g_stLoaderManager)[i];
        if (p != 0) fn_27_23BB10(p);
        p = ((LObj**)g_stLoaderManager)[i];
        if (p != 0) ((LoaderFlags*)p)->b7 = 0;
    }
}
}
}

// TODO: clean up, give variables real names
namespace jj_229A4 {
extern "C" {

extern int lbl_1_bss_17A0[35];
extern int lbl_1_data_6DE8[35];
extern int lbl_1_bss_182C;

int randi__Fl(long);
bool gmCheckChKindUseEnable__F15gmCharacterKind(int);

inline int resolve(int value) {
    switch (value) {
    default:
        return value;
    case 72:
        return randi__Fl(3) * 2 + 29;
    case 73:
        return randi__Fl(2) + 3;
    case 74:
        return randi__Fl(2) + 14;
    }
}

int fn_1_229A4() {
    int result = 62;

    while (result == 62) {
        if (lbl_1_bss_182C >= 35) {
            for (int i = 0; i < 4; ++i) {
                lbl_1_bss_17A0[i] = lbl_1_bss_17A0[i + 31];
            }
            lbl_1_bss_182C = 5;
        }

        int index = randi__Fl(35);
        bool retry = true;
        int value = 0;

        while (retry == true) {
            value = lbl_1_data_6DE8[index];
            retry = false;

            for (int i = 0; i < lbl_1_bss_182C; ++i) {
                if (value == lbl_1_bss_17A0[i]) {
                    retry = true;
                    index = (index + 1) % 35;
                }
            }
        }

        lbl_1_bss_17A0[lbl_1_bss_182C] = value;
        ++lbl_1_bss_182C;

        value = resolve(value);
        if (gmCheckChKindUseEnable__F15gmCharacterKind(value) == true) {
            result = value;
        }
    }

    return result;
}

}
}

// TODO: clean up, give variables real names
namespace jj_22B28 {
extern "C" {
int gmCheckSrStageKind__FQ26Stages11srStageKind(int);
int randi__Fl(long);
extern int lbl_1_bss_1830[31];
extern int lbl_1_bss_18AC;
extern int lbl_1_data_6E74[31];

int fn_1_22B28() {
    int result = 0xFF;

    while (result == 0xFF) {
        if (lbl_1_bss_18AC >= 0x1F) {
            lbl_1_bss_1830[0] = lbl_1_bss_1830[30];
            lbl_1_bss_18AC = 1;
        }

        int index = randi__Fl(0x1F);
        int count = lbl_1_bss_18AC;
        bool retry = true;
        int value = 0;

        while (retry == true) {
            value = lbl_1_data_6E74[index];
            retry = false;

            for (int i = 0; i < count; ++i) {
                if (value == lbl_1_bss_1830[i]) {
                    index = (index + 1) % 31;
                    retry = true;
                }
            }
        }

        lbl_1_bss_1830[count] = value;
        lbl_1_bss_18AC += 1;

        if ((unsigned int)gmCheckSrStageKind__FQ26Stages11srStageKind(value) == 1) {
            result = value;
        }
    }

    return result;
}
}
}

