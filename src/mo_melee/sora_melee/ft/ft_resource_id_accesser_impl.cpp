#define IT_RESOURCE_ACCESSER_DTOR_INLINE // BYTES: the destructor inlines the empty base destructor
#include <ft/ft_common_data_accesser.h>
#include <ft/ft_manager.h>
#include <ft/ft_owner.h>
#include <ft/ft_resource_id_accesser_impl.h>
#include <so/so_heap_module.h>
#include <so/so_module_accesser.h>
#include <so/stageobject.h>

// MATCH-ONLY: the colour byte (bit 7 = spycloak) is handed over unnormalised in the bool parameter.
extern "C" u32 getModelResId__20ftCommonDataAccesserCFi6ftKindb(const ftCommonDataAccesser* self, int slotNo, ftKind kind, u8 color);

// The fighter's resource ids come from its common data (by fighter kind, resource slot and costume); the costume number
// gets bit 7 while the fighter wears the spycloak.
u32 ftResourceIdAccesserImpl::getMdlResId() const {
    ftOwner* owner = g_ftManager->getOwner(m_moduleAccsr->getWorkManageModule().getInt(0x10000000));
    u8 color = owner->getFighterColor();
    if (owner->getSpycloak() == true) {
        color |= 0x80;
    }
    return getModelResId__20ftCommonDataAccesserCFi6ftKindb(&g_ftCommonDataAccesser, m_moduleAccsr->getHeapModule().getSlotNo(), static_cast<ftKind>(m_moduleAccsr->getStageObject().soGetSubKind()), color);
}

// The motion resource of the slot, unless the kind has a combined motion/etc resource.
u32 ftResourceIdAccesserImpl::getAnmResId() const {
    u32 id = g_ftCommonDataAccesser.getMotionEtcResId(m_moduleAccsr->getHeapModule().getSlotNo(), static_cast<ftKind>(m_moduleAccsr->getStageObject().soGetSubKind()));
    if (id != 0xffff) {
        return id;
    }
    return g_ftCommonDataAccesser.getMotionResId(m_moduleAccsr->getHeapModule().getSlotNo(), static_cast<ftKind>(m_moduleAccsr->getStageObject().soGetSubKind()));
}

u32 ftResourceIdAccesserImpl::getBinResId() const {
    return g_ftCommonDataAccesser.getResId(static_cast<ftKind>(m_moduleAccsr->getStageObject().soGetSubKind()));
}

u32 ftResourceIdAccesserImpl::getEtcResId() const {
    u32 id = g_ftCommonDataAccesser.getMotionEtcResId(m_moduleAccsr->getHeapModule().getSlotNo(), static_cast<ftKind>(m_moduleAccsr->getStageObject().soGetSubKind()));
    if (id != 0xffff) {
        return id;
    }
    return g_ftCommonDataAccesser.getEtcResId(m_moduleAccsr->getHeapModule().getSlotNo(), static_cast<ftKind>(m_moduleAccsr->getStageObject().soGetSubKind()));
}

u32 ftResourceIdAccesserImpl::getFinalResId() const {
    return g_ftCommonDataAccesser.getFinalResId(static_cast<ftKind>(m_moduleAccsr->getStageObject().soGetSubKind()));
}

// Only Kirby's accesser has copy-ability resources.
u32 ftResourceIdAccesserImpl::getKirbyResId(int fighterKind) {
    return 0xffff;
}

u32 ftResourceIdAccesserImpl::getEntryResId() const {
    ftOwner* owner = g_ftManager->getOwner(m_moduleAccsr->getWorkManageModule().getInt(0x10000000));
    u8 color = owner->getFighterColor();
    if (owner->getSpycloak() == true) {
        color |= 0x80;
    }
    return g_ftCommonDataAccesser.getEntryResId(static_cast<ftKind>(m_moduleAccsr->getStageObject().soGetSubKind()), color);
}

u32 ftResourceIdAccesserImpl::getResultResId() const {
    ftOwner* owner = g_ftManager->getOwner(m_moduleAccsr->getWorkManageModule().getInt(0x10000000));
    u8 color = owner->getFighterColor();
    if (owner->getSpycloak() == true) {
        color |= 0x80;
    }
    return g_ftCommonDataAccesser.getResultResId(static_cast<ftKind>(m_moduleAccsr->getStageObject().soGetSubKind()), color);
}

u32 ftResourceIdAccesserImpl::getMdlArchiveId() {
    return getArchiveId();
}

u32 ftResourceIdAccesserImpl::getTexArchiveId() {
    return getArchiveId();
}

// With a combined motion/etc resource the motions come from archive 1 and the etc data from archive 0.
u32 ftResourceIdAccesserImpl::getAnmArchiveId() const {
    if (g_ftCommonDataAccesser.getMotionEtcResId(m_moduleAccsr->getHeapModule().getSlotNo(), static_cast<ftKind>(m_moduleAccsr->getStageObject().soGetSubKind())) != 0xffff) {
        return 1;
    }
    return getArchiveId();
}

u32 ftResourceIdAccesserImpl::getEtcArchiveId() const {
    if (g_ftCommonDataAccesser.getMotionEtcResId(m_moduleAccsr->getHeapModule().getSlotNo(), static_cast<ftKind>(m_moduleAccsr->getStageObject().soGetSubKind())) != 0xffff) {
        return 0;
    }
    return getArchiveId();
}

u32 ftResourceIdAccesserImpl::getBinArchiveId() {
    return getArchiveId();
}
