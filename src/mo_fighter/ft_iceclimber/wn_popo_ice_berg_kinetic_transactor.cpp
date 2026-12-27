#define MT_VEC3F_SUB_NOINLINE // BYTES: the node offsets call the REL's out-of-line Vec3f::operator-
#define WN_WEAPON_NO_COMMON_ENERGIES
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
#define WN_ARTICLE_ANIMCMD_INT
#define FT_REL_LINK_EXTERN
#define WN_KINETIC_GENERIC_BUILDER
#define WN_KINETIC_NORMAL_HOLDER_DEFAULT
#define WN_KINETIC_NORMAL_EXTERN
#define SO_NULLABLE_INLINE_CTOR
#define MT_VEC2F_ASSIGN_NOINLINE
#define MT_VEC3F_CTOR_NOINLINE
#include <wn/wn_module_accesser_builder.h>
#include <wn/popo/wn_popo_ice_berg.h>
#include <so/so_module_accesser.h>
#include <so/so_value_accesser.h>

void wnPopoIceBergKineticTransactor::changeKinetic(int kineticType, wnPopoIceBergKineticPools* pools, soModuleAccesser* acc) {
    if (kineticType <= 0x1f) {
        wnKineticTransactor::changeKinetic(kineticType, pools, acc);
        return;
    }
    switch (kineticType) {
    case 32:
        changeKineticSub(soIntToType<32>(), pools, acc);
        break;
    case 33:
        changeKineticSub(soIntToType<33>(), pools, acc);
        break;
    }
}

void wnPopoIceBergKineticTransactor::changeKineticSub(const soIntToType<32>&, wnPopoIceBergKineticPools* pools, soModuleAccesser* acc) {
    acc->getKineticModule().unableEnergyAll();
    float targetY = acc->getWorkManageModule().getFloat(0x11000004);
    float distance = targetY - acc->getPostureModule().getPos().m_y;
    float frames = soValueAccesser::getConstantInt(acc, 0x5dc0, 0);
    soKineticEnergyNormal* energy = pools->getEnergy(soIntToType<0>());
    *energy = soKineticEnergyNormal(Vec2f(0.0f, 0.0f), Vec2f(0.0f, 0.0f), Vec2f(-1.0f, -1.0f),
                                  Vec2f(0.0f, 0.0f), Vec2f(-1.0f, -1.0f), false, false);
    energy->setSpeed(&Vec2f(0.0f, distance / frames));
    energy->enable();
}

// BYTES: link order. This unit owns the weak copies of the normal energy's constructor, speed setter and assignment.
__declspec(weak) soKineticEnergyNormal::soKineticEnergyNormal(const Vec2f& speed, const Vec2f& accel, const Vec2f& target,
                                                    const Vec2f& brake, const Vec2f& limit, bool unk30, bool friction) :
    soKineticEnergy(false) {
    Vec2f::copy(m_speed, speed);
    Vec2f::copy(m_accel, accel);
    Vec2f::copy(m_speedTarget, target);
    Vec2f::copy(m_brake, brake);
    Vec2f::copy(m_speedLimit, limit);
    m_unk30 = unk30;
    m_considerGroundFriction = friction;
    m_unk32 = true;
}

__declspec(weak) void soKineticEnergyNormal::setSpeed(Vec2f* speed) {
    m_speed.m_x = speed->m_x;
    m_speed.m_y = speed->m_y;
}

__declspec(weak) soKineticEnergyNormal& soKineticEnergyNormal::operator=(const soKineticEnergyNormal& other) {
    soKineticEnergy::operator=(other);
    Vec2f::copy(m_speed, other.m_speed);
    Vec2f::copy(m_accel, other.m_accel);
    Vec2f::copy(m_speedTarget, other.m_speedTarget);
    Vec2f::copy(m_brake, other.m_brake);
    Vec2f::copy(m_speedLimit, other.m_speedLimit);
    m_unk30 = other.m_unk30;
    m_considerGroundFriction = other.m_considerGroundFriction;
    m_unk32 = other.m_unk32;
    return *this;
}

void wnPopoIceBergKineticTransactor::changeKineticSub(const soIntToType<33>&, wnPopoIceBergKineticPools* pools, soModuleAccesser* acc) {
    acc->getKineticModule().unableEnergyAll();
    float targetY = acc->getWorkManageModule().getFloat(0x11000004);
    float offset = soValueAccesser::getConstantFloat(acc, 0xfa2, 0);
    offset *= acc->getWorkManageModule().getFloat(0x11000002);
    float distance = targetY - offset - acc->getPostureModule().getPos().m_y;
    float frames = soValueAccesser::getConstantInt(acc, 0x5dc1, 0);
    soKineticEnergyNormal* energy = pools->getEnergy(soIntToType<0>());
    *energy = soKineticEnergyNormal(Vec2f(0.0f, 0.0f), Vec2f(0.0f, 0.0f), Vec2f(-1.0f, -1.0f),
                                  Vec2f(0.0f, 0.0f), Vec2f(-1.0f, -1.0f), false, false);
    energy->setSpeed(&Vec2f(0.0f, distance / frames));
    energy->enable();
}
