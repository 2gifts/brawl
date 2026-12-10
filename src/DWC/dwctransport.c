#include <types.h>

// HYPOTHESIS: Brawl's DWC transport connection layout, stride 0x48, sendState at 0x1C.
typedef struct DWCTransportConnectionView
{
    u8* sendBuffer;
    u8* recvBuffer;
    int recvBufferSize;
    int sendingSize;
    int recvingSize;
    int requestSendSize;
    int requestRecvSize;
    u8 sendState;
    u8 recvState;
    u8 lastRecvState;
    u8 pads[3];
    u16 lastRecvType;
    u8 unk24[4];
    s64 recvTick;
    int recvTickEnabled;
    u8 unk34[0xC];
    s64 lastRecvTick;
} DWCTransportConnectionView;

// HYPOTHESIS: Brawl's DWC transport info, 32 connections followed by callbacks.
typedef struct DWCTransportInfoView
{
    DWCTransportConnectionView connections[32];
    void* sendCallback;
    void* recvCallback;
    void* recvTimeoutCallback;
    void (*pingCallback)(int latency, u8 aid);
    u16 sendSplitMax;
} DWCTransportInfoView;

// HYPOTHESIS: untyped placeholders for the zero-initialized .sbss of this unit, sizes and order from the original layout.
DWCTransportInfoView* lbl_805A0FB0[2] __attribute__((aligned(4))) = { 0 };

extern void* memset(void*, int, unsigned long);
extern s64 OSGetTime(void);
extern u8 DWCi_GetConnectionAID(void* connection);
extern void DWC_Printf(unsigned long level, const char* format, ...);

int DWC_SetUserRecvCallback(void* callback)
{
    if (lbl_805A0FB0[0] == 0)
    {
        return 0;
    }
    lbl_805A0FB0[0]->recvCallback = callback;
    return 1;
}

void DWCi_InitTransport(DWCTransportInfoView* info)
{
    lbl_805A0FB0[0] = info;
    memset(info, 0, sizeof(DWCTransportInfoView));
    lbl_805A0FB0[0]->sendSplitMax = 0x5B9;
}

void DWCi_ResetLastSomeDataRecvTimeByAid(u8 aid)
{
    lbl_805A0FB0[0]->connections[aid].lastRecvTick = OSGetTime();
}

void DWCi_PingCallback(void* connection, int latency)
{
    if (lbl_805A0FB0[0]->pingCallback != 0)
    {
        lbl_805A0FB0[0]->pingCallback(latency, DWCi_GetConnectionAID(connection));
    }
}

int DWC_SetRecvBuffer(u8 aid, u8* recvBuffer, int size)
{
    DWCTransportConnectionView* connection = &lbl_805A0FB0[0]->connections[aid];
    if ((int)connection->recvState == 2)
    {
        DWC_Printf(0x10000, "+++ Cannot set recv buffer\n");
        return 0;
    }
    connection->recvBuffer = recvBuffer;
    connection->recvBufferSize = size;
    connection->recvState = 1;
    connection->recvingSize = 0;
    connection->requestRecvSize = 0;
    return 1;
}

// TODO: clean up, give variables real names

void fn_8034EAB8(int arg0)
{
    int off;

    if (lbl_805A0FB0[0] == 0) {
        return;
    }
    off = arg0 * 0x48;
    *(int *)((char *)lbl_805A0FB0[0] + off + 0xC) = 0;
    *(int *)((char *)lbl_805A0FB0[0] + off + 0x10) = 0;
    *(int *)((char *)lbl_805A0FB0[0] + off + 0x14) = 0;
    *(int *)((char *)lbl_805A0FB0[0] + off + 0x18) = 0;
    *(unsigned char *)((char *)lbl_805A0FB0[0] + off + 0x1C) = 0;
    if (*(unsigned char *)((char *)lbl_805A0FB0[0] + off + 0x1D) != 0) {
        *(unsigned char *)((char *)lbl_805A0FB0[0] + off + 0x1D) = 1;
    }
    *(short *)((char *)lbl_805A0FB0[0] + off + 0x22) = 0;
}

// TODO: clean up, give variables real names
/* jj_8034EB74 */
#define lbl_805A0FB0 (*(int*)&lbl_805A0FB0)

void DWCi_ShutdownTransport(void) {
    lbl_805A0FB0 = 0;
}
#undef lbl_805A0FB0


extern int DWCi_IsError(void);
extern int DWC_IsValidAID(u8 aid);
extern void* DWCi_GetGT2Connection(u8 aid);
extern int gt2Send(void* connection, const void* message, int len, int reliable);

int DWC_SendUnreliable(u8 aid, const void* buffer, int size)
{
    if (DWCi_IsError()) {
        return 0;
    }
    if (!DWC_IsValidAID(aid)) {
        DWC_Printf(8, "aid %d is now unavailable.\n", aid);
        return 0;
    }
    if (size > lbl_805A0FB0[0]->sendSplitMax) {
        DWC_Printf(0x8000, "+++ SendUnreliable size is too large ( %d > %d )\n", size, lbl_805A0FB0[0]->sendSplitMax);
        return 0;
    }
    gt2Send(DWCi_GetGT2Connection(aid), buffer, size, 0);
    if (lbl_805A0FB0[0]->sendCallback != 0) {
        ((void (*)(int, u8))lbl_805A0FB0[0]->sendCallback)(size, aid);
    }
    return 1;
}

