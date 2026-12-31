#define NT_SHARED_SYNC_LAYOUT
#include <nt/network.h>
#include <nt/nt_net_report.h>
#include <nt/nt_report.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_file_io_manager.h>
#include <string.h>
#include <nt/nt_offline.h>
#include <mu/wifi/mu_wifi_interface.h>
#include <nt/nt_send.h>
#include <nt/nt_match.h>
#include <nt/nt_tr.h>
#include <ip/ip_network_producer.h>
#include <math.h>
#include <revolution/OS/OSTime.h>
#include <gf/gf_callback.h>
#include <ip/ip_switch.h>
#include <gf/gf_error_manager.h>
#include <types.h>

// HYPOTHESIS: the players of a console: the index of the first one and their number (as in nt_base.cpp).
struct StationPlayers {
    u8 m_start;
    u8 m_count;
};

// HYPOTHESIS: a list of callbacks that are told when a synchronous match starts and stops.
struct ntSyncCallBack {
    ntSyncCallBack* m_next;
    virtual void userProc() = 0;
    u8 m_isSync;
};

extern NtSend* lbl_805A03D4; // the queue of the sync packets
extern NtMatching* lbl_805A0434;
extern s32 lbl_805A03E8; // the network error (NtMatching::setErrorStatus)
extern u8 lbl_805A0409;  // frames per second of the match
extern StationPlayers lbl_805A0418[NtShared::MaxNodes];
extern ntSyncCallBack* lbl_805A0428;

void netMinReport(const char* fmt, ...);
extern "C" int fn_80146F34(u8* packet);                                      // checks the two leading bytes
extern "C" u8 fn_800CB194(muWifiInterfaceTask* self, int index);             // muWifiInterfaceTask::getAssignedPlayerAID
extern "C" void fn_800D2164(muWifiInterfaceTask* self, int index, u8 time);  // muWifiInterfaceTask::putFriendStatusRoundTripTime
extern "C" void fn_8014BF68(NtMatching* matching, int zone);                 // NtMatching::setCriticalZone

// The commands of a sync packet. Its header is two bytes that add up to zero, the command (six bits) and the size (ten bits).
enum SyncCommand {
    Command_ParentSyncRet = 1,
    Command_ChildSync2 = 2,
    Command_ChildSync = 3,
    Command_Data = 5,
    Command_AckExit = 6,
};

static const int SyncPacketSize = 0x18;
static const int DataHeaderSize = 13;
static const int MaxDataPacketSize = 0x400;

static const f32 FrameMsec = 1000.0f / 60.0f;

NtShared* g_NtShared;
void (*NtShared::NtConsumedDataCallback)(const u16*, u32, u16);
void (*NtShared::NtPutProductDataCallback)(void**, u32*, u16);
NtShared::ntStopCallback_t NtShared::NtStopCallback;
NtShared::ntExitCallback_t NtShared::NtExitCallback;

static inline void setPacketId(u8* packet) {
    packet[0] = 8;
    packet[1] = 0xF8;
}

static inline void setPacketCommand(u8* packet, int command) {
    packet[2] = (packet[2] & 3) | (command << 2);
}

static inline void setPacketSize(u8* packet, int size) {
    packet[2] = (packet[2] & 0xFC) | ((size >> 8) & 3);
    packet[3] = size;
}

static inline int getPacketSize(u8* packet) {
    return packet[3] + ((packet[2] & 3) << 8);
}

static inline u16 getU16(const u8* data) {
    return data[1] + (data[0] << 8);
}

static inline void putU16(u8* data, u16 value) {
    data[0] = value >> 8;
    data[1] = value;
}

static inline u32 getU32(const u8* data) {
    return data[3] + (data[2] << 8) + ((data[0] << 24) + (data[1] << 16));
}

static inline void putU32(u8* data, u32 value) {
    data[0] = value >> 24;
    data[1] = value >> 16;
    data[2] = value >> 8;
    data[3] = value;
}

// Adds a packet to the buffer that ntSendBuffer sends, when it still fits.
static inline void appendPacket(NtBuffer* buffer, const void* packet, s32 size) {
    if ((s32)(buffer->m_size - buffer->unk8) >= size) {
        memcpy(static_cast<u8*>(buffer->m_buf) + buffer->unk8, packet, size);
        buffer->unk8 += size;
    }
}

NtShared::NtShared()
    : m_nodeBitmap(0),
      m_unk13(MaxRequests),
      m_requestCount(0),
      m_unk15(0),
      m_unk16(0),
      m_averageRequestCount(0.0f),
      m_requestCountDeviation(0.0f),
      m_nodeStorage(NULL),
      m_unk4C(0),
      m_localDataSize(0),
      m_playerDataSize(0),
      m_status(Status_Reset),
      m_unkAC(1),
      m_unk130(0),
      m_unk134(0),
      m_starvedFrames(0),
      m_unk13C(0),
      m_firstSequence(-1000),
      m_productSequence(0),
      m_consumeSequence(0),
      m_unk146(0),
      m_purgedSequence(0),
      m_requestDataSize(0),
      m_senderTick(0),
      m_unk198(0),
      m_localPlayerCount(0),
      m_unk1A5(0),
      m_unk1A6(0),
      m_consumedCount(0),
      m_unk1A8(0),
      m_sendTimer(0),
      m_consumedPerSecond(0),
      m_unk1AB(0),
      m_unk1AC(0),
      m_unk1AD(0),
      m_unk1AE(0),
      m_stockMargin(0),
      m_srtt(0),
      m_srttChange(0),
      m_unk1BC(0),
      m_consumedSequence(0),
      m_averageDelay(0),
      m_targetStock(0),
      m_unk1C8(0),
      m_unk1CC(0),
      m_productWait(0),
      m_consumeWait(0),
      m_isExitRequested(false),
      m_closeState(Close_None),
      m_closeReason(0),
      m_closeWaitFrames(0),
      m_closeStep(0),
      m_closeSequence(0),
      m_error(0),
      m_lastConsumeSequence(0),
      m_unk1F0(0),
      m_health(0.0f),
      m_ackAdvance(0.0f),
      m_averageAckAdvance(0.0f),
      m_bufferMul(1.0f),
      m_bufferAdd(2.5f),
      m_unk208(0.0f),
      m_sequenceAdvance(0.0f),
      m_dampingRate(0.0f),
      m_deviationMul(0.0f),
      m_deviationMax(0.0f),
      m_head(NULL),
      m_tail(NULL),
      m_freeList(NULL) {
    g_NtShared = this;
    m_dampingRate = 1.0f / 120.0f;
    m_deviationMul = 4.0f;
    m_deviationMax = 2.0f;
    m_bufferAdd60[0] = 4.0f;
    m_bufferAdd60[1] = 4.1f;
    m_bufferAdd60[2] = 4.3f;
    m_bufferAdd30 = 1.0f;
    for (int i = 0; i < 6; i++) {
        lbl_805A0434->putPacketDelay(i, 0);
        lbl_805A0434->putPacketLost(i, 0);
    }
}

NtShared::~NtShared() {
    g_NtShared = NULL;
}

// Empties the request nodes and chains them all into the free list.
inline void NtShared::clearRequests() {
    SyncRequestNode* node = m_nodeStorage;
    for (int i = 0; i < MaxRequests; i++) {
        u8* data = static_cast<u8*>(m_nodeData.m_buf) + m_requestDataSize * i;
        node->m_state = Request_Free;
        node->m_next = NULL;
        node->m_previous = NULL;
        node->m_isConsumed = 0;
        node->m_isSent = 0;
        node->m_sequence = 0;
        for (u8 j = 0; j < MaxNodes; j++) {
            node->m_players[j].clear();
        }
        node->m_data = data;
        node++;
    }
    m_head = NULL;
    m_tail = NULL;
    m_requestCount = 0;
    int j;
    m_freeList = m_nodeStorage;
    SyncRequestNode* free = m_freeList;
    for (j = 0; j < MaxRequests; j++, free++) {
        if (j == MaxRequests - 1) {
            free->m_next = NULL;
        } else {
            free->m_next = free + 1;
        }
        free->m_previous = NULL;
    }
    memset(m_consumedData.m_buf, 0, m_consumedData.m_size);
}

