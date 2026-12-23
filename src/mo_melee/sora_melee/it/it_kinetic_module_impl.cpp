#define SO_INSTANCE_UNIT_LOCAL_TEMPLATE
#define SO_INSTANCE_UNIT_EXTERNAL_FULL_PROPERTY_CTOR
#define SO_INSTANCE_UNIT_EXTERNAL_GET_ATTRIBUTE
#define SO_INSTANCE_UNIT_PTR_DTOR
#define SO_ARRAY_LIST_EXTERNAL_INDEX_MEMBERS
#define SO_ARRAY_LIST_UNIQ_HELPERS
#define MT_VEC3F_MUL_INLINE
#define MT_VEC3F_SUB_FRESH_REGS
#define MT_VEC3F_OPERATOR_MUL_FRESH_REGS
#define IT_KINETIC_MODULE_IMPL_FULL
#define IT_KINETIC_ENERGY3F_CLEAR_CHAIN
#define SO_KINETIC_MODULE_IMPL_CTOR_2

#include <it/item.h>
#include <it/kinetic/it_kinetic_energy.h>
#include <it/kinetic/it_kinetic_module_impl.h>
#include <math.h>
#include <mt/mt_prng.h>
#include <new>
#include <so/kinetic/so_kinetic_module_impl.h>
#include <so/so_kinetic_utility.h>
#include <so/so_module_accesser.h>
#include <types.h>

// HYPOTHESIS: the item status data keeps the kinetic type of the status in bits 11-18 of its word at +0xC.
struct itStatusData : public soStatusData {
    char unk0[0xC];
    int unkC : 11;
    int m_kineticType : 8;
    int unkC_19 : 13;
};

// HYPOTHESIS: an inline of the ground movement energy in the original (as in emKineticModuleImpl): its outside speed and
// rotation inputs; the zero rotation is still added.
static inline void addGroundMovementOutside(soKineticEnergyGroundMovement* energy, const Vec2f* speed, float rotation) {
    energy->m_outsideSpeed += *speed;
    energy->m_rotation += rotation;
}

itKineticModuleImpl::itKineticModuleImpl(soModuleAccesser* moduleAccesser)
    : soKineticModuleImpl(moduleAccesser, &m_energyManager),
      soStatusEventObserver(moduleAccesser->getEventManageModule().getManageId(), -1), soAnimCmdEventObserver(-1, static_cast<s8>(0)),
      m_kineticType(-1), m_kineticFlag(0), m_unk2C0(0), m_unk2C4(0), m_unk2C8(-1), m_slopeType(static_cast<itParam::SlopeType>(0)),
      m_unk2D0(0), m_unk2D4(0.0f, 0.0f), m_unk2DC(0.0f, 0.0f), m_unk2E4(1.0f), m_unk2E8(0.0f), m_unk2F4(false),
      m_unk2F8(0.0f, 0.0f, 0.0f), m_unk304(0), m_unk305(0), m_unk306(0), m_unk30C(0xFFFF) {
    addEnergy(&m_rotEnergy, BaseItem::Kinetic::Energy::Id_Rot, soKineticEnergy::AttributeFlag(soKineticEnergy::ATTRIBUTE_MASK_MAIN), -1);
    unableEnergy(BaseItem::Kinetic::Energy::Id_Rot);
    addEnergy(&m_moveEnergy, BaseItem::Kinetic::Energy::Id_Outer, soKineticEnergy::AttributeFlag(soKineticEnergy::ATTRIBUTE_MASK_MAIN), -1);
    unableEnergy(BaseItem::Kinetic::Energy::Id_Outer);
    addEnergy(&m_gravityEnergy, BaseItem::Kinetic::Energy::Id_Gravity, soKineticEnergy::AttributeFlag(soKineticEnergy::ATTRIBUTE_MASK_MAIN), -1);
    unableEnergy(BaseItem::Kinetic::Energy::Id_Gravity);
    addEnergy(&m_energy3, BaseItem::Kinetic::Energy::Id_Ground, soKineticEnergy::AttributeFlag(soKineticEnergy::ATTRIBUTE_MASK_MAIN), -1);
    unableEnergy(BaseItem::Kinetic::Energy::Id_Ground);
    addEnergy(&m_aiMoveEnergy, BaseItem::Kinetic::Energy::Id_AI_Move, soKineticEnergy::AttributeFlag(soKineticEnergy::ATTRIBUTE_MASK_MAIN), -1);
    unableEnergy(BaseItem::Kinetic::Energy::Id_AI_Move);
    addEnergy(&m_aiRotEnergy, BaseItem::Kinetic::Energy::Id_AI_Rot, soKineticEnergy::AttributeFlag(soKineticEnergy::ATTRIBUTE_MASK_MAIN), -1);
    unableEnergy(BaseItem::Kinetic::Energy::Id_AI_Rot);
    addEnergy(&m_energy6, BaseItem::Kinetic::Energy::Id_Motion, soKineticEnergy::AttributeFlag(soKineticEnergy::ATTRIBUTE_MASK_MAIN), -1);
    unableEnergy(BaseItem::Kinetic::Energy::Id_Motion);
    addEnergy(&m_energy7, BaseItem::Kinetic::Energy::Id_Stop, soKineticEnergy::AttributeFlag(soKineticEnergy::ATTRIBUTE_MASK_MAIN), -1);
    unableEnergy(BaseItem::Kinetic::Energy::Id_Stop);
    addEnergy(&m_jostleEnergy, BaseItem::Kinetic::Energy::Id_Jostle, soKineticEnergy::AttributeFlag(soKineticEnergy::ATTRIBUTE_MASK_EXTERN), -1);
    unableEnergy(BaseItem::Kinetic::Energy::Id_Jostle);
    addEnergy(&m_groundMovementEnergy, BaseItem::Kinetic::Energy::Id_Ground_Movement, soKineticEnergy::AttributeFlag(soKineticEnergy::ATTRIBUTE_MASK_GROUND), -1);
    unableEnergy(BaseItem::Kinetic::Energy::Id_Ground_Movement);
    addEnergy(&m_windEnergy, BaseItem::Kinetic::Energy::Id_Wind, soKineticEnergy::AttributeFlag(soKineticEnergy::ATTRIBUTE_MASK_EXTERN), -1);
    unableEnergy(BaseItem::Kinetic::Energy::Id_Wind);
    m_unk308 = 0;
    m_unk30C = 0xFFFF;
}

