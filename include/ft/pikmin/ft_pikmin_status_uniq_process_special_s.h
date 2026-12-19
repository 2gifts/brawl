#pragma once

// The side special status process on its own: its unit includes this header first, so that the class is defined ahead of
// so/so_array.h (vtables and RTTI come out in reverse order of class definition, and the original has this vtable after
// the RTTI of soArrayVectorCalcInterface).

#include <types.h>

class soModuleAccesser;
class wnPikminPikminTroopsManager;

#include <so/status/so_status_uniq_process.h>

class ftPikminStatusUniqProcessSpecialS : public soStatusUniqProcess {
    wnPikminPikminTroopsManager* m_troops;
public:
    ftPikminStatusUniqProcessSpecialS(wnPikminPikminTroopsManager* troops) : m_troops(troops) { }
    virtual ~ftPikminStatusUniqProcessSpecialS() { }
    virtual void initStatus(soModuleAccesser* moduleAccesser);
    virtual void execStatus(soModuleAccesser* moduleAccesser);
    virtual void execFixPos(soModuleAccesser* moduleAccesser);
    virtual void exitStatus(soModuleAccesser* moduleAccesser, int nextStatusKind);
    void updateHoldPikmin(soModuleAccesser* moduleAccesser);
};
