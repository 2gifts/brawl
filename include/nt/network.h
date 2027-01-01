#pragma once
// Local BrawlHeaders shadow: input-product, stop and exit callbacks, local packet size API and
// the AID/user-id accessors used by the online menu task.

#include <StaticAssert.h>
#include <nt/d_net_connect.h>
#include <nt/etc/nt_etc_dwc.h>
#include <nt/nt_report.h>
#include <DWC.h>
#include <NHTTP.h>
#include <revolution/OS/OSTime.h>
#include <types.h>

struct NetworkUserData;

class NtMatching;
class NtTr;

// Keeps the inputs of up to four consoles in step (function names from the map).
class NtShared : public NtBase {
public:
    typedef void (*ntPutProductDataCallback_t)(void**, u32*);
    typedef void (*ntConsumedDataCallback_t)(const u16*);
    // HYPOTHESIS: the parameter lists come from the nt_sync call sites of the stored pointers;
    // the storage names follow NtConsumedDataCallback.
    typedef void (*ntStopCallback_t)(u16, u8);
    typedef void (*ntExitCallback_t)(u8, u16, u8);

    NtShared();
    virtual ~NtShared();
    void init();
    // HYPOTHESIS: the functions below return bool; the map gives no return types.
    bool ntRequestExit(u8 reason);
    bool ntRequestStop(u8 reason);
    void create(s32 size);
    void destroy();
    bool ntStartSync();
    void ntStopSync();
    static void resetNodes();
    bool setupIDList();
    bool task();
    static void ntDecodeCmd(u8 aid, u8* buffer, int size);
    void ntRequestSyncLoadData(u16 id);
    f32 getAckAdvance();

    static void ntSetPutProductDataCallback(ntPutProductDataCallback_t cb);
    static void ntSetConsumedDataCallback(ntConsumedDataCallback_t cb) {
        NtConsumedDataCallback = reinterpret_cast<ntConsumedDataCaller_t>(cb);
    }
    // HYPOTHESIS: the original calls the setters out of line.
    static void ntSetStopCallback(ntStopCallback_t cb) __attribute__((never_inline));
    static void ntSetExitCallback(ntExitCallback_t cb) __attribute__((never_inline));

    static const int MaxNodes = 4;
    static const int MaxRequests = 20;
    static const int MaxFileSyncs = 64;

    enum Status {
        Status_Reset,
        Status_Ready,
        Status_Start,        // the parent begins
        Status_WaitChildren, // the parent waits for the answers of the others
        Status_WaitParent,   // a child has answered the parent
        Status_Begin,
        Status_Running,
    };

    // HYPOTHESIS: control signal in front of a console's data.
    enum SignalType {
        Signal_Value,    // m_value is the number of frames the console has in stock
        Signal_Close,    // m_value is the CloseState, m_byte1 the reason
        Signal_LoadSync, // m_byte1 and m_byte2 are the id of a loaded file
    };
    enum CloseState {
        Close_None,
        Close_Stop,
        Close_Exit,
    };
    struct SyncPacket {
        u8 m_type : 2;
        u8 m_value : 6;
        u8 m_byte1;
        u8 m_byte2;
    };

    // The part of one console in a request.
    struct SyncInfo {
        u8 m_isReceived;
        u8 m_isAcknowledged;
        s32 m_type; // SignalType
        u8 m_closeState;
        u8 m_reason;
        u16 m_loadSyncId;
        u32 m_senderTick; // the tick the console sent along
        u32 m_receivedTick;
        u32 m_producedTick;

        void clear() {
            m_isReceived = 0;
            m_isAcknowledged = 0;
            m_closeState = 0;
            m_reason = 0;
            m_type = 0;
            m_loadSyncId = 0;
            m_senderTick = 0;
            m_receivedTick = 0;
        }
    };

    enum RequestState {
        Request_Free = 0,
        Request_Produced = 2,
        Request_Sent = 3,
        Request_Complete = 4,
    };
    // One frame of input from every console.
    struct SyncRequestNode {
        s32 m_state;
        SyncRequestNode* m_next;
        SyncRequestNode* m_previous;
        u8 m_isConsumed;
        u8 m_isSent;
        u16 m_sequence;
        SyncPacket m_packet;
        SyncInfo m_players[MaxNodes];
        u8* m_data;
    };
    static_assert(sizeof(SyncRequestNode) == 0x78, "Class is the wrong size!");

    struct SyncPeer {
        s8 m_isActive;
        u8 m_stock; // frames of data the console holds back
        u8 m_status; // 1 after sending to the console, 2 after receiving from it
        s8 m_isExitAcknowledged;
        u16 m_retryCount;
        f32 m_roundTripTime;
        f32 m_averageRoundTripTime;
        char _pad10[4];
        u32 m_sentTick;
        u32 m_receivedTick;
        u16 m_acknowledgedSequence;
        u16 m_lastAcknowledgedSequence;