// HYPOTHESIS: inlines of the energies in the original (the wind energy's virtual init is their out-of-line counterpart):
// every energy back to its default state.
static inline void init(itKineticEnergy3f* energy) {
    energy->m_speed = energy->m_accel = energy->m_brake = Vec3f(0.0f, 0.0f, 0.0f);
    energy->m_stableSpeed = energy->m_limit = Vec3f(-1.0f, -1.0f, -1.0f);
    energy->m_isFollowGroundNormal = false;
    energy->m_considerGroundFriction = false;
    energy->m_limitFlags = 0x3F;
}

static inline void init(itKineticEnergy* energy) {
    energy->m_speed = energy->m_accel = energy->m_brake = Vec2f(0.0f, 0.0f);
    energy->m_stableSpeed = energy->m_limit = Vec2f(-1.0f, -1.0f);
    energy->m_isFollowGroundNormal = false;
    energy->m_considerGroundFriction = false;
    energy->m_limitFlags = 0x3F;
}

static inline void init(itKineticEnergyGravity* energy) {
    energy->m_speed = energy->m_accel = energy->m_brake = 0.0f;
    energy->m_stableSpeed = energy->m_limit = -1.0f;
    energy->m_limitFlags = 0x3F;
}

static inline void init(soKineticEnergyJostle* energy) {
    energy->m_speed = Vec3f(0.0f, 0.0f, 0.0f);
}

static inline void init(soKineticEnergyGroundMovement* energy) {
    energy->m_speed = energy->m_outsideSpeed = Vec2f(0.0f, 0.0f);
    energy->m_outsideRotation = 0.0f;
    energy->m_rotation = 0.0f;
    energy->m_prevGroundAngle = 0.0f;
    energy->m_rotationEnabled = false;
}

void itKineticModuleImpl::activate() {
    soKineticModuleImpl::activate();
    m_kineticType = -1;
    m_kineticFlag.m_mask = 0;
    m_unk2C4 = m_unk2C0 = 0;
    m_unk2C8 = -1;
    m_slopeType = static_cast<itParam::SlopeType>(0);
    m_unk2D0 = 0;
    m_unk2D4 = Vec2f(0.0f, 0.0f);
    m_unk2DC = Vec2f(0.0f, 0.0f);
    m_unk2E4 = 1.0f;
    m_unk2E8 = 0.0f;
    m_unk2EC = Vec2f(0.0f, 0.0f);
    m_unk2F4 = false;
    m_unk2F8 = Vec3f(0.0f, 0.0f, 0.0f);
    init(&m_rotEnergy);
    init(&m_moveEnergy);
    init(&m_gravityEnergy);
    init(&m_energy3);
    init(&m_aiMoveEnergy);
    init(&m_aiRotEnergy);
    init(&m_energy6);
    init(&m_energy7);
    init(&m_jostleEnergy);
    init(&m_groundMovementEnergy);
    m_windEnergy.init();
    m_rotEnergy.resume();
    m_gravityEnergy.resume();
    m_energy3.resume();
    m_aiMoveEnergy.resume();
    m_aiRotEnergy.resume();
    m_energy6.resume();
    m_energy7.resume();
    m_jostleEnergy.resume();
    m_groundMovementEnergy.resume();
    m_windEnergy.resume();
    unableEnergyAll();
    m_unk308 = 0;
    m_unk30C = 0xFFFF;
    m_unk305 = 0;
    m_unk304 = 0;
    m_unk306 = 0;
}