// Takes a node off the free list and puts it at the head of the requests. Returns NULL when none is free.
inline NtShared::SyncRequestNode* NtShared::allocRequest() {
    SyncRequestNode* node = m_freeList;
    if (node == NULL) {
        return NULL;
    }
    m_freeList = node->m_next;
    node->m_next = NULL;
    node->m_previous = NULL;
    m_requestCount++;
    if (m_head != NULL) {
        m_head->m_previous = node;
        node->m_next = m_head;
    }
    m_head = node;
    if (m_tail == NULL) {
        m_tail = node;
    }
    return node;
}

// Unlinks a node and gives it back to the free list.
inline void NtShared::freeRequest(SyncRequestNode* node) {
    if (node->m_previous != NULL) {
        node->m_previous->m_next = node->m_next;
    }
    if (node->m_next != NULL) {
        node->m_next->m_previous = node->m_previous;
    }
    if (m_tail == node) {
        m_tail = node->m_previous;
    }
    if (m_head == node) {
        m_head = node->m_next;
    }
    node->m_state = Request_Free;
    node->m_next = m_freeList;
    node->m_previous = NULL;
    m_freeList = node;
    if (m_requestCount != 0) {
        m_requestCount--;
    }
}

// Counts the active consoles.
inline void NtShared::updateNodes() {
    m_nodeCount = 0;
    m_nodeBitmap = 0;
    for (u8 i = 0; i < MaxNodes; i++) {
        if (m_peers[i].m_isActive != 0) {
            m_nodeBitmap |= 1 << i;
            m_nodeCount++;
        }
    }
}

// Sets how many frames of data to hold back for the number of consoles and the frame rate.
inline void NtShared::setBufferAdd() {
    switch (m_nodeCount) {
    case 2:
        m_bufferMul = 1.0f;
        m_bufferAdd = m_bufferAdd60[0];
        break;
    case 3:
        m_bufferMul = 1.0f;
        m_bufferAdd = m_bufferAdd60[1];
        break;
    case 4:
    default:
        m_bufferMul = 1.0f;
        m_bufferAdd = m_bufferAdd60[2];
        break;
    }
    if (lbl_805A0409 <= 30) {
        m_bufferAdd += m_bufferAdd30;
    }
}

// Counts console aid as done in every open file sync, and releases the ones that waited only for it.
static inline void releaseFileSyncs(NtShared* self, u8 aid, u16 sequence) {
    u32 bit = 1 << aid;
    u32 others = self->m_nodeBitmap & ~bit;
    NtShared::FileSyncEntry* sync = self->m_fileSyncs;
    for (int i = 0; i < NtShared::MaxFileSyncs; i++, sync++) {
        if (sync->m_nodeBitmap != 0) {
            sync->m_nodeBitmap |= bit;
            if (others == (others & sync->m_nodeBitmap)) {
                netReport("Complete SyncCRC %.4X:%.2X Seq:%d from SID%d (cleanup)\n", sync->m_id, sync->m_round, sequence, aid);
                gfFileIOManager::syncCallback(0, sync->m_id);
                sync->clear();
            }
        }
    }
}

// Notes the time since the echoed tick as the round-trip time of a console.
inline void NtShared::putRoundTripTime(u8 aid, u32 tick) {
    if (tick != 0) {
        SyncPeer* peer = &g_NtShared->m_peers[aid];
        peer->m_roundTripTime = OSGetTick() - tick;
        if (0.0f == peer->m_averageRoundTripTime) {
            peer->m_averageRoundTripTime = peer->m_roundTripTime;
        } else {
            peer->m_averageRoundTripTime = 0.9916667f * peer->m_averageRoundTripTime + 1.0f / 120.0f * peer->m_roundTripTime;
        }
    }
}

// Copies the data of the next complete request to `data`. Returns the request, or NULL when it is not complete yet.
inline NtShared::SyncRequestNode* NtShared::takeCompleteRequest(void* data) {
    SyncRequestNode* node = g_NtShared->m_tail;
    while (node != NULL) {
        if (node->m_state == Request_Complete && node->m_sequence == m_consumeSequence && node->m_isConsumed == 0) {
            node->m_isConsumed = 1;
            memcpy(data, node->m_data, m_requestDataSize);
            m_consumeSequence++;
            m_unk146 = m_consumeSequence;
            return node;
        }
        node = node->m_previous;
    }
    return NULL;
}

// Releases every open file sync (this console is alone).
static inline void flushFileSyncs(NtShared* self, u16 sequence) {
    NtShared::FileSyncEntry* sync = self->m_fileSyncs;
    for (int i = 0; i < NtShared::MaxFileSyncs; i++, sync++) {
        if (sync->m_nodeBitmap != 0) {
            netReport("Flush 1node  Sync CRC %.4X:%.2X Seq:%d\n", sync->m_id, sync->m_round, sequence);
            gfFileIOManager::syncCallback(0, sync->m_id);
            sync->clear();
        }
    }
}

void NtShared::init() {
    resetNodes();
}

// Chooses how many frames of data are kept back (m_targetStock): the round-trip time in frames, plus four times the average
// deviation of the number of requests in flight. A console whose own delay is above the average of all by more than a
// frame for long enough skips a frame (m_productWait).
void NtShared::ntBufferControl() {
    static f32 s_excess;
    f32 roundTripTime = m_srtt / (OS_TIME_SPEED / 1000);
    if (0.0f == m_averageRequestCount) {
        m_requestCountDeviation = 0.0f;
        m_averageRequestCount = m_requestCount;
    } else {
        f32 difference = (f32)m_requestCount - m_averageRequestCount;
        f32 deviation = fabs(difference);
        m_averageRequestCount += difference / 70.0f;
        m_requestCountDeviation += (deviation - m_requestCountDeviation) / 70.0f;
    }
    f32 frames = m_bufferAdd + m_bufferMul * (roundTripTime / FrameMsec);
    f32 margin = 4.0f * m_requestCountDeviation;
    if (margin < 1.0f && margin > 0.01f) {
        margin = 1.0f;
    }
    f32 limit = roundTripTime / FrameMsec / 2.0f;
    if (margin > limit) {
        margin = limit;
    }
    m_stockMargin = margin;
    m_targetStock = frames + margin;
    if (m_targetStock > MaxRequests) {
        m_targetStock = MaxRequests;
    }
    if (m_targetStock < 2) {
        m_targetStock = 2;
    }
    if (m_requestCount >= m_targetStock && m_productWait == 0) {
        m_productWait = 1;
    }
    f32 sum = 0.0f;
    int count = 0;
    for (int i = 0; i < MaxNodes; i++) {
        if (g_NtShared->m_peers[i].m_isActive != 0) {
            count++;
            sum += (f32)g_NtShared->m_peers[i].m_stock;
        }
    }
    if (count == 0) {
        NtMatching::setErrorStatus(10);
        return;
    }
    sum /= (f32)count;
    f32 excess = (f32)m_peers[lbl_8059E742].m_stock - sum - 0.945f;
    if (excess > 0.0f) {
        s_excess += excess;
        if (s_excess >= 100.0f) {
            s_excess -= 100.0f;
            if (m_productWait == 0) {
                m_productWait = 1;
            }
        }
    }
}

// Asks for this console to leave the match. The close signal goes out with the next data.
bool NtShared::ntRequestExit(u8 reason) {
    if (m_status != Status_Running || m_closeStep != 0) {
        return false;
    }
    if (m_closeState != Close_None) {
        return false;
    }
    m_isExitRequested = true;
    m_closeWaitFrames = 80;
    m_closeState = Close_Exit;
    m_closeReason = reason;
    return true;
}

