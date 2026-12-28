#include <types.h>

extern void* RFLiGetDBManager(void);
extern void* RFLiGetHDBManager(void);
extern void* MEMAllocFromExpHeapEx(void* heap, u32 size, int align);
extern void RFLiClearDBBuffer(void);
extern int RFLAvailable(void);
extern int RFLiNeedRepairError(void);
extern int RFLiNotFoundError(void);
extern int RFLiIsValidID(void* arg0);
extern u32 fn_803D5B90(void* info);
extern void* memset(void*, int, unsigned long);
extern void* memcpy(void*, const void*, unsigned long);

// Layouts follow RVLFaceLib's RFLiCharData / RFLiCharInfo.
typedef struct RFLiCharData {
    u16 padding0 : 1;
    u16 sex : 1;
    u16 birthMonth : 4;
    u16 birthDay : 5;
    u16 favoriteColor : 4;
    u16 favorite : 1;
    u16 name[10];        // at 0x2
    u8 height;           // at 0x16
    u8 build;            // at 0x17
    u8 createID[8];      // at 0x18
    u16 faceType : 3;    // at 0x20
    u16 faceColor : 3;
    u16 faceTex : 4;
    u16 padding2 : 3;
    u16 localonly : 1;
    u16 type : 2;
    u16 hairType : 7;    // at 0x22
    u16 hairColor : 3;
    u16 hairFlip : 1;
    u16 padding3 : 5;
    u16 eyebrowType : 5; // at 0x24
    u16 eyebrowRotate : 5;
    u16 padding4 : 6;
    u16 eyebrowColor : 3; // at 0x26
    u16 eyebrowScale : 4;
    u16 eyebrowY : 5;
    u16 eyebrowX : 4;
    u16 eyeType : 6;     // at 0x28
    u16 eyeRotate : 5;
    u16 eyeY : 5;
    u16 eyeColor : 3;    // at 0x2A
    u16 eyeScale : 4;
    u16 eyeX : 4;
    u16 padding5 : 5;
    u16 noseType : 4;    // at 0x2C
    u16 noseScale : 4;
    u16 noseY : 5;
    u16 padding6 : 3;
    u16 mouthType : 5;   // at 0x2E
    u16 mouthColor : 2;
    u16 mouthScale : 4;
    u16 mouthY : 5;
    u16 glassType : 4;   // at 0x30
    u16 glassColor : 3;
    u16 glassScale : 4;
    u16 glassY : 5;
    u16 mustacheType : 2; // at 0x32
    u16 beardType : 2;
    u16 beardColor : 3;
    u16 beardScale : 4;
    u16 beardY : 5;
    u16 moleType : 1;    // at 0x34
    u16 moleScale : 4;
    u16 moleY : 5;
    u16 moleX : 5;
    u16 padding8 : 1;
    u16 creatorName[10]; // at 0x36
} RFLiCharData;

typedef struct RFLiCharInfo {
    struct {
        u16 type : 3;
        u16 color : 3;
        u16 texture : 4;
        u16 padding : 6;
    } faceline; // at 0x0
    struct {
        u16 type : 7;
        u16 color : 3;
        u16 flip : 1;
        u16 padding : 5;
    } hair; // at 0x2
    struct {
        u32 type : 6;
        u32 color : 3;
        u32 scale : 4;
        u32 rotate : 5;
        u32 x : 4;
        u32 y : 5;
        u32 padding : 5;
    } eye; // at 0x4
    struct {
        u32 type : 5;
        u32 color : 3;
        u32 scale : 4;
        u32 rotate : 5;
        u32 x : 4;
        u32 y : 5;
        u32 padding : 6;
    } eyebrow; // at 0x8
    struct {
        u16 type : 4;
        u16 scale : 4;
        u16 y : 5;
        u16 padding : 3;
    } nose; // at 0xC
    struct {
        u16 type : 5;
        u16 color : 2;
        u16 scale : 4;
        u16 y : 5;
    } mouth; // at 0xE
    struct {
        u16 mustache : 2;
        u16 type : 2;
        u16 color : 3;
        u16 scale : 4;
        u16 y : 5;
    } beard; // at 0x10
    struct {
        u16 type : 4;
        u16 color : 3;
        u16 scale : 4;
        u16 y : 5;
    } glass; // at 0x12
    struct {
        u16 type : 1;
        u16 scale : 4;
        u16 x : 5;
        u16 y : 5;
        u16 padding : 1;
    } mole; // at 0x14
    struct {
        u8 height;
        u8 build;
    } body; // at 0x16
    struct {
        u16 name[11];    // at 0x18
        u16 creator[11]; // at 0x2E
        u16 sex : 1;     // at 0x44
        u16 bmonth : 4;
        u16 bday : 5;
        u16 color : 4;
        u16 favorite : 1;
        u16 localOnly : 1;
    } personal; // at 0x18
    u8 createID[8]; // at 0x46
} RFLiCharInfo;

