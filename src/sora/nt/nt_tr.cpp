#include <string.h>
#include <nt/nt_send.h>
#include <revolution/OS/OSTime.h>
#include <revolution/OS/OSHardware.h>
#include <mu/wifi/mu_wifi_interface.h>
#include <nt/nt_match.h>
#include <nt/nt_net_report.h>
#include <nt/nt_tr.h>
#include <nt/nt_offline.h>
#include <nt/network.h>
#include <types.h>

// HYPOTHESIS: the matching manager instance (the map leaves it unnamed; nt_match.cpp types it as its own view).
extern NtMatching* lbl_805A0434;

NtTr::NtTr() : unk47DC(0) {
    lbl_805A03A8 = this;
    unk20 = 0;
    unk24 = 0;
    unk28 = 0;
    unk2C = 0;
    unk3C = 0;
}

NtTr::~NtTr() {
    lbl_805A03A8 = 0;
}

extern "C" const float lbl_805A2B50;

void NtTr::init(bool reset) {
    unk18 = 0;
    unk1C = 0;
    unk34 = 0;
    unk38 = 0;
    unk3E.a = 0;
    unk3E.b = 0;
    unk3E.d = 0;
    unk3E.e = 0;
    unk40 = 0;
    unk47D4 = 0;
    unk47D8 = 0;
    unk47DC = 0;
    unk3D = 0;

    __typeof__(unk44[0])* entry = unk44;
    unsigned int i = 0;
    do {
        entry->unk0 = 0;
        entry->unk1 = 0;
        entry->unk2 = 0;
        entry->unk4 = lbl_805A2B50;
        entry->unk8 = 0;
        entry->unk10 = 0;
        entry->unk18 = 0;
        entry->unk14 = 0;
        memset(entry->unk1C, 0, 0xe30);
        __typeof__(unk480C[0])* status = &unk480C[(unsigned char)i];
        ++i;
        ++entry;
        status->unk0 = 0;
        status->unk4 = 0;
        status->unk8 = 0;
        status->unkC = 0;
        status->unk10 = 0;
        status->unk14 = 0;
    } while (i < 4u);

    __typeof__(unk3984.unk10[0])* first = unk3984.unk10;
    unk4808 = 0;
    unk3984.unk4 = 0;
    unk3984.unk0 = 0;
    unk3984.unk8 = first;
    unk3984.unk10[0].unk4 = first + 1;
    unk3984.unk10[1].unk4 = first + 2;
    unk3984.unk10[2].unk4 = first + 3;
    unk3984.unk10[3].unk4 = 0;
    if (reset)
        resetAllAID();
}

void NtTr::closeAID(u8 aid) {
    unk44[aid].init();
    u32 mask = ~(1 << aid);
    unk1C &= mask;
    unk38 &= mask;
    unk4808 &= mask;
    lbl_805A0434->watchResetNodeMissMatch();
    g_muWifiInterfaceTask->closeAIDWifi(aid);
}

extern u32 g_NtAIDBitmap;
extern u8 lbl_8059E742;
extern char lbl_8045EE20[0x44];
extern char lbl_8045EEA4[0x2B];
extern char lbl_8045EED0[0x2EC];

bool NtTr::refSendCmd(u8 aid, void** command, u32 size, u16* sequence, u8 type) {
    __typeof__(unk44[0].unk1CData[0])* packet;
    u16 packetSize = size + 0x10;
    __typeof__(unk44[0])* queue = &unk44[aid];
    if (!(g_NtAIDBitmap & (1 << aid)))
        return false;
    if (3 - ((queue->unk18 + 4 - queue->unk14) % 4) < 1)
        packet = 0;
    else
        packet = &queue->unk1CData[queue->unk18];
    if (!packet) {
        netReport(lbl_8045EE20);
        return false;
    }
    packet->unk0 = 1;
    packet->unk4 = ++queue->unk10;
    if (sequence)
        *sequence = packet->unk4;
    packet->unk6 = 9;
    packet->unk7 = 0xF7;
    packet->unkC = packetSize;
    packet->unkA = type;
    packet->unkE = packet->unk4;
    *command = packet->unk16;
    return true;
}

bool NtTr::isSendQueueEmpty() {
    unsigned int aid;
    // MATCH-ONLY: take the array address before testing the AID bitmap in each inlined check.
    __typeof__(lbl_805A03A8->unk44[0])* q = lbl_805A03A8->unk44;
    for (aid = 0; aid < 4; ++aid) {
        u8 destination = aid;
        if (aid != lbl_8059E742 && (g_NtAIDBitmap & (1 << destination))) {
            if (q[aid].unk14 != q[aid].unk18)
                break;
        }
    }
    return aid == 4;
}

extern u8 lbl_805A0410[4];
extern u8 lbl_805A0414;