// Asks for the match to stop on every console.
bool NtShared::ntRequestStop(u8 reason) {
    if (m_status != Status_Running || m_closeStep != 0) {
        return false;
    }
    int state = m_closeState;
    if (state != Close_None) {
        netReport("既に切断要求がリクエストされています %d\n", state);
        return false;
    }
    m_closeState = Close_Stop;
    m_closeWaitFrames = 0;
    m_closeReason = reason;
    flushLogToSDCard();
    return true;
}

// Restarts the sequence numbers at `sequence` and clears the request nodes, the consoles' state and the pending file syncs.
void NtShared::resetSequence(u16 sequence, int resetRoundTripTime) {
    m_productSequence = sequence;
    m_consumeSequence = sequence;
    m_purgedSequence = sequence - 1;
    m_isExitRequested = false;
    m_frame = 0;
    m_averageDelay = 0;
    m_unk146 = sequence;
    m_starvedFrames = 0;
    m_unk13C = 0;
    m_unk1C8 = 0;
    m_targetStock = MaxRequests;
    m_srtt = 0;
    m_srttChange = 0;
    m_closeStep = 0;
    m_error = 0;
    m_requestCount = 0;
    m_unk15 = 0;
    m_consumedPerSecond = 0;
    m_lastConsumeSequence = 0;
    m_unk1F0 = 0;
    m_health = 0.0f;
    m_averageAckAdvance = 0.0f;
    m_ackAdvance = 0.0f;
    m_sequenceAdvance = 0.0f;
    m_averageRequestCount = 0.0f;
    m_requestCountDeviation = 0.0f;
    m_unk198 = 0;
    m_closeState = Close_None;
    m_closeWaitFrames = 0;
    m_unk1AD = 0;
    m_sendTimer = 0;
    m_stockMargin = 0;

    clearRequests();
    updateNodes();

    SyncPeer* peer = m_peers;
    for (u32 i = 0; i < MaxNodes; i++, peer++) {
        peer->m_retryCount = 0;
        peer->m_stock = 0;
        peer->m_isExitAcknowledged = 0;
        peer->m_status = 0;
        peer->m_receivedTick = OSGetTick();
        peer->m_lastAcknowledgedSequence = peer->m_acknowledgedSequence = m_purgedSequence;
        if (resetRoundTripTime) {
            peer->m_roundTripTime = 7 * FrameMsec;
            peer->m_averageRoundTripTime = 0.0f;
        }
    }

    setBufferAdd();

    memset(m_consumedData.m_buf, 0, m_consumedData.m_size);
    m_loadSyncQueue.clear();
    for (int i = 0; i < MaxFileSyncs; i++) {
        m_fileSyncs[i].clear();
    }
}

// Allocates the buffers for `size` bytes of data per player, clears the request nodes and sets the consoles up.
void NtShared::create(s32 size) {
    s32 total = 0;
    m_playerDataSize = size;
    m_unk4C = 0;
    m_localDataSize = 0;
    m_requestDataSize = size * MaxNodes;
    m_consumedData.allocBuffer(m_requestDataSize, Heaps::Network);
    s32 requestDataSize = m_requestDataSize;
    s32 dataSize = requestDataSize * MaxRequests;
    total += requestDataSize;
    m_nodeData.allocBuffer(dataSize, Heaps::Network);
    total += dataSize;
    m_nodeStorage = static_cast<SyncRequestNode*>(gfHeapManager::alloc(Heaps::Network, sizeof(SyncRequestNode) * MaxRequests));
    total += sizeof(SyncRequestNode) * MaxRequests;
    m_packetBuffer.allocBuffer(0x35C, Heaps::Network);
    total += 0x35C;
    m_loadSyncQueue.create(MaxFileSyncs, sizeof(u16), Heaps::Network);
    total += MaxFileSyncs * sizeof(u16);
    for (u32 i = 0; i < MaxNodes; i++) {
        m_sendBuffers[(u8)i].allocBuffer(0x35C, Heaps::Network);
        total += 0x35C;
    }

    clearRequests();

    m_unk16 = 8;
    m_sequenceAdvance = 0.0f;
    m_frame = 0;
    setBufferAdd();
    for (int i = 0; i < MaxNodes; i++) {
        m_peers[i].m_isActive = 0;
        m_peers[i].m_retryCount = 0;
        m_peers[i].m_stock = 0;
        m_peers[i].m_isExitAcknowledged = 0;
        m_peers[i].m_status = 0;
        m_peers[i].m_receivedTick = OSGetTick();
        m_peers[i].m_roundTripTime = 7 * FrameMsec;
        m_peers[i].m_averageRoundTripTime = 0.0f;
    }
    netReport("::Alloc %7d (Net Sync Buffer)\n", total);
}

void NtShared::destroy() {
    m_consumedData.freeBuffer();
    m_nodeData.freeBuffer();
    gfHeapManager::free(m_nodeStorage);
    m_nodeStorage = NULL;
    m_packetBuffer.freeBuffer();
    m_loadSyncQueue.destroy();
    for (u8 i = 0; i < MaxNodes; i++) {
        m_sendBuffers[i].freeBuffer();
    }
}

// Starts the match on the parent: counts the players of each console and restarts the sequence.
bool NtShared::ntStartSync() {
    if (lbl_805A03E8 != 0) {
        ntStopSync();
        return false;
    }

    u8 counts[MaxNodes];
    memset(counts, 0, sizeof(counts));
    for (int i = 0; i < MaxNodes; i++) {
        if (g_muWifiInterfaceTask->getAssignedPlayerKind(i) == 0) {
            counts[fn_800CB194(g_muWifiInterfaceTask, i)]++;
        }
    }
    int total = 0;
    for (u8 i = 0; i < MaxNodes; i++) {
        total += counts[i];
        NtBase::setSIDPlayer(i, counts[i]);
    }
    if (total == 0) {
        netReport("HUMANプレイヤーがいないため、送信PAD数を強制的に1に設定します。\n");
        for (u8 i = 0; i < MaxNodes; i++) {
            NtBase::setSIDPlayer(i, 1);
        }
    }

    if (!setupIDList()) {
        NtMatching::setErrorStatus(10);
        netReport("SIDリストが作れませんでした\n");
        netMinReport("startSyncErr1\n");
        return false;
    }
    if (g_NtMatchingStatus != 9) {
        NtMatching::setErrorStatus(10);
        netReport("メッシュが完成していないので中止しました matchingStatus:%d\n", g_NtMatchingStatus);
        netMinReport("startSyncErr2\n");
        return false;
    }
    // HYPOTHESIS: the original has && here, so this never happens.
    if (m_status == Status_Reset && m_status == Status_Ready) {
        NtMatching::setErrorStatus(10);
        netReport("同期通信できる状態ではないので中止しました %d\n", m_status);
        netMinReport("startSyncErr3\n");
        return false;
    }

    netReport("■同期通信の開始を通知しました\n");
    u8 maxCount = 0;
    for (int i = 0; i < MaxNodes; i++) {
        if (maxCount < lbl_805A0418[i].m_count) {
            maxCount = lbl_805A0418[i].m_count;
        }
    }
    m_unk4C = maxCount * m_playerDataSize;
    m_localDataSize = m_playerDataSize * lbl_805A0418[lbl_8059E742].m_count;
    m_firstSequence = m_consumeSequence / 1000 * 1000;
    m_status = Status_Start;
    m_unk1CC = 0;
    return true;
}

// Tells the sync callbacks whether a synchronous match is on.
static inline void notifySync(bool isSync) {
    if (lbl_805A0428 != NULL) {
        lbl_805A0428->m_isSync = isSync;
        ntSyncCallBack* callback = lbl_805A0428;
        callback->userProc();
        for (callback = callback->m_next; callback != NULL; callback = callback->m_next) {
            callback->userProc();
        }
    }
}

// Ends the match on this console and goes back to the local pads.
void NtShared::ntStopSync() {
    g_muWifiInterfaceTask->clearPrepareLoadStage();
    resetNodes();
    ipSwitch* input = ipSwitch::getInstance();
    if (input->m_source == 1) {
        input->setSource(0);
        notifySync(false);
    }
}