extern void DWCi_SetError(int lastError, int errorCode);
extern void DWCi_Np_CPUCopyFast(void* destination, const void* source, u32 size);
extern int gt2GetIncomingBufferFreeSpace(void* connection);


void fn_8034EB80(void* connection, u8* message, int size);

void fn_8034E5D4(void* connection, u8* message, int size, int reliable)
{
    DWCTransportConnectionView* conn;
    u8 aid;

    if (lbl_805A0FB0[0] == 0) {
        return;
    }
    if (message == 0 || size == 0) {
        DWC_Printf(8, "Recv NULL message %x, size = %d\n", message, size);
        return;
    }
    aid = DWCi_GetConnectionAID(connection);
    conn = &lbl_805A0FB0[0]->connections[aid];
    conn->lastRecvTick = OSGetTime();
    if (reliable) {
        fn_8034EB80(connection, message, size);
        return;
    }
    aid = DWCi_GetConnectionAID(connection);
    conn = &lbl_805A0FB0[0]->connections[aid];
    if (conn->recvBuffer != 0 && conn->recvBufferSize >= size) {
        DWCi_Np_CPUCopyFast(conn->recvBuffer, message, size);
    } else {
        DWC_Printf(0x10000, "Recv data size is too large (%d > %d)\n", size, conn->recvBufferSize);
        return;
    }
    if (lbl_805A0FB0[0]->recvCallback != 0) {
        ((void (*)(u8, u8*, int))lbl_805A0FB0[0]->recvCallback)(aid, conn->recvBuffer, size);
    }
    if (lbl_805A0FB0[0]->recvTimeoutCallback != 0 && conn->recvTickEnabled) {
        conn->recvTick = OSGetTime();
    }
}

// HYPOTHESIS: Brawl's DWC transport header layout, as DWCstTransportHeader.
typedef struct DWCTransportHeaderView
{
    int size;
    u16 type;
    char magicStrings[2];
} DWCTransportHeaderView;

extern int memcmp(const void* a, const void* b, unsigned long n);

void DWCs_RecvDataHeader(u8 aid, const u8* message, int size)
{
    DWCTransportConnectionView* conn = &lbl_805A0FB0[0]->connections[aid];
    DWCTransportHeaderView header;
    DWCTransportHeaderView check;
    u16 type;
    u32 tmp;
    u32 data;
    u16 sdata;

    conn->lastRecvState = conn->recvState;
    DWCi_Np_CPUCopyFast(&check, message, sizeof(DWCTransportHeaderView));
    if (memcmp(check.magicStrings, "DT", 2) == 0) {
        type = (u16)((check.type >> 8) | (check.type << 8));
    } else {
        type = 0;
    }

    switch (type) {
    case 1:
        if (size != sizeof(DWCTransportHeaderView)) {
            DWC_Printf(0x10000, "+++ Invalid header from aid %d\n", aid);
            return;
        }
        DWCi_Np_CPUCopyFast(&header, message, sizeof(DWCTransportHeaderView));
        data = (u32)header.size;
        tmp = ((data >> 8) & 0x00FF00FF) | ((data << 8) & 0xFF00FF00);
        header.size = (int)((tmp >> 16) | (tmp << 16));
        sdata = header.type;
        header.type = (u16)((sdata >> 8) | (sdata << 8));
        conn->requestRecvSize = header.size;
        conn->recvingSize = 0;
        if (conn->recvBuffer != 0 && conn->recvBufferSize >= conn->requestRecvSize) {
            conn->recvState = 2;
        } else {
            conn->recvState = 4;
        }
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        DWC_Printf(0x10000, "Received system header(%d).\n", type);
        conn->recvState = 3;
        break;
    default:
        DWC_Printf(0x10000, "+++ Invalid header from aid %d\n", aid);
        break;
    }
    conn->lastRecvType = type;
}

void fn_8034EEC4(u8 aid, const u8* buffer, int size)
{
    int offset = aid * sizeof(DWCTransportConnectionView);
    DWCTransportConnectionView* conn = (DWCTransportConnectionView*)((u8*)lbl_805A0FB0[0]->connections + offset);
    int requestSize;
    int state;

    if ((int)conn->recvState == 2) {
        if (conn->recvingSize + size > conn->recvBufferSize) {
            DWC_Printf(2, "Recv buffer over flow.\n");
            DWCi_SetError(6, -97620);
            return;
        }
        DWCi_Np_CPUCopyFast(conn->recvBuffer + conn->recvingSize, buffer, size);
    }
    conn->recvingSize += size;
    state = ((DWCTransportConnectionView*)((u8*)lbl_805A0FB0[0]->connections + offset))->recvState;
    DWC_Printf(0x10000, "aid = %d size = %d/%d state = %d incoming buffer = %d\n", aid, conn->recvingSize, conn->requestRecvSize, state, gt2GetIncomingBufferFreeSpace(DWCi_GetGT2Connection(aid)));
    requestSize = conn->requestRecvSize;
    if (conn->recvingSize == requestSize) {
        conn->recvState = 1;
        conn->recvingSize = 0;
        conn->requestRecvSize = 0;
        if (lbl_805A0FB0[0]->recvCallback != 0) {
            ((void (*)(u8, u8*, int))lbl_805A0FB0[0]->recvCallback)(aid, conn->recvBuffer, requestSize);
        }
    }
    if (lbl_805A0FB0[0]->recvTimeoutCallback != 0 && conn->recvTickEnabled) {
        conn->recvTick = OSGetTime();
    }
}