void NtTr::task() {
    int i;
    u8* dest;
    bool active = g_NtMatchingStatus >= 7 && g_NtMatchingStatus <= 9;
    if (!active)
        return;

    // MATCH-ONLY: retain the reservation result on failure and reload the write index through a reference.
    if (unk3EBits.unk3E_b5 && isSendQueueEmpty()) {
        unk3EBits.unk3E_b5 = 0;
        muWifiInterfaceTask* wifi = g_muWifiInterfaceTask;
        u8 me = Network::getMyAID();
        if (me == 255)
            me = 4;
        const void* data = wifi->m_aidInfos[me].unk1D8;
        for (u8 aid = 0; aid < 4; ++aid) {
            bool sent;
            void* out;
            if (!(g_NtAIDBitmap & (1 << aid))) {
                sent = false;
            } else {
                bool ok = refSendCmd(aid, &out, 56, NULL, 18);
                if (!ok) {
                    sent = ok;
                } else {
                    memcpy(out, data, 56);
                    __typeof__(unk44[0])* q = &unk44[aid];
                    s32& write = q->unk18;
                    void* packet = 3 - (q->unk18 + 4 - q->unk14) % 4 < 1 ? NULL : q->unk1C[q->unk18];
                    if (!packet) {
                        sent = false;
                    } else {
                        q->unk18 = (write + 1) % 4;
                        sent = true;
                    }
                }
            }
            if (sent)
                netReport("\226\274\221O\202\360AID%d\202\311\221\227\202\350\202\334\202\265\202\275\201B\012", aid);
        }
    }

    if (unk3EBits.unk3E_b3 && isSendQueueEmpty()) {
        unk3EBits.unk3E_b3 = 0;
        const void* data = &g_muWifiInterfaceTask->unk1000[0];
        for (u8 aid = 0; aid < 4; ++aid) {
            if (aid == lbl_8059E742)
                continue;
            bool sent;
            void* out;
            if (!(g_NtAIDBitmap & (1 << aid))) {
                sent = false;
            } else {
                bool ok = refSendCmd(aid, &out, 36, NULL, 21);
                if (!ok) {
                    sent = ok;
                } else {
                    memcpy(out, data, 36);
                    __typeof__(unk44[0])* q = &unk44[aid];
                    s32& write = q->unk18;
                    void* packet = 3 - (q->unk18 + 4 - q->unk14) % 4 < 1 ? NULL : q->unk1C[q->unk18];
                    if (!packet) {
                        sent = false;
                    } else {
                        q->unk18 = (write + 1) % 4;
                        sent = true;
                    }
                }
            }
            if (sent)
                netReport("\203\213\201[\203\213\220\335\222\350\216\322\202\252\203\213\201[\203\213\202\360AID%d\202\311\221\227\202\350\202\334\202\265\202\275\201B\012", aid);
        }
    }

    if (unk3EBits.unk3E_b2 && isSendQueueEmpty()) {
        unk3EBits.unk3E_b2 = 0;
        const void* data = &g_muWifiInterfaceTask->unk1000[1];
        for (u8 aid = 0; aid < 4; ++aid) {
            if (aid == lbl_8059E742)
                continue;
            bool sent;
            void* out;
            if (!(g_NtAIDBitmap & (1 << aid))) {
                sent = false;
            } else {
                bool ok = refSendCmd(aid, &out, 36, NULL, 22);
                if (!ok) {
                    sent = ok;
                } else {
                    memcpy(out, data, 36);
                    __typeof__(unk44[0])* q = &unk44[aid];
                    s32& write = q->unk18;
                    void* packet = 3 - (q->unk18 + 4 - q->unk14) % 4 < 1 ? NULL : q->unk1C[q->unk18];
                    if (!packet) {
                        sent = false;
                    } else {
                        q->unk18 = (write + 1) % 4;
                        sent = true;
                    }
                }
            }
            if (sent)
                netReport("\220e\202\252\203\213\201[\203\213\202\360AID%d\202\311\224z\225z\202\265\202\334\202\265\202\275\201B\012", aid);
        }
    }

    if (unk3EBits.unk3E_b6 && isSendQueueEmpty()) {
        unk3EBits.unk3E_b6 = 0;
        const void* data = ntFriendInfo::getInstance()->unk0->unk450;
        for (u8 aid = 0; aid < 4; ++aid) {
            if (aid == lbl_8059E742)
                continue;
            bool sent;
            void* out;
            if (!(g_NtAIDBitmap & (1 << aid))) {
                sent = false;
            } else {
                bool ok = refSendCmd(aid, &out, 160, NULL, 19);
                if (!ok) {
                    sent = ok;
                } else {
                    memcpy(out, data, 160);
                    __typeof__(unk44[0])* q = &unk44[aid];
                    s32& write = q->unk18;
                    void* packet = 3 - (q->unk18 + 4 - q->unk14) % 4 < 1 ? NULL : q->unk1C[q->unk18];
                    if (!packet) {
                        sent = false;
                    } else {
                        q->unk18 = (write + 1) % 4;
                        sent = true;
                    }
                }
            }
            if (sent)
                netReport("\203V\203\207\201[\203g\203\201\203b\203Z\201[\203W\202\360AID%d\202\311\221\227\202\350\202\334\202\265\202\275\201B\012", aid);
        }
    }

    if (unk3EBits.unk3E_b7) {
        // MATCH-ONLY: the queue check produces a boolean on both exits before testing it.
        bool full;
        __typeof__(unk44[0])* q = lbl_805A03A8->unk44;
        u8 aid;
        u8 mine = lbl_8059E742;
        u32 bitmap = g_NtAIDBitmap;
        for (aid = 0; aid < 4; ++aid, ++q) {
            if (aid != mine && (bitmap & (1 << aid)) && 3 - (q->unk18 + 4 - q->unk14) % 4 < 1) {
                full = true;
                goto checked;
            }
        }
        full = false;
    checked:
        if (!full) {
            i = 0;
            dest = lbl_805A0410;
            for (; i < lbl_805A0414; ++dest, ++i) {
                u8 aid = *dest;
                void* out;
                if (aid != lbl_8059E742 && (g_NtAIDBitmap & (1 << aid)) && refSendCmd(aid, &out, 0, NULL, 15)) {
                    __typeof__(unk44[0])* q = &unk44[aid];
                    int end = q->unk18;
                    s32& write = q->unk18;
                    void* packet = 3 - (end + 4 - q->unk14) % 4 < 1 ? NULL : q->unk1C[end];
                    if (packet)
                        q->unk18 = (write + 1) % 4;
                }
            }
            unk3EBits.unk3E_b7 = 0;
        }
    }
    if (unk34) {
        unk34 = 0;
        unk1C |= unk38;
        unk1C &= ~(1 << lbl_8059E742);
        unk18 = 1;
        unk30 = OSGetTick();
    }
    if (unk18)
        broadcastTask();
    for (u8 aid = 0; aid < 4; aid++) {
        if ((g_NtAIDBitmap & (1 << aid)) && aid != lbl_8059E742)
            taskSend(aid);
    }
}

