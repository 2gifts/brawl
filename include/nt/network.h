#pragma once
// Local BrawlHeaders shadow: input-product, stop and exit callbacks, local packet size API and
// the AID/user-id accessors used by the online menu task.

#include <StaticAssert.h>
#include <nt/d_net_connect.h>
#include <nt/etc/nt_etc_dwc.h>
#include <nt/nt_report.h>
#include <DWC.h>
#include <NHTTP.h>
#include <types.h>

struct NetworkUserData;

class NtMatching;

// HYPOTHESIS: the sync ring owns this NtBuffer extension at offset 0x22C.
struct NtBufferWork : NtBuffer {
    s32 m_ringCapacity;
    s32 m_ringStride;
    s32 m_ringRead;
    s32 m_ringWrite;

    ~NtBufferWork() {
        if (!unkC && m_buf)
            gfHeapManager::free(m_buf);
        m_buf = nullptr;
        m_size = 0;
        unk8 = 0;
        m_ringCapacity = 0;
        m_ringStride = 0;
        m_ringRead = 0;
        m_ringWrite = 0;
    }
};
static_assert(sizeof(NtBufferWork) == 0x24, "Class is the wrong size!");

// HYPOTHESIS: this derived buffer owns the OSMutex initialized at offset 0x17C.
struct NtBufferMutex : NtBuffer {
    OSMutex m_mutex;
};

class NtShared {
public:
    ~NtShared();
    typedef void (*ntPutProductDataCallback_t)(void**, u32*);
    static void ntSetPutProductDataCallback(ntPutProductDataCallback_t cb);
    static void ntDecodeCmd(u8 aid, u8* buffer, int size);
    typedef void (*ntConsumedDataCallback_t)(const u16*);
    static void ntSetConsumedDataCallback(ntConsumedDataCallback_t cb) {
        NtConsumedDataCallback = cb;
    }
    // HYPOTHESIS: the parameter lists come from the nt_sync call sites of the stored pointers;
    // the storage names follow NtConsumedDataCallback.
    typedef void (*ntStopCallback_t)(u16, u8);
    // HYPOTHESIS: the original calls the setters out of line.
    static void ntSetStopCallback(ntStopCallback_t cb) __attribute__((never_inline));
    typedef void (*ntExitCallback_t)(u8, u16, u8);
    static void ntSetExitCallback(ntExitCallback_t cb) __attribute__((never_inline));
    // HYPOTHESIS: the parameter lists come from the register use in st_operator_network.
    static void ntStartSync(NetworkUserData* data);
    static bool ntRequestStop(NetworkUserData* data, u8 arg);
    static bool ntRequestExit(NetworkUserData* data, u8 arg);
    void ntCalcSRTT();
    // HYPOTHESIS: false starts a fresh request; true reuses the current tail.
    int ntCmdRequestSync(bool reuseTail);
#ifdef NT_SHARED_SYNC_LAYOUT
    struct SyncRequestNode {
        s32 m_command;
        SyncRequestNode* m_next;
        SyncRequestNode* m_previous;
        u8 m_active;
        u8 m_priority;
        u16 m_sequence;
        u32 m_unk10;
        struct PlayerRequest {
            u8 m_mask;
            u8 m_priority;
            char _pad2[2];
            u32 m_data;
            u8 m_state;
            u8 m_result;
            u16 m_unkA;
            u32 m_unkC;
            u32 m_unk10;
            char _pad14[4];
        };
        PlayerRequest m_players[4];
        char _pad74[4];
    };
    static_assert(sizeof(SyncRequestNode) == 0x78, "Class is the wrong size!");
    bool ntDeleteSession(SyncRequestNode* request);
    union SyncCommandFlags {
        u8 m_byte;
        struct Bits {
            u8 m_flags : 6;
            u8 m_low : 2;
        } m_bits;
    };
    struct SyncCommandPacket {
        u8 m_byte0;
        u8 m_byte1;
        SyncCommandFlags m_byte2;
        u8 m_byte3;
        u8 m_bytes4To19[0x10];
        f32 m_unk14;
    };
    static_assert(sizeof(SyncCommandPacket) == 0x18, "Class is the wrong size!");

