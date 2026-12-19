#pragma once

class soModuleAccesser;
#include <so/status/so_status_uniq_process.h>

// The status unique process shared by all statuses of the pot. Its functions are the unit
// wn_kirby_nabe_status_uniq_process.cpp (own .rodata pool and thunk-block boundary in the native REL);
// the article unit only reads the instance.
class wnKirbyNabeStatusUniqProcess : public soStatusUniqProcess {
public:
    virtual ~wnKirbyNabeStatusUniqProcess() { }
    virtual void initStatus(soModuleAccesser* moduleAccesser);
    virtual void execStatus(soModuleAccesser* moduleAccesser);
    virtual void execStop(soModuleAccesser* moduleAccesser);
    virtual void execFixPos(soModuleAccesser* moduleAccesser);
    virtual void exitStatus(soModuleAccesser* moduleAccesser, int nextStatus);
    void setModelTurn(soModuleAccesser* moduleAccesser);
    void checkAttachGround(soModuleAccesser* moduleAccesser);
};

extern wnKirbyNabeStatusUniqProcess g_wnKirbyNabeStatusUniqProcess;