void NtTr::broadcastMyShortComment() {
    unk3EBits.unk3E_b6 = 1;
}

void NtTr::broadcastMyName() {
    unk3EBits.unk3E_b5 = 1;
}

bool NtTr::ntTrRecvQue::stock(u8 aid, u8 type, const void* command, u32 size) {
    if (size > 0x384) {
        netReport(lbl_8045EEA4, size);
        return false;
    }
    __typeof__(unk10[0])* packet = static_cast<__typeof__(unk10[0])*>(unk8);
    unk8 = packet->unk4;
    if (!packet) {
        netReport(lbl_8045EED0, aid);
        return false;
    }
    packet->unk8Data = aid;
    packet->unk9 = type;
    memcpy(packet->unkA, command, size);
    if (unk0)
        static_cast<__typeof__(unk10[0])*>(unk0)->unk0 = packet;
    packet->unk4 = unk0;
    packet->unk0 = 0;
    unk0 = packet;
    if (!unk4)
        unk4 = packet;
    return true;
}

void NtTr::defineBroadcastArea(void* area, u32 size0, u32 size1, u32 size2) {
    unk20 = static_cast<u8*>(area);
    unk24 = size0;
    unk28 = size1;
    unk2C = size2;
}

// TODO: clean up, give variables real names
extern "C" void fn_80143C44(void) {}

extern "C" const float lbl_805A2B50;

void NtTr::resetAllAID() {
    float value = lbl_805A2B50;
    unsigned int i = 0;
    do {
        __typeof__(unk44[0])* entry = &unk44[(unsigned char)i];
        entry->unk0 = 0;
        entry->unk1 = 0;
        entry->unk2 = 0;
        entry->unk4 = value;
        entry->unk8 = 0;
        entry->unk10 = 0;
        entry->unk18 = 0;
        entry->unk14 = 0;
        memset(entry->unk1C, 0, 0xe30);
        ++i;
    } while (i < 4u);

    __typeof__(unk3984.unk10[0])* first = unk3984.unk10;
    unk3984.unk4 = 0;
    unk3984.unk0 = 0;
    unk3984.unk8 = first;
    unk3984.unk10[0].unk4 = first + 1;
    unk3984.unk10[1].unk4 = first + 2;
    unk3984.unk10[2].unk4 = first + 3;
    unk3984.unk10[3].unk4 = 0;
    unk18 = 0;
    unk34 = 0;
    unk1C = 0;
    unk3E.b = 0;
    unk3E.d = 0;
    unk3E.a = 0;
    unk3E.e = 0;
}

