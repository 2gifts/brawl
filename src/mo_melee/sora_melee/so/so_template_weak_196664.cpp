#define SO_ARRAY_LIST_CTOR_FLAG_DEFINE
#define FT_ABNORMAL_MODULE_UNIT
#define SO_NULLABLE_EXTERN_ISNULL
#define FT_FIGHTER_FIELDS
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

// MATCH-ONLY: the reference dynamic_cast spelled as its runtime call; the operator would emit weak copies of the
// Fighter type information here.
extern "C" void* __dynamic_cast(void* object, long vtableOffset, const void* target, const void* source, int isReference);
extern "C" const char __RTTI__7Fighter[];
extern "C" const char __RTTI__11StageObject[];

// MATCH-ONLY: stand-ins with the real layout. Their key virtuals are defined nowhere in this unit, so no vtable or
// weak member comes out here.
template <>
class soArrayContractibleNull<const acAnimCmdConv*> {
public:
    virtual void unitKey();
    soArrayContractibleNull();
};

class VelaTableSlotsconstsoCollisionHitStatus {
public:
    virtual bool isNull() const;
    virtual const soCollisionHitStatus& at(s32 index);
    virtual const soCollisionHitStatus& at(s32 index) const;
    virtual s32 size() const;
    virtual bool isEmpty() const;
    virtual void dtorSlot();
    virtual void shift();
    virtual void pop();
    virtual void clear();
    virtual const soCollisionHitStatus& atSub(s32 index) const;
};

template <>
class soArrayContractibleTable<const soCollisionHitStatus> : public VelaTableSlotsconstsoCollisionHitStatus, public soConnectable<soArrayContractibleTable<const soCollisionHitStatus> > {
    const soCollisionHitStatus* m_elements;
    s32 m_size;

public:
    virtual void unitKey();
    soArrayContractibleTable(const soCollisionHitStatus* elmnts, s32 size);
    virtual ~soArrayContractibleTable();
    virtual const soCollisionHitStatus& at(s32 index);
    virtual const soCollisionHitStatus& at(s32 index) const;
    virtual void shift();
    virtual void pop();
    virtual void clear();
    virtual s32 size() const;
    virtual bool isNull() const;
    virtual const soCollisionHitStatus& atSub(s32 index) const;
};

template <>
class soArrayFixed<const soCollisionHitStatus> {
public:
    virtual bool isNull() const;
    virtual const soCollisionHitStatus& at(s32 index);
    virtual const soCollisionHitStatus& at(s32 index) const;
    virtual s32 size() const;
    bool isEmpty() const;
};

template <>
class soArrayListUnit<wnPikminPikmin*, s8> {
    u32 m_data[3];

public:
    soArrayListUnit();
    ~soArrayListUnit();
};

template <>
class soArrayList<wnPikminPikmin*, 10> {
public:
    virtual bool isNull() const;
    virtual void entry1();
    virtual void entry2();
    virtual void entry3();
    virtual void entry4();
    virtual void entry5();
    virtual void entry6();
    virtual void entry7();
    virtual void clear();

private:
    s32 m_freeIndex : sizeof(bit_width<10>) + 1;
    s32 m_topIndex : sizeof(bit_width<10>) + 1;
    s32 m_lastIndex : sizeof(bit_width<10>) + 1;
    s32 m_size : sizeof(bit_width<10>) + 1;
    soArrayListUnit<wnPikminPikmin*, s8> m_units[10];

public:
    soArrayList(s32 flag);
    virtual ~soArrayList();
};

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
        int weights[6];
        for (int i = 0; i < 6; i++) {
            weights[i] = m_param1.m_weights.m_weights[i];
        }
        switch (situation) {
        case Situation_Ground:
            break;
        case Situation_Air:
            weights[2] = 0;
            weights[0] = 0;
            break;
        case 1:
        case 3:
        case 4:
        case 5:
        case 6:
            weights[2] = 0;
            weights[1] = 0;
            weights[0] = 0;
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
            weights[2] = 0;
            weights[1] = 0;
            weights[0] = 0;
            break;
        }
        int total = 0;
        for (int i = 0; i < 6; i++) {
            total += weights[i];
        }
        if (total > 0) {
            int roll = randi(total);
            int sum = 0;
            int action;
            for (action = 0; action < 6; action++) {
                if (roll < sum + weights[action]) {
                    break;
                }
                sum += weights[action];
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
                static_cast<Fighter*>(__dynamic_cast(&m_moduleAccesser->getStageObject(), 0x3C, __RTTI__7Fighter, __RTTI__11StageObject, 1))->setFlower(true, m_param1.m_14, 0.0f, false, false);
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

soArrayContractibleNull<const acAnimCmdConv*>::soArrayContractibleNull() { }
soArrayContractibleTable<const soCollisionHitStatus>::soArrayContractibleTable(const soCollisionHitStatus* elmnts, s32 size) : m_elements(elmnts), m_size(size) {
    if (!elmnts) {
        m_size = 0;
    }
}
soArrayContractibleTable<const soCollisionHitStatus>::~soArrayContractibleTable() { }
const soCollisionHitStatus& soArrayContractibleTable<const soCollisionHitStatus>::at(s32 index) {
    return atSub(index);
}
const soCollisionHitStatus& soArrayContractibleTable<const soCollisionHitStatus>::at(s32 index) const {
    return atSub(index);
}
void soArrayContractibleTable<const soCollisionHitStatus>::shift() {
    if (!this->isEmpty()) {
        if (m_size > 0) {
            if (--m_size <= 0) {
                m_elements = nullptr;
            } else {
                m_elements++;
            }
        } else if (this->m_link) {
            this->m_link->shift();
        }
    }
}
void soArrayContractibleTable<const soCollisionHitStatus>::pop() {
    if (this->m_link && !this->m_link->isEmpty()) {
        this->m_link->pop();
    } else if (m_size > 0) {
        m_size--;
    }
}
void soArrayContractibleTable<const soCollisionHitStatus>::clear() {
    if (this->m_link) {
        this->m_link->clear();
    }
    m_elements = nullptr;
    m_size = 0;
}
s32 soArrayContractibleTable<const soCollisionHitStatus>::size() const {
    s32 res = m_size;
    if (!m_elements) {
        res = 0;
    }
    if (this->m_link) {
        return res + this->m_link->size();
    }
    return res;
}
bool soArrayContractibleTable<const soCollisionHitStatus>::isNull() const {
    return false;
}
const soCollisionHitStatus& soArrayContractibleTable<const soCollisionHitStatus>::atSub(s32 index) const {
    if (index >= m_size && this->m_link) {
        return this->m_link->at(index - m_size);
    }
    return m_elements[index];
}
bool soArrayFixed<const soCollisionHitStatus>::isEmpty() const {
    return this->size() == 0;
}
soArrayList<wnPikminPikmin*, 10>::soArrayList(s32) : m_freeIndex(-1), m_topIndex(-1), m_lastIndex(-1) {
    clear();
}
soArrayList<wnPikminPikmin*, 10>::~soArrayList() { }
