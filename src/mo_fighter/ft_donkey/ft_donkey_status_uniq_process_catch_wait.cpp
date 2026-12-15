#define SO_STATUS_UNIQ_PROCESS_OUT_OF_LINE
#include <ft/ft_status_uniq_process_catch_pull.h>
#include <so/status/so_status_module_impl.h>
#include <types.h>

// Shared base for the catch-wait status (defined in the sora_melee ft status code); it derives from the catch-pull base.
// The base overrides initStatus and exitStatus; its destructor is out of line in the original.
class ftStatusUniqProcessCatchWait : public ftStatusUniqProcessCatchPull {
public:
    virtual ~ftStatusUniqProcessCatchWait() __attribute__((never_inline)) { }
    virtual void initStatus(soModuleAccesser* moduleAccesser);
    virtual void exitStatus(soModuleAccesser* moduleAccesser, int);
};

class ftDonkeyStatusUniqProcessCatchWait : public ftStatusUniqProcessCatchWait {
public:
    virtual ~ftDonkeyStatusUniqProcessCatchWait() { }
    virtual void exitStatus(soModuleAccesser* moduleAccesser, int nextStatus);
};

// Exiting into status 0x120 keeps the catch-wait handling; any other exit defers to the base.
void ftDonkeyStatusUniqProcessCatchWait::exitStatus(soModuleAccesser* moduleAccesser, int nextStatus) {
    if (nextStatus != 0x120) {
        return ftStatusUniqProcessCatchWait::exitStatus(moduleAccesser, nextStatus);
    }
}

ftDonkeyStatusUniqProcessCatchWait g_ftDonkeyStatusUniqProcessCatchWait;
