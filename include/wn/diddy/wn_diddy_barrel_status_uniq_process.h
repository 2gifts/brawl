#pragma once

class soModuleAccesser;
#include <so/status/so_status_uniq_process.h>

// The barrel's one status process (all three statuses share the instance). Its functions are the unit
// wn_diddy_barrel_status_uniq_process.cpp (link map file name); the article unit only reads the instance.
class wnDiddyBarrelStatusUniqProcess : public soStatusUniqProcess {
public:
    static wnDiddyBarrelStatusUniqProcess* getInstance();
    virtual ~wnDiddyBarrelStatusUniqProcess();
    virtual void initStatus(soModuleAccesser* moduleAccesser);
    virtual void execStatus(soModuleAccesser* moduleAccesser);
    virtual void execStop(soModuleAccesser* moduleAccesser);
    virtual void exitStatus(soModuleAccesser* moduleAccesser, int nextStatus);
};

extern wnDiddyBarrelStatusUniqProcess g_wnDiddyBarrelStatusUniqProcess;

inline wnDiddyBarrelStatusUniqProcess* wnDiddyBarrelStatusUniqProcess::getInstance() {
    return &g_wnDiddyBarrelStatusUniqProcess;
}
