#define IT_RESOURCE_MODULE_REF_BASE
#include <it/it_archive.h>
#include <it/it_resource_id_accesser_impl.h>
#include <it/it_resource_module_impl.h>
#include <types.h>

itResourceModuleImpl::itResourceModuleImpl(itArchive* archive, u8 group, soResourceIdAccesser* accesser) :
    soResourceModuleRef(accesser, group),
    unk2C(NULL),
    unk30(NULL),
    unk34(NULL) {
    setGroupNo(group, 0xff);
    soResourceModule* impl = &unkC;
    itResourceIdAccesserImpl& idAccesser = dynamic_cast<itResourceIdAccesserImpl&>(*impl->getResourceIdAccesser());
    unk2C = static_cast<itResourceModuleAllParam*>(archive->getAllParam(idAccesser.getItKind(), idAccesser.getArchiveId()));
    unk30 = unk2C->first;
    unk34 = NULL;
    int kind = idAccesser.getItKind();
    if (unk2C != NULL) {
        unk34 = static_cast<itResourceModuleParam34*>(unk2C->table[kind]);
    }
    if (unk34 != NULL) {
        unk38 = unk34->unkE8;
    }
}
