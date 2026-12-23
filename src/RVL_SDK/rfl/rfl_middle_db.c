#include <types.h>
#include <RVLFaceLib/RFL_DataUtility.h>
#include <RVLFaceLib/RFL_MiddleDatabase.h>
#include <RVLFaceLib/RFLi_Model.h>

extern void RFLiConvertRaw2Info(void* raw, void* info);

typedef struct {
 unsigned short a:3,b:3,c:4,d:6;
 unsigned short e:7,f:3,g:1,h:5;
 unsigned int i:6,j:3,k:4,l:5,m:4,n:5,o:5;
 unsigned int p:5,q:3,r:4,s:5,t:4,u:5,v:6;
 unsigned short w:4,x:4,y:5,z:3;
 unsigned short aa:5,ab:2,ac:4,ad:5;
 unsigned short ae:2,af:2,ag:3,ah:4,ai:5;
 unsigned short aj:4,ak:3,al:4,am:5;
 unsigned short an:1,ao:4,ap:5,aq:5,ar:1;
} Data;

unsigned int fn_803D5B90(Data *p);
extern s32 RFLiPickupCharInfo(void* info, s32 source, void* db, u16 index);
extern int RFLiIsValidID(void *p);
extern int RFLAvailable(void);
extern int RFLiGetCharInfoMiddleDB(void *arg0, u8 *arg1, u32 arg2);
extern s32 RFLiGetCharInfo(void* info, u16 index);
extern int RFLiGetControllerData(void* info, s32 chan, u16 index, int arg);

extern int RFLAvailable(void);
extern int RFLiCalculateCRC(int, int);
extern int RFLiAddMiddleDBUserData(void*, void*);

extern void RFLiConvertHRaw2Info(void *a, void *b);

extern void* memset(void*, int, unsigned long);
typedef struct {
    int type;
    int x4;
    void* buf;
    unsigned short count;
    unsigned short xe;
    union {
        struct { unsigned char a, b, c, d; } u8;
        struct { unsigned short h; unsigned char c, d; } u16;
        struct { unsigned pad : 2; unsigned f : 15; unsigned rest : 15; } bf;
        unsigned w;
    } u;
    int x14;
} Obj;

/* HYPOTHESIS: layouts of the face database manager and database, from the offsets used */
typedef struct {
    short c0;
    short c1;
    short c2;
    short c3;
    unsigned short sex : 1;
    short next : 15;
    short pad2 : 1;
    short prev : 15;
} DBTableEntry;
typedef struct {
    unsigned int identifier;
    u8 rawData[0x1CE8];
    unsigned int isolation : 1;
    unsigned int padding1 : 31;
    u8 pad1CF0[0x10];
    unsigned int hiddenIdentifier;
    short head;
    short tail;
    DBTableEntry table[10000];
} DBDatabase;
typedef struct {
    DBDatabase* database;
} DBManager;

extern DBManager* RFLiGetDBManager(void);
extern void RFLiConvertRaw2HRaw(void* raw, void* hraw);