void itKineticModuleImpl::setSlopeType(itParam::SlopeType slopeType) {
    m_slopeType = slopeType;
}

void itKineticModuleImpl::changeKinetic(int kineticType, soModuleAccesser* moduleAccesser) {
    int prevType = m_kineticType;
    m_kineticType = kineticType;
    if (kineticType == prevType) {
        return;
    }
    switch (kineticType) {
        case 0:
            initializeNormal(moduleAccesser);
            break;
        case 1:
            initializeHave(moduleAccesser);
            break;
        case 2:
            initializeRolling(moduleAccesser);
            break;
        case 3:
            initializeNormal(moduleAccesser);
            m_energy3.disable();
            m_energy7.disable();
            m_energy6.disable();
            break;
        case -1:
            m_jostleEnergy.disable();
            break;
    }
}

void itKineticModuleImpl::addRotation(const Vec3f* rot, soModuleAccesser* moduleAccesser) {
    Vec3f sum = m_rotEnergy.getRotation() + *rot;
    Vec3f brake(0.02f, 0.02f, 0.02f);
    m_rotEnergy.resetEnergy(-1, Vec2f(0.0f, 0.0f), sum, moduleAccesser);
    m_rotEnergy.m_stableSpeed = Vec3f(0.0f, 0.0f, 0.0f);
    m_rotEnergy.m_brake = brake;
    m_rotEnergy.enable();
}

void itKineticModuleImpl::clearRotation() {
    m_rotEnergy.clearRotSpeed();
}

void itKineticModuleImpl::clearSpeed(bool clearGravity, soModuleAccesser* moduleAccesser) {
    m_moveEnergy.clearSpeed();
    if (clearGravity && m_gravityEnergy.isEnable()) {
        m_gravityEnergy.clearSpeed();
    }
}

void itKineticModuleImpl::addSpeed(const Vec3f* speed, bool addGravity, soModuleAccesser* moduleAccesser) {
    Vec3f sum = m_moveEnergy.getSpeed3f();
    sum.m_x += speed->m_x;
    sum.m_z += speed->m_z;
    if (addGravity && m_gravityEnergy.isEnable()) {
        Vec2f gravity = m_gravityEnergy.getSpeed();
        gravity.m_y += speed->m_y;
        m_gravityEnergy.m_speed = gravity.m_y;
    } else {
        sum.m_y += speed->m_y;
    }
    BaseItem* item = static_cast<BaseItem*>(&moduleAccesser->getStageObject());
    Vec3f rot(0.0f, 0.0f, 0.0f);
    m_moveEnergy.m_speed = sum;
    m_moveEnergy.m_stableSpeed = Vec3f(0.0f, 0.0f, 0.0f);
    m_moveEnergy.m_brake = Vec3f(item->getParam(itValueAccesser::Specialized_Param_Float_Air_Brake_X),
                                 item->getParam(itValueAccesser::Specialized_Param_Float_Gravity_Accel), 0.0f);
    m_moveEnergy.m_limit = Vec3f(item->getParam(itValueAccesser::Specialized_Param_Float_Outer_Limit_Speed_X),
                                 item->getParam(itValueAccesser::Specialized_Param_Float_Outer_Limit_Speed_Y), -1.0f);
    m_moveEnergy.enable();
}

void itKineticModuleImpl::addSpeedOutside(soKineticEnergy::OutsideType type, Vec3f* speed) {
    switch (type) {
        case soKineticEnergy::Outside_Movement_Ground: {
            Vec2f outside(0.0f, 0.0f);
            switch (m_moduleAccesser->getSituationModule().getKind()) {
                case Situation_Ground:
                    {
 Vec2f normal(m_moduleAccesser->getGroundModule().getTouchNormal(8, 0));
 outside = soKineticUtility::projectionNormalFollow(Vec2f(speed->m_x, 0.0f), normal);
}
                    break;
            }
            if (0.0f != outside.m_x || 0.0f != outside.m_y) {
                addGroundMovementOutside(&m_groundMovementEnergy, &outside, 0.0f);
            }
            break;
        }
        case soKineticEnergy::Outside_Wind: {
            BaseItem* item = static_cast<BaseItem*>(&m_moduleAccesser->getStageObject());
            if (!(m_kineticFlag.m_mask & itParam::KINETIC_MASK_NO_WIND) && !(item->getTrait() & itParam::TRAIT_MASK_WEAPON)) {
                Vec2f wind(0.0f, 0.0f);
                Vec2f brake(0.0f, 0.0f);
                switch (m_moduleAccesser->getSituationModule().getKind()) {
                    case 0:
                        wind.m_x = speed->m_x;
                        brake.m_x = item->getParam(itValueAccesser::Specialized_Param_Float_Ground_Brake_X);
                        if (brake.m_x < 0.081f) {
                            brake.m_x = 0.081f;
                        }
                        break;
                    case 1:
                        break;
                    case 2:
                    case 3:
                        wind.m_x = speed->m_x;
                        wind.m_y += speed->m_y;
                        brake.m_x = 0.081f;
                        break;
                }
                if (0.0f != wind.m_x || 0.0f != wind.m_y) {
                    m_windEnergy.m_windSpeed += wind;
                    m_windEnergy.m_responseRetention = 0.8f;
                    m_windEnergy.m_brake = brake;
                    m_windEnergy.enable();
                }
            }
            break;
        }
        case soKineticEnergy::Outside_Attack: {
            soModuleAccesser* moduleAccesser = m_moduleAccesser;
            if (!(m_kineticFlag.m_mask & itParam::KINETIC_MASK_NO_OUTSIDE_ATTACK)) {
                addSpeedDamage(speed, moduleAccesser);
            }
            break;
        }
    }
}