void NtTr::create() {
    float value = lbl_805A2B50;
    __typeof__(unk44[0])* p = unk44;
    unsigned int i = 0;

    do {
        p->unk18 = 0;
        p->unk14 = 0;
        memset(p->unk1C, 0, 0xe30);
        p->unk0 = 0;
        p->unk1 = 0;
        p->unk2 = 0;
        p->unk4 = value;
        p->unk8 = 0;
        p->unk10 = 0;
        p->unk18 = 0;
        p->unk14 = 0;
        memset(p->unk1C, 0, 0xe30);
        ++i;
        ++p;
    } while (i < 4);

    __typeof__(unk3984.unk10[0])* first = unk3984.unk10;
    unk3984.unk4 = 0;
    unk3984.unk0 = 0;
    unk3984.unk8 = first;
    unk3984.unk10[0].unk4 = first + 1;
    unk3984.unk10[1].unk4 = first + 2;
    unk3984.unk10[2].unk4 = first + 3;
    unk3984.unk10[3].unk4 = 0;
    init(false);
}

namespace jj_8014615C {
extern "C" void netReport__FPCce(const char*, ...);
extern "C" void *memcpy(void *, const void *, unsigned long);
extern "C" char lbl_8045E7E8[];

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
extern "C" int fn_8014615C(char *base, int idx, const char *data, int len) {
    char *s = base + idx * 0x18;
    char *msg = lbl_8045E7E8;
    unsigned int size;
    unsigned int write;

    if (*(int *)(s + 0x4810) != 1) {
        netReport__FPCce(msg + 0x878);
        return 0;
    }

    unsigned int buf = *(unsigned int *)(s + 0x4820);
    if (buf != 0) {
        netReport__FPCce(msg + 0x8A8);
        return 0;
    }

    write = *(unsigned int *)(s + 0x481C);
    size = *(unsigned int *)(s + 0x4814);

    if ((int)(size - write) < len) {
        netReport__FPCce(msg + 0x8D0, idx, size, write + len);
        *(s + 0x480C) = 0;
        *(int *)(s + 0x4810) = 0;
        return 0;
    }

    memcpy((void *)(buf + write), data + 0x20, len);
    *(unsigned int *)(s + 0x481C) += len;

    if ((int)*(unsigned int *)(s + 0x4814) == (int)*(unsigned int *)(s + 0x481C)) {
        *(s + 0x480C) = 0;
        *(int *)(s + 0x4810) = 0;
        netReport__FPCce(msg + 0x918, idx, *(unsigned int *)(s + 0x481C));
    }
    return 1;
}
}

namespace jj_80145B98 {

extern "C" void netReport__FPCce(const char*, ...);
extern "C" void* getSafeParentAIDInfo__19muWifiInterfaceTaskFv(void* arg0);
extern "C" unsigned char lbl_8059E742;
extern "C" unsigned char lbl_8059E745;
extern "C" char lbl_8045EE64[];

struct NtRecv {
    char pad0[0x18];
    int state;
    unsigned int mask;
    void* buf;
    char pad24[0xC];
    unsigned int tick;
};

struct WifiEntry {
    char pad0[0xE8];
    unsigned char flag : 1;
    unsigned char rest : 7;
};

// TODO: clean up, give variables real names
extern "C" int fn_80145B98(NtRecv* self, unsigned int arg1) {
    unsigned char idx;
    unsigned char other;
    unsigned int flag;
    unsigned int task;
    unsigned int i;

    if (self->buf == 0) {
        netReport__FPCce(lbl_8045EE64);
        return 0;
    }
    if (arg1 == 0xFF) {
        return 0;
    }
    idx = lbl_8059E742;
    if (idx >= 4) {
        return 0;
    }
    other = lbl_8059E745;
    flag = 0;
    task = (unsigned int)g_muWifiInterfaceTask;
    if (idx == other && idx != 0xFF) {
        flag = 1;
    }
    ((WifiEntry*)(task + idx * 0x218))->flag = flag;
    if (arg1 == 0xFE) {
        self->mask |= g_NtAIDBitmap;
    } else if (arg1 == 0xFD) {
        i = 0;
        do {
            int valid;
            if ((unsigned char)i >= 4) {
                valid = 0;
            } else {
                valid = !(((unsigned char*)getSafeParentAIDInfo__19muWifiInterfaceTaskFv((void*)task))[(unsigned char)i + 0x68] - 1);
            }
            if (valid) {
                self->mask |= (1u << (unsigned char)i);
            }
            i++;
        } while (i < 4);
    } else {
        self->mask |= g_NtAIDBitmap & (1 << arg1);
    }
    self->mask &= ~(1 << lbl_8059E742);
    self->state = 1;
    self->tick = OSGetTick();
    return 1;
}
}