// The six built-in default faces in raw (0x4A-byte) character-data form, read from the original .rodata.
const u8 lbl_8041AEC0[6][0x4A] = {
    {
        0x00, 0x08, 0x00, 0x6E, 0x00, 0x6F, 0x00, 0x20, 0x00, 0x6E, 0x00, 0x61, 0x00, 0x6D, 0x00, 0x65,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0x40, 0x80, 0x00, 0x00, 0x00, 0xEC, 0xFF, 0x82, 0xD2,
        0x10, 0x04, 0x88, 0x00, 0x31, 0x80, 0x08, 0xA2, 0x08, 0x8C, 0x08, 0x58, 0x14, 0x4A, 0xB8, 0x8D,
        0x00, 0x8A, 0x00, 0x8A, 0x25, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    },
    {
        0x00, 0x0A, 0x00, 0x6E, 0x00, 0x6F, 0x00, 0x20, 0x00, 0x6E, 0x00, 0x61, 0x00, 0x6D, 0x00, 0x65,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0x40, 0x80, 0x00, 0x00, 0x01, 0xEC, 0xFF, 0x82, 0xD2,
        0x00, 0x04, 0x6F, 0x80, 0x31, 0x80, 0xC8, 0xA2, 0x08, 0x8C, 0x88, 0x58, 0x14, 0x4A, 0xB8, 0x8D,
        0x00, 0x8A, 0x00, 0x8A, 0x25, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    },
    {
        0x00, 0x00, 0x00, 0x6E, 0x00, 0x6F, 0x00, 0x20, 0x00, 0x6E, 0x00, 0x61, 0x00, 0x6D, 0x00, 0x65,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0x40, 0x80, 0x00, 0x00, 0x02, 0xEC, 0xFF, 0x82, 0xD2,
        0x04, 0x04, 0x42, 0x40, 0x31, 0x80, 0x28, 0xA2, 0x08, 0x8C, 0x08, 0x58, 0x14, 0x4A, 0xB8, 0x8D,
        0x00, 0x8A, 0x00, 0x8A, 0x25, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    },
    {
        0x40, 0x04, 0x00, 0x6E, 0x00, 0x6F, 0x00, 0x20, 0x00, 0x6E, 0x00, 0x61, 0x00, 0x6D, 0x00, 0x65,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0x40, 0x80, 0x00, 0x00, 0x03, 0xEC, 0xFF, 0x82, 0xD2,
        0x08, 0x04, 0x30, 0x00, 0x01, 0x80, 0x08, 0xA2, 0x10, 0x6C, 0x08, 0x58, 0x14, 0x4A, 0xB8, 0x8D,
        0x00, 0x8A, 0x00, 0x8A, 0x25, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    },
    {
        0x40, 0x0C, 0x00, 0x6E, 0x00, 0x6F, 0x00, 0x20, 0x00, 0x6E, 0x00, 0x61, 0x00, 0x6D, 0x00, 0x65,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0x40, 0x80, 0x00, 0x00, 0x04, 0xEC, 0xFF, 0x82, 0xD2,
        0x00, 0x04, 0x1D, 0xC0, 0x01, 0x80, 0xE8, 0xA2, 0x10, 0x6C, 0xA8, 0x58, 0x14, 0x4A, 0xB8, 0x8D,
        0x00, 0x8A, 0x00, 0x8A, 0x25, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    },
    {
        0x40, 0x0E, 0x00, 0x6E, 0x00, 0x6F, 0x00, 0x20, 0x00, 0x6E, 0x00, 0x61, 0x00, 0x6D, 0x00, 0x65,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0x40, 0x80, 0x00, 0x00, 0x05, 0xEC, 0xFF, 0x82, 0xD2,
        0x00, 0x04, 0x18, 0x40, 0x01, 0x80, 0x28, 0xA2, 0x10, 0x6C, 0x08, 0x58, 0x14, 0x4A, 0xB8, 0x8D,
        0x00, 0x8A, 0x00, 0x8A, 0x25, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    },
};

// The original calls these helpers out of line (RFLiGetDefaultData, the validity check, the middle-DB adders).
#pragma auto_inline off

u32 RFLGetMiddleDBBufferSize(u16 num) {
    return num << 6;
}

void RFLInitMiddleDB(Obj* o, int type, void* buf, unsigned short count) {
    if (o == 0) return;
    if (buf == 0) return;
    o->type = type;
    o->x4 = 0;
    o->count = count;
    o->buf = buf;
    o->xe = 0;
    o->u.w = 0;
    o->x14 = 0;
    switch (type) {
    case 3:
        if (count > 100) return;
        o->u.u8.a = 2;
        o->u.u8.b = 3;
        o->u.u8.c = 3;
        break;
    case 1:
    case 2:
        if (count > 10000) return;
        o->u.bf.f = -1;
        break;
    case 0:
        o->u.u16.h = 0;
        o->u.u16.c = 2;
        break;
    }
    memset(o->buf, 0, o->count << 6);
}

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
int RFLiGetCharInfoMiddleDB(void *arg0, u8 *arg1, u32 arg2) {
    u8 *temp;

    if (arg1 == 0) {
        return 0;
    }
    if (arg2 >= *(u16 *)(arg1 + 0xC)) {
        return 0;
    }
    if (*(u16 *)(arg1 + 0xE) == 0) {
        return 0;
    }
    temp = *(u8 **)(arg1 + 0x8) + ((arg2 << 6) & 0x3FFFC0);
    if (RFLiIsValidID(temp + 0x18) == 0) {
        return 0;
    }
    RFLiConvertHRaw2Info(temp, arg0);
    return 1;
}

int RFLiAddMiddleDBUserData(void* dbp, void* raw) {
    Obj* db = (Obj*)dbp;
    u8 hraw[0x40];
    u8 info[0x50];

    if (db == 0) return 0xF;
    if (raw == 0) return 0xF;
    if (RFLAvailable() == 0) return 1;
    RFLiConvertRaw2HRaw(raw, hraw);
    if (db->type != 4) return 1;
    if (RFLiIsValidID(hraw + 0x18) == 0) return 7;
    RFLiConvertRaw2Info(raw, info);
    if (fn_803D5B90((Data*)info) == 0) return 7;
    if (db->xe >= db->count) return 9;
    memcpy((u8*)db->buf + (db->xe << 6), hraw, 0x40);
    db->xe++;
    return 0;
}

int RFLAddMiddleDBStoreData(int arg0, int arg1) {
    if (arg0 == 0) return 0xF;
    if (arg1 == 0) return 0xF;
    if (RFLAvailable() == 0) return 1;
    if (RFLiCalculateCRC(arg1, 0x4C) & 0xFFFF) return 7;
    return RFLiAddMiddleDBUserData((void*)arg0, (void*)arg1);
}