        void clear() {
            m_isActive = 0;
            m_retryCount = 0;
            m_stock = 0;
            m_isExitAcknowledged = 0;
            m_status = 0;
            m_receivedTick = OSGetTick();
            m_roundTripTime = 116.666664f; // seven frames
            m_averageRoundTripTime = 0.0f;
        }
    };
    static_assert(sizeof(SyncPeer) == 0x20, "Class is the wrong size!");

    // A gfFileIOManager sync that waits: the consoles that reported it (one bit per AID), its round and its id.
    struct FileSyncEntry {
        u8 m_nodeBitmap;
        u8 m_round;
        u16 m_id;
        u32 m_tick;

        void clear() {
            m_nodeBitmap = 0;
            m_round = 0;
            m_id = 0;
            m_tick = 0;
        }
    };

    char _pad8[9];
    u8 m_nodeCount;  // 0x11
    u8 m_nodeBitmap; // 0x12
    u8 m_unk13;
    u8 m_requestCount;
    u8 m_unk15;
    u8 m_unk16;
    f32 m_averageRequestCount;   // 0x18
    f32 m_requestCountDeviation; // 0x1C
    SyncRequestNode* m_nodeStorage;
    char _pad24[0x14];
    NtBuffer m_nodeData; // 0x38
    s32 m_unk4C;
    s32 m_localDataSize;           // 0x50
    s32 m_playerDataSize;          // 0x54
    NtBuffer m_sendBuffers[MaxNodes]; // 0x58
    s32 m_status;                  // 0xA8
    u8 m_unkAC;
    SyncPeer m_peers[MaxNodes]; // 0xB0
    s32 m_unk130;
    s32 m_unk134;
    s32 m_starvedFrames; // 0x138
    s32 m_unk13C;
    u16 m_firstSequence;    // 0x140
    u16 m_productSequence;  // 0x142
    u16 m_consumeSequence;  // 0x144
    u16 m_unk146;           // 0x146: follows m_consumeSequence
    u16 m_purgedSequence;   // 0x148
    u32 m_frame;            // 0x14C
    NtBuffer m_consumedData; // 0x150
    s32 m_requestDataSize;   // 0x164
    NtLockBuffer m_packetBuffer; // 0x168
    u32 m_senderTick;            // 0x194
    u32 m_unk198 : 8;
    // The pads of the players on this console.
    u8 m_localPlayerCount;
    u8 m_localPlayers[3]; // 0x19A
    u8 m_localPads[4];    // 0x19D
    u8 m_padToLocal[4];   // 0x1A1
    u8 m_unk1A5;
    u8 m_unk1A6;
    s8 m_consumedCount; // 0x1A7
    u8 m_unk1A8;
    u8 m_sendTimer; // 0x1A9
    s8 m_consumedPerSecond;
    s8 m_unk1AB;
    u8 m_unk1AC;
    u8 m_unk1AD;
    u16 m_unk1AE;
    s32 m_stockMargin; // 0x1B0
    u32 m_srtt;        // 0x1B4: smoothed round-trip time in ticks
    s32 m_srttChange;
    u8 m_unk1BC;
    u16 m_consumedSequence; // 0x1BE
    u32 m_averageDelay;     // 0x1C0: ticks from producing the own data to consuming it
    s32 m_targetStock;      // 0x1C4: frames of data to hold back
    s32 m_unk1C8;
    s32 m_unk1CC;
    s32 m_productWait; // 0x1D0
    s32 m_consumeWait; // 0x1D4
    // HYPOTHESIS: packed state word at 0x1D8.
    bool m_isExitRequested : 1;
    s32 m_closeState : 8; // CloseState
    u8 m_closeReason; // 0x1DA
    s32 m_closeWaitFrames;
    s32 m_closeStep; // 0x1E0: 1 when the close signal has been sent, 2 when it is carried out
    u16 m_closeSequence;
    s32 m_error; // 0x1E8
    s32 m_lastConsumeSequence;
    s32 m_unk1F0;
    f32 m_health; // 0x1F4: 0 to 100
    f32 m_ackAdvance;
    f32 m_averageAckAdvance;
    // HYPOTHESIS: the names of the next fields follow the debug report formats in nt_tr.cpp (bufMul(current),
    // bufAdd(current), drate, sdMul, sdMax, bufAdd60[0..2], bufAdd30Adj).
    f32 m_bufferMul; // 0x200
    f32 m_bufferAdd; // 0x204
    f32 m_unk208;
    f32 m_sequenceAdvance; // 0x20C
    f32 m_dampingRate;     // 0x210
    f32 m_deviationMul;    // 0x214
    f32 m_deviationMax;    // 0x218
    f32 m_bufferAdd60[3];  // 0x21C: for two, three and four consoles
    f32 m_bufferAdd30;     // 0x228
    ntCueBuffer m_loadSyncQueue; // 0x22C
    FileSyncEntry m_fileSyncs[MaxFileSyncs]; // 0x250
    SyncRequestNode* m_head;     // 0x450: the newest request
    SyncRequestNode* m_tail;     // 0x454: the oldest request
    SyncRequestNode* m_freeList; // 0x458

