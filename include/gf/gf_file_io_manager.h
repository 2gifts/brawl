// Local BrawlHeaders shadow: declare the verified replay synchronization API.
#pragma once

#include <StaticAssert.h>
#include <gf/gf_thread.h>
#include <gf/gf_file_io_request.h>
#include <types.h>

class utBitArray;

// The fixed set of requests the manager hands out: a bit set of the ones in use and the request storage.
// HYPOTHESIS: names.
struct gfFileIORequestPool {
    s32 unk0;
    utBitArray* m_usedBits;
    gfFileIORequest* m_requests;
};

class gfFileIOManager {
public:
    s32 m_state; // HYPOTHESIS: 1 once the manager is running
    gfThread* m_thread;
    gfFileIORequestQueue* m_queue1;
    gfFileIORequestQueue* m_queue2;
    gfFileIORequestPool* m_requestPool; // 0x10
    // HYPOTHESIS: sync commands that arrived before their read request.
    struct SyncCommand {
        u8 command;
        u8 unk1;
        u16 value;
    };
    utQueue<SyncCommand, 32> m_syncCommands; // 0x14
    bool unk98 : 1;
    bool m_isIdle : 1;   // HYPOTHESIS: 0x40, result of update
    bool unk98_b5 : 1;   // HYPOTHESIS
    bool unk98_b4 : 1;   // HYPOTHESIS
    u8 unk99[0x3];
public:
    u32 getNumActiveRequests() { return m_queue1->getSize(); };

    void setSyncMode(bool enable);

    gfFileIORequest* allocRequest();
    bool freeRequest(gfFileIORequest* req);
    void push(gfFileIORequest* req);
    gfFileIOManager();
    static gfFileIOManager* create();
    static void syncCallback(u8 command, u16 value);
    void callback(u8 command, u16 value);
};
static_assert(sizeof(gfFileIOManager) == 0x9c, "Wrong size for class!");

extern gfFileIOManager* g_gfFileIOManager;

class gfFileIOReplayCallback {
public:
    virtual int notify_SyncCommand(u8 command, u16 value);
};
