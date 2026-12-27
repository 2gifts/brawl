#include <ft/ft_manager.h>
#include <ft/ft_owner.h>
#include <so/glow/so_glow_module.h>
#include <so/so_module_accesser.h>
#include <types.h>

// The fighter glow module: per-attribute and per-region attack glow, defense glow and queued attack statuses on top of
// the common glow module.
// HYPOTHESIS: the field roles follow the setters; the array lengths follow the field offsets.
class ftGlowModuleImpl : public soGlowModuleImpl {
public:
    int m_attackStatusAdd;       // 0x24
    int m_attackStatus[4][2];    // 0x28
    int m_attackStatusCount;     // 0x48
    int m_weaponAttack;          // 0x4C
    int m_attackRegion[26];      // 0x50
    int m_attackAttr[24];        // 0xB8
    int m_defenseAttr[24];       // 0x118
    ftOwner* m_owner;            // 0x178

    ftGlowModuleImpl(soModuleAccesser* acc);
    virtual ~ftGlowModuleImpl();
    virtual void clear();
    virtual void setup(soModuleAccesser* moduleAccesser);
    virtual void setGlowAttackAttr(int attr, int add);
    virtual void setGlowAttackRegion(int region, int add);
    virtual void clearGlowAttackStatus();
    virtual void setGlowAttackStatus(int status, int value);
    virtual void addGlowAttackStatus(int add);
    virtual int getGlowAttackAdd(soCollisionAttackData* attackData);
    virtual int getGlowAttack(soCollisionAttackData* attackData) const;
    virtual void setWeaponGlowAttack(int add);
    virtual int getWeaponGlowAttack();
    virtual void setGlowDefenseAttr(int attr, int add);
    virtual int getGlowDefense(soCollisionAttackData* attackData);
    virtual void notifyEventChangeStatus(int status);
    using soGlowModuleImpl::getGlowAttack;
    using soGlowModuleImpl::getGlowDefense;
};

ftGlowModuleImpl::ftGlowModuleImpl(soModuleAccesser* acc) : soGlowModuleImpl(acc) {
    m_owner = NULL;
}

ftGlowModuleImpl::~ftGlowModuleImpl() { }

void ftGlowModuleImpl::clear() {
    soGlowModuleImpl::clear();
    m_weaponAttack = 12;
    m_attackStatusAdd = 0;
    m_attackStatusCount = 0;
    for (int i = 0; i < 26; i++) {
        m_attackRegion[i] = 0;
    }
    for (int i = 0; i < 24; i++) {
        m_attackAttr[i] = 0;
    }
    for (int i = 0; i < 24; i++) {
        m_defenseAttr[i] = 0;
    }
}

void ftGlowModuleImpl::setup(soModuleAccesser* moduleAccesser) {
    ftManager* manager = g_ftManager;
    m_owner = manager->getOwner(moduleAccesser->getWorkManageModule().getInt(0x10000000));
}

void ftGlowModuleImpl::setGlowAttackAttr(int attr, int add) {
    m_attackAttr[attr] += add;
}

void ftGlowModuleImpl::setGlowAttackRegion(int region, int add) {
    m_attackRegion[region] += add;
}

void ftGlowModuleImpl::setGlowAttackStatus(int status, int value) {
    int* entry = m_attackStatus[m_attackStatusCount];
    entry[0] = status;
    entry[1] = value;
    m_attackStatusCount++;
}

// HYPOTHESIS: the attack data words at 0x30 and 0x38 carry the attribute and the region in their low five bits.
int ftGlowModuleImpl::getGlowAttackAdd(soCollisionAttackData* attackData) {
    u32 attr = reinterpret_cast<u32*>(attackData)[0x30 / 4] & 0x1f;
    u32 region = reinterpret_cast<u32*>(attackData)[0x38 / 4] & 0x1f;
    return m_attackRegion[region] + m_attackAttr[attr];
}

int ftGlowModuleImpl::getGlowAttack(soCollisionAttackData* attackData) const {
    int attack = getGlowAttack();
    return m_owner->getGlowAttackAdd() + (m_attackStatusAdd + (attack + const_cast<ftGlowModuleImpl*>(this)->getGlowAttackAdd(attackData)));
}

int ftGlowModuleImpl::getWeaponGlowAttack() {
    return m_weaponAttack;
}

void ftGlowModuleImpl::setGlowDefenseAttr(int attr, int add) {
    m_defenseAttr[attr] += add;
}

int ftGlowModuleImpl::getGlowDefense(soCollisionAttackData* attackData) {
    int defense = getGlowDefense();
    int add = m_owner->getGlowDefenseAdd();
    return m_defenseAttr[reinterpret_cast<u32*>(attackData)[0x30 / 4] & 0x1f] + (add + defense);
}

// The queued attack glow of the new status counts from now on.
void ftGlowModuleImpl::notifyEventChangeStatus(int status) {
    if (isGlow() == true) {
        m_attackStatusAdd = 0;
        for (int i = 0; i < m_attackStatusCount; i++) {
            if (m_attackStatus[i][0] == status) {
                m_attackStatusAdd += m_attackStatus[i][1];
            }
        }
    }
}

void ftGlowModuleImpl::setWeaponGlowAttack(int add) {
    m_weaponAttack += add;
}

void ftGlowModuleImpl::addGlowAttackStatus(int add) {
    m_attackStatusAdd += add;
}

void ftGlowModuleImpl::clearGlowAttackStatus() {
    m_attackStatusCount = 0;
}