void* fn_803D5B54(u32 index) {
    if (index >= 6) {
        return 0;
    }
    return (void*)lbl_8041AEC0[index];
}

void RFLiGetDefaultData(void* info, int index) {
    RFLiConvertRaw2Info((void*)lbl_8041AEC0[index], info);
}

// TODO: clean up, give variables real names
unsigned int fn_803D5B90(Data *p) {
 if (p->a > 7) return 0;
 if (p->b > 5) return 0;
 if (p->c > 11) return 0;
 if (p->e > 71) return 0;
 if (p->f > 7) return 0;
 if (p->g > 1) return 0;
 if (p->i > 47) return 0;
 if (p->j > 5) return 0;
 if (p->k > 7) return 0;
 if (p->l > 7) return 0;
 if (p->m > 12) return 0;
 if (p->n > 18) return 0;
 if (p->p > 23) return 0;
 if (p->q > 7) return 0;
 if (p->r > 8) return 0;
 if (p->s > 11) return 0;
 if (p->t > 12) return 0;
 if (p->u < 3) return 0;
 if (p->u > 18) return 0;
 if (p->w > 11) return 0;
 if (p->x > 8) return 0;
 if (p->y > 18) return 0;
 if (p->aa > 23) return 0;
 if (p->ab > 2) return 0;
 if (p->ac > 8) return 0;
 if (p->ad > 18) return 0;
 if (p->ae > 3) return 0;
 if (p->af > 3) return 0;
 if (p->ag > 7) return 0;
 if (p->ah > 8) return 0;
 if (p->ai > 16) return 0;
 if (p->aj > 8) return 0;
 if (p->ak > 5) return 0;
 if (p->al > 7) return 0;
 if (p->am > 20) return 0;
 if (p->an > 1) return 0;
 if (p->ao > 8) return 0;
 if (p->ap > 16) return 0;
 return p->aq <= 30;
}

s32 RFLiPickupCharInfo(void* info, s32 source, void* db, u16 index) {
    s32 err;

    if (RFLAvailable() == 0) return 1;
    switch (source) {
    case 0:
        err = RFLiGetCharInfo(info, index);
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        if (RFLiGetControllerData(info, source - 2, (u8)index, 0)) {
            err = 0;
        } else {
            err = 7;
        }
        break;
    case 7:
        if (RFLiGetCharInfoMiddleDB(info, db, index)) {
            err = 0;
        } else {
            err = 7;
        }
        break;
    case 6:
        RFLiGetDefaultData(info, index);
        err = 0;
        break;
    }
    if (err == 0) {
        if (RFLiIsValidID((u8*)info + 0x46) == 0) {
            err = 7;
        } else if (fn_803D5B90((Data*)info) == 0) {
            err = 7;
        }
    }
    return err;
}

static void copyChar2Additional_(RFLAdditionalInfo* to, const RFLiCharInfo* from) {
    u8 height;
    u8 build;

    memcpy(to->name, from->personal.name, sizeof(wchar_t) * RFL_NAME_LEN);
    to->name[RFL_NAME_LEN] = L'\0';
    memcpy(to->creator, from->personal.creator, sizeof(wchar_t) * RFL_CREATOR_LEN);
    to->name[RFL_NAME_LEN] = L'\0';
    to->sex = from->personal.sex;
    to->bmonth = from->personal.bmonth;
    to->bday = from->personal.bday;
    to->color = from->personal.color;
    to->favorite = from->personal.favorite;
    height = from->body.height;
    build = from->body.build;
    if (height > 127) {
        height = 127;
    }
    if (build > 127) {
        build = 127;
    }
    to->height = height;
    to->build = build;
    memcpy(&to->createID, &from->createID, sizeof(to->createID));
    to->reserved = 0;
    to->skinColor = RFLiGetFacelineColor(from);
}

RFLErrcode RFLGetAdditionalInfo(RFLAdditionalInfo* info, RFLDataSource source, struct RFLMiddleDB* db, u16 index) {
    RFLiCharInfo charInfo;
    RFLErrcode err;

    err = (RFLErrcode)RFLiPickupCharInfo(&charInfo, source, db, index);
    if (err == RFLErrcode_Success) {
        copyChar2Additional_(info, &charInfo);
    }
    return err;
}

void RFLiClearDBBuffer(void) {
    DBDatabase* db = RFLiGetDBManager()->database;
    int i;
    memset((u8*)db + 4, 0, 0x1F1E0);
    db->identifier = 0x524E4F44;
    db->isolation = 1;
    db->hiddenIdentifier = 0x524E4844;
    db->head = -1;
    db->tail = -1;
    for (i = 0; i < 10000; i++) {
        DBTableEntry* e = &db->table[i];
        memset(e, 0, 0xC);
        e->next = -1;
        e->prev = -1;
    }
}