void itKineticModuleImpl::addSpeedDamage(const Vec3f* speed, soModuleAccesser* moduleAccesser) {
    BaseItem* item = static_cast<BaseItem*>(&moduleAccesser->getStageObject());
    Vec3f damage(*speed);
    bool isStop;
    bool addGravity = false;
    Vec2f brake(item->getParam(itValueAccesser::Specialized_Param_Float_Air_Brake_X), 0.0f);
    Vec2f limit(-1.0f, -1.0f);
    Vec2f stableSpeed(0.0f, 0.0f);
    if (m_kineticFlag.m_mask & itParam::KINETIC_MASK_SANDBAG) {
        isStop = true;
        brake.m_x = 0.0f;
        brake.m_y = item->getParam(itValueAccesser::Specialized_Param_Float_Gravity_Accel);
    } else {
        isStop = true;
        addGravity = true;
        brake.m_x = 0.0f;
        brake.m_y = item->getParam(itValueAccesser::Specialized_Param_Float_Gravity_Accel);
    }
    if (isStop) {
        if (addGravity && m_gravityEnergy.isEnable()) {
            Vec2f gravity = m_gravityEnergy.getSpeed();
            gravity.m_y += damage.m_y;
            m_gravityEnergy.m_speed = gravity.m_y;
            damage.m_y = 0.0f;
        }
        m_energy7.resetEnergy(-1, m_energy7.getSpeed() + Vec2f(damage), Vec3f(0.0f, 0.0f, 0.0f), moduleAccesser);
        m_energy7.m_stableSpeed = Vec2f(0.0f, 0.0f);
        m_energy7.m_brake = brake;
        m_energy7.m_limit = Vec2f(item->getParam(itValueAccesser::Specialized_Param_Float_Stop_Limit_Speed_X),
                                  item->getParam(itValueAccesser::Specialized_Param_Float_Stop_Limit_Speed_Y));
        m_energy7.enable();
    } else {
        addSpeed(&damage, addGravity, moduleAccesser);
    }
}

void itKineticModuleImpl::setThrowParam(Vec3f* speed, Vec3f* rot, soModuleAccesser* moduleAccesser, bool unk) {
    m_gravityEnergy.enable();
    clearSpeed(unk, moduleAccesser);
    addSpeed(speed, unk, moduleAccesser);
    BaseItem* item = static_cast<BaseItem*>(&moduleAccesser->getStageObject());
    if (m_kineticFlag.m_mask & 0x200) {
        u32 createOwner = item->m_createOwnerTaskId;
        if (createOwner == static_cast<u32>(item->getTeamOwnerTaskId())) {
            Vec3f halfRot = *rot * 0.5f;
            addRotation(&halfRot, moduleAccesser);
            goto afterRot;
        }
    }
    addRotation(rot, moduleAccesser);
afterRot:
    if (speed->m_y >= -0.0f) {
        moduleAccesser->getGroundModule().setCorrect(soGroundShapeImpl::Correct_Air, 0);
        moduleAccesser->getSituationModule().setKind(Situation_Air, false);
        if (m_kineticFlag.m_mask & 0x100) {
            m_unk306 = 3;
        }
    }
}

static inline float fabsInline(float x) {
    return fabs(x);
}
static inline double fabsDouble(double x) {
    return __fabs(x);
}

void itKineticModuleImpl::characterBound(soModuleAccesser* moduleAccesser, bool isScatter) {
    BaseItem* item = static_cast<BaseItem*>(&moduleAccesser->getStageObject());
    Vec2f speed = getSumSpeed(soKineticEnergy::AttributeFlag(soKineticEnergy::ATTRIBUTE_MASK_ALL));
    clearSpeedAll();
    if (isScatter && fabsInline(speed.m_x) < 0.001f) {
        float a = 0.5f * randf();
        float b = fabsDouble(speed.m_y);
        float c = randaf();
        speed.m_x += c * ((0.2f + b) * (0.5f + a));
    }
    speed.m_x *= -item->getParam(itValueAccesser::Specialized_Param_Float_Bound_RefSpeed_Character_Mul);
    speed.m_y = speed.m_y * item->getParam(itValueAccesser::Specialized_Param_Float_Bound_RefSpeed_Character_Mul) +
                item->getParam(itValueAccesser::Specialized_Param_Float_Bound_RefSpeed_Character_Add_Y);
    item->onPreBound(&speed, itParam::BOUND_MASK_THROW);
    Vec3f bound(speed.m_x, speed.m_y, 0.0f);
    addSpeed(&bound, moduleAccesser);
    moduleAccesser->getWorkManageModule().setInt(0x10, BaseItem::Instance::Work::Int_Bound_Flag);
    item->requestAnimEvent(BaseItem::AnimCmd::Event_Bound);
}

