#define SO_ARRAY_LIST_CTOR_FLAG_DEFINE // the Pikmin troops manager calls this copy with the ignored argument (so/so_array.h)
#include <ft/ft_abnormal_module_impl.h>
#include <so/so_array.h>
#include <types.h>
#include <ft/fighter.h>
#include <so/so_module_accesser.h>
#include <so/situation/so_situation_event_presenter.h>
#include <mt/mt_prng.h>

enum soCollisionHitStatus { soCollisionHitStatus_Unk0 };
struct acAnimCmdConv;
class wnPikminPikmin;

#pragma dont_inline on
void matchOnlyFt196664Ctors(soCollisionHitStatus* p, void* q) {
    soArrayContractibleNull<const acAnimCmdConv*> a;
    soArrayContractibleTable<const soCollisionHitStatus> b(p, 0);
}
void matchOnlyFt196664List() {
    soArrayList<wnPikminPikmin*, 10> list(0);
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

// Ailment 1 rolls every m_interval frames; on a hit it picks one of six weighted actions: the song sleep, the dizzy
// (shield break fall in the air), a taunt, the flower, damage and slow. The first three need a ground situation and a
// status in which the fighter can be interrupted.
void ftAbnormalModuleImpl::update() {
    if (m_slots[1].m_kind == -1) {
        return;
    }
    if (m_count <= 0) {
        return;
    }
    if (--m_count != 0) {
        return;
    }
    if (randf() < m_rate) {
        int situation = m_moduleAccesser->getSituationModule().getKind();
        int sleepWeight = m_param1.m_weights.m_weights[0];
        int dizzyWeight = m_param1.m_weights.m_weights[1];
        int appealWeight = m_param1.m_weights.m_weights[2];
        int flowerWeight = m_param1.m_weights.m_weights[3];
        int damageWeight = m_param1.m_weights.m_weights[4];
        int slowWeight = m_param1.m_weights.m_weights[5];
        switch (situation) {
        case Situation_Ground:
            break;
        case Situation_Air:
            appealWeight = 0;
            sleepWeight = 0;
            break;
        case 1:
        case 3:
        case 4:
        case 5:
        case 6:
            appealWeight = 0;
            dizzyWeight = 0;
            sleepWeight = 0;
            break;
        }
        switch (m_moduleAccesser->getStatusModule().getStatusKind()) {
        case 0:
        case 1:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 17:
        case 18:
        case 21:
        case 22:
        case 23:
        case 24:
            break;
        default:
            appealWeight = 0;
            dizzyWeight = 0;
            sleepWeight = 0;
            break;
        }
        int total = 0;
        total += sleepWeight;
        total += dizzyWeight;
        total += appealWeight;
        total += flowerWeight;
        total += damageWeight;
        total += slowWeight;
        if (total > 0) {
            int roll = randi(total);
            int action = 0;
            if (roll >= sleepWeight) {
                int sum = sleepWeight;
                action = 1;
                if (roll >= sum + dizzyWeight) {
                    sum += dizzyWeight;
                    action = 2;
                    if (roll >= sum + appealWeight) {
                        sum += appealWeight;
                        action = 3;
                        if (roll >= sum + flowerWeight) {
                            sum += flowerWeight;
                            action = 4;
                            if (roll >= sum + damageWeight) {
                                sum += damageWeight;
                                action = 5;
                                if (roll >= sum + slowWeight) {
                                    action = 6;
                                }
                            }
                        }
                    }
                }
            }
            switch (action) {
            case 0:
                m_moduleAccesser->getStatusModule().changeStatusRequest(Fighter::Status::Damage_Song_Start, m_moduleAccesser);
                break;
            case 1: {
                int status = Fighter::Status::Shield_Break_Fall;
                if (situation == Situation_Ground) {
                    status = Fighter::Status::FuraFura;
                }
                m_moduleAccesser->getStatusModule().changeStatusRequest(status, m_moduleAccesser);
                break;
            }
            case 2:
                m_moduleAccesser->getWorkManageModule().onFlag(0x2200000E);
                m_moduleAccesser->getStatusModule().changeStatusRequest(Fighter::Status::Appeal, m_moduleAccesser);
                m_moduleAccesser->getWorkManageModule().offFlag(0x2200000E);
                break;
            case 3:
                dynamic_cast<Fighter*>(&m_moduleAccesser->getStageObject())->setFlower(true, m_param1.m_14, 0.0f, false, false);
                break;
            case 4:
                m_moduleAccesser->getDamageModule().addDamage(m_param1.m_10, 0);
                break;
            case 5:
                m_moduleAccesser->getSlowModule().set(m_param1.m_18, m_param1.m_1c);
                break;
            }
        }
        m_rate = m_param1.m_rateFirst;
    } else {
        m_rate = m_param1.m_rate;
    }
    m_count = m_param1.m_interval;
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
