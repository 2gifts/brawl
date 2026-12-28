#pragma once

#include <so/status/so_status_uniq_process.h>
#include <mt/mt_vector.h>

class soModuleAccesser;

// The status process of Great Aether (Ike's final smash).
class ftIkeStatusUniqProcessFinal : public soStatusUniqProcess {
public:
    virtual ~ftIkeStatusUniqProcessFinal() { }
    virtual void initStatus(soModuleAccesser* moduleAccesser);
    virtual void execStatus(soModuleAccesser* moduleAccesser);
    virtual void execStop(soModuleAccesser* moduleAccesser);
    virtual void execFixPos(soModuleAccesser* moduleAccesser);
    virtual void exitStatus(soModuleAccesser* moduleAccesser, int nextStatus);
    // HYPOTHESIS: parameter types; the caller in ft_ike passes the addresses of two local positions.
    static float getTargetLr(Vec3f* targetPos, Vec3f* pos, soModuleAccesser* moduleAccesser);
};