// NtTr::openAID. Keep its current symbol until nt_match.cpp can call the member directly.
extern "C" void fn_80143D80(NtTr* self, u8 idx) {
    unsigned char* entry = NULL;
    __typeof__(self->unk44[0])* e = &self->unk44[idx];
    void* out1;
    void* out2;
    int mask;
    s32& write = e->unk18;

    e->unk0 = 0;
    e->unk1 = 0;
    e->unk2 = 0;
    e->unk4 = lbl_805A2B50;
    e->unk8 = 0;
    e->unk10 = 0;
    e->unk18 = 0;
    e->unk14 = e->unk18;
    memset(e->unk1C, 0, sizeof(e->unk1C));

    mask = 1;
    e->unk0 = mask;
    e->unk10 = (unsigned short)(OSGetTick() % 10000);
    mask <<= idx;

    if (g_NtAIDBitmap & mask) {
        if (self->refSendCmd(idx, &out1, 0, 0, 6) != 0) {
            if (3 - ((e->unk18 + 4 - e->unk14) % 4) < 1) {
                entry = NULL;
            } else {
                entry = e->unk1C[e->unk18];
            }
            if (entry != NULL) {
                e->unk18 = (write + 1) % 4;
            }
        }
    }

    if (g_NtAIDBitmap & mask) {
        if (self->refSendCmd(idx, &out2, 0, 0, 6) != 0) {
            unsigned char* p;
            if (3 - ((e->unk18 + 4 - e->unk14) % 4) < 1) {
                p = NULL;
            } else {
                p = e->unk1C[e->unk18];
            }
            if (p != NULL) {
                e->unk18 = (1 + write) % 4;
            }
        }
    }

    lbl_805A0434->watchResetNodeMissMatch();
    g_muWifiInterfaceTask->clearShortComment(idx);
}


namespace jj_801454A4 {
typedef unsigned char u8;
typedef int s32;

extern "C" {
void OSLockMutex(void*);
void OSUnlockMutex(void*);
void netReport__FPCce(const char*, ...);
void netMinReport__FPCce(const char*, ...);
void fn_800D0E58(void*, u8, int, int);
u8 getParentAID__7NetworkFv();
int isParent__6NtBaseFv();
void fn_800D1314(void*, u8);
void fn_800D55E8(void*);
void disconnectAll__7NetworkFb(void*, int);
extern "C" char* lbl_805A03A8;
extern "C" char* lbl_805A0434;
extern "C" char* g_muWifiInterfaceTask;
extern "C" char lbl_8045E7E8[];
extern "C" unsigned char lbl_8049EC48[];
extern "C" u8 lbl_8059E744;
extern "C" u8 lbl_8059E745;
extern "C" char g_Network[];
}

struct TopBit { u8 f : 1; u8 rest : 7; };
struct Bit4 { u8 hi : 3; u8 f : 1; u8 lo : 4; };
struct StateWord { int st : 8; int rest : 24; };

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
extern "C" void fn_801454A4(u8 arg0, int arg1, int arg2) {
    char* base = lbl_8045E7E8;
    (lbl_805A03A8 + arg0 * 0xE50)[0x46] = 1;
    int len = arg2 - 0x10;
    int data = arg1 + 0x10;
    int expected = *(int*)(lbl_805A03A8 + 0x28);
    if (len != expected) {
        netReport__FPCce(base + 0x3D8, arg0, expected, len);
        netMinReport__FPCce(base + 0x414, arg0, expected, arg2 - 0x10);
        return;
    }
    expected = (int)g_muWifiInterfaceTask;
    OSLockMutex(lbl_8049EC48);
    fn_800D0E58((void*)expected, arg0, data, arg2 - 0x10);
    OSUnlockMutex(lbl_8049EC48);
    char* task = g_muWifiInterfaceTask;
    if (lbl_8059E745 != lbl_8059E744) {
        lbl_8059E745 = lbl_8059E744;
        netReport__FPCce(base + 0x43C, lbl_8059E744);
    }
    lbl_805A0434[0x33CE] = 1;
    char* e = task + arg0 * 0x218;
    if (((TopBit*)(e + 0x280))->f) return;
    ((TopBit*)(e + 0x280))->f = 1;
    if (((TopBit*)(task + 0xFC9))->f && *(long long*)(e + 0x248) == 0) {
        netReport__FPCce(base + 0x478);
    }
    if (arg0 == getParentAID__7NetworkFv()) {
        netReport__FPCce(base + 0x49C);
        task[0xFD3] = arg0;
        u8 j = getParentAID__7NetworkFv();
        char* q;
        if (j == 0xFF) {
            q = 0;
        } else {
            q = task + j * 0x218 + 0x70;
        }
        int flag;
        if (q != 0) {
            flag = ((Bit4*)(q + 0x78))->f;
        } else {
            flag = 1;
        }
        if (flag != 0) {
            netReport__FPCce(base + 0x4C4);
            netMinReport__FPCce(base + 0x510);
            if (((TopBit*)(task + 0xFC9))->f) {
                if (((StateWord*)(task + 0xFCC))->st < 4) {
                    ((StateWord*)(task + 0xFCC))->st = 5;
                }
            } else {
                disconnectAll__7NetworkFb(g_Network, 1);
            }
            return;
        }
    } else {
        if (isParent__6NtBaseFv() != 0) {
            netReport__FPCce(base + 0x52C);
            fn_800D1314(task, arg0);
        } else {
            netReport__FPCce(base + 0x554);
        }
    }
    if ((u8)lbl_805A0434[0x33F6] == 1) {
        netReport__FPCce(base + 0x574);
        return;
    }
    if (((TopBit*)(task + 0xFC9))->f) {
        fn_800D55E8(task);
    }
}
}