static void convertRaw2InfoCore_(const RFLiCharData* raw, RFLiCharInfo* info);

// Layout follows RVLFaceLib's RFLiCtrlBuf / RFLiCtrlBufManager.
typedef struct RFLiCtrlBuf {
    u32 identifier;         // at 0x0
    u16 secretFlag;         // at 0x4
    u16 padding;            // at 0x6
    RFLiCharData data[10];  // at 0x8
    u16 deleted;            // at 0x2EC
    u16 checksum;           // at 0x2EE
} RFLiCtrlBuf;

typedef struct RFLiCtrlBufManager {
    RFLiCtrlBuf* buffer[4];     // at 0x0
    BOOL loaded[4];             // at 0x10
    RFLiCtrlBuf* replaceBuf[2]; // at 0x20
    BOOL read;                  // at 0x28
    u8 file[0x14];              // at 0x2C
    void* tempBuffer;           // at 0x40
    void* readBuffer;           // at 0x44
    void* writeBuffer;          // at 0x48
    u16 writeSize;              // at 0x4C
    u16 writeOffset;            // at 0x4E
    u16 deleted;                // at 0x50
    s32 writeChan;              // at 0x54
    const void* writeDeleteList; // at 0x58
    u16 readSize;               // at 0x5C
    u16 currPos;                // at 0x5E
    BOOL readIsChMode;          // at 0x60
    u8 writeCount;              // at 0x64
    u16 rwLen;                  // at 0x66
    u8 retry;                   // at 0x68
    u8* verifyBuffer;           // at 0x6C
    u8 hiddenMDB[0x18];         // at 0x70
} RFLiCtrlBufManager;

extern RFLiCtrlBufManager* RFLiGetCtrlBufManager(void);
extern u32 RFLGetMiddleDBBufferSize(u16 num);
extern void RFLInitMiddleDB(void* db, int type, void* buf, u16 num);
void RFLiConvertRaw2Info(const RFLiCharData* raw, RFLiCharInfo* info);

void RFLiInitHiddenDatabase(void) {
    u32* manager = RFLiGetHDBManager();
    if (manager != NULL) {
        manager[0x34 / 4] = 0;
        manager[0x38 / 4] = 0;
    }
}

void RFLiInitDatabase(void* heap) {
    u32* manager = RFLiGetDBManager();
    manager[0] = (u32)MEMAllocFromExpHeapEx(heap, 0x1F1E0, 0x20);
    manager[1] = 0;
    manager[2] = 0;
    manager[3] = 0;
    RFLiClearDBBuffer();
}

/* jj_803D4BD8 */
typedef struct { char pad[0x1b40]; int state; } State;
typedef struct { char pad[12]; void (*callback)(void); } Context;
extern int RFLAvailable(void);
extern int RFLiIsWorking(void);
extern int RFLiOpenAsync(int, int, void *);
extern int RFLiGetLastReason(void);
extern void RFLiClearDBBuffer(void);
extern State *RFLiGetManager(void);
extern int RFLGetAsyncStatus(void);
extern void RFLiSetFileBroken(s32 arg0);
extern void bootloadDBcallback_(void);
extern int RFLiReadAsync(int, void*, int, void*, int);