// Shows the round-trip times of the friends in the match: 5 for less than 45 ms, one less for each 33 ms more.
void NtShared::calcNodeSrtt() {
    muWifiInterfaceTask* task = g_muWifiInterfaceTask;
    for (u32 i = 0; i < MaxNodes; i++) {
        if ((u8)i == lbl_8059E742) {
            continue;
        }
        if (m_peers[(u8)i].m_isActive != 0) {
            int index = task->getFriendAIDIndexAID((u8)i);
            if (index < 0) {
                continue;
            }
            ntFriendInfo::getInstance();
            f32 averageTime = g_NtShared->m_peers[(u8)i].m_averageRoundTripTime;
            f32 msec = (f32)((u32)averageTime / (OS_TIME_SPEED / 1000)) - (45.0f - 33.33f);
            if (msec < 0.0f) {
                msec = 0.0f;
            }
            s32 level = msec / 33.33f;
            if (level > 4) {
                level = 4;
            }
            fn_800D2164(task, index, 5 - level);
        }
    }
}

void NtShared::resetNodes() {
    g_NtShared->m_status = Status_Reset;
    g_NtShared->clearRequests();
}

// Finds the active consoles and the pads of the players on this console.
bool NtShared::setupIDList() {
    m_unk1BC = 0;
    m_nodeCount = 0;
    u8 bitmap = lbl_805A0434->unk34A9;
    SyncPeer* peers = m_peers;
    for (u32 i = 0; i < MaxNodes; i++) {
        m_peers[(u8)i].clear();
        if (bitmap & (1 << (u8)i)) {
            m_nodeCount++;
            peers[(u8)i].m_isActive = 1;
        }
    }
    updateNodes();

    muWifiInterfaceTask* task = g_muWifiInterfaceTask;
    m_localPlayerCount = 0;
    memset(m_localPlayers, 0, sizeof(m_localPlayers));
    memset(m_localPads, 0xFF, sizeof(m_localPads));
    for (int i = 0; i < MaxNodes; i++) {
        if (lbl_8059E742 == fn_800CB194(task, i) && task->getAssignedPlayerKind(i) == 0) {
            m_localPlayers[m_localPlayerCount] = i;
            m_localPads[m_localPlayerCount] = task->getLocalPlayerContNum(i) - 1;
            m_localPlayerCount++;
        }
    }
    memset(m_padToLocal, 0xFF, sizeof(m_padToLocal));
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < m_localPlayerCount; j++) {
            if (m_localPads[j] == i) {
                m_padToLocal[i] = j;
            }
        }
    }
    m_consumeWait = 19;
    m_productWait = 0;
    lbl_805A0434->unk33CE = 1;
    return true;
}

// The work of one frame. Returns whether data was consumed.
bool NtShared::task() {
    m_consumedCount = 0;
    if (g_NtMatchingStatus != 9) {
        return false;
    }
    switch (m_status) {
    case Status_Reset:
        clearRequests();
        m_status = Status_Ready;
        break;
    case Status_Ready:
        break;
    case Status_Start:
    case Status_WaitChildren:
    case Status_WaitParent:
    case Status_Begin:
        m_frame = 0;
        // FALL-THROUGH
    case Status_Running:
        m_frame++;
        ntFrameTask();
        break;
    }
    return m_consumedCount != 0;
}

// Once a second: rates the connection from the frames this console has to hold back, and gives up when a file sync has
// waited for 10 seconds.
void NtShared::calcHealth() {
    if (m_frame == 180) {
        NtMatching* matching = lbl_805A0434;
        fn_8014BF68(matching, 0);
        matching->unk3430 = 0;
    }
    if (m_frame % 60 == 1) {
        s32 health = 100;
        m_consumedPerSecond = m_consumeSequence - m_lastConsumeSequence;
        m_lastConsumeSequence = m_consumeSequence;
        m_unk1AB = m_unk130 - m_unk1F0;
        m_unk1F0 = m_unk130;
        u8 stock = m_peers[lbl_8059E742].m_stock;
        if (stock > 8) {
            health = 100 - (stock - 8) * 10;
            if (health < 20) {
                health = 20;
            }
        }
        u8 count = m_unk1AB;
        if (count > 3) {
            health -= (count - 3) * 10;
        }
        if (health < 0) {
            health = 0;
        }
        m_health = health;
    } else if (m_frame % 60 == 2) {
        u32 tick = OSGetTick();
        FileSyncEntry* sync = m_fileSyncs;
        for (int i = 0; i < MaxFileSyncs; i++, sync++) {
            if (sync->m_nodeBitmap != 0 && tick - sync->m_tick >= OS_SEC_TO_TICKS(10)) {
                netReport("calcHealth: load sync delay %dsecond CRC:%X bit:%1X\n", 10, sync->m_id, sync->m_nodeBitmap);
                netMinReport("calcHealth: load sync delay %dsecond CRC:%X bit:%1X\n", 10, sync->m_id, sync->m_nodeBitmap);
                NtReport::report("Nt:load sync");
                NtMatching::setErrorStatus(10);
            }
        }
    }
}

// The parent's request to start: a child takes over its sequence, players and frame rate, and answers.
u32 NtShared::ntChildSync(u8 aid, u32 size, u8* packet) {
    if (size < SyncPacketSize) {
        netReport("ntChildSync: Illegal packet data\n");
        return size;
    }
    if (g_NtShared->m_status != Status_WaitParent) {
        g_NtShared->m_status = Status_WaitParent;
        g_NtShared->setupIDList();
        g_NtShared->resetSequence(getU16(packet + 4), 1);
        g_NtShared->m_unk146 = g_NtShared->m_consumeSequence;
        for (u32 i = 0; i < MaxNodes; i++) {
            NtBase::setSIDPlayer(i, packet[10 + (u8)i]);
        }
        g_NtShared->m_localDataSize = g_NtShared->m_playerDataSize * lbl_805A0418[lbl_8059E742].m_count;
        lbl_805A0409 = packet[14];
        g_NtShared->m_bufferAdd = *reinterpret_cast<f32*>(packet + 20);
    }
    u8* reply = static_cast<u8*>(g_NtShared->m_packetBuffer.m_buf);
    setPacketId(reply);
    setPacketSize(reply, SyncPacketSize);
    setPacketCommand(reply, Command_ParentSyncRet);
    putU16(reply + 4, getU16(packet + 4));
    putU32(reply + 6, g_NtShared->m_senderTick);
    lbl_805A03D4->pushback(aid, reply, SyncPacketSize);
    return SyncPacketSize;
}

// The parent's answer to a child's: the child is ready to begin.
u32 NtShared::ntChildSync2(u8 aid, u32 size, u8* packet) {
    if (size < SyncPacketSize) {
        netReport("ntChildSync2: Illegal packet data\n");
        return size;
    }
    if (g_NtShared->m_status == Status_WaitParent) {
        g_NtShared->m_status = Status_Begin;
        putRoundTripTime(aid, getU32(packet + 6));
    }
    return SyncPacketSize;
}

// The request node of a sequence that can still take data, or NULL.
static inline NtShared::SyncRequestNode* findRequest(u16 sequence) {
    NtShared::SyncRequestNode* node = g_NtShared->m_tail;
    while (node != NULL) {
        if (node->m_sequence == sequence) {
            if ((u32)(node->m_state - NtShared::Request_Sent) > 1) {
                break;
            }
            return node;
        }
        node = node->m_previous;
    }
    return NULL;
}

// A child's answer to the request to start: the parent notes it and answers in turn.
u32 NtShared::ntParentSyncRet(u8 aid, u32 size, u8* packet) {
    if (size < SyncPacketSize) {
        netReport("ntParentSyncRet: Illegal packet data\n");
        return size;
    }
    if (g_NtShared->m_status > Status_WaitChildren) {
        return SyncPacketSize;
    }
    SyncRequestNode* node = findRequest(getU16(packet + 4));
    if (node == NULL) {
        return SyncPacketSize;
    }
    node->m_players[aid].m_isReceived = 1;
    putRoundTripTime(aid, getU32(packet + 6));
    u8* reply = static_cast<u8*>(g_NtShared->m_packetBuffer.m_buf);
    setPacketId(reply);
    setPacketSize(reply, SyncPacketSize);
    setPacketCommand(reply, Command_ChildSync2);
    putU16(reply + 4, getU16(packet + 4));
    putU32(reply + 6, g_NtShared->m_senderTick);
    lbl_805A03D4->pushback(aid, reply, SyncPacketSize);
    return SyncPacketSize;
}

