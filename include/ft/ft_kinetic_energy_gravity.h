#pragma once

#include <StaticAssert.h>
#include <mt/mt_vector.h>
#include <so/kinetic/so_kinetic_energy.h>
#include <types.h>

// The fighter gravity energy (the code is in sora_melee). Part of ft_kinetic_energy.h, which includes this header.
class ftKineticEnergyGravity : public soKineticEnergy {
public:
    ftKineticEnergyGravity(); // sora_melee
    virtual ~ftKineticEnergyGravity() { }
    virtual void resetEnergy(int, const Vec2f&, const Vec3f&, soModuleAccesser*);
    virtual void clearSpeed();
    virtual void updateEnergy(soModuleAccesser*);
    virtual void mulSpeed(Vec3f*);
    virtual void mulAccel(Vec3f*);
    virtual void reflectSpeed(const Vec3f&);
    virtual void reflectAccel(const Vec3f&);
    virtual void clearRotSpeed();
    virtual Vec3f getRotation() const;
    virtual Vec2f getSpeed() const;

    s32 m_resetType;
    // Verified by ftKineticEnergyGravity::getSpeed: vertical speed at 0xC.
    float m_speedY;
    float m_gravity;
    float m_fallSpeedMax;
    // Yoshi kinetic mode 0x68 writes this offset as a scalar float.
    float unk18;
    // Vertical speed limit used when m_limitMode selects the current direction.
    float unk1C;
    // Reset snapshots the owner's gravity multiplier; update applies it to speed and acceleration.
    float m_gravityMul;
    // -1 disables the limit; 0 limits falling, 1 rising, 2 both directions.
    s32 m_limitMode;
};
static_assert(sizeof(ftKineticEnergyGravity) == 0x28, "Gravity energy extent");
