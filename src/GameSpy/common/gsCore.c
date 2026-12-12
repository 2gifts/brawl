#include <types.h>
#include <string.h>
#include <GameSpy/common/gsCore.h>

// HYPOTHESIS: the static core manager (gsiGetStaticCore in the SDK).
GSCoreMgr lbl_805348E0 = { 0 };

// HYPOTHESIS: gsiCoreCancelTask, inlined into gsCoreTaskThink.
static inline void gsiCoreCancelTaskInl(GSTask* theTask) {
    GSCoreMgr* aCore = &lbl_805348E0;

    fn_8035D24C(&aCore->mQueueCrit);
    if (theTask->mIsRunning) {
        if (!theTask->mIsCanceled) {
            theTask->mIsCanceled = 1;
            if (theTask->mCancelFunc) {
                theTask->mCancelFunc(theTask->mTaskData);
            }
        }
    }
    fn_8035D250(&aCore->mQueueCrit);
}

// Function bodies below are derived from https://github.com/jj-link/brawl, where each
// one was matched in a translation unit of its own; they follow the GameSpy SDK's
// gsCore.c.

// TODO: clean up, give variables real names
void fn_8035E380(void) {
    fn_8035D254(&lbl_805348E0.mQueueCrit);
}

// TODO: clean up, give variables real names
void fn_8035E390(void) {
    GSCoreMgr* aCore = &lbl_805348E0;

    while (aCore->mIsShuttingDown) {
        msleep(100);
    }
    if (gsiInterlockedIncrement(&aCore->mRefCount) == 1) {
        if (!aCore->mIsStaticInitComplete) {
            fn_8035D248(&aCore->mQueueCrit);
            atexit(fn_8035E380);
            aCore->mIsStaticInitComplete = 1;
        }
        fn_8035D24C(&aCore->mQueueCrit);
        fn_8035D250(&aCore->mQueueCrit);
        while (aCore->mIsShuttingDown) {
            msleep(100);
        }
        memset(aCore->mTaskArray, 0, sizeof(aCore->mTaskArray));
        ghttpStartup();
        aCore->mIsInitialized = 1;
        return;
    }
    while (!aCore->mIsStaticInitComplete) {
        msleep(100);
    }
    fn_8035D24C(&aCore->mQueueCrit);
    fn_8035D250(&aCore->mQueueCrit);
    while (!aCore->mIsInitialized) {
        msleep(100);
    }
}

// TODO: clean up, give variables real names
int fn_8035E848(void) {
    GSCoreMgr* aCore = &lbl_805348E0;

    int result;

    if (aCore->mIsShuttingDown) {
        return 1;
    }
    result = 0;
    if (aCore->mRefCount == 0) {
        result = 2;
    }
    return result;
}

// TODO: clean up, give variables real names
void fn_8035E87C(GSTask* task, u32 timeoutMs) {
    GSCoreMgr* aCore = &lbl_805348E0;
    int aTaskSlot = -1;
    int i;

    task->mIsCallbackPending = 1;
    task->mIsStarted = 1;
    task->mIsRunning = 1;
    task->mTimeout = timeoutMs;
    task->mStartTime = current_time();
    if (task->mExecuteFunc) {
        task->mExecuteFunc(task->mTaskData);
    }
    fn_8035D24C(&aCore->mQueueCrit);
    for (i = 0; i < GSICORE_MAXTASKS; i++) {
        if (aCore->mTaskArray[i] == NULL) {
            aTaskSlot = i;
            break;
        }
    }
    aCore->mTaskArray[aTaskSlot] = task;
    fn_8035D250(&aCore->mQueueCrit);
}

// TODO: clean up, give variables real names
GSTask* fn_8035EA18(void) {
    GSTask* aTask;

    aTask = gsimalloc(sizeof(GSTask));
    if (aTask == NULL) {
        return NULL;
    }
    memset(aTask, 0, sizeof(GSTask));
    aTask->mAutoThink = 1;
    return aTask;
}

void gsCoreThink(u32 timeoutMs) {
    GSCoreMgr* aCore = &lbl_805348E0;
    u32 startTime;
    int i;
    int allTasksDone = 1;

    if (aCore->mIsInitialized) {
        fn_8035D24C(&aCore->mQueueCrit);
        startTime = current_time();
        for (i = 0; i < GSICORE_MAXTASKS; i++) {
            GSTask* task = aCore->mTaskArray[i];
            if (task != NULL) {
                allTasksDone = 0;
                if (task->mAutoThink == 1) {
                    gsCoreTaskThink(task);
                }
            }
            if (timeoutMs != 0 && current_time() - startTime > timeoutMs) {
                break;
            }
        }
        if (aCore->mIsShuttingDown) {
            if (allTasksDone) {
                ghttpCleanup();
                aCore->mIsShuttingDown = 0;
            }
        }
        fn_8035D250(&aCore->mQueueCrit);
    }
}

// HYPOTHESIS: results 1 = in progress, 3 = timed out, 4 = finished.
int gsCoreTaskThink(GSTask* theTask) {
    GSCoreMgr* aCore = &lbl_805348E0;
    int aResult = 0;
    int aCleanup;
    int i;

    if (theTask == NULL) {
        return 4;
    }
    if (theTask->mIsRunning) {
        if (theTask->mThinkFunc) {
            aResult = theTask->mThinkFunc(theTask->mTaskData);
        }
    }
    if (!theTask->mIsCanceled) {
        if (aResult == 1) {
            if (theTask->mTimeout != 0) {
                if (current_time() - theTask->mStartTime > theTask->mTimeout) {
                    gsiCoreCancelTaskInl(theTask);
                    if (theTask->mIsCallbackPending) {
                        theTask->mIsCallbackPending = 0;
                        if (theTask->mCallbackFunc) {
                            theTask->mCallbackFunc(theTask->mTaskData, 3);
                        }
                    }
                }
            }
            goto done;
        }
    }
    if (aResult != 1) {
        aCleanup = 1;
        if (theTask->mIsRunning) {
            if (theTask->mIsCallbackPending) {
                theTask->mIsCallbackPending = 0;
                if (theTask->mCallbackFunc) {
                    theTask->mCallbackFunc(theTask->mTaskData, aResult);
                }
            }
            theTask->mIsRunning = 0;
        }
        if (theTask->mCleanupFunc) {
            aCleanup = theTask->mCleanupFunc(theTask->mTaskData);
        }
        if (aCleanup) {
            fn_8035D24C(&aCore->mQueueCrit);
            for (i = 0; i < GSICORE_MAXTASKS; i++) {
                if (aCore->mTaskArray[i] == theTask) {
                    aCore->mTaskArray[i] = NULL;
                    gsifree(theTask);
                    break;
                }
            }
            fn_8035D250(&aCore->mQueueCrit);
            return 4;
        }
    }
done:
    return 1;
}

// HYPOTHESIS: gsCoreShutdown, kept under its fn_ name for the callers.
void fn_8035E76C(void) {
    GSTask* task;
    GSCoreMgr* aCore = &lbl_805348E0;
    int i;

    if (aCore->mIsInitialized) {
        fn_8035D24C(&aCore->mQueueCrit);
        if (gsiInterlockedDecrement((s32*)aCore) != 0) {
            fn_8035D250(&aCore->mQueueCrit);
            return;
        }
        aCore->mIsShuttingDown = 1;
        for (i = 0; i < GSICORE_MAXTASKS; i++) {
            task = aCore->mTaskArray[i];
            if (task != NULL) {
                gsiCoreCancelTaskInl(task);
            }
        }
        fn_8035D250(&aCore->mQueueCrit);
    }
}
