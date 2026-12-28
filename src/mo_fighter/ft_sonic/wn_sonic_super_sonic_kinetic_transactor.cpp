// MATCH-ONLY: built without FT_MODULE_BUILDER (configure.py): the module-builder header layouts change the inlined soKineticEnergy destructors here.
// MATCH-ONLY: native final-move updates call the scalar Vec2 assignment.
#define MT_VEC2F_ASSIGN_NOINLINE
// BYTES: inline the base constructor and use this unit's normal energy constructor and assignment below.
#define FT_KINETIC_STOP_IMPLEMENTATION
#define WN_KINETIC_NORMAL_EXTERN
// BYTES: the destructor of the base energy is a call here (the temporary energy of the reset stays on the stack).
#define SO_KINETIC_ENERGY_DTOR_EXTERN
#include <wn/sonic/wn_sonic_super_sonic_kinetic_transactor.h>
#include <wn/wn_kinetic_transactor.h>
#include <so/so_module_accesser.h>
#include <so/so_value_accesser.h>
#include <so/controller/so_controller_impl.h>
#include <math.h>

// BYTES: constructing the five vectors in place lets MWCC form the temporary's address at destruction.
inline soKineticEnergyNormal::soKineticEnergyNormal(const Vec2f& speed, const Vec2f& accel, const Vec2f& target,
                                                   const Vec2f& brake, const Vec2f& limit, bool unk30, bool friction)
    : soKineticEnergy(false), m_speed(speed), m_accel(accel), m_speedTarget(target), m_brake(brake), m_speedLimit(limit) {
    m_unk30 = unk30;
    m_considerGroundFriction = friction;
    m_unk32 = true;
}

// MATCH-ONLY: as in so_kinetic_energy_normal.h, the assignment copies each vector as two words.
inline soKineticEnergyNormal& soKineticEnergyNormal::operator=(const soKineticEnergyNormal& other) {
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

// The original family owns these finite-value and near-zero helpers.
// HYPOTHESIS: public spelling is map-derived; behavior is proved by both callers.
inline bool mtIsNormal(float value) __attribute__((never_inline)) {
    union { float value; u32 bits; } data;
    data.value = value;
    bool result = true;
    if (((data.bits >> 23) & 0xff) == 0xff) result = false;
    return result;
}
inline bool mtIsZero(float value) __attribute__((never_inline)) {
    bool result = false;
    double magnitude = __fabs(value);
    value = magnitude;
    if (value < 0.00001f) result = true;
    return result;
}

// HYPOTHESIS: the transactor reaches each energy of its instance pools through an overload selected by an empty
// soIntToType<pool level> tag; the value-initialized one-byte tag temporary is the zero byte stored before each lookup
// (as in wn_pikmin_pikmin.cpp and wn_diddy_barrel_kinetic_transactor.cpp).
static inline soKineticEnergyNormal* getEnergy(wnSonicSuperSonicNormalEnergyPool* pools, const soIntToType<0>&) {
    return pools->getSub().getInstanceAt(0);
}
static inline wnKineticEnergyGravity* getEnergy(wnSonicSuperSonicKineticPools* pools, const soIntToType<1>&) {
    return pools->getSub().getInstanceAt(0);
}

static inline void setFinalMoveSpeedLimit(soKineticEnergyNormal* normalEnergy, soModuleAccesser* acc) {
    Vec2f speedLimit(soValueAccesser::getConstantFloat(acc, 0xfa1, 0), soValueAccesser::getConstantFloat(acc, 0xfa3, 0));
    normalEnergy->m_speedLimit = speedLimit;
}
static inline void setFinalMoveSpeedTarget(soKineticEnergyNormal* normalEnergy, soModuleAccesser* acc) {
    Vec2f speedTarget(soValueAccesser::getConstantFloat(acc, 0xfa1, 0), soValueAccesser::getConstantFloat(acc, 0xfa3, 0));
    normalEnergy->m_speedTarget = speedTarget;
}

// Kinetic 0x20 initializes the Final Move energy; 0x21 adds the vertical
// gravity energy. Earlier kinds use the shared weapon policy.
void wnSonicSuperSonicKineticTransactor::changeKinetic(
    int kineticType, wnSonicSuperSonicKineticPools* pools, soModuleAccesser* acc) {
    if (kineticType <= 0x1F) {
        wnKineticTransactor::changeKinetic(kineticType, pools, acc);
        return;
    }
    switch (kineticType) {
    case 0x20: {
        wnSonicSuperSonicKineticTransactor empty = {};
        empty.changeKineticFinalMove(pools, acc);
        break;
    }
    case 0x21: {
        wnSonicSuperSonicKineticTransactor empty = {};
        empty.changeKineticSub(pools, acc);
        break;
    }
    }
}

// Preserve the current main-attribute velocity when re-entering either Final
// Move mode, then reset the normal energy's targets from the article parameters.
void wnSonicSuperSonicKineticTransactor::changeKineticFinalMoveCommon(
    wnSonicSuperSonicKineticPools* pools, soModuleAccesser* acc) {
    Vec2f previousSpeed = acc->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(soKineticEnergy::ATTRIBUTE_MASK_MAIN));
    acc->getKineticModule().unableEnergyAll();

    soKineticEnergyNormal* normalEnergy = getEnergy(pools, soIntToType<0>());
    *normalEnergy = soKineticEnergyNormal(Vec2f(0.0f, 0.0f), Vec2f(0.0f, 0.0f), Vec2f(-1.0f, -1.0f), Vec2f(0.0f, 0.0f),
                                          Vec2f(-1.0f, -1.0f), false, false);

    if (acc->getKineticModule().getKineticType() == 0x20 ||
        acc->getKineticModule().getKineticType() == 0x21) {
        normalEnergy->m_speed = previousSpeed;
    }

    setFinalMoveSpeedLimit(normalEnergy, acc);
    setFinalMoveSpeedTarget(normalEnergy, acc);
    normalEnergy->enable();
}

