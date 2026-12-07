#include <ft/ft_abnormal_module_impl.h>
#include <so/so_array.h>
#include <types.h>

enum soCollisionHitStatus { soCollisionHitStatus_Unk0 };
struct acAnimCmdConv;
class wnPikminPikmin;

#pragma dont_inline on
void matchOnlyFt196664Ctors(soCollisionHitStatus* p, void* q) {
    soArrayContractibleNull<const acAnimCmdConv*> a;
    soArrayContractibleTable<const soCollisionHitStatus> b(p, 0);
}
void matchOnlyFt196664List() {
    soArrayList<wnPikminPikmin*, 10> list;
}
#pragma dont_inline reset

ftAbnormalModuleImpl::ftAbnormalModuleImpl(soModuleAccesser* moduleAccesser) : m_moduleAccesser(moduleAccesser) {
    activate();
}

ftAbnormalModuleImpl::~ftAbnormalModuleImpl() { }

void ftAbnormalModuleImpl::activate() {
    clearAll();
    m_count = 0;
    m_rate = 0.0f;
}

void ftAbnormalModuleImpl::set(int index, int kind, int subKind, void* param) {
    ftAbnormalSlot& slot = m_slots[index];
    if (kind == slot.m_kind) {
        return;
    }
    slot.m_kind = kind;
    slot.m_subKind = subKind;
    switch (index) {
    case 0:
        m_param0 = *static_cast<ftAbnormalParam0*>(param);
        break;
    case 1:
        m_param1 = *static_cast<ftAbnormalParam1*>(param);
        m_count = 1;
        m_rate = m_param1.m_rateFirst;
        break;
    }
}

void ftAbnormalModuleImpl::clear(int index, int subKind) {
    ftAbnormalSlot& slot = m_slots[index];
    if (slot.m_kind != -1 && subKind == slot.m_subKind) {
        slot.m_kind = -1;
    }
}

void ftAbnormalModuleImpl::clearAll() {
    m_slots[0].m_kind = -1;
    m_slots[1].m_kind = -1;
}

float ftAbnormalModuleImpl::getDamageReactionMul() {
    if (isStatus(0) == true) {
        return m_param0.m_damageReactionMul;
    }
    return 1.0f;
}

float ftAbnormalModuleImpl::getAttackPowerMul() {
    if (isStatus(0) == true) {
        return m_param0.m_attackPowerMul;
    }
    return 1.0f;
}