// Stores the data packet of a console: its acknowledged sequence, the round-trip time of the echoed tick and, for every
// sequence in the packet that has not arrived yet, the status bytes and the input data.
int NtShared::ntCollectData(u8 aid, s32 size, u8* buffer) {
    s32 dataSize[1]; // MATCH-ONLY: an array of one, and the declarations up here, for the register order
    u16 sequence;
    u8* data;
    int count;
    if (g_NtShared->m_status == Status_WaitParent) {
        g_NtShared->m_status = Status_Begin;
        return size;
    }
    u16 acknowledged = getU16(buffer + 8);
    g_NtShared->m_peers[aid].m_acknowledgedSequence = acknowledged;
    SyncRequestNode* node = g_NtShared->m_tail;
    while (node != NULL) {
        if ((s16)(acknowledged - node->m_sequence) < 0) {
            break;
        }
        node->m_players[aid].m_isAcknowledged = 1;
        node = node->m_previous;
    }
    putRoundTripTime(aid, getU32(buffer + 4));
    count = buffer[12];
    sequence = getU16(buffer + 10);
    data = buffer + DataHeaderSize;
    dataSize[0] = g_NtShared->m_playerDataSize * lbl_805A0418[aid].m_count;
    s32 stride = dataSize[0] + sizeof(SyncPacket);
    for (; count > 0; count--) {
        SyncRequestNode* node = findRequest(sequence);
        if (node != NULL) {
            SyncInfo* player = &node->m_players[aid];
            if (player->m_isReceived == 0) {
                player->m_isReceived = 1;
                player->m_senderTick = g_NtShared->m_senderTick;
                player->m_receivedTick = OSGetTick();
                player->m_type = (data[0] >> 6) & 3;
                switch (player->m_type) {
                case Signal_Value:
                    g_NtShared->m_peers[aid].m_stock = data[0] & 0x3F;
                    break;
                case Signal_Close:
                    player->m_closeState = data[0] & 0x3F;
                    player->m_reason = data[1];
                    g_NtShared->calcNodeSrtt();
                    break;
                case Signal_LoadSync:
                    player->m_loadSyncId = getU16(data + 1);
                    netReport("Receive      Sync CRC %.4X Seq:%d from%d%s\n", player->m_loadSyncId, sequence, aid, aid == lbl_8059E742 ? " (own)" : "");
                    break;
                default:
                    netReport("Network: Illegal NtShareStatusType\n");
                    break;
                }
                memcpy(node->m_data + g_NtShared->m_playerDataSize * lbl_805A0418[aid].m_start, data + sizeof(SyncPacket), dataSize[0]);
            }
        }
        data += stride;
        sequence++;
    }
    return data - buffer;
}

// Smooths m_srtt toward the largest round-trip time of the other active consoles with the factor m_dampingRate (ten times
// slower after a jump of more than 40%), caps it at 20 frames and keeps the change.
void NtShared::ntCalcSRTT() {
    f32 maxTime = 0.0f;
    f32 rate = m_dampingRate;
    for (u8 i = 0; i < MaxNodes; i++) {
        if (i != lbl_8059E742 && m_peers[i].m_isActive != 0 && maxTime < m_peers[i].m_roundTripTime) {
            maxTime = m_peers[i].m_roundTripTime;
        }
    }
    f32 previous = m_srtt;
    if (m_srtt == 0) {
        m_srtt = maxTime;
    } else {
        if (1.4f * m_srtt < (u32)maxTime) {
            rate *= 0.1f;
        }
        m_srtt = (1.0f - rate) * m_srtt + rate * maxTime;
    }
    u32 msTicks = OS_TIME_SPEED / 1000;
    if (m_srtt > (u32)(333.33337f * msTicks)) {
        m_srtt = 333.33337f * msTicks;
    }
    m_srttChange = m_srtt - previous;
}

// Sends the request to start to every other active console. Without reuseTail a node is taken from the free list and put at
// the head; otherwise the tail is sent again.
int NtShared::ntCmdRequestSync(bool reuseTail) {
    SyncRequestNode* node;
    if (!reuseTail) {
        node = allocRequest();
    } else {
        node = m_tail;
    }
    if (node == NULL) {
        if (lbl_805A03E8 == 0) {
            NtMatching::setErrorStatus(10);
        }
        return 0;
    }
    u8* packet = static_cast<u8*>(m_packetBuffer.m_buf);
    setPacketId(packet);
    setPacketSize(packet, SyncPacketSize);
    setPacketCommand(packet, Command_ChildSync);
    putU16(packet + 4, m_productSequence);
    putU32(packet + 6, 0);
    packet[10] = lbl_805A0418[0].m_count;
    packet[11] = lbl_805A0418[1].m_count;
    packet[12] = lbl_805A0418[2].m_count;
    packet[13] = lbl_805A0418[3].m_count;
    packet[14] = lbl_805A0409;
    *reinterpret_cast<f32*>(packet + 20) = m_bufferAdd;
    SyncPeer* peer = m_peers;
    for (u8 i = 0; i < MaxNodes; i++, peer++) {
        if (!reuseTail) {
            node->m_players[i].m_isReceived = 0;
        }
        if (i != lbl_8059E742 && peer->m_isActive != 0) {
            appendPacket(&m_sendBuffers[i], packet, SyncPacketSize);
        }
    }
    node->m_players[lbl_8059E742].m_isReceived = 1;
    node->m_players[lbl_8059E742].m_isAcknowledged = 1;
    node->m_state = Request_Sent;
    node->m_sequence = m_productSequence;
    // HYPOTHESIS: the result is always 0.
    return 0;
}

// The last request of the unbroken run, from the oldest on, that has the data of console aid. NULL when the oldest lacks it.
NtShared::SyncRequestNode* NtShared::ntSearchPurgeSequenceContReceived(int aid) {
    SyncRequestNode* node = m_tail;
    if (node == NULL) {
        return NULL;
    }
    if (node->m_players[aid].m_isReceived == 0) {
        return NULL;
    }
    u16 sequence = node->m_sequence;
    while (true) {
        SyncRequestNode* newer = node->m_previous;
        if (newer == NULL) {
            return node;
        }
        sequence++;
        // MATCH-ONLY: newer->m_players[aid], in the operand order of the original
        if (((SyncInfo*)((u8*)newer + offsetof(SyncRequestNode, m_players)))[aid].m_isReceived == 0) {
            return node;
        }
        if (newer->m_sequence != sequence) {
            return node;
        }
        node = newer;
    }
}

// A console has noted that this one leaves.
static inline u32 ntAckExit(u8 aid, u32 size, u8* packet) {
    if (size < 4) {
        netReport("NETCMD_ACKEXIT: Illegal packet data\n");
        return size;
    }
    g_NtShared->m_peers[aid].m_isExitAcknowledged = 1;
    return 4;
}