extern char lbl_8045EE80[];

void NtTr::broadcastTask() {
    switch (unk18) {
    case 1: {
        if (!isSendQueueEmpty())
            return;
        unk1C &= g_NtAIDBitmap;
        if (unk1C == 0) {
            unk18 = 0;
            return;
        }
        u8* src = unk20 + lbl_8059E742 * unk24;
        for (u8 i = 0; i < 4; i++) {
            if ((g_NtAIDBitmap & (1 << i)) && (unk1C & (1 << i))) {
                void* out;
                bool sent;
                int size = unk28;
                if (!(g_NtAIDBitmap & (1 << i))) {
                    sent = false;
                } else {
                    bool ok = refSendCmd(i, &out, size, NULL, 14);
                    if (!ok) {
                        sent = ok;
                    } else {
                        if (size != 0)
                            memcpy(out, src, size);
                        __typeof__(unk44[0])* q = &unk44[i];
                        s32& write = q->unk18;
                        void* packet = 3 - (q->unk18 + 4 - q->unk14) % 4 < 1 ? NULL : q->unk1C[q->unk18];
                        if (!packet) {
                            sent = false;
                        } else {
                            q->unk18 = (write + 1) % 4;
                            sent = true;
                        }
                    }
                }
                if (sent)
                    netReport(lbl_8045EE80, i);
            }
        }
        unk1C = 0;
        unk18 = 2;
        break;
    }
    case 2:
        if (isSendQueueEmpty())
            unk18 = 0;
        break;
    }
}

extern "C" int lbl_805A03E8;

// HYPOTHESIS: whether the transport is idle (nothing queued for any other console, no pending broadcast or request);
// always true while lbl_805A03E8 is set. Called as fn_8014592C(lbl_805A03A8) by muWifiInterfaceTask.
extern "C" bool fn_8014592C(NtTr* self) {
    if (lbl_805A03E8 != 0) {
        return true;
    }
    if (!NtTr::isSendQueueEmpty()) {
        return false;
    }
    if (self->unk18 != 0) {
        return false;
    }
    if (self->unk34 != 0) {
        return false;
    }
    if (self->unk1C != 0) {
        return false;
    }
    if (self->unk3EBits.unk3E_b5) {
        return false;
    }
    if (self->unk3EBits.unk3E_b3) {
        return false;
    }
    if (self->unk3EBits.unk3E_b2) {
        return false;
    }
    if (self->unk3EBits.unk3E_b6) {
        return false;
    }
    return !self->unk3EBits.unk3E_b7;
}

extern char lbl_8045E7E8[];

void NtTr::handleRecvName(u8 aid, const void* packet, u32 size) {
    const char* const& messages = lbl_8045E7E8;
    netReport(messages + 0x5AC, aid);
    u32 payload = size - 0x10;
    if (payload != 0x38) {
        netReport(messages + 0x5D0, 0x38, payload);
        return;
    }
    muWifiInterfaceTask* task = g_muWifiInterfaceTask;
    muWifiAIDInfo& info = task->m_aidInfos[aid];
    bool first = info.unk1D8Id == 0;
    memcpy(info.unk1D8, (const u8*)packet + 0x10, 0x38);
    if (info.unk1D8Id == 0)
        netReport(messages + 0x5F8);
    lbl_805A0434->searchFriendID(aid);
    int index = task->getFriendAIDIndexAID(aid);
    task->setFriendFlag(aid, index >= 0);
    if (index >= 0)
        netReport(messages + 0x618, aid, index);
    if (((task->unkFC9 >> 7) & 1) && first)
        task->sendInitialAIDInfo(aid);
}

extern u8 lbl_8059E741;
extern u8 lbl_8059E745;
extern "C" void fn_800CA7E8(muWifiInterfaceTask*, const void*);
extern "C" void fn_800CA988(muWifiInterfaceTask*, const void*);

