#define MU_NAME_CPP

#include <gf/gf_heap_manager.h>
#include <gf/gf_pad_system.h>
#include <memory.h>
#include <string.h>
#include <types.h>

#include <mu/menu.h>
#include <mu/mu_name.h>

extern "C" int fn_802253B4(int channel, const u16** name);
extern "C" void fn_80225454(const u16* name);
extern char* g_muNameRemoteMagic;

// The bytes of the status of the pad system: bit 7 of the byte at 0x35 says that the request for the game data of the Wii Remote
// is over, and the code at 0xB6C is how it ended.
static inline bool isGameDataRequestOver() {
    return g_gfPadSystem->m_flags35.f7 != 0;
}

static inline bool wcscmpEqual(const u16* a, const u16* b) {
    while (*a != 0 || *b != 0) {
        if (*a != *b) {
            return false;
        }
        a++;
        b++;
    }
    return true;
}

static inline bool isBufZero(const u8* p) {
    for (int i = 0; i < 0x3C; i++, p++) {
        if (*p != 0) {
            return false;
        }
    }
    return true;
}

static inline int getGameDataRequestCode() {
    return g_gfPadSystem->m_gameData;
}

// What the Wii Remote has to keep as the name of its owner, so that the game can tell its own data.
static const int sGameDataSize = 0x40;

static char s_remoteTaskName[] = "MuNameRemoteTask";

muNameRemoteTask* muNameRemoteTask::create() {
    muNameRemoteTask* task = new (Heaps::MenuInstance) muNameRemoteTask();
    wchar_t owner[0x18];
    Message::utf8to16(owner, g_muNameRemoteMagic);
    fn_80225454(reinterpret_cast<const u16*>(owner));
    return task;
}

inline muNameRemoteTask::muNameRemoteTask() : gfTask(s_remoteTaskName, Category_Menu, 0xF, 8, true) {
    m_pad = 0;
    m_wait = 0;
    m_readRetries = 0;
    m_writeRetries = 0;
    m_result = 0;
    m_state = State_Idle;
    m_verifying = false;
    unk2C_b1 = false;
    memset(m_readBuf, 0, sizeof(m_readBuf));
    memset(m_writeBuf, 0, sizeof(m_writeBuf));
}

muNameRemoteTask::~muNameRemoteTask() {
}

void muNameRemoteTask::processDefault() {
    switch (m_state) {
    case State_Reading:
        readProcess();
        break;
    case State_Writing:
        writeProcess();
        break;
    }
}

// Starts to read what the Wii Remote keeps.
void muNameRemoteTask::read() {
    m_readRetries = 0;
    m_wait = 0;
    g_gfPadSystem->readGameDataRequest(m_pad & 0xFF, reinterpret_cast<int>(m_readBuf), sGameDataSize, 0);
    m_result = 1;
    m_state = State_Reading;
}

static inline bool checkRemoteSum(const u8* buf) {
    const u8* q = buf;
    u32 sum = 0;
    for (int i = 0; i < 0x3C; i++, q++) {
        sum += *q;
    }
    if (*reinterpret_cast<const u32*>(buf + 0x3C) == sum) {
        return true;
    }
    return false;
}

// How the request for the data ended: the data has to belong to the game (the owner name of the Wii Remote and a sum of the bytes
// are checked).
int muNameRemoteTask::getReadStatus() {
    if (!isGameDataRequestOver()) {
        return Status_Busy;
    }
    int code = getGameDataRequestCode();
    if (code != 0) {
        switch (code) {
        case -5:
            return Status_Unknown3;
        case -6:
            return Status_Unknown4;
        case -3:
        default:
            return Status_NoRemote;
        }
    }
    const u16* ownerName;
    if (fn_802253B4(m_pad, &ownerName) != 0) {
        return Status_BadData;
    }
    wchar_t magic[0x12];
    Message::utf8to16(magic, g_muNameRemoteMagic);
    if (!wcscmpEqual(ownerName, reinterpret_cast<const u16*>(magic))) {
        return Status_BadData;
    }
    if (isBufZero(m_readBuf)) {
        return Status_BadData;
    }
    if (!checkRemoteSum(m_readBuf)) {
        return Status_BadData;
    }
    return Status_Ok;
}

void muNameRemoteTask::readProcess() {
    if (m_wait > 0) {
        if (--m_wait <= 0) {
            g_gfPadSystem->readGameDataRequest(m_pad & 0xFF, reinterpret_cast<int>(m_readBuf), sGameDataSize, 0);
        }
        return;
    }
    int status = getReadStatus();
    if (status == Status_Busy) {
        return;
    }
    if (status == Status_Ok) {
        m_result = 0;
        m_state = State_Idle;
        return;
    }
    if (m_readRetries >= 3) {
        m_result = status;
        m_state = State_Idle;
        return;
    }
    m_readRetries++;
    m_wait = 5;
}

// Starts to write the name to the Wii Remote (the sum of the bytes is added to the data).
void muNameRemoteTask::write(const muNameRemoteData* data) {
    m_writeRetries = 0;
    m_verifying = false;
    *reinterpret_cast<muNameRemoteData*>(m_writeBuf) = *data;
    u32 sum = 0;
    const u8* p = m_writeBuf;
    for (int i = 0; i < 0x3C; i++, p++) {
        sum += *p;
    }
    *reinterpret_cast<u32*>(&m_writeBuf[0x3C]) = sum;
    g_gfPadSystem->writeGameDataRequest(m_pad & 0xFF, reinterpret_cast<int>(m_writeBuf), sGameDataSize, 0);
    m_result = 1;
    m_state = State_Writing;
    m_verifying = false;
}

// Waits for the write, then reads the data back and compares it; a write that failed is tried again up to 3 times.
void muNameRemoteTask::writeProcess() {
    if (m_verifying) {
        int status = getReadStatus();
        if (status == Status_Busy) {
            return;
        }
        if (status == Status_Ok && memcmp(m_readBuf, m_writeBuf, sGameDataSize) == 0) {
            m_result = 0;
            m_state = State_Idle;
            return;
        }
        if (m_writeRetries >= 3) {
            m_result = Status_Failed;
            m_state = State_Idle;
            return;
        }
        g_gfPadSystem->writeGameDataRequest(m_pad & 0xFF, reinterpret_cast<int>(m_writeBuf), sGameDataSize, 0);
        m_verifying = false;
        m_wait = 0;
        m_writeRetries++;
        return;
    }
    if (m_wait > 0) {
        if (--m_wait <= 0) {
            g_gfPadSystem->writeGameDataRequest(m_pad & 0xFF, reinterpret_cast<int>(m_writeBuf), sGameDataSize, 0);
        }
        return;
    }
    int status;
    if (!g_gfPadSystem->m_flags35.f7) {
        status = Status_Busy;
    } else {
        status = Status_Ok;
        if (getGameDataRequestCode() != 0) {
            status = Status_Failed;
        }
    }
    if (status == Status_Busy) {
        return;
    }
    if (status == Status_Ok) {
        m_readRetries = 0;
        m_wait = 0;
        g_gfPadSystem->readGameDataRequest(m_pad & 0xFF, reinterpret_cast<int>(m_readBuf), sGameDataSize, 0);
        m_result = 1;
        m_verifying = true;
        return;
    }
    if (m_writeRetries >= 3) {
        m_result = status;
        m_state = State_Idle;
        return;
    }
    m_writeRetries++;
    m_wait = 5;
}
