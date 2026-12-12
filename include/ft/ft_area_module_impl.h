#pragma once

#include <so/area/so_area_module_impl.h>

// Fighter-specific area data extends the shared area module. The inheritance
// and size follow the native RTTI and builder layout; the added state is unknown.
class ftAreaModuleImpl : public soAreaModuleImpl {
    soAreaEnviromentElementCheckerImpl m_envChecker;
public:
    ftAreaModuleImpl(soModuleAccesser* acc, u8 category, void* instances,
                     void* contactLogs, void* checker, void* winds,
                     soEventObserverRegistrationDesc* regDesc, int unk8);
    virtual ~ftAreaModuleImpl();
    void setAreaData(soSet<soAreaData>* areas);
    virtual void activate(int ownerId);
    virtual void update();
};
static_assert(sizeof(ftAreaModuleImpl) == 0x68, "Fighter area module layout");