void itKineticModuleImpl::notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData,
                                                  soModuleAccesser* moduleAccesser) {
    changeKinetic(static_cast<const itStatusData*>(statusData)->m_kineticType, moduleAccesser);
}

void itKineticModuleImpl::fn_27_2B6AE8(soModuleAccesser* moduleAccesser) {
    soMotionModule& motion = moduleAccesser->getMotionModule();
    if (motion.isTransMove()) {
        motion.updateTransMoveSpeed();
        Vec3f trans = motion.getTransMoveSpeed();
        if (0.0f != moduleAccesser->getPostureModule().getLr() && !(m_kineticFlag.m_mask & 0x20)) {
            if (m_kineticFlag.m_mask & 0x40) {
                trans.m_z *= moduleAccesser->getPostureModule().getLr();
            } else {
                float x = trans.m_x;
                trans.m_x = trans.m_z * moduleAccesser->getPostureModule().getLr();
                trans.m_z = x * -moduleAccesser->getPostureModule().getLr();
            }
        }
        m_energy6.m_accel = trans - m_energy6.getSpeed3f();
        m_energy6.enable();
    } else {
        m_energy6.disable();
    }
}

float itKineticModuleImpl::getSlopeAngle(soModuleAccesser* moduleAccesser, int attribute) {
    if (m_unk2C0 != 0) {
        Vec2f normal = moduleAccesser->getGroundModule().getTouchNormal(attribute, 0);
        float angle = 57.29578f * normal.angle(&Vec2f(1.0f, 0.0f)) + -90.0f;
        if (normal.m_y < 0.0f) {
            angle = 180.0f - angle;
        }
        return angle;
    }
    return 0.0f;
}

// HYPOTHESIS: an inline of the original: the angle in degrees brought into 0..360.
static inline float clampDegValue(float degree) {
    float result = fmod(degree, 360.0);
    if (result < 0.0f) {
        result += 360.0f;
    }
    return result;
}

// HYPOTHESIS: unnamed in the map: the rotation (in degrees) turned toward another one the short way round.
extern "C" Vec3f fn_27_2B71EC(Vec3f* from, Vec3f* to, float rate) {
    float x = clampDegValue(from->m_x);
    float y = clampDegValue(from->m_y);
    float z = clampDegValue(from->m_z);
    Vec3f fromDegree(x, y, z);
    x = clampDegValue(to->m_x);
    y = clampDegValue(to->m_y);
    z = clampDegValue(to->m_z);
    Vec3f toDegree(x, y, z);
    Vec3f diff = toDegree - fromDegree;
    if (diff.m_x > 180.0f) {
        diff.m_x -= 360.0f;
    } else if (diff.m_x < -180.0f) {
        diff.m_x += 360.0f;
    }
    if (diff.m_y > 180.0f) {
        diff.m_y -= 360.0f;
    } else if (diff.m_y < -180.0f) {
        diff.m_y += 360.0f;
    }
    if (diff.m_z > 180.0f) {
        diff.m_z -= 360.0f;
    } else if (diff.m_z < -180.0f) {
        diff.m_z += 360.0f;
    }
    return *from + diff * rate;
}

void itKineticModuleImpl::initializeHave(soModuleAccesser* moduleAccesser) {
    m_moveEnergy.disable();
    m_gravityEnergy.disable();
    m_rotEnergy.clearRotSpeed();
    m_rotEnergy.disable();
    m_energy3.clearSpeed();
    m_energy3.disable();
    m_aiMoveEnergy.clearSpeed();
    m_aiMoveEnergy.disable();
    m_aiRotEnergy.clearRotSpeed();
    m_aiRotEnergy.disable();
    m_energy6.clearSpeed();
    m_energy7.clearSpeed();
    m_energy7.disable();
    m_groundMovementEnergy.clearSpeed();
    m_groundMovementEnergy.disable();
    m_windEnergy.clearSpeed();
    m_windEnergy.disable();
}