// Splits a received buffer into its packets and handles each by its command. The sender's tick stands in the last four bytes.
void NtShared::ntDecodeCmd(u8 aid, u8* buffer, int size) {
    if (aid >= MaxNodes) {
        netReport("ntDecodeCmd: unknown aid%d\n", aid);
        return;
    }
    if ((u32)size < 6) {
        return;
    }
    u8* packet = buffer;
    s32 remaining = size - 4;
    u8* end = buffer + size;
    g_NtShared->m_senderTick = getU32(end - 4);
    SyncPeer* peer = &g_NtShared->m_peers[aid];
    peer->m_status = 2;
    peer->m_receivedTick = OSGetTick();
    while (remaining > 2) {
        if (fn_80146F34(packet) == 0) {
            netReport("SY: Illegal UDP Header\n");
            NtReport::report("SY: Illegal  UDP Header");
            return;
        }
        if (packet[0] != 8) {
            if (g_NtShared->m_decodeCallback != NULL) {
                g_NtShared->m_decodeCallback(aid, buffer, remaining);
            }
            return;
        }
        if (aid == 0xFF) {
            NtReport::report("SY: Undefined SID");
            return;
        }
        int command = (packet[2] >> 2) & 0x3F;
        if (command >= 7) {
            netReport("SY: Illegal Net Command\n");
            NtReport::report("SY: Illegal Net Command");
            return;
        }
        int packetSize = getPacketSize(packet);
        switch (command) {
        case Command_ChildSync:
            ntChildSync(aid, remaining, packet);
            break;
        case Command_ChildSync2:
            ntChildSync2(aid, remaining, packet);
            break;
        case Command_ParentSyncRet:
            ntParentSyncRet(aid, remaining, packet);
            break;
        case Command_Data:
            ntCollectData(aid, remaining, packet);
            break;
        case Command_AckExit:
            ntAckExit(aid, remaining, packet);
            break;
        case 4:
        default:
            NtReport::report("SY: Illegal Pk Command");
            netReport("SY: Illegal Pk Command\n");
            return;
        }
        packet += packetSize;
        remaining -= packetSize;
    }
}

// Releases a complete request once every other active console has its data. Returns whether it was released.
bool NtShared::ntDeleteSession(SyncRequestNode* node) {
    if (node->m_state != Request_Complete) {
        return false;
    }
    if (node->m_isConsumed == 0) {
        return false;
    }
    SyncInfo* players = node->m_players;
    for (u8 i = 0; i < MaxNodes; i++) {
        if (i != lbl_8059E742 && m_peers[i].m_isActive != 0 && players[i].m_isAcknowledged == 0) {
            return false;
        }
    }
    if ((s16)(node->m_sequence - m_purgedSequence) > 0) {
        m_purgedSequence = node->m_sequence;
    }
    node->m_isConsumed = 0;
    node->m_isSent = 0;
    node->m_state = Request_Free;
    for (u8 i = 0; i < MaxNodes; i++) {
        node->m_players[i].clear();
    }
    freeRequest(node);
    return true;
}

// Whether the data of every active console has arrived.
static inline bool isReceived(NtShared* self, NtShared::SyncInfo* players) {
    for (int i = 0; i < NtShared::MaxNodes; i++) {
        if (self->m_peers[i].m_isActive != 0 && players[(u8)i].m_isReceived == 0) {
            return false;
        }
    }
    return true;
}

// Marks the requests that are complete. A console that is alone waits for no one.
void NtShared::ntTestChildReceived() {
    SyncInfo* players;
    ntCalcSRTT();
    if (m_nodeCount == 1) {
        for (SyncRequestNode* node = g_NtShared->m_tail; node != NULL; node = node->m_previous) {
            if ((u32)(node->m_state - Request_Produced) <= 1) {
                node->m_state = Request_Complete;
            }
        }
    } else {
        for (SyncRequestNode* node = g_NtShared->m_tail; node != NULL; node = node->m_previous) {
            if (node->m_state == Request_Sent) {
                players = node->m_players;
                if (isReceived(this, players)) {
                    node->m_state = Request_Complete;
                }
            }
        }
    }
}

// Whether every other console has answered the request to start. The request is sent again every 60 ms; a console that has not
// answered after 500 times is dropped.
bool NtShared::ntParentSyncTest() {
    bool isReady;
    SyncInfo* players;
    u32 tick = OSGetTick();
    SyncPeer* peer = m_peers;
    players = m_tail->m_players;
    isReady = true;
    for (u8 i = 0; i < MaxNodes; i++, peer++) {
        if (i != lbl_8059E742 && peer->m_isActive != 0 && players[i].m_isReceived == 0) {
            isReady = false;
            u32 sentTick = peer->m_sentTick;
            if (tick - sentTick > OS_MSEC_TO_TICKS(60)) {
                peer->m_retryCount++;
                if (peer->m_retryCount >= 500) {
                    netReport("同期開始時にSID%dが応答しませんでした\n", i, sentTick);
                    netMinReport("Nt:sync start err\n");
                    m_peers[i].m_isActive = 0;
                    updateNodes();
                    lbl_805A03A8->closeAID(i);
                    NtMatching::setErrorStatus(10);
                    peer->m_retryCount = 0;
                }
                peer->m_sentTick = tick;
                ntCmdRequestSync(true);
            }
        }
    }
    return isReady;
}

// Takes a free request node for the next sequence and fills it with this console's data and control signal. The node is given
// back when the game has no data yet.
void NtShared::ntProductData() {
    if (m_productWait > 0) {
        m_productWait--;
        return;
    }
    SyncRequestNode* node = allocRequest();
    if (node != NULL) {
        memset(node->m_data + m_playerDataSize * lbl_805A0418[0].m_start, 0, m_requestDataSize);
        void* data;
        u32 size;
        if (m_unk1BC == 0 && NtPutProductDataCallback != NULL) {
            NtPutProductDataCallback(&data, &size, m_productSequence);
            if (data == NULL) {
                netReport("no production data seq%d\n", m_productSequence);
                freeRequest(node);
                return;
            }
            if (size > (u32)m_localDataSize) {
                netReport("ntProductData: Too large local data size %d > %d\n", size, m_localDataSize);
            }
            memcpy(node->m_data + m_playerDataSize * lbl_805A0418[lbl_8059E742].m_start, data, size);
        }
        SyncInfo* own = &node->m_players[lbl_8059E742];
        own->m_producedTick = OSGetTick();
        node->m_sequence = m_productSequence++;
        node->m_state = Request_Produced;
        node->m_isSent = 0;
        for (u8 i = 0; i < MaxNodes; i++) {
            node->m_players[i].m_isReceived = 0;
            node->m_players[i].m_isAcknowledged = 0;
            if (i == lbl_8059E742) {
                node->m_players[lbl_8059E742].m_isReceived = 1;
                node->m_players[lbl_8059E742].m_isAcknowledged = 1;
            }
        }
        ntProductMakeControlSignal(node->m_sequence, &node->m_packet, own);
    }
}

// The control signal of this console: a requested stop or exit goes first, then the loaded files, then the stock of frames.
void NtShared::ntProductMakeControlSignal(u16 sequence, SyncPacket* packet, SyncInfo* info) {
    if (m_closeState != Close_None && m_closeStep == 0) {
        m_closeStep = 1;
        m_closeSequence = sequence;
        packet->m_type = Signal_Close;
        packet->m_value = m_closeState;
        packet->m_byte1 = m_closeReason;
        netReport("Send %s request at %d, reason %d\n", (m_closeState == Close_Stop) ? "stop" : "exit", sequence, m_closeReason);
    } else if (m_loadSyncQueue.getCount() > 0) {
        s32 offset = m_loadSyncQueue.m_read * m_loadSyncQueue.m_stride;
        u8* data = static_cast<u8*>(m_loadSyncQueue.m_buf);
        packet->m_type = Signal_LoadSync;
        packet->m_byte1 = *(u16*)(data + offset) >> 8;
        packet->m_byte2 = *(u16*)(data + offset);
        info->m_loadSyncId = *(u16*)(data + offset);
        info->m_senderTick = info->m_receivedTick = OSGetTick();
        m_loadSyncQueue.m_read = (m_loadSyncQueue.m_read + 1) % m_loadSyncQueue.m_capacity;
        netReport("Send    Load Sync CRC %.4X    Seq:%d\n", *(u16*)(data + offset), sequence);
    } else {
        packet->m_type = Signal_Value;
        packet->m_value = m_peers[lbl_8059E742].m_stock;
    }
    info->m_type = packet->m_type;
}

