#pragma once

#include <so/status/so_status_module_impl.h>

class soModuleAccesser;

// Ness's PK Thunder flight (special hi attack): the same status process as Lucas's
// (ft_lucas_status_uniq_process_special_hi_attack.cpp) with Ness's data and rotation node.
class ftNessStatusUniqProcessSpecialHiAttack : public soStatusUniqProcess {
public:
    virtual ~ftNessStatusUniqProcessSpecialHiAttack();
    virtual void initStatus(soModuleAccesser* moduleAccesser);
    virtual void exitStatus(soModuleAccesser* moduleAccesser, int nextStatus);
    virtual void execStatus(soModuleAccesser* moduleAccesser);
    virtual void execStop(soModuleAccesser* moduleAccesser);
    virtual void execFixPosCounter(soModuleAccesser* moduleAccesser);
};