void itKineticModuleImpl::initializeRolling(soModuleAccesser* moduleAccesser) {
    BaseItem* item = static_cast<BaseItem*>(&moduleAccesser->getStageObject());
    moduleAccesser->getSituationModule().getKind();
    Vec3f speed(0.0f, 0.0f, 0.0f);
    Vec3f rot(0.0f, 0.0f, 0.0f);
    m_rotEnergy.clearRotSpeed();
    m_rotEnergy.disable();
    speed.m_x += m_energy3.getSpeed().m_x;
    m_energy3.resetEnergy(-1, Vec2f(0.0f, 0.0f), Vec3f(0.0f, 0.0f, 0.0f), moduleAccesser);
    m_energy3.m_limit = Vec2f(5.0f, 1.0f);
    m_energy3.m_speed = Vec2f(speed.m_x, 0.0f);
    m_energy3.enable();
    Vec2f gravity = m_gravityEnergy.getSpeed();
    gravity.m_y += speed.m_y;
    m_gravityEnergy.resetEnergy(-1, gravity, Vec3f(0.0f, 0.0f, 0.0f), moduleAccesser);
    m_gravityEnergy.m_accel = -item->getParam(itValueAccesser::Specialized_Param_Float_Gravity_Accel);
    m_gravityEnergy.m_limit = item->getParam(itValueAccesser::Specialized_Param_Float_Gravity_Accel_Max);
    m_gravityEnergy.m_limitFlags = itKineticEnergy::Limit_PlusX | itKineticEnergy::Limit_MinusX | itKineticEnergy::Limit_MinusY;
    m_gravityEnergy.enable();
    m_groundMovementEnergy.enable();
}

void itKineticModuleImpl::fn_27_2B986C(Vec3f* speed, Vec3f* limit, Vec3f* stableSpeed, Vec3f* accel, Vec3f* brake,
                                       soModuleAccesser* moduleAccesser) {
    m_aiMoveEnergy.resetEnergy(-1, Vec2f(speed->m_x, speed->m_y), Vec3f(0.0f, 0.0f, 0.0f), moduleAccesser);
    Vec2f accel2(accel->m_x, accel->m_y);
    Vec2f brake2(brake->m_x, brake->m_y);
    Vec2f stableSpeed2(stableSpeed->m_x, stableSpeed->m_y);
    Vec2f limit2(limit->m_x, limit->m_y);
    m_aiMoveEnergy.m_accel = accel2;
    m_aiMoveEnergy.m_brake = brake2;
    m_aiMoveEnergy.m_stableSpeed = stableSpeed2;
    m_aiMoveEnergy.m_limit = limit2;
    m_aiMoveEnergy.enable();
}

bool itKineticModuleImpl::isObserv(char group) {
    bool result = false;
    if (soKineticModuleImpl::isObserv(group) || group == 'f') {
        result = true;
    }
    return result;
}

Vec2f itKineticModuleImpl::getSumSpeed(soKineticEnergy::AttributeFlag attr) {
    Vec2f sum(0.0f, 0.0f);
    if (m_kineticType == -1) {
        return sum;
    }
    if (attr.m_mask & soKineticEnergy::ATTRIBUTE_MASK_EXTERN) {
        if (m_jostleEnergy.isEnable()) {
            sum += m_jostleEnergy.getSpeed();
        }
        if (m_windEnergy.isEnable()) {
            sum += m_windEnergy.getSpeed();
        }
    }
    if (attr.m_mask & soKineticEnergy::ATTRIBUTE_MASK_GROUND) {
        if (m_groundMovementEnergy.isEnable()) {
            sum += m_groundMovementEnergy.getSpeed();
        }
    }
    if (attr.m_mask & soKineticEnergy::ATTRIBUTE_MASK_MAIN) {
        if (m_moveEnergy.isEnable()) {
            sum += m_moveEnergy.getSpeed();
        }
        if (m_gravityEnergy.isEnable()) {
            sum += m_gravityEnergy.getSpeed();
        }
        if (m_energy3.isEnable()) {
            sum += m_energy3.getSpeed();
        }
        if (m_aiMoveEnergy.isEnable()) {
            sum += m_aiMoveEnergy.getSpeed();
        }
        if (m_energy6.isEnable()) {
            sum += m_energy6.getSpeed();
        }
        if (m_energy7.isEnable()) {
            sum += m_energy7.getSpeed();
        }
    }
    return sum;
}

Vec3f itKineticModuleImpl::getSumSpeed3f(soKineticEnergy::AttributeFlag attr) {
    Vec3f sum(0.0f, 0.0f, 0.0f);
    if (m_kineticType == -1) {
        return sum;
    }
    if (attr.m_mask & soKineticEnergy::ATTRIBUTE_MASK_EXTERN) {
        if (m_jostleEnergy.isEnable()) {
            Vec3f s = m_jostleEnergy.getSpeed3f();
            Vec3fAdd(&sum, &sum, &s);
        }
        if (m_windEnergy.isEnable()) {
            Vec3f s = m_windEnergy.getSpeed3f();
            Vec3fAdd(&sum, &sum, &s);
        }
    }
    if (attr.m_mask & soKineticEnergy::ATTRIBUTE_MASK_GROUND) {
        if (m_groundMovementEnergy.isEnable()) {
            Vec3f s = m_groundMovementEnergy.getSpeed3f();
            Vec3fAdd(&sum, &sum, &s);
        }
    }
    if (attr.m_mask & soKineticEnergy::ATTRIBUTE_MASK_MAIN) {
        if (m_moveEnergy.isEnable()) {
            Vec3f s = m_moveEnergy.getSpeed3f();
            Vec3fAdd(&sum, &sum, &s);
        }
        if (m_gravityEnergy.isEnable()) {
            Vec3f s = m_gravityEnergy.getSpeed3f();
            Vec3fAdd(&sum, &sum, &s);
        }
        if (m_energy3.isEnable()) {
            Vec3f s = m_energy3.getSpeed3f();
            Vec3fAdd(&sum, &sum, &s);
        }
        if (m_aiMoveEnergy.isEnable()) {
            Vec3f s = m_aiMoveEnergy.getSpeed3f();
            Vec3fAdd(&sum, &sum, &s);
        }
        if (m_energy6.isEnable()) {
            Vec3f s = m_energy6.getSpeed3f();
            Vec3fAdd(&sum, &sum, &s);
        }
        if (m_energy7.isEnable()) {
            Vec3f s = m_energy7.getSpeed3f();
            Vec3fAdd(&sum, &sum, &s);
        }
    }
    return sum;
}