// Sends every other active console the acknowledged sequence, the echoed tick and up to 16 requests it has not acknowledged.
// A console that has been silent for 20 seconds is dropped. Returns -1 when there is no request.
int NtShared::ntSendData() {
    SyncRequestNode* node;
    u32 tick = OSGetTick();
    if (m_tail == NULL) {
        return -1;
    }
    s32 stride = m_localDataSize + sizeof(SyncPacket);
    SyncPeer* peer = m_peers;
    for (u8 i = 0; i < MaxNodes; i++, peer++) {
        if (i == lbl_8059E742 || peer->m_isActive == 0) {
            continue;
        }
        s32 elapsed = tick - peer->m_receivedTick;
        if (elapsed > (s32)OS_MSEC_TO_TICKS(20000)) {
            netReport("ntCmdSendData Timeout(%dms > %dms) sid%d\n", OS_TICKS_TO_MSEC((u32)elapsed), 20000, i);
            for (u32 j = 0; j < MaxNodes; j++) {
                netReport("ntCmdSendData current %.8X  acktime %.8X status %d\n", tick, m_peers[(u8)j].m_receivedTick, m_peers[(u8)j].m_status);
            }
            m_peers[i].m_isActive = 0;
            updateNodes();
            lbl_805A03A8->closeAID(i);
            releaseFileSyncs(this, i, 8888);
            netMinReport("Nt:sync mode err\n");
            NtMatching::setErrorStatus(10);
        } else {
            m_packetBuffer.unk8 = 0;
            u8* packet = static_cast<u8*>(m_packetBuffer.m_buf);
            setPacketId(packet);
            setPacketCommand(packet, Command_Data);

            u16 acknowledged = m_purgedSequence;
            SyncRequestNode* received = ntSearchPurgeSequenceContReceived(i);
            if (received != NULL) {
                acknowledged = received->m_sequence;
            }
            putU16(packet + 8, acknowledged);
            f32 advance = peer->m_acknowledgedSequence - acknowledged;
            g_NtShared->m_sequenceAdvance = (s16)(advance + (2.0f + (f32)OS_TICKS_TO_MSEC(g_NtShared->m_srtt) / FrameMsec));
            if (received != NULL && received->m_players[i].m_senderTick != 0) {
                putU32(packet + 4, received->m_players[i].m_senderTick + (OSGetTick() - received->m_players[i].m_receivedTick));
            } else {
                putU32(packet + 4, 0);
            }

            u32 count = 0;
            u8* data = packet + DataHeaderSize;
            node = m_tail;
            while (node != NULL) {
                if (node->m_players[i].m_isAcknowledged == 0) {
                    break;
                }
                node = node->m_previous;
            }
            if (node != NULL) {
                putU16(packet + 10, node->m_sequence);
                for (u32 left = 16; node != NULL && left != 0; left--) {
                    data[0] = reinterpret_cast<u8*>(&node->m_packet)[0];
                    data[1] = reinterpret_cast<u8*>(&node->m_packet)[1];
                    data[2] = reinterpret_cast<u8*>(&node->m_packet)[2];
                    memcpy(data + sizeof(SyncPacket), node->m_data + m_playerDataSize * lbl_805A0418[lbl_8059E742].m_start, m_localDataSize);
                    data += stride;
                    count++;
                    peer->m_retryCount = 0;
                    peer->m_status = 1;
                    peer->m_sentTick = tick;
                    node->m_state = Request_Sent;
                    node->m_isSent = 1;
                    node = node->m_previous;
                }
            }
            packet[12] = count;
            s32 packetSize = stride * count + DataHeaderSize;
            if (packetSize >= MaxDataPacketSize) {
                netReport("ntSendData: total packet size >= 0x400\n");
            } else {
                setPacketSize(packet, packetSize);
                appendPacket(&m_sendBuffers[i], m_packetBuffer.m_buf, packetSize);
            }
        }
    }
    return 0;
}

// Carries a stop out: the match ends after four times the largest stock of frames, at least 60 frames.
void NtShared::ntSetCloseWait(u16 aid, u8 reason) {
    f32 maxStock = 0.0f;
    SyncPeer* peer;
    u8 i;
    m_closeState = Close_Stop;
    m_closeStep = 2;
    m_closeReason = reason;
    peer = g_NtShared->m_peers;
    for (i = 0; i < MaxNodes; i++, peer++) {
        if (peer->m_isActive != 0) {
            if (maxStock < (f32)peer->m_stock) {
                maxStock = (f32)peer->m_stock;
            }
        }
    }
    m_closeWaitFrames = (s32)(4.0f * maxStock / 16666.666f);
    if (m_closeWaitFrames < 60) {
        m_closeWaitFrames = 60;
    }
}

// Hands the data of the next complete sequence to the game and carries out the control signals that came with it: stopping,
// a console leaving and file syncs. Without data for 1200 frames the match ends with error 10.
void NtShared::ntConsumeData() {
    if (m_consumeWait > 0) {
        m_consumeWait--;
        return;
    }
    ipNetworkProducer* producer = ipNetworkProducer::getInstance();
    if (m_unk1BC == 0 && producer->getCount() >= 1) {
        if (m_starvedFrames < 1200) {
            m_starvedFrames++;
            if (m_starvedFrames == 1200) {
                netReport("ntConsumeData: overflow ipNetworkProducer queue while %dsecond\n", 20);
                netMinReport("Nt:sync overflow\n");
                NtMatching::setErrorStatus(10);
            }
        }
        return;
    }
    m_starvedFrames = 0;
    SyncRequestNode* node = takeCompleteRequest(m_consumedData.m_buf);
    if (node == NULL) {
        return;
    }
    SyncInfo* own = &node->m_players[lbl_8059E742];
    m_consumedCount++;
    u32 elapsed = OSGetTick() - own->m_producedTick;
    m_averageDelay = (1.0 - 1.0 / 150.0) * (f32)m_averageDelay + 1.0 / 150.0 * (f32)elapsed;
    u32 frames = 1.0f + (f32)OS_TICKS_TO_MSEC(m_averageDelay) / FrameMsec;
    if (frames > 62) {
        frames = 62;
    }
    m_peers[lbl_8059E742].m_stock = frames;
    if (m_closeState == Close_Stop && m_closeStep == 1 && node->m_sequence == m_closeSequence) {
        ntSetCloseWait(lbl_8059E742, m_closeReason);
    }
    SyncInfo* player = node->m_players;
    for (u32 i = 0; i < MaxNodes; i++, player++) {
        if (player->m_closeState == Close_Stop) {
            if (m_closeStep != 2) {
                ntSetCloseWait((u8)i, player->m_reason);
            }
            break;
        } else if (player->m_closeState == Close_Exit) {
            m_peers[(u8)i].m_isActive = 0;
            u8* packet = static_cast<u8*>(g_NtShared->m_packetBuffer.m_buf);
            setPacketId(packet);
            setPacketSize(packet, 4);
            setPacketCommand(packet, Command_AckExit);
            lbl_805A03D4->pushback(i, packet, 4);
            if (NtExitCallback != NULL) {
                NtExitCallback(i, node->m_sequence, player->m_reason);
            }
            NtReport::report("sid %d was exit seq %d rea%d", (u8)i, node->m_sequence, player->m_reason);
            netReport("sid %d was exit at %d reason %d sidBitmap:0x%.1X\n", (u8)i, node->m_sequence, player->m_reason, m_nodeBitmap);
            m_peers[(u8)i].m_isActive = 0;
            updateNodes();
            lbl_805A03A8->closeAID(i);
            lbl_805A0434->requestDisconnectAIDBitmap(1 << (u8)i);
            releaseFileSyncs(this, i, node->m_sequence);
            g_muWifiInterfaceTask->clearPlayerLive(i, node->m_sequence);
        } else if (player->m_type == Signal_LoadSync) {
            ntRecvSyncLoadData(i, player->m_loadSyncId, player->m_receivedTick, node->m_sequence);
        }
    }
    if (m_nodeCount == 1) {
        flushFileSyncs(this, node->m_sequence);
    }
    if (m_closeStep == 2) {
        m_consumedCount = 0;
    }
    if (m_consumedCount != 0) {
        m_consumedSequence = node->m_sequence;
        if (m_closeStep == 0 && NtConsumedDataCallback != NULL) {
            NtConsumedDataCallback(static_cast<u16*>(m_consumedData.m_buf), m_consumedData.m_size, node->m_sequence);
        }
    }
}

