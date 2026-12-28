#include <ft/ft_resource_id_accesser_impl.h>
#include <ft/ft_common_data_accesser.h>
#include <so/so_module_accesser.h>
#include <so/so_heap_module.h>
#include <so/work/so_work_manage_module_impl.h>

// Kirby's own accesser: the texture of a copied ability comes from the copy ability's resources.
u32 ftKirbyResourceIdAccesserImpl::getTexResId() {
    if (m_moduleAccsr->getWorkManageModule().isFlag(0x12000042) == true) {
        return ftKirbyResourceIdAccesserImpl::getKirbyResId(m_moduleAccsr->getWorkManageModule().getInt(0x10000048));
    }
    return getMdlResId();
}

u32 ftKirbyResourceIdAccesserImpl::getKirbyResId(int fighterKind) {
    soWorkManageModule& work = m_moduleAccsr->getWorkManageModule();
    soHeapModule& heap = m_moduleAccsr->getHeapModule();
    return g_ftCommonDataAccesser.getKirbyResId(heap.getSlotNo(), static_cast<ftKind>(fighterKind), work.getInt(0x10000049));
}