void itKineticModuleImpl::mulSpeed(Vec3f* speed, soKineticEnergy::AttributeFlag attr) {
    if (m_kineticType == -1) {
        return;
    }
    if (attr.m_mask & soKineticEnergy::ATTRIBUTE_MASK_EXTERN) {
        if (m_jostleEnergy.isEnable()) {
            m_jostleEnergy.mulSpeed(speed);
        }
        if (m_windEnergy.isEnable()) {
            m_windEnergy.mulSpeed(speed);
        }
    }
    if (attr.m_mask & soKineticEnergy::ATTRIBUTE_MASK_GROUND) {
        if (m_groundMovementEnergy.isEnable()) {
            m_groundMovementEnergy.mulSpeed(speed);
        }
    }
    if (attr.m_mask & soKineticEnergy::ATTRIBUTE_MASK_MAIN) {
        if (m_moveEnergy.isEnable()) {
            m_moveEnergy.mulSpeed(speed);
        }
        if (m_gravityEnergy.isEnable()) {
            m_gravityEnergy.mulSpeed(speed);
        }
        if (m_energy3.isEnable()) {
            m_energy3.mulSpeed(speed);
        }
        if (m_aiMoveEnergy.isEnable()) {
            m_aiMoveEnergy.mulSpeed(speed);
        }
        if (m_energy6.isEnable()) {
            m_energy6.mulSpeed(speed);
        }
        if (m_energy7.isEnable()) {
            m_energy7.mulSpeed(speed);
        }
    }
}

Vec3f itKineticModuleImpl::getSumRotation(soKineticEnergy::AttributeFlag attr) {
    Vec3f sum(0.0f, 0.0f, 0.0f);
    if (m_kineticType == -1) {
        return sum;
    }
    if (attr.m_mask & soKineticEnergy::ATTRIBUTE_MASK_MAIN) {
        if (m_rotEnergy.isEnable()) {
            Vec3f rot = m_rotEnergy.getRotation();
            Vec3fAdd(&sum, &sum, &rot);
        }
        if (m_aiRotEnergy.isEnable()) {
            Vec3f rot = m_aiRotEnergy.getRotation();
            Vec3fAdd(&sum, &sum, &rot);
        }
    }
    return sum;
}

bool itKineticModuleImpl::isTouchDown(int moduleAccesser) {
    // HYPOTHESIS: the int argument is the item's module accesser.
    soModuleAccesser* acc = reinterpret_cast<soModuleAccesser*>(moduleAccesser);
    if (acc->getSituationModule().getKind() == Situation_Ground || (m_unk308 & 1)) {
        return true;
    }
    return false;
}

void itKineticModuleImpl::setAIRotEnergy(Vec3f* rot, Vec3f brake, soModuleAccesser* moduleAccesser) {
    m_aiRotEnergy.resetEnergy(-1, Vec2f(0.0f, 0.0f), *rot, moduleAccesser);
    m_aiRotEnergy.m_stableSpeed = Vec3f(0.0f, 0.0f, 0.0f);
    m_aiRotEnergy.m_brake = brake;
    m_aiRotEnergy.enable();
}

s32 soInstanceManagerFullPropertyUniqImpl<soKineticEnergy*, 11>::add(soKineticEnergy*& elm, s32 id, soAttributeFlag attr, s16 prio) {
    s32 prevPos = size() - 1;
    if (prio >= 0) {
        prevPos = findInsertPos(prio);
    }
    s32 idx = m_arrayList.insertSubPublic(prevPos, id);
    if (idx >= 0) {
        m_arrayList.atArrayIndex(idx) = soInstanceUnitFullProperty<soKineticEnergy*>(elm, id, attr, prio);
    }
    return idx;
}

void soInstanceManagerFullPropertyUniqImpl<soKineticEnergy*, 11>::erase(s32 id) {
    m_arrayList.eraseSubPublic(id);
}

