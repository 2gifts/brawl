#pragma once

class soModuleAccesser;
#include <so/status/so_status_uniq_process.h>

// The star missile's status process. Its functions are the unit wn_kirby_starmissile_status_uniq_process.cpp
// (link map file name); that unit reads this header first, so the class is defined before the article's classes
// (the native .data lists the gravity energy's type info before this class's vtable).
class wnKirbyStarmissileStatusUniqProcess : public soStatusUniqProcess {
public:
    virtual ~wnKirbyStarmissileStatusUniqProcess() { }
    virtual void initStatus(soModuleAccesser* moduleAccesser);
    virtual void execStatus(soModuleAccesser* moduleAccesser);
    virtual void execStop(soModuleAccesser* moduleAccesser);
    virtual void execFixPos(soModuleAccesser* moduleAccesser);
    virtual void exitStatus(soModuleAccesser* moduleAccesser, int nextStatus);
};

extern wnKirbyStarmissileStatusUniqProcess g_wnKirbyStarmissileStatusUniqProcess;
