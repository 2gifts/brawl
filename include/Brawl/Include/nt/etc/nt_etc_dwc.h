#pragma once

#include <StaticAssert.h>
#include <gf/gf_task.h>
#include <nt/etc/nt_etc_so.h>
#include <revolution/OS/OSMutex.h>
#include <types.h>

class nteWatchingErrorProc;

// HYPOTHESIS (class name): the owner's SO startup error callback; nteDWC::notifyDoneSOProc passes it the negated
// NET startup error. The method name showSOError is from the map (nteContribution::showSOError)
// (nteContribution implements it).
class nteDWCStartupErrorProc {
public:
    virtual void showSOError(s32 code) = 0;
};

class nteDWC : public gfTask, public nteSODone {
    // The owners (nteContribution) install their callbacks directly.
    friend class nteContribution;

    OSMutex m_mutex;
    u32 m_loggedIn;
    nteDWCStartupErrorProc* unk60;
    // The DWC error callback, called with (error code, error type) like nteSBS's.
    nteWatchingErrorProc* unk64;
    bool m_initialized;
    u32 unk6C; // TODO: it's an index into a URL table
    nteSO m_socketHandler;
    const char* m_name;
    u32 m_appCode;

public:
    nteDWC();
    virtual void processDefault();
    virtual ~nteDWC();
    virtual void notifyDoneSOProc(nteSODone::NotifType nType, s32 code);

    bool startupDWC();
    bool finishDWC();
    bool login(s32 p1, s32 p2, s32 p3, s32 p4);
    bool logout();
    bool isOnline() const;
    bool isInitialized() const { return m_initialized; }
    // Static: nteContribution::run and nteCheckData call it without an object.
    static s64 getTime();

    static void* AllocEx(int heap, size_t size, int align);
    static void FreeEx(int heap, void*, int unused = 0);
    static void callbackLogin(s32 p1, s32 p2, void* p3);
};
static_assert(sizeof(nteDWC) == 0x3C8, "Class is wrong size!");