void soInstanceManagerFullPropertyUniqImpl<soKineticEnergy*, 11>::clear() {
    m_arrayList.clear();
}

soKineticEnergy*& soInstanceManagerFullPropertyUniqImpl<soKineticEnergy*, 11>::at(s32 id) {
    isContain(id);
    return m_arrayList.atArrayIndex(id).m_element;
}

soKineticEnergy*& soInstanceManagerFullPropertyUniqImpl<soKineticEnergy*, 11>::atIndex(s32 idx) {
    return m_arrayList.at(idx).m_element;
}

u32 soInstanceManagerFullPropertyUniqImpl<soKineticEnergy*, 11>::size() const {
    return m_arrayList.size();
}

bool soInstanceManagerFullPropertyUniqImpl<soKineticEnergy*, 11>::isContain(s32 id) const {
    return m_arrayList.isInUse(id);
}

soAttributeFlag soInstanceManagerFullPropertyUniqImpl<soKineticEnergy*, 11>::getAttribute(s32 id) const {
    if (!isContain(id)) {
        return soAttributeFlag(0);
    }
    return m_arrayList.atArrayIndex(id).getAttribute();
}

void soInstanceManagerFullPropertyUniqImpl<soKineticEnergy*, 11>::getPriorityArray(soArray<soKineticEnergy**>& arr) {
    s32 idx = m_arrayList.getTopIndex();
    while (idx >= 0) {
        if (idx >= 0)
            static_cast<void>(m_arrayList.capacity());
        arr.push(&m_arrayList.getUnits()[idx].m_element.m_element);
        if (idx >= 0)
            static_cast<void>(m_arrayList.capacity());
        idx = m_arrayList.getUnits()[idx].m_next;
    }
}

s32 soInstanceManagerFullPropertyUniqImpl<soKineticEnergy*, 11>::getId(s32 idx) {
    return m_arrayList.at(idx).m_id;
}

u32 soInstanceManagerFullPropertyUniqImpl<soKineticEnergy*, 11>::capacity() {
    return m_arrayList.capacity();
}

soInstanceUnitFullProperty<soKineticEnergy*>& soInstanceManagerFullPropertyUniqImpl<soKineticEnergy*, 11>::atUnitIndexFast(s32 idx) {
    return m_arrayList.at(idx);
}

s32 soInstanceManagerFullPropertyUniqImpl<soKineticEnergy*, 11>::getIndex(s32 id) const {
    return id;
}

void soInstanceManagerFullPropertyUniqImpl<soKineticEnergy*, 11>::set(soKineticEnergy* const& elm, s32 id) {
    soKineticEnergy*& dst = at(id);
    dst = elm;
}

void soInstanceManagerFullPropertyUniqImpl<soKineticEnergy*, 11>::getAttributeArray(soAttributeFlag mask, soArray<soKineticEnergy**>& arr) {
    s32 idx = m_arrayList.getTopIndex();
    while (idx >= 0) {
        if (idx >= 0)
            static_cast<void>(m_arrayList.capacity());
        soArrayListUnit<soInstanceUnitFullProperty<soKineticEnergy*>, s8>* unit = &m_arrayList.getUnits()[idx];
        soAttributeFlag attr = unit->m_element.getAttribute();
        if (attr.m_mask & mask.m_mask) {
            if (idx >= 0)
                static_cast<void>(m_arrayList.capacity());
            arr.push(&unit->m_element.m_element);
        }
        if (idx >= 0)
            static_cast<void>(m_arrayList.capacity());
        idx = unit->m_next;
    }
}

// TODO: clean up: these calls only stand in for the module's use of its energy members (the constructor and the
// energy users are not decompiled yet); they make the unit put out the energies' inline functions.
#pragma dont_inline on
void itKineticModuleImpl_useEnergies(void* p, itKineticEnergy3f* e3f, itKineticEnergyGravity* eg, itKineticEnergy* e,
                                     const Vec2f& v2, const Vec3f& v3) {
    new (p) itKineticRotEnergy3f();
    e3f->itKineticEnergy3f::getSpeed3f();
    e3f->itKineticEnergy3f::clearSpeed();
    e3f->itKineticEnergy3f::getSpeed();
    e3f->itKineticEnergy3f::onConsiderGroundFriction();
    e3f->itKineticEnergy3f::offConsiderGroundFriction();
    eg->itKineticEnergyGravity::clearSpeed();
    eg->itKineticEnergyGravity::getSpeed();
    eg->itKineticEnergyGravity::resetEnergy(0, v2, v3, NULL);
    e->itKineticEnergy::getSpeed();
    e->itKineticEnergy::resetEnergy(0, v2, v3, NULL);
    e->itKineticEnergy::clearSpeed();
    delete e3f;
    delete eg;
    delete e;
    delete (itKineticEnergyInterface*)p;
    delete (itKineticEnergyStop*)p;
    delete (soArrayList<soInstanceUnitFullProperty<soKineticEnergy*>, 11>*)p;
}
#pragma dont_inline reset