bool NtTr::handleTrSystemCmd(u8 aid, const void* packet, u32 size) {
    const char* const& messages = lbl_8045E7E8;
    const u8* data = (const u8*)packet;
    u8 type = data[4];
    switch (type) {
    case 15:
        netReport(messages + 0x190, aid);
        lbl_805A03A8->unk34 = 1;
        lbl_805A03A8->unk38 |= 1 << aid;
        break;
    case 14:
        if (lbl_8059E741 > 2)
            netReport(messages + 0x1BC, aid);
        jj_801454A4::fn_801454A4(aid, (int)packet, size);
        break;
    case 16:
        g_muWifiInterfaceTask->resetLimitTime(0);
        break;
    case 18:
        handleRecvName(aid, packet, size);
        break;
    case 19: {
        netReport(messages + 0x1E0, aid);
        if (size - 0x10 != 0xA0) {
            netReport(messages + 0x210, 0xA0, size - 0x10);
            break;
        }
        int offset;
        int i = 0;
        offset = 0;
        for (; i < 4; ++i, offset += 0x28) {
            wchar_t comment[20];
            memcpy(comment, data + 0x10 + offset, sizeof(comment));
            g_muWifiInterfaceTask->putShortComment(aid, i, comment);
        }
        break;
    }
    case 21: {
        muWifiInterfaceTask* task = g_muWifiInterfaceTask;
        netReport(messages + 0x248, aid);
        if (aid != task->getRuleMasterAID()) {
            netReport(messages + 0x278, task->getRuleMasterAID(), aid);
            NtMatching::setErrorStatus(13);
            break;
        }
        if (size - 0x10 != 0x24) {
            netReport(messages + 0x2B0, 0x24, size - 0x10);
            NtMatching::setErrorStatus(13);
            break;
        }
        fn_800CA7E8(task, data + 0x10);
        break;
    }
    case 22: {
        muWifiInterfaceTask* task = g_muWifiInterfaceTask;
        netReport(messages + 0x2D8, aid);
        if (lbl_8059E745 != aid) {
            netReport(messages + 0x2FC, lbl_8059E745, aid);
            NtMatching::setErrorStatus(13);
            break;
        }
        if (size - 0x10 != 0x24) {
            netReport(messages + 0x2B0, 0x24, size - 0x10);
            NtMatching::setErrorStatus(13);
            break;
        }
        fn_800CA988(task, data + 0x10);
        break;
    }
    case 24: {
        NtTr* transport = lbl_805A03A8;
        __typeof__(transport->unk480C[0])* status = &transport->unk480C[aid];
        status->unk0 = 0;
        status->unk8 = 0;
        status->unk10 = 0;
        status->unk14 = 0;
        status->unk4 = 2;
        status->unkC = 0;
        netReport(messages + 0x328, aid, 0, 0);
        transport->unk4808 |= 1 << aid;
        break;
    }
    case 25:
        jj_8014615C::fn_8014615C((char*)lbl_805A03A8, aid, (const char*)packet, size);
        break;
    case 7:
    case 8:
    case 9:
    case 10:
    case 29:
    case 30:
        break;
    default:
        if (type >= 28 && type < 31)
            break;
        netReport(messages + 0x354, type);
        return false;
    }
    return true;
}

void netMinReport(const char*, ...);

void NtTr::taskSend(u8 aid) {
    const char* messages = lbl_8045E7E8;
    __typeof__(unk44[0])* queue = &unk44[aid];
    u32 now = OSGetTick();
    for (;;) {
        __typeof__(queue->unk1CData[0])* packet;
        s32 read;
        s32 write = queue->unk18;
        read = queue->unk14;
        if (read == write)
            packet = NULL;
        else
            packet = &queue->unk1CData[read];
        if (!packet) {
            // NtSend's private start and end indices at 0x38 and 0x3C.
            const s32* indices = (const s32*)g_NtSend + 0x38 / sizeof(s32);
            u32 empty = (u32)__cntlzw(indices[1] - indices[0]) >> 5;
            if (empty && g_muWifiInterfaceTask->needKeepAlive() &&
                now - queue->unkE4C >= (OS_BUS_CLOCK_SPEED / 4 / 1000) * 5000)
                jj_80145B98::fn_80145B98((jj_80145B98::NtRecv*)this, aid);
            return;
        }
        if ((s32)packet->unk0 == 3) {
            // BYTES: the dequeue path reloads the index after testing the packet state.
            if (read != write)
                queue->unk14 = (*(s32*)&queue->unk14 + 1) % 4;
            continue;
        }
        u8* data = &packet->unk6;
        if ((s32)packet->unk0 == 1) {
            packet->unk0 = 2;
            queue->unk1 = 0;
            *(u32*)(data + 0xC) = now;
            queue->unkC = now;
            queue->unkE4C = now;
            g_NtSend->pushback(aid, data, *(u16*)(data + 6));
            return;
        }
        u32 last = *(u32*)(data + 0xC);
        u32 elapsed = OSGetTick() - last;
        if (elapsed < (OS_BUS_CLOCK_SPEED / 4 / 1000) * 80)
            return;
        if (now - queue->unkC > (OS_BUS_CLOCK_SPEED / 4) * 120) {
            netReport(messages + 0x98, aid, 120);
            netReport(messages + 0xC0, 120, aid);
            netMinReport(messages + 0xEC, aid);
            NtMatching::setErrorStatus(9);
            return;
        }
        // The original sign-extends the retry count before comparing it against 255.
        if ((s8)queue->unk1 < 255)
            ++queue->unk1;
        *(u32*)(data + 0xC) = now;
        queue->unkE4C = now;
        g_NtSend->pushback(aid, data, *(u16*)(data + 6));
        return;
    }
}

