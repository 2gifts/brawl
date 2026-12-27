#include <types.h>
#include <so/kinetic/so_kinetic_module_impl.h>
#include <so/so_module_accesser.h>
#include <so/work/so_work_manage_module_impl.h>
#include <wn/wn_value_accesser.h>

wnValueAccesser::wnValueAccesser() : soValueAccesser(2) {}

wnValueAccesser::~wnValueAccesser() { }

soParamAccesser* wnValueAccesser::getExtendParamAccesser(soModuleAccesser* moduleAccesser) {
    return static_cast<soParamAccesser*>(moduleAccesser->getWorkManageModule().getParamAccesser());
}

// BYTES: the original compares the id signed, like emValueAccesser's cores.
// HYPOTHESIS: ids 1000..1002 are the kinetic sum-speed length and its x and y components, as in the fighter and enemy
// accessers (Var_Float_Kinetic_Sum_Speed, _X, _Y); the weapons ask the kinetic module with the attribute flag 1.
float wnValueAccesser::getVariableFloatCore(const soModuleAccesser& moduleAccesser, u32 id, u32 p3) {
    s32 kind = id;
    if (kind <= 999) {
        return soValueAccesser::getVariableFloatCore(moduleAccesser, id, p3);
    }
    switch (kind) {
    case 1000:
        return moduleAccesser.getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(1)).length();

    case 1001:
        return moduleAccesser.getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(1)).m_x;

    case 1002:
        return moduleAccesser.getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(1)).m_y;

    }
    return 0.0f;
}

int wnValueAccesser::getVariableIntCore(soModuleAccesser* moduleAccesser, u32 value, u32 extra) {
    if ((s32)value <= 20999) {
        return soValueAccesser::getVariableIntCore(moduleAccesser, value, extra);
    }
    return 0;
}

float wnValueAccesser::getConstantFloatCore(soModuleAccesser* moduleAccesser, u32 value, u32 extra) {
    if ((s32)value <= 2999) {
        return soValueAccesser::getConstantFloatCore(moduleAccesser, value, extra);
    }
    return 0.0f;
}

int wnValueAccesser::getConstantIntCore(soModuleAccesser* moduleAccesser, u32 value, u32 extra) {
    if ((s32)value <= 22999) {
        return soValueAccesser::getConstantIntCore(moduleAccesser, value, extra);
    }
    return 0;
}

void* wnValueAccesser::getConstantIndefiniteCore(soModuleAccesser* moduleAccesser, u32 value, u32 extra) {
    return soValueAccesser::getConstantIndefiniteCore(moduleAccesser, value, extra);
}

// HYPOTHESIS: local name of the weapon value accesser instance (as g_ykValueAccesser).
wnValueAccesser g_wnValueAccesser;
