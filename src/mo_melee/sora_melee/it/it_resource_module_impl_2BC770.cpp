#define IT_RESOURCE_MODULE_REF_BASE
#include <it/it_archive.h>
#include <it/it_resource_id_accesser_impl.h>
#include <it/it_resource_module_impl.h>
#include <types.h>

itResourceModuleImpl::~itResourceModuleImpl() { }

void itResourceModuleImpl::reset(itArchive* archive, u8 group) {
    setGroupNo(group, 0xff);
    soResourceModule* impl = &unkC;
    itResourceIdAccesserImpl& accesser = dynamic_cast<itResourceIdAccesserImpl&>(*impl->getResourceIdAccesser());
    unk2C = static_cast<itResourceModuleAllParam*>(archive->getAllParam(accesser.getItKind(), accesser.getArchiveId()));
    unk30 = unk2C->first;
    unk34 = NULL;
    int kind = accesser.getItKind();
    if (unk2C != NULL) {
        unk34 = static_cast<itResourceModuleParam34*>(unk2C->table[kind]);
    }
    if (unk34 != NULL) {
        unk38 = unk34->unkE8;
    }
}

void* soResourceModuleRef::getFile(u32 resId, ARCNodeType nodeType, u16 fileIndex) {
    u32 prevGroup = unk24->getGroupNo(0);
    soResourceModule* target = unk24;
    u32 group = getGroupNo(0);
    target->setGroupNo(group, 0xff);
    void* file = unk24->getFile(resId, nodeType, fileIndex);
    unk24->setGroupNo(prevGroup, 0xff);
    return file;
}

void* soResourceModuleRef::getBinFile(u32 binResId, u16 fileIndex, s32 archiveId) {
    u32 prevGroup = unk24->getGroupNo(0);
    soResourceModule* target = unk24;
    u32 group = getGroupNo(0);
    target->setGroupNo(group, 0xff);
    if (binResId == 0xffff) {
        soResourceModule* impl = &unkC;
        binResId = impl->getResourceIdAccesser()->getBinResId();
    }
    void* file = unk24->getBinFile(binResId, fileIndex, archiveId);
    unk24->setGroupNo(prevGroup, 0xff);
    return file;
}