    // HYPOTHESIS: these are the owned NtBuffer members torn down by the nt_sync destructor.
    void* m_vtable;
    s32 m_unk4;
    char _pad8[0xA];
    u8 m_unk12;
    u8 m_unk13;
    u8 m_requestCount;
    u8 m_unk15;
    u8 m_unk16;
    char _pad17;
    f32 m_unk18;
    f32 m_unk1C;
    SyncRequestNode* m_nodeStorage;
    char _pad24[0x14];
    NtBuffer m_unk38;
    char _pad4C[0xC];
    NtBuffer m_unk58[4];
    s32 m_status;
    u8 m_unkAC;
    char _padAD[3];
    // HYPOTHESIS: per-player sync state, four entries of 0x20 bytes starting at 0xB0.
    struct SyncPeer {
        s8 m_active;
        u8 m_value;
        char _pad2[6];
        f32 m_roundTripTime;
        char _padC[0x14];
    };
    SyncPeer m_peers[4];
    s32 m_unk130;
    s32 m_unk134;
    s32 m_unk138;
    s32 m_unk13C;
    u16 m_unk140;
    u16 m_syncSequence;
    u16 m_unk144;
    u16 m_unk146;
    u16 m_unk148;
    char _pad14A[6];
    NtBuffer m_unk150;
    char _pad164[4];
    NtBufferMutex m_unk168;
    char _pad194[0x20];
    // HYPOTHESIS: smoothed round-trip time in ticks (fn_80140C84) and its last change.
    u32 m_unk1B4;
    s32 m_unk1B8;
    char _pad1BC[0x1C];
    // HYPOTHESIS: packed state word at 0x1D8.
    union {
        struct {
            u32 m_closeWaitFlag : 1;
            s32 m_state : 8;
            u32 m_rest : 23;
        };
        struct {
            u8 _pad1D8[2];
            u8 m_closeWait;
            u8 _pad1DB;
        };
    };
    s32 m_closeWaitFrames;
    s32 m_unk1E0;
    void ntSetCloseWait(u16 unused, u8 closeWait);
    // HYPOTHESIS: control packet header, two type bits over six payload bits.
    struct SyncPacket {
        u8 m_type : 2;
        u8 m_low6 : 6;
        u8 m_byte1;
        u8 m_byte2;
    };
    // HYPOTHESIS: bookkeeping record the control signal fills in for the caller.
    struct SyncInfo {
        char _pad0[4];
        u32 m_type;
        char _pad8[2];
        u16 m_value;
        u32 m_tick1;
        u32 m_tick2;
    };
    // HYPOTHESIS: u16 and the pending load-sync ring buffer at 0x22C.
    u16 m_unk1E4;
    char _pad1E6[0x1F4 - 0x1E6];
    f32 m_unk1F4;
    f32 m_unk1F8;
    f32 m_unk1FC;
    f32 m_unk200;
    f32 m_unk204;
    f32 m_unk208;
    f32 m_unk20C;
    f32 m_unk210;
    f32 m_unk214;
    f32 m_unk218;
    f32 m_unk21C;
    f32 m_unk220;
    f32 m_unk224;
    f32 m_unk228;
    NtBufferWork m_ringBuffer;
    // HYPOTHESIS: a pending gfFileIOManager sync: the consoles that reported it (one bit per AID), its round and id
    // (fn_80142CB8 releases it through gfFileIOManager::syncCallback once every active console has reported).
    struct FileSyncEntry {
        u8 m_mask;
        u8 m_round;
        u16 m_id;
        u32 m_unk4;
    };
    FileSyncEntry m_fileSyncs[0x40];
    SyncRequestNode* m_head;
    SyncRequestNode* m_tail;
    SyncRequestNode* m_freeList;
    void ntProductMakeControlSignal(u16 seq, SyncPacket* packet, SyncInfo* info);
#endif
private:
    static ntPutProductDataCallback_t NtPutProductDataCallback;
    static ntConsumedDataCallback_t NtConsumedDataCallback;
    static ntStopCallback_t NtStopCallback;
    static ntExitCallback_t NtExitCallback;
};
#ifdef NT_SHARED_SYNC_LAYOUT
static_assert(sizeof(NtShared) == 0x45C, "Class is the wrong size!");
#endif
// TODO size

class ntResetCallback {
    virtual void userProc();
    virtual ~ntResetCallback();
};

class ntReturnStatusCallback {
    virtual bool returnStatus();
};

class ntShutdown : public ntReturnStatusCallback {
public:
    virtual bool returnStatus();
};

// HYPOTHESIS: own and parent AIDs of the current session (0xFF when unset).
extern u8 lbl_8059E742;
extern u8 lbl_8059E745;

// HYPOTHESIS: per-session DWC user data; only the user id is known.
struct NetworkUserData {
    union {
        char unk0[0x3440];
        struct {
            char _padA8[0xA8];
            int unkA8;
            char _padAC[0x134];
            int unk1E0;
        };
    };
    u64 m_userId;
#ifdef MU_WIFI_INTERFACE_TASK_INTERNAL
    // HYPOTHESIS: a 32-bit id the interface task widens into its AID info.
    s32 unk3448;
#endif
};

class Network {
public:
    virtual ~Network();
    void create(bool);
    // HYPOTHESIS: matching arguments are word-sized integers in the menu callers.
    bool retryMatching(int, int);
    bool disconnectAll(bool);
    static void alarmCallback(Network* network);
    void shutdown();
    void setLocalDataSize(u16 size);
    // HYPOTHESIS: the original calls these out of line; their weak copies are
    // emitted in mu_wifi_interface.o.
    static u8 getMyAID() __attribute__((never_inline));
    static u8 getParentAID() __attribute__((never_inline));

private:
    friend class ntReturnStatusCallback;
    // HYPOTHESIS: callback state, countdown and matching arguments occupy these words.
    union {
        char _0x4[0x2C];
        struct {
            char unk4[0x10];
            s32 unk14;
            s32 unk18;
            int unk1C;
            int unk20;
            int unk24;
            char unk28[8];
        };
    };

public:
    // HYPOTHESIS: the field is the NtMatching manager, whose leading bytes hold the user data.
    union {
        NetworkUserData* m_userData;
        NtMatching* m_matching;
    };

    // HYPOTHESIS: a second pointer to the per-session data, read by the stop, exit and sync requests.
    union {
        char _0x34[0xC];
        struct {
            NetworkUserData* unk34;
            char _0x38[8];
        };
    };
};

inline u8 Network::getMyAID() {
    return lbl_8059E742;
}

inline u8 Network::getParentAID() {
    return lbl_8059E745;
}
static_assert(sizeof(Network) == 0x40, "Class is wrong size!");

extern Network g_Network;
