#define SO_STATUS_UNIQ_PROCESS_OUT_OF_LINE
#include <so/status/so_status_module_impl.h>
#include <types.h>

class soModuleAccesser;

class ftToonLinkStatusUniqProcessSpecialRSlash : public soStatusUniqProcess {
public:
    virtual ~ftToonLinkStatusUniqProcessSpecialRSlash();
    virtual void initStatus(soModuleAccesser* moduleAccesser);
    virtual void execStatus(soModuleAccesser* moduleAccesser);
};

void ftToonLinkStatusUniqProcessSpecialRSlash::initStatus(soModuleAccesser*) { }

void ftToonLinkStatusUniqProcessSpecialRSlash::execStatus(soModuleAccesser*) { }

// Shared virtual defaults are emitted in their original function order (this is the first unit of the REL that needs them).
bool soStatusUniqProcess::checkTransitionPrecede(soModuleAccesser*, void*, int) { return true; }
void soStatusUniqProcess::leaveStop(soModuleAccesser*, int, bool) {}
bool soStatusUniqProcess::onChangeLr(soModuleAccesser*, float, float) { return false; }
void soStatusUniqProcess::checkAttack(soModuleAccesser*, const soCollisionLog*, float) {}
bool soStatusUniqProcess::checkDamage(soModuleAccesser*, void*) { return false; }
void soStatusUniqProcess::execFixCamera(soModuleAccesser*) {}
void soStatusUniqProcess::execFixPos(soModuleAccesser*) {}
void soStatusUniqProcess::execFixPosCounter(soModuleAccesser*) {}
void soStatusUniqProcess::execMapCorrection(soModuleAccesser*) {}
void soStatusUniqProcess::execStop(soModuleAccesser*) {}
void soStatusUniqProcess::exitStatus(soModuleAccesser*, int) {}
// The destructor sits between the shared defaults (as in ft_gamewatch_status_uniq_process_special_s.cpp).
ftToonLinkStatusUniqProcessSpecialRSlash::~ftToonLinkStatusUniqProcessSpecialRSlash() { }
void soStatusUniqProcess::execStatus(soModuleAccesser*) {}

ftToonLinkStatusUniqProcessSpecialRSlash g_ftToonLinkStatusUniqProcessSpecialRSlash;