    u32 getLocalPlayerCount() const {
        return m_localPlayerCount;
    }

    bool isRunning() const {
        return m_status == Status_Running && m_closeStep == 0;
    }

    void ntBufferControl();
    // HYPOTHESIS: the flag also restores the round-trip times of the consoles.
    void resetSequence(u16 sequence, int resetRoundTripTime);
    void calcNodeSrtt();
    void calcHealth();
    static u32 ntChildSync(u8 aid, u32 size, u8* packet);
    static u32 ntChildSync2(u8 aid, u32 size, u8* packet);
    static u32 ntParentSyncRet(u8 aid, u32 size, u8* packet);
    static int ntCollectData(u8 aid, s32 size, u8* buffer);
    void ntCalcSRTT();
    // HYPOTHESIS: false starts a fresh request; true reuses the current tail.
    int ntCmdRequestSync(bool reuseTail);
    SyncRequestNode* ntSearchPurgeSequenceContReceived(int aid);
    bool ntDeleteSession(SyncRequestNode* request);
    void ntTestChildReceived();
    bool ntParentSyncTest();
    void ntProductData();
    void ntProductMakeControlSignal(u16 sequence, SyncPacket* packet, SyncInfo* info);
    int ntSendData();
    void ntSetCloseWait(u16 aid, u8 reason);
    void ntConsumeData();
    void ntSendBuffer();
    void ntRecvSyncLoadData(u8 aid, u16 id, u32 tick, u16 sequence);
    void ntFrameTask();

private:
    void clearRequests();
    SyncRequestNode* allocRequest();
    void freeRequest(SyncRequestNode* node);
    void updateNodes();
    void setBufferAdd();
    SyncRequestNode* takeCompleteRequest(void* data);
    static void putRoundTripTime(u8 aid, u32 tick);
    // HYPOTHESIS: the callers pass the sequence (and the size of the consumed data) as well; the callbacks leave them out.
    typedef void (*ntPutProductDataCaller_t)(void**, u32*, u16);
    typedef void (*ntConsumedDataCaller_t)(const u16*, u32, u16);
    static ntPutProductDataCaller_t NtPutProductDataCallback;
    static ntConsumedDataCaller_t NtConsumedDataCallback;
    static ntStopCallback_t NtStopCallback;
    static ntExitCallback_t NtExitCallback;
};
static_assert(sizeof(NtShared) == 0x45C, "Class is the wrong size!");

extern NtShared* g_NtShared;

// HYPOTHESIS: own and parent AIDs of the current session (0xFF when unset).
extern u8 lbl_8059E742;
extern u8 lbl_8059E745;

// HYPOTHESIS: per-session DWC user data; only the user id is known.
struct NetworkUserData {
    char unk0[0x3440];
    u64 m_userId;
#ifdef MU_WIFI_INTERFACE_TASK_INTERNAL
    // HYPOTHESIS: a 32-bit id the interface task widens into its AID info.
    s32 unk3448;
#endif
};

class Network : public NtBase {
public:
    // HYPOTHESIS: the per-session objects are made by create.
    Network() : m_restart(false), m_userData(nullptr), m_shared(nullptr), m_tr(nullptr) { }
    virtual ~Network();
    void create(bool);
    // HYPOTHESIS: parameter and return types of resetMatching and startMatching (names from the map).
    void resetMatching();
    int startMatching(int mode, int maxNodes, int minNodes);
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
    friend class ntResetCallback;
    // HYPOTHESIS: callback state, countdown and matching arguments occupy these words.
    char _0x8[0xC];
    s32 unk14;
    s32 unk18;
    int unk1C;
    int unk20;
    int unk24;

public:
    // NtMatching's network thread reads m_restart.
    bool m_restart; // 0x28 HYPOTHESIS: disconnectAll asks netTask to match again with the same arguments
    s32 m_restartWait; // 0x2C HYPOTHESIS: frames until the restart

    // HYPOTHESIS: the field is the NtMatching manager, whose leading bytes hold the user data.
    union {
        NetworkUserData* m_userData;
        NtMatching* m_matching;
    };

    NtShared* m_shared; // 0x34
    NtTr* m_tr;         // 0x38
    NtReport* m_report; // 0x3C
};

inline u8 Network::getMyAID() {
    return lbl_8059E742;
}

inline u8 Network::getParentAID() {
    return lbl_8059E745;
}
static_assert(sizeof(Network) == 0x40, "Class is wrong size!");

extern Network g_Network;
