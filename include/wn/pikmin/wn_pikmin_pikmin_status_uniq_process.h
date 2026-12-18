#pragma once

#include <so/status/so_status_module_impl.h>
#include <types.h>
#include <wn/pikmin/wn_pikmin_pikmin_status_uniq_process_follow_common.h>

// The status processes of the Pikmin article, one instance each (the article's status table points at them).

class wnPikminPikminStatusUniqProcessTurn : public soStatusUniqProcess {
public:
    virtual ~wnPikminPikminStatusUniqProcessTurn() { }
    virtual void execFixPos(soModuleAccesser* moduleAccesser);
};

extern wnPikminPikminStatusUniqProcessTurn g_wnPikminPikminStatusUniqProcessTurn;

class wnPikminPikminStatusUniqProcessJump : public soStatusUniqProcess {
public:
    virtual ~wnPikminPikminStatusUniqProcessJump() { }
    virtual void execFixPos(soModuleAccesser* moduleAccesser);
};

extern wnPikminPikminStatusUniqProcessJump g_wnPikminPikminStatusUniqProcessJump;

class wnPikminPikminStatusUniqProcessGroundFollow : public wnPikminPikminStatusUniqProcessFollowCommon {
public:
    virtual ~wnPikminPikminStatusUniqProcessGroundFollow() { }
    virtual void execStatus(soModuleAccesser* moduleAccesser);
    virtual void execFixPosCounter(soModuleAccesser* moduleAccesser);
};

extern wnPikminPikminStatusUniqProcessGroundFollow g_wnPikminPikminStatusUniqProcessGroundFollow;

class wnPikminPikminStatusUniqProcessAirFollow : public wnPikminPikminStatusUniqProcessFollowCommon {
public:
    virtual ~wnPikminPikminStatusUniqProcessAirFollow() { }
    virtual void initStatus(soModuleAccesser* moduleAccesser);
    virtual void execStatus(soModuleAccesser* moduleAccesser);
    virtual void execFixPosCounter(soModuleAccesser* moduleAccesser);
};

extern wnPikminPikminStatusUniqProcessAirFollow g_wnPikminPikminStatusUniqProcessAirFollow;

class wnPikminPikminStatusUniqProcessWaterFollow : public wnPikminPikminStatusUniqProcessFollowCommon {
public:
    virtual ~wnPikminPikminStatusUniqProcessWaterFollow() { }
    virtual void initStatus(soModuleAccesser* moduleAccesser);
    virtual void execFixPosCounter(soModuleAccesser* moduleAccesser);
};

extern wnPikminPikminStatusUniqProcessWaterFollow g_wnPikminPikminStatusUniqProcessWaterFollow;

// HYPOTHESIS: the exit of the catch statuses of a Pikmin (status kinds 0x22-0x29 except 0x24 continue the catch).
class wnPikminPikminStatusUniqProcessCatchCommon : public soStatusUniqProcess {
public:
    virtual ~wnPikminPikminStatusUniqProcessCatchCommon() { }
    virtual void exitStatus(soModuleAccesser* moduleAccesser, int next);
};

extern wnPikminPikminStatusUniqProcessCatchCommon g_wnPikminPikminStatusUniqProcessCatchCommon;

// HYPOTHESIS: the Pikmin article that clings to a fighter (Special S, the thrown Pikmin that holds on to the victim): the exit
// takes the model constraint off, faces the Pikmin the way the node it hung on pointed and links it back to its owner (the
// task id kept in the work int 0x10000000).
class wnPikminPikminStatusUniqProcessSpecialSCling : public soStatusUniqProcess {
public:
    virtual ~wnPikminPikminStatusUniqProcessSpecialSCling() { }
    virtual void initStatus(soModuleAccesser* moduleAccesser);
    virtual void exitStatus(soModuleAccesser* moduleAccesser, int);
};

extern wnPikminPikminStatusUniqProcessSpecialSCling g_wnPikminPikminStatusUniqProcessSpecialSCling;

// HYPOTHESIS: the status of a Pikmin article that has been called back by Olimar (Special Lw): on exit the Pikmin is put at
// the position of the fighter whose task id is kept in the work int 0x10000000, and its kinetic energies are reset.
class wnPikminPikminStatusUniqProcessSpecialLwComp : public soStatusUniqProcess {
public:
    virtual ~wnPikminPikminStatusUniqProcessSpecialLwComp() { }
    virtual void exitStatus(soModuleAccesser* moduleAccesser, int);
};

extern wnPikminPikminStatusUniqProcessSpecialLwComp g_wnPikminPikminStatusUniqProcessSpecialLwComp;
