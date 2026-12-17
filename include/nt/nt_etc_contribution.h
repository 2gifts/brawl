#pragma once

#include <StaticAssert.h>
#include <gf/gf_thread.h>
#include <nt/etc/nt_etc_dwc.h>
#include <nt/nt_etc_sbs.h>
#include <revolution/OS/OSTime.h>
#include <sr/sr_common.h>
#include <types.h>

// Uploads one contribution (encrypted with gfCryptoAES) through DWC login and SBS on its own thread.
// The error interfaces sit at 0x340 (nteDWC/nteSBS errors), 0x344 (nteDWC startup error) and 0x348 (SBS end).
class nteContribution : public gfThread,
                        public nteWatchingErrorProc,
                        public nteDWCStartupErrorProc,
                        public nteWatchingEndProc {
public:
    // run() states (m_state).
    enum State {
        State_Succeeded = 0,
        State_Running = 1,
        State_Error = 2,
        State_UploadError = 3,
    };
    // m_job while no upload is queued.
    static const s32 Job_None = 100;

    bool m_isFinished;       // 0x34C
    s32 m_state;             // 0x350
    s32 m_job;               // 0x354: the nteSBS upload kind
    void* m_data;            // 0x358
    u32 m_dataSize;          // 0x35C
    Heaps::HeapType m_heap;  // 0x360
    nteDWC* m_dwc;           // 0x364
    nteSBS* m_sbs;           // 0x368
    bool m_isAborted;        // 0x36C
    s32 unk370;              // 0x370
    bool m_hasStartupError;  // 0x374
    s32 m_errorCode;         // 0x378
    bool m_hasNetError;      // 0x37C
    s32 m_uploadErrorCode;   // 0x380
    bool m_hasUploadError;   // 0x384
    // Milliseconds each wait may take (0 waits forever).
    s32 m_timeoutMs;         // 0x388

    nteContribution(Heaps::HeapType heap);
    ~nteContribution();
    virtual void run();
    virtual void showSOError(s32 code);
    virtual void showError(s32 code, s32 type);
    // HYPOTHESIS: callback arguments are word-sized notification and result codes.
    virtual void notifySBSEndProc(s32 notification, s32 result);
    // HYPOTHESIS: parameter types follow upload's pointer and word tests.
    bool upload(s32 kind, void* data, u32 size);
    bool isAbleToContribute();
    static bool isInfinityContribute();

    // HYPOTHESIS: inline wait-deadline test; true while the wait started at start may continue.
    bool isInTime(s64 start) {
        if (m_timeoutMs == 0) {
            return true;
        }
        return OSGetTime() <= start + OS_MSEC_TO_TICKS(m_timeoutMs);
    }
};
static_assert(sizeof(nteContribution) == 0x390, "Class is the wrong size!");
