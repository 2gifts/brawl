#include <types.h>
#include <nw4r/ut.h>

#include <revolution/OS.h>

namespace nw4r {
namespace ut {

NW4R_UT_RTTI_DEF_DERIVED(DvdLockedFileStream, DvdFileStream);

bool DvdLockedFileStream::sInitialized = false;
OSMutex DvdLockedFileStream::sMutex;
OSThreadQueue DvdLockedFileStream::sThreadQueue;

void DvdLockedFileStream::InitMutex_() {
    BOOL enabled = OSDisableInterrupts();

    if (!sInitialized) {
        OSInitMutex(&sMutex);
        OSInitThreadQueue(&sThreadQueue);
        sInitialized = true;
    }

    OSRestoreInterrupts(enabled);
}

DvdLockedFileStream::DvdLockedFileStream(s32 entrynum)
    : DvdFileStream(entrynum), mCancelFlag(false) {
    InitMutex_();
}

DvdLockedFileStream::DvdLockedFileStream(const DVDFileInfo* pInfo, bool close)
    : DvdFileStream(pInfo, close), mCancelFlag(false) {
    InitMutex_();
}

DvdLockedFileStream::~DvdLockedFileStream() {}

static inline bool LockMutex_(OSMutex* pMutex, OSThreadQueue* pQueue, const bool& rCancel) {
    BOOL enabled = OSDisableInterrupts();

    while (!OSTryLockMutex(pMutex)) {
        OSSleepThread(pQueue);

        if (rCancel) {
            OSRestoreInterrupts(enabled);
            return false;
        }
    }

    OSRestoreInterrupts(enabled);
    return true;
}

static inline void UnlockMutex_(OSMutex* pMutex, OSThreadQueue* pQueue) {
    BOOL enabled = OSDisableInterrupts();
    OSUnlockMutex(pMutex);
    OSWakeupThread(pQueue);
    OSRestoreInterrupts(enabled);
}

s32 DvdLockedFileStream::Read(void* pDst, u32 size) {
    if (!LockMutex_(&sMutex, &sThreadQueue, mCancelFlag)) {
        return -3;
    }

    s32 result = DvdFileStream::Read(pDst, size);
    UnlockMutex_(&sMutex, &sThreadQueue);
    return result;
}

s32 DvdLockedFileStream::Peek(void* pDst, u32 size) {
    if (!LockMutex_(&sMutex, &sThreadQueue, mCancelFlag)) {
        return -3;
    }

    s32 result = DvdFileStream::Peek(pDst, size);
    UnlockMutex_(&sMutex, &sThreadQueue);
    return result;
}

// BYTES: the original epilogue restores LR before r31, which the peephole pass reorders
#pragma push
#pragma peephole off
void DvdLockedFileStream::Close() {
    DvdFileStream::Close();
    mCancelFlag = false;
}
#pragma pop

void DvdLockedFileStream::Cancel() {
    BOOL enabled = OSDisableInterrupts();
    mCancelFlag = true;
    OSWakeupThread(&sThreadQueue);
    OSRestoreInterrupts(enabled);
    DvdFileStream::Cancel();
}

} // namespace ut
} // namespace nw4r