extern void OSCancelAlarm(void *alarm);
extern void OSSetAlarmUserData(void *alarm, void *arg);
extern void OSSetAlarm(void *alarm, s64 tick, void *handler);
extern void RFLiSetFileBroken(s32 arg0);
extern void RFLiStartWorking(void);
extern void RFLiCloseAsync(s32 a, s32 b);
extern void alarmCheckCb_(void);

// HYPOTHESIS: layout of the CRC check state inside the database manager (see RFLiCRCInfo).
typedef struct {
    u8 pad[0x60];
    void* head;
    u32 size;
    u8* current;
    u32 count;
    u16 crc;
    u8 pad2[6];
    u8 alarm[0x30];
    void (*callback)(u16);
} DBMgr;

void bootloadCheckCRCCb_(s32 arg0) {
    s32 *p;
    s32 state;

    p = RFLiGetDBManager();
    if (arg0 != 0) {
        state = 3;
        RFLiGetManager()->state = state;
        RFLiSetFileBroken(1);
    } else {
        state = 0;
        RFLiGetManager()->state = state;
    }
    RFLiCloseAsync(0, p[3]);
}

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
void bootloadDBcallback_(void) {
    s32 *p;
    s32 *q;
    s32 v;

    p = RFLiGetDBManager();
    switch (RFLGetAsyncStatus()) {
    case 0:
        q = RFLiGetDBManager();
        if (RFLiIsWorking() == 0) {
            RFLiStartWorking();
        }
        v = q[0];
        q[24] = v;
        q[25] = 0x1F1E0;
        q[26] = v;
        q[27] = 0;
        *(s16 *)&q[28] = 0;
        q[42] = (s32)(void *)bootloadCheckCRCCb_;
        OSCancelAlarm(&q[30]);
        OSSetAlarmUserData(&q[30], &q[24]);
        OSSetAlarm(&q[30], (s64)(((*(u32 *)0x800000F8 >> 2) / 1000) * 0x13), (void *)alarmCheckCb_);
        return;
    case 2:
        switch (RFLiGetLastReason()) {
        case -4:
            RFLiSetFileBroken(3);
            break;
        default:
        case -5:
        case -15:
            *(s32 *)((char *)RFLiGetManager() + 0x1B40) = 3;
            RFLiSetFileBroken(1);
            break;
        }
        RFLiCloseAsync(0, p[3]);
        return;
    default:
    case 1:
        RFLiSetFileBroken(1);
        RFLiCloseAsync(0, p[3]);
        return;
    }
}

void bootloadDBopencallback_(void) {
    Context* p = RFLiGetDBManager();
    int result;

    switch (RFLGetAsyncStatus()) {
    case 0:
        result = RFLiReadAsync(0, ((void**)p)[0], 0x1F1E0, (void*)bootloadDBcallback_, 0);
        switch (result) {
        case 0:
        case 6:
            break;
        default:
            if (p->callback != 0) p->callback();
            break;
        }
        break;
    case 2:
        switch (RFLiGetLastReason()) {
        case -12: {
            int zero;
            RFLiSetFileBroken(0);
            zero = 0;
            RFLiGetManager()->state = zero;
            if (p->callback != 0) p->callback();
            break;
        }
        case -4:
            RFLiSetFileBroken(3);
            break;
        case -5:
        case -15:
            RFLiSetFileBroken(1);
            if (p->callback != 0) p->callback();
            break;
        }
        break;
    }
}

// TODO: clean up, give variables real names
int RFLiBootLoadDatabaseAsync(void (*callback)(void)) {
    Context *p;
    if (RFLAvailable() == 0) return 5;
    if (RFLiIsWorking() != 0) return 5;
    p = RFLiGetDBManager();
    if (p == 0) return 5;
    p->callback = callback;
    switch (RFLiOpenAsync(0, 1, (void *)bootloadDBopencallback_)) {
    case 0:
    case 6:
        break;
    case 2:
        if (RFLiGetLastReason() == -12) {
            RFLiClearDBBuffer();
            RFLiGetManager()->state = 0;
            if (p->callback != 0) p->callback();
        }
        break;
    }
    return RFLGetAsyncStatus();
}

