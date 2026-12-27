#include <it/it_extend_param_accesser.h>
#include <it/it_resource_module_impl.h>
#include <so/stageobject.h>
#include <types.h>

itExtendParamAccesser::itExtendParamAccesser() { }

// The instance it_value_accesser.cpp hands the extended ids to.
itExtendParamAccesser g_itExtendParamAccesser;

float itExtendParamAccesser::getParamFloat(soModuleAccesser* moduleAccesser, s32 id, s32 index) {
    if (id <= 3999) {
        return soValueAccesser::getConstantFloat(moduleAccesser, id, index);
    }
    itResourceModuleImpl& resource = dynamic_cast<itResourceModuleImpl&>(moduleAccesser->getResourceModule());
    __typeof__(resource.unk34) params = resource.unk34;
    if (params->unkEC != NULL) {
        itSubParam* table;
        int i = index + (id - 4000 - moduleAccesser->getStageObject().soGetSubKind() * 50);
        table = params->unkEC;
        if (i >= 0 && (u32)i < table->m_floatNum) {
            return table->m_floats[i];
        }
    }
    return 0.0f;
}

s32 itExtendParamAccesser::getParamInt(soModuleAccesser* moduleAccesser, s32 id, s32 index) {
    if (id <= 23999) {
        return soValueAccesser::getConstantInt(moduleAccesser, id, index);
    }
    itResourceModuleImpl& resource = dynamic_cast<itResourceModuleImpl&>(moduleAccesser->getResourceModule());
    __typeof__(resource.unk34) params = resource.unk34;
    if (params->unkEC != NULL) {
        itSubParam* table;
        int i = index + (id - 24000 - moduleAccesser->getStageObject().soGetSubKind() * 50);
        table = params->unkEC;
        if (i >= 0 && (u32)i < table->m_intNum) {
            return table->m_ints[i];
        }
    }
    return 0;
}
