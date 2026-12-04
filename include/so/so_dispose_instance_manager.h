#pragma once

// Local shadow of BrawlHeaders' so/so_dispose_instance_manager.h: the original plus a constructor for
// soDisposeInstanceEventObserver (the fighter manager constructs one as a base; the constructor registers
// through the virtual addObserver, as the fighter manager constructor shows).

#include <StaticAssert.h>
#ifdef SO_DISPOSE_INSTANCE_MANAGER_BUILDER
#include <so/so_array.h>
#include <so/templates/so_array_value_soDisposeInstanceTerm.h>
#endif
#include <so/event/so_event_presenter.h>
#include <types.h>

class soDisposeInstanceTerm;

#ifdef SO_DISPOSE_INSTANCE_MANAGER_BUILDER
class soDisposeInstanceEventObserver;

class soDisposeInstanceEventPresenter : public soEventPresenter<soDisposeInstanceEventObserver> {
public:
    soDisposeInstanceEventPresenter(s16 manageId, s16 unitId) : soEventPresenter<soDisposeInstanceEventObserver>(manageId, unitId) { }
    virtual ~soDisposeInstanceEventPresenter() { }
};
#endif

class soDisposeInstanceManager {
#ifdef SO_DISPOSE_INSTANCE_MANAGER_BUILDER
    u8 unk0[0x100];
    soDisposeInstanceEventPresenter m_presenter; // +0x100
    // The queue of models to dispose (soDisposeInstanceTerm array at +0x10C, the manager's own vtable pointer follows at +0xD0C).
    soArrayVector<soDisposeInstanceTerm, 255> m_terms;
#else
    u8 unk0[0xD0C];
#endif

public:
    virtual void notifyDrawDone();
    void req(const soDisposeInstanceTerm& term);

    // Dynamically allocate and populate *g_soDisposeInstanceManager
    static void create();
};
static_assert(sizeof(soDisposeInstanceManager) == 0xD10, "Class is wrong size!");

class soDisposeInstanceEventObserver : public soEventObserver<soDisposeInstanceEventObserver> {
public:
    soDisposeInstanceEventObserver() : soEventObserver<soDisposeInstanceEventObserver>(0) {
        initialize(-1, -1);
    }

    virtual void addObserver(short param1, s8 param2);
#ifdef SO_DISPOSE_INSTANCE_MANAGER_BUILDER
    virtual bool isObserv(u8 kind);
#else
    virtual bool isObserv(); // TODO
#endif
#ifdef SO_DISPOSE_INSTANCE_MANAGER_BUILDER
    virtual void notifyDisposeInstance(u8 kind, u8 subKind, int taskId);
#else
    virtual void notifyDisposeInstance(bool, int, int taskId);
#endif
    virtual void notifyDrawDone(); // TODO
    char _spacer1[2];
};
static_assert(sizeof(soDisposeInstanceEventObserver) == 12, "Class is wrong size!");

extern soDisposeInstanceManager* g_soDisposeInstanceManager;