// HYPOTHESIS: returns the raw record for a slot, or NULL when the database is unusable or the slot is empty.
static inline int isValidIDInline(void* arg0) {
    int var_r4;
    if (arg0 == NULL)
        return 0;
    var_r4 = 0;
    if (*(int*)arg0 != 0 || *(int*)((char*)arg0 + 4) != 0)
        var_r4 = 1;
    return var_r4;
}

static inline int dbUsable(void) {
    int ok;
    if (!RFLAvailable()) {
        ok = 0;
    } else if (RFLiGetDBManager() == NULL) {
        ok = 0;
    } else {
        ok = 0;
        if (!RFLiNeedRepairError() && !RFLiNotFoundError()) {
            ok = 1;
        }
    }
    return ok;
}

u8* RFLiGetCharData(u32 index) {
    u8 info[0x50];
    u8* raw;
    u8* id;
    u32* mgr;
    int ok;

    if (index >= 100) {
        return NULL;
    }
    if (!RFLAvailable()) {
        return NULL;
    }
    mgr = RFLiGetDBManager();
    if (mgr == NULL || !dbUsable()) {
        return NULL;
    }
    raw = (u8*)(mgr[0] + 4 + index * 0x4A);
    id = raw + 0x18;
    if (!isValidIDInline(id)) {
        return NULL;
    }
    convertRaw2InfoCore_((const RFLiCharData*)raw, (RFLiCharInfo*)info);
    memcpy(info + 0x2E, raw + 0x36, 0x14);
    *(u16*)(info + 0x42) = 0;
    if (!fn_803D5B90(info)) {
        return NULL;
    }
    return raw;
}

static void convertRaw2InfoCore_(const RFLiCharData* raw, RFLiCharInfo* info) {
    info->faceline.type = raw->faceType;
    info->faceline.color = raw->faceColor;
    info->faceline.texture = raw->faceTex;

    info->hair.type = raw->hairType;
    info->hair.color = raw->hairColor;
    info->hair.flip = raw->hairFlip;

    info->eye.type = raw->eyeType;
    info->eye.color = raw->eyeColor;
    info->eye.scale = raw->eyeScale;
    info->eye.rotate = raw->eyeRotate;
    info->eye.x = raw->eyeX;
    info->eye.y = raw->eyeY;

    info->eyebrow.type = raw->eyebrowType;
    info->eyebrow.color = raw->eyebrowColor;
    info->eyebrow.scale = raw->eyebrowScale;
    info->eyebrow.rotate = raw->eyebrowRotate;
    info->eyebrow.x = raw->eyebrowX;
    info->eyebrow.y = raw->eyebrowY;

    info->nose.type = raw->noseType;
    info->nose.scale = raw->noseScale;
    info->nose.y = raw->noseY;

    info->mouth.type = raw->mouthType;
    info->mouth.color = raw->mouthColor;
    info->mouth.scale = raw->mouthScale;
    info->mouth.y = raw->mouthY;

    info->beard.mustache = raw->mustacheType;
    info->beard.type = raw->beardType;
    info->beard.color = raw->beardColor;
    info->beard.scale = raw->beardScale;
    info->beard.y = raw->beardY;

    info->glass.type = raw->glassType;
    info->glass.color = raw->glassColor;
    info->glass.scale = raw->glassScale;
    info->glass.y = raw->glassY;

    info->mole.type = raw->moleType;
    info->mole.scale = raw->moleScale;
    info->mole.x = raw->moleX;
    info->mole.y = raw->moleY;

    info->body.height = raw->height;
    info->body.build = raw->build;

    memcpy(info->personal.name, raw->name, sizeof(raw->name));
    info->personal.name[10] = 0;
    memcpy(info->createID, raw->createID, sizeof(raw->createID));

    info->personal.sex = raw->sex;
    info->personal.bmonth = raw->birthMonth;
    info->personal.bday = raw->birthDay;
    info->personal.color = raw->favoriteColor;
    info->personal.favorite = raw->favorite;
    info->personal.localOnly = raw->localonly;
}

