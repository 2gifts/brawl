#pragma once

#include <so/status/so_status_module_impl.h>
#include <so/so_module_accesser.h>

// The native HiThrow vtable reuses these Cling callbacks as its base subobject.
class ftGanonStatusUniqProcessSpecialHiCling : public soStatusUniqProcess {
public:
#ifdef FT_GANON_HI_CLING_EXPLICIT_CTOR
    // BYTES: the explicit constructor makes the original emit soStatusUniqProcess's overridden virtual copies ahead of the
    // static initializer (opt-in: ft_ganon_status_uniq_process_special_hi_cling.cpp, where the unit owns those copies).
    ftGanonStatusUniqProcessSpecialHiCling() { }
#endif
    virtual ~ftGanonStatusUniqProcessSpecialHiCling() { }
    virtual void execFixPos(soModuleAccesser* moduleAccesser);
    virtual void exitStatus(soModuleAccesser* moduleAccesser, int nextStatus);
    virtual bool checkDamage(soModuleAccesser* moduleAccesser, void* data);
    virtual bool onChangeLr(soModuleAccesser* moduleAccesser, float, float);
};