// The aerial sub-mode keeps the common normal energy and enables vertical
// movement with its parameterized launch speed and no gravity acceleration.
void wnSonicSuperSonicKineticTransactor::changeKineticSub(
    wnSonicSuperSonicKineticPools* pools, soModuleAccesser* acc) {
    changeKineticFinalMoveCommon(pools, acc);
    wnKineticEnergyGravity* gravity = getEnergy(pools, soIntToType<1>());
    gravity->m_speedY = soValueAccesser::getConstantFloat(acc, 0xfa7, 0);
    gravity->m_gravity = 0.0f;
    gravity->m_speedLimit = -1.0f;
    gravity->enable();
}

void wnSonicSuperSonicKineticTransactor::updateEnergy(soKineticEnergyNormal* energy, soModuleAccesser* acc) {
    if (acc->getKineticModule().getKineticType() == 0x20 || acc->getKineticModule().getKineticType() == 0x21)
        updateEnergyFinalMoveCommon(energy, acc);
    else
        energy->updateEnergy(acc);
}
static inline bool isNormalVec(const Vec2f& v) {
    bool result = mtIsNormal(v.m_x);
    if (result) result = mtIsNormal(v.m_y);
    return result;
}
static inline bool isZeroVec(const Vec2f& v) {
    bool result = false;
    if (mtIsZero(v.m_x) && mtIsZero(v.m_y)) result = true;
    return result;
}
static inline bool isMoving(soKineticEnergyNormal* energy) {
    return isNormalVec(energy->getSpeed()) == true && isZeroVec(energy->getSpeed()) == false;
}
void wnSonicSuperSonicKineticTransactor::updateEnergyFinalMoveCommon(soKineticEnergyNormal* energy, soModuleAccesser* acc) {
    float stickX = acc->getControllerModule().getStickX();
    float stickY = acc->getControllerModule().getStickY();
    float magnitude;
    float brake = 0.0f;
    if (isNormalVec(energy->getSpeed()) == true && isZeroVec(energy->getSpeed()) == false) {
        brake = energy->getSpeed().length() * soValueAccesser::getConstantFloat(acc, 0xfa5, 0);
    }
    Vec2f braking(0.0f, 0.0f);
    Vec2f target(-1.0f, -1.0f);
    Vec2f acceleration(0.0f, 0.0f);
    Vec2f retainedSpeed = energy->getSpeed();
    float priorLength = energy->getSpeed().length();
    double absolute = __fabs(stickX);
    magnitude = absolute;
    if (magnitude < soValueAccesser::getConstantFloat(acc, 0xfa4, 0)) {
        braking.m_x = brake;
        target.m_x = 0.0f;
    } else {
        acceleration.m_x = stickX * soValueAccesser::getConstantFloat(acc, 0xfa0, 0);
    }
    if (acc->getKineticModule().getKineticType() == 0x20 && stickY < soValueAccesser::getConstantFloat(acc, 0xfa4, 0)) {
        retainedSpeed.m_y = 0.0f;
    } else {
        absolute = __fabs(stickY);
        magnitude = absolute;
        if (magnitude < soValueAccesser::getConstantFloat(acc, 0xfa4, 0)) {
            braking.m_y = brake;
            target.m_y = 0.0f;
        } else {
            acceleration.m_y = stickY * soValueAccesser::getConstantFloat(acc, 0xfa2, 0);
            if (acc->getKineticModule().getKineticType() == 0x20) {
                acc->getSituationModule().setKind(Situation_Air, false);
                acc->getGroundModule().setCorrect(soGroundShapeImpl::Correct_Air, 0);
            }
        }
    }
    energy->m_accel = acceleration;
    energy->m_brake = braking;
    energy->m_speedTarget = target;
    energy->m_speed = retainedSpeed;
    if (energy->isEnable() == true && !energy->isSuspend()) energy->updateEnergy(acc);
    bool stop = false;
    if (energy->getSpeed().length() < priorLength) {
        if (energy->getSpeed().length() < soValueAccesser::getConstantFloat(acc, 0xfa6, 0)) stop = true;
    }
    if (stop) energy->m_speed = Vec2f(0.0f, 0.0f);
}
void wnSonicSuperSonicKineticTransactor::updateEnergy(wnKineticEnergyGravity* energy, soModuleAccesser* acc) {
    if (acc->getKineticModule().getKineticType() == 0x21)
        updateEnergyFinalMoveCommon(energy, acc);
    else
        energy->updateEnergy(acc);
}
void wnSonicSuperSonicKineticTransactor::updateEnergyFinalMoveCommon(wnKineticEnergyGravity* energy, soModuleAccesser* acc) {
    double absoluteStick = __fabs(acc->getControllerModule().getStickY());
    float magnitude = absoluteStick;
    if (magnitude < soValueAccesser::getConstantFloat(acc, 0xfa4, 0))
        energy->m_speedY = soValueAccesser::getConstantFloat(acc, 0xfa7, 0);
    else
        energy->m_speedY = 0.0f;
}
