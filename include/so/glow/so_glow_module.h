#pragma once

#include <StaticAssert.h>
#include <so/so_null.h>
#include <types.h>

class soModuleAccesser;
struct soCollisionAttackData;

// The glow ("aura") module: an attack and a defense level, an attack cap and the damage multiplier range used when an
// attacker's glow attack differs from the defender's glow defense. soGlowModuleSimple (so_glow_module_simple.cpp) is the
// variant for articles, which can take the glow of the fighter they are linked to; ftGlowModuleImpl is the fighters' one.
// HYPOTHESIS: the method names of the slots that no map name covers. so/glow/so_glow_module_impl.h (the module builders)
// and so/glow/so_glow_module_simple.h declare these classes with fewer members: include only one of the three.
class soGlowModule : public soNullable {
public:
    virtual ~soGlowModule() { }
    virtual void clear() = 0; // 0x10
    virtual void setup(soModuleAccesser* moduleAccesser) = 0; // 0x14
    virtual int getGlowAttack() const = 0; // 0x18
    virtual void setGlowAttack(int attack) = 0; // 0x1C
    virtual bool isGlow() const = 0; // 0x20
    virtual int getGlowDefense() = 0; // 0x24
    virtual void setGlowDefense(int defense) = 0; // 0x28
    virtual void setGlowEffect(float eff, float min, float max) = 0; // 0x2C
    virtual float getGlowEffect() = 0; // 0x30
    virtual float getGlowDamageMin() = 0; // 0x34
    virtual float getGlowDamageMax() = 0; // 0x38
    virtual void setGlowAttackMax(int attackMax) = 0; // 0x3C
    virtual int getGlowAttackMax() = 0; // 0x40
    virtual void setGlowAttackAttr(int attr, int add) = 0; // 0x44
    virtual void setGlowAttackRegion(int region, int add) = 0; // 0x48
    virtual void clearGlowAttackStatus() = 0; // 0x4C
    virtual void setGlowAttackStatus(int status, int value) = 0; // 0x50
    virtual void addGlowAttackStatus(int add) = 0; // 0x54
    virtual int getGlowAttackAdd(soCollisionAttackData* attackData) = 0; // 0x58
    virtual int getGlowAttack(soCollisionAttackData* attackData) const = 0; // 0x5C
    virtual void setWeaponGlowAttack(int add) = 0; // 0x60
    virtual int getWeaponGlowAttack() = 0; // 0x64
    virtual void setGlowDefenseAttr(int attr, int add) = 0; // 0x68
    virtual int getGlowDefense(soCollisionAttackData* attackData) = 0; // 0x6C
    virtual float modifyPower(float power, soCollisionAttackData* attackData, soGlowModule* attacker) = 0; // 0x70
    virtual float calcPower(float power, soCollisionAttackData* attackData, int attack) = 0; // 0x74
    virtual void setRefLinkNo(int refLinkNo) = 0; // 0x78
    virtual void debugPrint() = 0; // 0x7C
    virtual void notifyEventChangeStatus(int status) = 0; // 0x80
};

class soGlowModuleImpl : public soGlowModule {
public:
    int m_glowAttack; // 0x08
    int m_glowDefense; // 0x0C
    int m_glowAttackMax; // 0x10
    float m_glowEffect; // 0x14
    float m_glowDamageMin; // 0x18
    float m_glowDamageMax; // 0x1C
    bool m_isGlow; // 0x20

    soGlowModuleImpl(soModuleAccesser* moduleAccesser);
    virtual ~soGlowModuleImpl();
    virtual void clear();
    virtual void setup(soModuleAccesser* moduleAccesser) { }
    virtual int getGlowAttack() const { return m_glowAttack; }
    virtual void setGlowAttack(int attack);
    virtual bool isGlow() const { return m_isGlow; }
    virtual int getGlowDefense();
    virtual void setGlowDefense(int defense);
    virtual void setGlowEffect(float eff, float min, float max) {
        m_glowEffect = eff;
        m_glowDamageMin = min;
        m_glowDamageMax = max;
    }
    virtual float getGlowEffect() { return m_glowEffect; }
    virtual float getGlowDamageMin() { return m_glowDamageMin; }
    virtual float getGlowDamageMax() { return m_glowDamageMax; }
    virtual void setGlowAttackMax(int attackMax) { m_glowAttackMax = attackMax; }
    virtual int getGlowAttackMax() { return m_glowAttackMax; }
    virtual void setGlowAttackAttr(int attr, int add) { }
    virtual void setGlowAttackRegion(int region, int add) { }
    virtual void clearGlowAttackStatus() { }
    virtual void setGlowAttackStatus(int status, int value) { }
    virtual void addGlowAttackStatus(int add) { }
    virtual int getGlowAttackAdd(soCollisionAttackData* attackData) { return 0; }
    virtual int getGlowAttack(soCollisionAttackData* attackData) const { return getGlowAttack(); }
    virtual void setWeaponGlowAttack(int add) { }
    virtual int getWeaponGlowAttack() { return getGlowAttack(); }
    virtual void setGlowDefenseAttr(int attr, int add) { }
    virtual int getGlowDefense(soCollisionAttackData* attackData);
    virtual float modifyPower(float power, soCollisionAttackData* attackData, soGlowModule* attacker);
    virtual float calcPower(float power, soCollisionAttackData* attackData, int attack);
    virtual void setRefLinkNo(int refLinkNo) { }
    virtual void debugPrint();
    virtual void notifyEventChangeStatus(int status) { }
};
static_assert(sizeof(soGlowModuleImpl) == 0x24, "Class is wrong size!");
