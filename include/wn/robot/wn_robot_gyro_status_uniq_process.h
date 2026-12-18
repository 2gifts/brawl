#pragma once

#include <so/status/so_status_module_impl.h>

// The Gyro's three status processes (all of their handlers are empty).
// BYTES: link order, the vtables are emitted in reverse order of these definitions (Hold first in .data).
class wnRobotGyroStatusUniqProcessStop : public soStatusUniqProcess {
public:
    virtual ~wnRobotGyroStatusUniqProcessStop() { }
    virtual void initStatus(soModuleAccesser* moduleAccesser);
    virtual void execStatus(soModuleAccesser* moduleAccesser);
};

class wnRobotGyroStatusUniqProcessMove : public soStatusUniqProcess {
public:
    virtual ~wnRobotGyroStatusUniqProcessMove() { }
    virtual void initStatus(soModuleAccesser* moduleAccesser);
    virtual void execStatus(soModuleAccesser* moduleAccesser);
};

class wnRobotGyroStatusUniqProcessHold : public soStatusUniqProcess {
public:
    virtual ~wnRobotGyroStatusUniqProcessHold() { }
    virtual void initStatus(soModuleAccesser* moduleAccesser);
    virtual void execStatus(soModuleAccesser* moduleAccesser);
    virtual void execFixPos(soModuleAccesser* moduleAccesser);
};