#pragma push
#pragma auto_inline off // the controller code calls these out of line
void RFLiConvertRaw2Info(const RFLiCharData* raw, RFLiCharInfo* info) {
    convertRaw2InfoCore_(raw, info);
    memcpy(info->personal.creator, raw->creatorName, sizeof(raw->creatorName));
    info->personal.creator[10] = 0;
}

#pragma pop

void RFLiConvertHRaw2Info(const RFLiCharData* raw, RFLiCharInfo* info) {
    convertRaw2InfoCore_(raw, info);
    memset(info->personal.creator, 0, sizeof(raw->creatorName));
    info->personal.creator[10] = 0;
    info->personal.bmonth = 0;
    info->personal.bday = 0;
}

void RFLiConvertRaw2HRaw(u8* raw, u8* hraw) {
    memset(hraw, 0, 0x40);
    memcpy(hraw, raw, 0x36);
    *(u16*)hraw &= ~0x3FE0;
}

int RFLiGetCharInfo(RFLiCharInfo* info, u16 index) {
    RFLiCharData* raw;
    u16 term;

    if (info == NULL) {
        return 0xF;
    }
    if (index >= 100) {
        return 0xF;
    }
    raw = (RFLiCharData*)RFLiGetCharData(index);
    if (raw == NULL) {
        return 1;
    }
    convertRaw2InfoCore_(raw, info);
    memcpy(info->personal.creator, raw->creatorName, sizeof(raw->creatorName));
    // MATCH-ONLY: keeps the zero in a register across the check, as the original does (terminator and result share it)
    info->personal.creator[10] = 0;
    term = info->personal.creator[10];
    if (fn_803D5B90(info)) {
        return term;
    }
    return 7;
}

BOOL RFLIsAvailableOfficialData(u32 index) {
    if (index >= 100) {
        return FALSE;
    }
    return RFLiGetCharData(index) != 0;
}

/* jj_803D51A4 */

// TODO: clean up, give variables real names
u16 RFLGetAvailableOfficialDataNum(void) {
    u16 count = 0;
    unsigned int i = 0;
    do {
        int result;
        if ((u16)i >= 100U) {
            result = 0;
        } else {
            result = RFLiGetCharData((u16)i) != 0;
        }
        if (result != 0) {
            count++;
        }
        i++;
    } while (i < 100U);
    return count;
}

// TODO: clean up, give variables real names
/* jj_803D521C */
#pragma push
#pragma auto_inline off
int RFLiIsValidID(void* arg0) {
    int var_r4;
    if (arg0 == NULL)
        return 0;
    var_r4 = 0;
    if (*(int*)arg0 != 0 || *(int*)((char*)arg0 + 4) != 0)
        var_r4 = 1;
    return var_r4;
}
#pragma pop

/* jj_803D5254 */
#define CRC_STEP()                              \
    if (crc & 0x8000) {                         \
        crc <<= 1;                              \
        crc ^= 0x1021;                          \
    } else {                                    \
        crc <<= 1;                              \
    }                                           \
    if (byte & 0x80) {                          \
        crc ^= 1;                               \
    }                                           \
    byte <<= 1;

u16 RFLiCalculateCRC(u8 *data, u32 len) {
    u32 i;
    u16 crc;
    u8 byte;
    u16 j;

    for (i = 0, crc = 0; i < len; i++) {
        byte = *data;
        for (j = 0; j < 6; j++) {
            CRC_STEP();
            CRC_STEP();
            CRC_STEP();
            CRC_STEP();
            j += 2;
        }
        data++;
    }
    return crc;
}