extern "C" void fn_8013FB0C(void);
extern "C" void report__8NtReportFPCce(const char* fmt, ...);
extern "C" bool stock__Q24NtTr11ntTrRecvQueFUcUcPCvUl(void* self, u8 aid, u8 type, const void* command, u32 size, u16 sequence);

struct ntTrCmdHeader {
    u8 m_magic;
    u8 m_unk1;
    u8 _2[2];
    u8 m_type;
    u8 _5;
    u16 m_size;
    u16 m_sequence;
    u8 _A[2];
    u32 m_time;
};

static inline void ntTrReply(u8 aid, const u8* buffer, u8 type) {
    u8 packet[sizeof(ntTrCmdHeader)];
    ntTrCmdHeader* header = (ntTrCmdHeader*)packet;
    header->m_magic = 9;
    header->m_unk1 = 247;
    header->m_size = sizeof(packet);
    header->m_type = type;
    header->m_sequence = *(const u16*)(buffer + 8);
    header->m_time = *(const u32*)(buffer + 12);
    g_NtSend->pushback(aid, packet, sizeof(packet));
}

typedef void (*ntTrRecvCallback)(u8 aid, const void* data, s32 size, u16 sequence);

extern "C" void decodeCmd__4NtTrFUcPUcl(u8 aid, u8* buffer, s32 size) {
    const char* messages = lbl_8045E7E8;
    if (buffer[0] == 9) {
        if (aid >= 4) {
            netReport(messages + 0x108, aid);
            return;
        }
        __typeof__(lbl_805A03A8->unk44[0])* queue = &lbl_805A03A8->unk44[aid];
        if (queue->unk0 == 0) {
            netReport(messages + 0x118, aid);
            return;
        }
        u8 type = buffer[4];
        switch (type) {
        case 1:
            queue->unk8 = *(u16*)(buffer + 8);
            ntTrReply(aid, buffer, 2);
            lbl_805A03A8->init(true);
            fn_8013FB0C();
            break;
        case 2:
        case 3: {
            __typeof__(queue->unk1CData[0])* packet = queue->unk14 == queue->unk18 ? NULL : &queue->unk1CData[queue->unk14];
            if (packet && *(u16*)(buffer + 8) == *(u16*)((u8*)packet + 14)) {
                if (type == 2)
                    *(s32*)&packet->unk0 = 3;
                else
                    *(s32*)&packet->unk0 = 4;
                float elapsed = (u32)(OSGetTick() - *(u32*)(buffer + 12));
                if (0.0f == queue->unk4)
                    queue->unk4 = elapsed;
                else
                    queue->unk4 = 0.9f * queue->unk4 + 0.1f * elapsed;
            }
            break;
        }
        default:
            if (type == 6) {
                queue->unk8 = *(u16*)(buffer + 8);
                netReport(messages + 0x130, aid, *(u16*)(buffer + 8));
            }
            if ((s16)(*(u16*)(buffer + 8) - queue->unk8) <= 0) {
                ntTrReply(aid, buffer, 2);
                return;
            }
            if (lbl_805A03A8->unk3984.unk8 == 0) {
                ntTrReply(aid, buffer, 3);
                return;
            }
            ntTrReply(aid, buffer, 2);
            queue->unk8 = *(u16*)(buffer + 8);
            netReport(messages + 0x14C, aid, buffer[4], *(u16*)(buffer + 8));
            if (lbl_805A03E8 != 0) {
                return;
            }
            if (buffer[4] < 28) {
                NtTr::handleTrSystemCmd(aid, buffer, size);
            } else if (buffer[4] == 28) {
                ntTrRecvCallback callback = *(ntTrRecvCallback*)((u8*)lbl_805A03A8 + 0x14);
                if (callback) {
                    callback(aid, buffer + 16, size, *(u16*)(buffer + 8));
                } else {
                    report__8NtReportFPCce(messages + 0x16C, buffer[0]);
                }
            } else if (buffer[4] > 28) {
                stock__Q24NtTr11ntTrRecvQueFUcUcPCvUl(&lbl_805A03A8->unk3984, aid, buffer[4], buffer, (u16)size,
                                                      *(u16*)(buffer + 8));
            }
            break;
        }
    }
}