// Sends the collected packets, the consoles with the most frames in stock first.
void NtShared::ntSendBuffer() {
    u8 isDone[MaxNodes];
    for (int i = 0; i < MaxNodes; i++) {
        isDone[i] = m_peers[i].m_isActive == 0;
    }
    while (true) {
        SyncPeer* peer;
        NtBuffer* buffer;
        buffer = m_sendBuffers;
        peer = m_peers;
        u8 maxStock = 0;
        int selected = -1;
        for (u8 i = 0; i < MaxNodes; i++, buffer++, peer++) {
            if (!isDone[i] && peer->m_isActive != 0 && buffer->unk8 != 0 && maxStock <= peer->m_stock) {
                maxStock = peer->m_stock;
                selected = i;
            }
        }
        if (selected >= 0) {
            isDone[selected] = true;
            NtBuffer* chosen = &m_sendBuffers[selected];
            lbl_805A03D4->pushback(selected, chosen->m_buf, chosen->unk8);
            chosen->unk8 = 0;
        }
        if (selected < 0) {
            break;
        }
    }
}

// Queues the checksum of a loaded file: the next control signals tell the other consoles that it is ready here.
void NtShared::ntRequestSyncLoadData(u16 id) {
    if (m_loadSyncQueue.getFreeCount() < 1) {
        netReport("ntRequestSyncLoadData: Error フレーム同期要求のキューがいっぱいです\n");
        return;
    }
    m_loadSyncQueue.push(id);
    netReport("Push    Load Sync CRC %.4X\n", id);
}

// Records that console aid reached file sync id. When every active console has reported the oldest open round of id, the
// sync is released (gfFileIOManager::syncCallback) and the entry cleared; otherwise a new round opens.
void NtShared::ntRecvSyncLoadData(u8 aid, u16 id, u32 tick, u16 sequence) {
    FileSyncEntry* entry;
    int i;
    u8 bit = 1 << aid;
    u8 lastRound = 0;
    u8 openRound = 0xFF;
    int open = -1;
    for (i = 0, entry = m_fileSyncs; i < MaxFileSyncs; entry++, i++) {
        if (entry->m_nodeBitmap != 0 && entry->m_id == id) {
            if (entry->m_nodeBitmap & bit) {
                if (lastRound < entry->m_round) {
                    lastRound = entry->m_round;
                }
            } else if (openRound > entry->m_round) {
                openRound = entry->m_round;
                open = i;
            }
        }
    }
    if (open >= 0) {
        FileSyncEntry* sync = &m_fileSyncs[open];
        sync->m_nodeBitmap |= bit;
        if ((m_nodeBitmap & sync->m_nodeBitmap) == m_nodeBitmap) {
            netReport("Complete     Sync CRC %.4X:%.2X Seq:%d\n", sync->m_id, sync->m_round, sequence);
            gfFileIOManager::syncCallback(0, sync->m_id);
            sync->clear();
        }
    } else {
        FileSyncEntry* entry = m_fileSyncs;
        for (int i = 0; i < MaxFileSyncs; i++, entry++) {
            if (entry->m_nodeBitmap == 0) {
                entry->m_id = id;
                entry->m_round = lastRound + 1;
                entry->m_nodeBitmap = bit;
                entry->m_tick = tick;
                netReport("Regist  Load Sync CRC %.4X:%.2X Seq:%d from SID%d%s\n", id, entry->m_round, sequence, aid,
                          aid == lbl_8059E742 ? " (own)" : "");
                return;
            }
        }
        netReport("ntRecvSyncLoadData: no more entry _syncRecvBufferw\n");
    }
}

// Starts the match, runs one frame of it, or ends it.
void NtShared::ntFrameTask() {
    if (gfErrorManager::getInstance()->m_isSuspended && m_error == 0) {
        m_error = 14;
        ntRequestExit(100);
        netReport("■System Error was occurred, request exit\n");
    }
    if (lbl_805A03E8 != 0) {
        return;
    }
    switch (m_status) {
    case Status_Start:
        m_consumeSequence = m_firstSequence + 1000;
        resetSequence(m_consumeSequence, 1);
        m_srtt = 7 * FrameMsec * (OS_TIME_SPEED / 1000);
        ntCmdRequestSync(false);
        m_status = Status_WaitChildren;
        break;
    case Status_WaitChildren:
        if (ntParentSyncTest()) {
            m_status = Status_Begin;
        }
        break;
    case Status_Begin: {
        resetSequence(m_consumeSequence, 0);
        notifySync(true);
        muWifiInterfaceTask* task = g_muWifiInterfaceTask;
        task->initPlayerLive();
        task->reOpenMatching();
        netReport("■同期通信の状態に入りました\n");
        m_status = Status_Running;
        break;
    }
    case Status_Running: {
        ntTestChildReceived();
        ntConsumeData();
        SyncRequestNode* node = g_NtShared->m_tail;
        while (node != NULL) {
            if (!ntDeleteSession(node)) {
                break;
            }
            node = node->m_previous;
        }
        ntProductData();
        m_sendTimer += lbl_805A0409;
        if (m_sendTimer >= 60) {
            m_sendTimer -= 60;
            ntSendData();
        }
        ntBufferControl();
        if (m_closeState >= Close_Stop && m_closeWaitFrames != 0) {
            m_closeWaitFrames--;
            if (m_closeState == Close_Stop) {
                if (m_closeWaitFrames != 0) {
                    break;
                }
                netReport("Stop complete, reason %d\n", m_closeReason);
                if (!m_isExitRequested) {
                    if (NtStopCallback != NULL) {
                        NtStopCallback(m_consumedSequence, m_closeReason);
                    }
                    ntStopSync();
                    break;
                }
                netReport("Exit中にStopされました!!\n");
            } else {
                int count = 0;
                for (u32 i = 0; i < MaxNodes; i++) {
                    if (i != lbl_8059E742 && g_NtShared->m_peers[i].m_isActive != 0 && g_NtShared->m_peers[i].m_isExitAcknowledged == 0) {
                        count++;
                    }
                }
                if (m_closeWaitFrames != 0 && count != 0) {
                    break;
                }
            }
            if (NtExitCallback != NULL) {
                NtExitCallback(lbl_8059E742, m_consumedSequence, m_closeReason);
            }
            ntStopSync();
            g_Network.disconnectAll(false);
            if (m_error != 0) {
                netMinReport("Nt:sync exit err%d\n", m_error);
            }
        }
        break;
    }
    }
    ntSendBuffer();
    for (int i = 0; i < MaxNodes; i++) {
        m_sendBuffers[i].unk8 = 0;
    }
    calcHealth();
}

static inline f32 clamp(f32 value, f32 min, f32 max) {
    if (value < min) {
        value = min;
    }
    if (value > max) {
        value = max;
    }
    return value;
}

// The average number of sequences the other consoles have acknowledged since the last call, and its smoothed value.
f32 NtShared::getAckAdvance() {
    f32 sum = 0.0f;
    f32 count = 0.0f;
    u16 acknowledged;
    SyncPeer* peer = g_NtShared->m_peers;
    for (u8 i = 0; i < MaxNodes; i++, peer++) {
        if (i != lbl_8059E742 && peer->m_isActive != 0) {
            acknowledged = peer->m_acknowledgedSequence;
            int difference = acknowledged - peer->m_lastAcknowledgedSequence;
            peer->m_lastAcknowledgedSequence = acknowledged;
            f32 advance = clamp((f32)difference, 0.0f, 60.0f);
            count += 1.0f;
            sum += advance;
        }
    }
    if (count > 0.0f) {
        sum /= count;
    }
    f64 average = sum;
    m_ackAdvance = sum;
    if (0.0f == m_averageAckAdvance) {
        m_averageAckAdvance = average;
    } else {
        m_averageAckAdvance = 119.0f * m_averageAckAdvance / 120.0f + (f32)average / 120.0f;
    }
    return sum;
}