void alarmCheckCb_(void) {
    DBMgr* mgr = RFLiGetDBManager();
    u8* cur = mgr->current;
    u32 count = mgr->count;
    u16 crc = mgr->crc;
    u32 size = mgr->size;
    u32 i;

    for (i = 0; count < size; i++) {
        u8 byte;
        u16 j;

        byte = *cur;
        if (i >= 0x1400) {
            mgr->current = cur;
            mgr->count = count;
            mgr->crc = crc;
            OSCancelAlarm(mgr->alarm);
            OSSetAlarmUserData(mgr->alarm, &mgr->head);
            OSSetAlarm(mgr->alarm, (s64)(((*(u32 *)0x800000F8 >> 2) / 1000) * 0x13), (void *)alarmCheckCb_);
            return;
        }
        for (j = 0; j < 6; j++) {
            CRC_STEP();
            CRC_STEP();
            CRC_STEP();
            CRC_STEP();
            j += 2;
        }
        cur++;
        count++;
    }
    OSCancelAlarm(mgr->alarm);
    mgr->callback(crc);
}

extern void* fn_803D5B54(u32 index);

// HYPOTHESIS: source selects the data store (0 = official database, 6 = default data).
int RFLGetStoreData(void* out, int source, u16 index) {
    u8 buf[0x4C];
    u8* raw;

    if (!RFLAvailable()) {
        return 1;
    }
    switch (source) {
    case 0:
        if (index >= 100) {
            return 0xF;
        }
        raw = RFLiGetCharData(index);
        break;
    case 6:
        if (index >= 6) {
            return 0xF;
        }
        raw = fn_803D5B54(index);
        break;
    default:
        raw = NULL;
        break;
    }
    if (raw == NULL) {
        return 0xA;
    }
    memcpy(buf, raw, 0x4A);
    *(u16*)(buf + 0x4A) = 0;
    *(u16*)(buf + 0x4A) = RFLiCalculateCRC(buf, 0x4C);
    memcpy(out, buf, 0x4C);
    return 0;
}


static void initCtrlBuf_(RFLiCtrlBuf* buf) {
    int i;

    buf->identifier = 'RNCD';
    buf->secretFlag = 0;
    buf->deleted = 0;
    buf->checksum = 0;

    for (i = 0; i < 10; i++) {
        memset(&buf->data[i], 0, sizeof(RFLiCharData));
    }
}

void RFLiInitCtrlBuf(void* heap) {
    RFLiCtrlBufManager* mgr = RFLiGetCtrlBufManager();
    int i;

    for (i = 0; i < 4; i++) {
        mgr->buffer[i] = MEMAllocFromExpHeapEx(heap, sizeof(RFLiCtrlBuf), 32);
        initCtrlBuf_(mgr->buffer[i]);
        mgr->loaded[i] = FALSE;
    }

    mgr->replaceBuf[0] = MEMAllocFromExpHeapEx(heap, sizeof(RFLiCtrlBuf), 32);
    initCtrlBuf_(mgr->replaceBuf[0]);
    mgr->replaceBuf[1] = MEMAllocFromExpHeapEx(heap, sizeof(RFLiCtrlBuf), 32);
    initCtrlBuf_(mgr->replaceBuf[1]);

    mgr->readBuffer = NULL;
    mgr->writeBuffer = NULL;
    mgr->writeChan = -1;
    mgr->read = TRUE;
    mgr->verifyBuffer = NULL;

    RFLInitMiddleDB(mgr->hiddenMDB, 0,
                    MEMAllocFromExpHeapEx(heap, RFLGetMiddleDBBufferSize(10), 32),
                    10);
}

BOOL RFLiGetControllerData(RFLiCharInfo* info, s32 chan, u16 index,
                           BOOL allowHidden) {
    RFLiCtrlBufManager* mgr;
    RFLiCtrlBuf* buf;
    u16 mask;

    if (chan < 0 || chan >= 4) {
        return FALSE;
    }
    if (index >= 10) {
        return FALSE;
    }

    mgr = RFLiGetCtrlBufManager();
    if (mgr == NULL) {
        return FALSE;
    }
    if (!mgr->loaded[chan]) {
        return FALSE;
    }

    buf = mgr->buffer[chan];
    mask = 1 << index;
    if (!RFLiIsValidID(buf->data[index].createID)) {
        return FALSE;
    }
    if (!allowHidden && (buf->secretFlag & mask)) {
        return FALSE;
    }

    RFLiConvertRaw2Info(&buf->data[index], info);
    return TRUE;
}
