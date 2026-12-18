#define IP_INPUT_BUTTON_RAW
#define WN_PARAM_ACCESSER_INLINE_DTOR
#define WN_PIKMIN_FULL_BUILDER
#define WN_PIKMIN_STATUS_JAG_DTOR
#define WN_WEAPON_NO_COMMON_ENERGIES
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
#define FT_REL_LINK_EXTERN
#define WN_BUILD_DATA_INLINE_QUERIES
#define WN_ARTICLE_ANIMCMD_INT
#define WN_KINETIC_GENERIC_BUILDER
// Destructor spelling stays wnKineticTransactor. This is the transactor the pool forEach calls.
#define WN_KINETIC_UPDATE_TRANSACTOR wnPikminPikminKineticTransactor
#define WN_EXTEND_PARAM_ACCESSER_NOINLINE
#define SO_ARRAY_CONTRACTIBLE_DTORS_NOINLINE
#define MT_VEC2F_CTOR_NOINLINE
#define MT_VEC2F_CTOR_OUT_OF_LINE
#define WN_KINETIC_GRAVITY_INLINE_DTOR
#define MT_VEC2F_SUB_NOINLINE
#define MT_VEC2F_LENGTH_INLINE_SQ
#define MT_VEC3F_FROM_VEC2_CTOR_NOINLINE
#define SO_SLOW_GET_INSTANCE_OUT_OF_LINE
#include <so/so_array.h>
struct acAnimCmdConv;
// MATCH-ONLY: isEmpty is declared here and defined at the end of the file, because the table's vtable is sora_melee's
// and would not emit it from the class body. Spelled before the builders instantiate this class.
template <>
class soArrayFixed<const acAnimCmdConv*> : public soNullableInterface {
public:
    virtual bool isNull() const { return false; }
    virtual const acAnimCmdConv*& at(s32 index) = 0;
    virtual const acAnimCmdConv* const& at(s32 index) const = 0;
    virtual s32 size() const = 0;
    virtual bool isEmpty() const;
    virtual ~soArrayFixed() { }
};
#include <wn/wn_module_accesser_builder.h>
#include <ft/ft_external_value_accesser.h>
#include <so/so_module_accesser.h>
#include <so/so_slow.h>
#include <so/so_utility_lot_service.h>
#include <so/stop/so_stop_module_impl.h>
#include <math.h>
#include <so/so_value_accesser.h>
#include <so/catch/so_catch_module.h>
#include <so/team/so_team.h>
#include <wn/pikmin/wn_pikmin_pikmin.h>
#include <wn/pikmin/wn_pikmin_pikmin_module_accesser_build_data.h>
#include <wn/pikmin/wn_pikmin_pikmin_kinetic_transactor.h>
#include <so/so_kinetic_energy_normal.h>
#include <so/so_kinetic_utility.h>
#include <wn/wn_kinetic_energy_gravity.h>
#include <ft/ft_kinetic_energy.h>
#include <wn/wn_kinetic_transactor.h>
#include <so/so_type_list.h>
#include <wn/wn_activate_desc.h>
#include <types.h>
#include <wn/pikmin/wn_pikmin_pikmin_work.h>

// ---------------------------------------------------------------------------------------------------------------
// Kinetic transactor of the Pikmin article. The energy pools are an opaque block: the normal energy sits at +0x10,
// the gravity energy at +0x50 and the wind and ground-movement energies further up (HYPOTHESIS: offsets follow the
// pool type list of the mediator).
// ---------------------------------------------------------------------------------------------------------------
// MATCH-ONLY: the native code builds expression temporaries of Vec2f with inlined stores, while its named vectors
// call the out-of-line Vec2f constructor; this layout-identical temporary reproduces the inlined form.
struct PkVec2Temp {
    float m_x;
    float m_y;
    PkVec2Temp(float x, float y) : m_x(x), m_y(y) { }
};
#define PK_V2(x, y) reinterpret_cast<const Vec2f&>(PkVec2Temp((x), (y)))
// Named vector with the inlined construction; use PK_V2_REF(name) to read it as a Vec2f.
#define PK_V2_LOCAL(name, x, y) PkVec2Temp name##Storage((x), (y))
#define PK_V2_REF(name) reinterpret_cast<Vec2f&>(name##Storage)
#define PK_NORMAL(pools) (reinterpret_cast<soKineticEnergyNormal*>(static_cast<u8*>(pools) + 0x10))
#define PK_GRAVITY(pools) (reinterpret_cast<wnKineticEnergyGravity*>(static_cast<u8*>(pools) + 0x50))
// HYPOTHESIS: the transactor reaches an energy of the mediator's instance pools through an overload selected by an
// empty soIntToType<pool level> tag (0 = normal, 1 = gravity), as the general term module selects its checkEstablishSub
// overloads; the value-initialized one-byte tag temporary is the zero byte stored before each lookup.
static inline soKineticEnergyNormal* pkGetEnergy(void* pools, const soIntToType<0>&) { return PK_NORMAL(pools); }
static inline wnKineticEnergyGravity* pkGetEnergy(void* pools, const soIntToType<1>&) { return PK_GRAVITY(pools); }
// HYPOTHESIS: pool levels 2-5 follow at the same 0xC holder stride: ground movement, wind, and two energies the
// transactor only enables (their types are unknown).
static inline soKineticEnergyGroundMovement* pkGetEnergy(void* pools, const soIntToType<2>&) {
    return reinterpret_cast<soKineticEnergyGroundMovement*>(static_cast<u8*>(pools) + 0x70);
}
static inline soKineticEnergyWindNormal* pkGetEnergy(void* pools, const soIntToType<3>&) {
    return reinterpret_cast<soKineticEnergyWindNormal*>(static_cast<u8*>(pools) + 0xAC);
}
static inline soKineticEnergy* pkGetEnergy(void* pools, const soIntToType<4>&) {
    return reinterpret_cast<soKineticEnergy*>(static_cast<u8*>(pools) + 0xF8);
}
static inline soKineticEnergy* pkGetEnergy(void* pools, const soIntToType<5>&) {
    return reinterpret_cast<soKineticEnergy*>(static_cast<u8*>(pools) + 0x118);
}
#define PK_PARAMS(acc) (static_cast<soParamAccesser*>((acc)->getWorkManageModule().getParamAccesser()))
#define PK_VEC2(name, x, y) \
    Vec2f name;             \
    name.m_x = (x);         \
    name.m_y = (y)
// The native code rebuilds the normal energy from its five default vectors before it fills in the sub-mode values.
#define PK_RESET_NORMAL(normal)                                                                      \
    {                                                                                                \
        soKineticEnergyNormal fresh(PK_V2(0.0f, 0.0f), PK_V2(0.0f, 0.0f), PK_V2(-1.0f, -1.0f),      \
                                    PK_V2(0.0f, 0.0f), PK_V2(-1.0f, -1.0f), false, false);         \
        *(normal) = fresh;                                                                           \
    }
#define PK_RESET_GRAVITY(gravity)                                \
    {                                                            \
        wnKineticEnergyGravity fresh(0.0f, 0.0f, -1.0f);         \
        *(gravity) = fresh;                                      \
    }

#pragma dont_inline on
static bool mtIsZero(float value) {
    bool result = false;
    double magnitude = __fabs(value);
    value = magnitude;
    if (value < 0.00001f) result = true;
    return result;
}
static bool isZero(Vec2f* vec) {
    bool result = false;
    if (mtIsZero(vec->m_x) && mtIsZero(vec->m_y)) result = true;
    return result;
}
static Vec2f negate(Vec2f* vec) {
    Vec2f result;
    result.m_x = -vec->m_x;
    result.m_y = -vec->m_y;
    return result;
}
static void scale(Vec2f* vec, float factor) {
    vec->m_x = vec->m_x * factor;
    vec->m_y = vec->m_y * factor;
}
#pragma dont_inline reset

static inline void pkSetSpeed(soKineticEnergyNormal* normal, const Vec2f& speed) {
    normal->m_speed = speed;
}

void wnPikminPikminKineticTransactor::addSpeed(float* speed, void* pools, soModuleAccesser* acc) {
    float speedX = speed[0] * acc->getPostureModule().getLr();
    float speedY = speed[1];
    soKineticEnergyNormal* normal = pkGetEnergy(pools, soIntToType<0>());
    wnKineticEnergyGravity* gravity = pkGetEnergy(pools, soIntToType<1>());
    if (gravity->isEnable() == true) {
        gravity->m_speedY = speedY + gravity->getSpeed().m_y;
    } else if (normal->isEnable() == true) {
        pkSetSpeed(normal, Vec2f(normal->getSpeed().m_x, speedY + normal->getSpeed().m_y));
    }
    if (normal->isEnable() == true) {
        pkSetSpeed(normal, Vec2f(speedX + normal->getSpeed().m_x, normal->getSpeed().m_y));
    }
}

void wnPikminPikminKineticTransactor::addSpeedOutside(int type, float* speed, void* pools, soModuleAccesser* acc) {
    u8* poolBytes = static_cast<u8*>(pools);
    switch (type) {
    case soKineticEnergy::Outside_Movement_Ground: {
        Vec2f result;
        result.m_x = 0.0f;
        result.m_y = 0.0f;
        if (acc->getSituationModule().getKind() == 0) {
            Vec2f normal = acc->getGroundModule().getTouchNormal(8, 0);
            Vec2f along;
            along.m_x = speed[0];
            along.m_y = 0.0f;
            result = soKineticUtility::projectionNormalFollow(along, normal);
        }
        if (result.m_x != 0.0f || result.m_y != 0.0f) {
            soKineticEnergyGroundMovement* ground = pkGetEnergy(pools, soIntToType<2>());
            ground->m_outsideSpeed += result;
            ground->m_rotation = ground->m_rotation + 0.0f;
            ground->enable();
        }
        break;
    }
    case soKineticEnergy::Outside_Wind: {
        Vec2f delta;
        delta.m_x = 0.0f;
        delta.m_y = 0.0f;
        Vec2f brake;
        brake.m_x = 0.0f;
        brake.m_y = 0.0f;
        switch (acc->getSituationModule().getKind()) {
        case 0:
            delta.m_x = speed[0];
            brake.m_x = soValueAccesser::getConstantFloat(acc, 0xFC8, 0);
            break;
        case 1:
            break;
        case 2:
        case 3:
            delta.m_x = speed[0];
            delta.m_y = delta.m_y + speed[1];
            brake.m_x = soValueAccesser::getConstantFloat(acc, 0xFC8, 0);
            break;
        }
        if (delta.m_x != 0.0f || delta.m_y != 0.0f) {
            soKineticEnergyWindNormal* wind = pkGetEnergy(pools, soIntToType<3>());
            wind->m_windSpeed += delta;
            wind->m_responseRetention = soValueAccesser::getConstantFloat(acc, 0xFE0, 0);
            wind->m_brake = brake;
            wind->enable();
        }
        break;
    }
    }
}

// HYPOTHESIS (name): mode 0x22 reuses mode 0x21's setup through an inline member that builds a transactor of its
// own; that second empty object is the byte the case zeroes at the bottom of the frame.
inline void wnPikminPikminKineticTransactor::changeKineticSub1Again(void* pools, soModuleAccesser* acc) {
    wnPikminPikminKineticTransactor sub = {};
    sub.changeKineticSub1(pools, acc);
}

void wnPikminPikminKineticTransactor::changeKinetic(int mode, void* pools, soModuleAccesser* acc) {
    if (acc->getKineticModule().getKineticType() == 0x2A) {
        acc->getKineticModule().clearSpeedAll();
    }
    if (mode <= 0x1F) {
        wnKineticTransactor::changeKinetic(mode, pools, acc);
        return;
    }
    u8* poolBytes = static_cast<u8*>(pools);
    switch (mode) {
    case 0x20: {
        wnPikminPikminKineticTransactor empty = {};
        empty.changeKineticSub(pools, acc);
        break;
    }
    case 0x21: {
        wnPikminPikminKineticTransactor empty = {};
        empty.changeKineticSub1(pools, acc);
        break;
    }
    case 0x22: {
        wnPikminPikminKineticTransactor empty = {};
        empty.changeKineticSub1Again(pools, acc);
        break;
    }
    case 0x23: {
        wnPikminPikminKineticTransactor empty = {};
        empty.changeKineticSub2(pools, acc);
        break;
    }
    case 0x24: {
        wnPikminPikminKineticTransactor empty = {};
        empty.changeKineticSub3(pools, acc);
        break;
    }
    case 0x25: {
        wnPikminPikminKineticTransactor empty = {};
        empty.changeKineticSub4(pools, acc);
        break;
    }
    case 0x26: {
        wnPikminPikminKineticTransactor empty = {};
        empty.changeKineticSub5(pools, acc);
        break;
    }
    case 0x27: {
        wnPikminPikminKineticTransactor empty = {};
        empty.changeKineticSub6(pools, acc);
        break;
    }
    case 0x28: {
        wnPikminPikminKineticTransactor empty = {};
        empty.changeKineticSub9(pools, acc);
        break;
    }
    case 0x29: {
        wnPikminPikminKineticTransactor empty = {};
        empty.changeKineticSub10(pools, acc);
        break;
    }
    case 0x2A: {
        wnPikminPikminKineticTransactor empty = {};
        empty.changeKineticSub11(pools, acc);
        break;
    }
    case 0x2B: {
        wnPikminPikminKineticTransactor empty = {};
        empty.changeKineticSub13(pools, acc);
        break;
    }
    case 0x2C: {
        wnPikminPikminKineticTransactor empty = {};
        empty.changeKineticSub14(pools, acc);
        break;
    }
    case 0x2D: {
        wnPikminPikminKineticTransactor empty = {};
        empty.changeKineticSub15(pools, acc);
        break;
    }
    case 0x2E: {
        wnPikminPikminKineticTransactor empty = {};
        empty.changeKineticSub16(pools, acc);
        break;
    }
    case 0x2F: {
        wnPikminPikminKineticTransactor empty = {};
        empty.changeKineticSub17(pools, acc);
        break;
    }
    case 0x30: {
        wnPikminPikminKineticTransactor empty = {};
        empty.changeKineticSub12(pools, acc);
        break;
    }
    case 0x31: {
        wnPikminPikminKineticTransactor empty = {};
        empty.changeKineticSub18(pools, acc);
        break;
    }
    case 0x32: {
        wnPikminPikminKineticTransactor empty = {};
        empty.changeKineticSub19(pools, acc);
        break;
    }
    case 0x33: {
        wnPikminPikminKineticTransactor empty = {};
        empty.changeKineticSub20(pools, acc);
        break;
    }
    case 0x34: {
        wnPikminPikminKineticTransactor empty = {};
        empty.changeKineticSub21(pools, acc);
        break;
    }
    case 0x35: {
        wnPikminPikminKineticTransactor empty = {};
        empty.changeKineticSub22(pools, acc);
        break;
    }
    case 0x36: {
        wnPikminPikminKineticTransactor empty = {};
        empty.changeKineticSub23(pools, acc);
        break;
    }
    case 0x37: {
        wnPikminPikminKineticTransactor empty = {};
        empty.changeKineticSub24(pools, acc);
        break;
    }
    case 0x38: {
        wnPikminPikminKineticTransactor empty = {};
        empty.changeKineticSub8(pools, acc);
        break;
    }
    case 0x39: {
        wnPikminPikminKineticTransactor empty = {};
        empty.changeKineticSub7(pools, acc);
        break;
    }
    default:
        return;
    }
    pkGetEnergy(pools, soIntToType<5>())->enable();
    pkGetEnergy(pools, soIntToType<4>())->enable();
}

void wnPikminPikminKineticTransactor::changeKineticSub(void* pools, soModuleAccesser* acc) {
    soKineticEnergyNormal* normal;
    acc->getKineticModule().unableEnergyAll();
    soParamAccesser* params = PK_PARAMS(acc);
    float speedX = params->getParamFloat(acc, 0xFAA, 0);
    if (acc->getWorkManageModule().isFlag(0x22000000) == true) {
        speedX = params->getParamFloat(acc, 0xFAC, 0);
    }
    if (acc->getPostureModule().getLr() >= 0.0f) {
        speedX = -speedX;
    }
    normal = pkGetEnergy(pools, soIntToType<0>());
    PK_RESET_NORMAL(normal);
    normal->m_speed = PK_V2(speedX, 0.0f);
    normal->enable();
    wnKineticEnergyGravity* gravity = pkGetEnergy(pools, soIntToType<1>());
    gravity->m_speedY = params->getParamFloat(acc, 0xFAB, 0);
    gravity->m_gravity = -params->getParamFloat(acc, 0xFD4, 0);
    gravity->m_speedLimit = params->getParamFloat(acc, 0xFD5, 0);
    gravity->enable();
}

void wnPikminPikminKineticTransactor::changeKineticSub1(void* pools, soModuleAccesser* acc) {
    Vec2f current = acc->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(1));
    acc->getKineticModule().unableEnergyAll();
    soKineticEnergyNormal* normal;
    soParamAccesser* params = PK_PARAMS(acc);
    normal = pkGetEnergy(pools, soIntToType<0>());
    normal->m_unk30 = true;
    normal->onConsiderGroundFriction();
    if ((acc->getWorkManageModule().getInt(0x10000011) & 1) != 0) {
        soWorkManageModule& work = acc->getWorkManageModule();
        soPostureModule& posture = acc->getPostureModule();
        float ownerLr = work.getFloat(Work_Float_OwnerLrFollow);
        float lr = posture.getLr();
        if (lr * ownerLr >= 0.0f) {
            float limit = params->getParamFloat(acc, 0xFCE, 0);
            if (current.length() < limit) {
                if (isZero(&current) == true) {
                    current.m_x = 1.0f;
                    current.m_y = 0.0f;
                    if (acc->getPostureModule().getLr() < 0.0f) {
                        current = negate(&current);
                    }
                } else {
                    current.normalize();
                }
                scale(&current, params->getParamFloat(acc, 0xFCE, 0));
            }
        }
    }
    normal->m_speed = current;
    normal->m_speedTarget = PK_V2(wnPikminPikminKineticTransactor::getStableSpeed(acc), 0.0f);
    normal->m_brake = PK_V2(wnPikminPikminKineticTransactor::getBrake(acc), 0.0f);
    normal->m_speedLimit = PK_V2(wnPikminPikminKineticTransactor::getLimitSpeed(acc), 0.0f);
    float accelX = wnPikminPikminKineticTransactor::getAccel(acc);
    if (acc->getPostureModule().getLr() < 0.0f) {
        accelX = -accelX;
    }
    normal->m_accel = PK_V2(accelX, 0.0f);
    normal->enable();
}

void wnPikminPikminKineticTransactor::changeKineticSub2(void* pools, soModuleAccesser* acc) {
    Vec2f current = acc->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(1));
    acc->getKineticModule().unableEnergyAll();
    soKineticEnergyNormal* normal;
    soParamAccesser* params = PK_PARAMS(acc);
    float limit = params->getParamFloat(acc, 0xFCE, 0);
    if (current.length() < limit) {
        if (isZero(&current) == true) {
            current.m_x = 1.0f;
            current.m_y = 0.0f;
        } else {
            current.normalize();
        }
        scale(&current, params->getParamFloat(acc, 0xFCE, 0));
    }
    normal = pkGetEnergy(pools, soIntToType<0>());
    normal->m_unk30 = false;
    normal->offConsiderGroundFriction();
    normal->m_speed = current;
    float targetValue = params->getParamFloat(acc, 0xFC7, 0);
    normal->m_speedTarget = PK_V2(targetValue, targetValue);
    float brakeValue = params->getParamFloat(acc, 0xFC8, 0);
    normal->m_brake = PK_V2(brakeValue, brakeValue);
    float limitValue = params->getParamFloat(acc, 0xFC9, 0);
    normal->m_speedLimit = PK_V2(limitValue, limitValue);
    normal->m_accel = PK_V2(params->getParamFloat(acc, 0xFC6, 0), 0.0f);
    normal->enable();
}

void wnPikminPikminKineticTransactor::changeKineticSub3(void* pools, soModuleAccesser* acc) {
    Vec2f current = acc->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(1));
    acc->getKineticModule().unableEnergyAll();
    soKineticEnergyNormal* normal;
    soParamAccesser* params = PK_PARAMS(acc);
    normal = pkGetEnergy(pools, soIntToType<0>());
    PK_RESET_NORMAL(normal);
    normal->m_speed = current;
    normal->m_speedTarget = PK_V2(0.0f, 0.0f);
    normal->m_brake = PK_V2(params->getParamFloat(acc, 0xFC8, 0), 0.0f);
    normal->m_speedLimit = PK_V2(params->getParamFloat(acc, 0xFC9, 0), 0.0f);
    normal->onConsiderGroundFriction();
    normal->enable();
}

void wnPikminPikminKineticTransactor::changeKineticSub4(void* pools, soModuleAccesser* acc) {
    Vec2f current = acc->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(1));
    acc->getKineticModule().unableEnergyAll();
    PK_PARAMS(acc);
    soKineticEnergyNormal* normal = pkGetEnergy(pools, soIntToType<0>());
    normal->m_unk30 = true;
    normal->onConsiderGroundFriction();
    normal->m_speed = current;
    normal->m_speedTarget = PK_V2(wnPikminPikminKineticTransactor::getStableSpeed(acc), 0.0f);
    normal->m_brake = PK_V2(wnPikminPikminKineticTransactor::getBrake(acc), 0.0f);
    normal->m_speedLimit = PK_V2(wnPikminPikminKineticTransactor::getLimitSpeed(acc), 0.0f);
    float accelX = wnPikminPikminKineticTransactor::getAccel(acc);
    if (acc->getPostureModule().getLr() > 0.0f) {
        accelX = -accelX;
    }
    normal->m_accel = PK_V2(accelX, 0.0f);
    normal->enable();
}

void wnPikminPikminKineticTransactor::changeKineticSub5(void* pools, soModuleAccesser* acc) {
    Vec2f current = acc->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(1));
    acc->getKineticModule().unableEnergyAll();
    soKineticEnergyNormal* normal;
    soParamAccesser* params = PK_PARAMS(acc);
    normal = pkGetEnergy(pools, soIntToType<0>());
    normal->m_unk30 = true;
    normal->onConsiderGroundFriction();
    normal->m_speed = current;
    normal->m_speedTarget = PK_V2(params->getParamFloat(acc, 0xFC7, 0), 0.0f);
    normal->m_brake = PK_V2(params->getParamFloat(acc, 0xFC8, 0), 0.0f);
    normal->m_speedLimit = PK_V2(params->getParamFloat(acc, 0xFC9, 0), 0.0f);
    float extra = params->getParamFloat(acc, 0xFCF, 0);
    float base = params->getParamFloat(acc, 0xFC6, 0);
    float accelX = base + extra;
    if (acc->getPostureModule().getLr() > 0.0f) {
        accelX = -accelX;
    }
    normal->m_accel = PK_V2(accelX, 0.0f);
    normal->enable();
}

void wnPikminPikminKineticTransactor::changeKineticSub6(void* pools, soModuleAccesser* acc) {
    Vec2f current = acc->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(1));
    acc->getKineticModule().unableEnergyAll();
    soParamAccesser* params = PK_PARAMS(acc);
    soKineticEnergyNormal* normal = pkGetEnergy(pools, soIntToType<0>());
    normal->m_speed = PK_V2(current.m_x, 0.0f);
    normal->m_speedTarget = PK_V2(params->getParamFloat(acc, 0xFC7, 0), 0.0f);
    normal->m_brake = PK_V2(params->getParamFloat(acc, 0xFC8, 0), 0.0f);
    normal->m_speedLimit = PK_V2(params->getParamFloat(acc, 0xFC9, 0), 0.0f);
    normal->enable();
    wnKineticEnergyGravity* gravity = pkGetEnergy(pools, soIntToType<1>());
    gravity->m_speedY = current.m_y;
    gravity->m_gravity = -params->getParamFloat(acc, 0xFD4, 0);
    gravity->m_speedLimit = params->getParamFloat(acc, 0xFD5, 0);
    gravity->enable();
}

void wnPikminPikminKineticTransactor::changeKineticSub7(void* pools, soModuleAccesser* acc) {
    acc->getKineticModule().unableEnergyAll();
    soParamAccesser* params = PK_PARAMS(acc);
    wnKineticEnergyGravity* gravity = pkGetEnergy(pools, soIntToType<1>());
    gravity->m_speedY = 0.0f;
    gravity->m_gravity = -params->getParamFloat(acc, 0xFD4, 0);
    gravity->m_speedLimit = params->getParamFloat(acc, 0xFD5, 0);
    gravity->enable();
}

void wnPikminPikminKineticTransactor::changeKineticSub8(void* pools, soModuleAccesser* acc) {
    Vec2f current = acc->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(1));
    acc->getKineticModule().unableEnergyAll();
    soParamAccesser* params = PK_PARAMS(acc);
    wnKineticEnergyGravity* gravity = pkGetEnergy(pools, soIntToType<1>());
    gravity->m_speedY = current.m_y;
    gravity->m_gravity = -params->getParamFloat(acc, 0xFD4, 0);
    gravity->m_speedLimit = params->getParamFloat(acc, 0xFD5, 0);
    gravity->enable();
}

void wnPikminPikminKineticTransactor::changeKineticSub9(void* pools, soModuleAccesser* acc) {
    Vec2f current = acc->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(1));
    acc->getKineticModule().unableEnergyAll();
    soParamAccesser* params = PK_PARAMS(acc);
    soKineticEnergyNormal* normal = pkGetEnergy(pools, soIntToType<0>());
    normal->m_speed = PK_V2(current.m_x, 0.0f);
    normal->m_speedTarget = PK_V2(wnPikminPikminKineticTransactor::getStableSpeed(acc), 0.0f);
    normal->m_brake = PK_V2(wnPikminPikminKineticTransactor::getBrake(acc), 0.0f);
    normal->m_speedLimit = PK_V2(wnPikminPikminKineticTransactor::getLimitSpeed(acc), 0.0f);
    normal->enable();
    wnKineticEnergyGravity* gravity = pkGetEnergy(pools, soIntToType<1>());
    gravity->m_speedY = params->getParamFloat(acc, 0xFD2, 0);
    gravity->m_gravity = -params->getParamFloat(acc, 0xFD4, 0);
    gravity->m_speedLimit = params->getParamFloat(acc, 0xFD5, 0);
    gravity->enable();
}

void wnPikminPikminKineticTransactor::changeKineticSub10(void* pools, soModuleAccesser* acc) {
    wnPikminPikminKineticTransactor empty = {};
    empty.changeKineticSub9(pools, acc);
    wnKineticEnergyGravity* gravity = pkGetEnergy(pools, soIntToType<1>());
    gravity->m_speedY = soValueAccesser::getConstantFloat(acc, 0xFD3, 0);
}

void wnPikminPikminKineticTransactor::changeKineticSub11(void* pools, soModuleAccesser* acc) {
    acc->getKineticModule().unableEnergyAll();
    soKineticEnergyNormal* normal = pkGetEnergy(pools, soIntToType<0>());
    PK_RESET_NORMAL(normal);
    normal->enable();
}

void wnPikminPikminKineticTransactor::changeKineticSub12(void* pools, soModuleAccesser* acc) {
    acc->getKineticModule().unableEnergyAll();
    soKineticEnergyNormal* normal = pkGetEnergy(pools, soIntToType<0>());
    PK_RESET_NORMAL(normal);
    normal->enable();
    wnKineticEnergyGravity* gravity = pkGetEnergy(pools, soIntToType<1>());
    gravity->m_speedY = 3.0f;
    gravity->m_gravity = -0.005f;
    gravity->m_speedLimit = 0.0f;
    gravity->enable();
}

void wnPikminPikminKineticTransactor::changeKineticSub13(void* pools, soModuleAccesser* acc) {
    acc->getKineticModule().unableEnergyAll();
    soParamAccesser* params = PK_PARAMS(acc);
    soKineticEnergyNormal* normal = pkGetEnergy(pools, soIntToType<0>());
    float speedX = params->getParamFloat(acc, 0xFAE, 0);
    if (acc->getPostureModule().getLr() < 0.0f) {
        speedX = -speedX;
    }
    speedX = speedX * acc->getPostureModule().getScale();
    normal->m_speed = PK_V2(speedX, 0.0f);
    float accelX = params->getParamFloat(acc, 0xFAF, 0);
    if (acc->getPostureModule().getLr() < 0.0f) {
        accelX = -accelX;
    }
    accelX = accelX * acc->getPostureModule().getScale();
    normal->m_accel = PK_V2(accelX, 0.0f);
    normal->m_speedTarget = PK_V2(params->getParamFloat(acc, 0xFB0, 0), 0.0f);
    normal->m_brake = PK_V2(params->getParamFloat(acc, 0xFB1, 0), 0.0f);
    normal->m_speedLimit = PK_V2(params->getParamFloat(acc, 0xFB2, 0), 0.0f);
    normal->enable();
    wnKineticEnergyGravity* gravity = pkGetEnergy(pools, soIntToType<1>());
    gravity->m_speedY = params->getParamFloat(acc, 0xFB3, 0);
    gravity->m_gravity = -params->getParamFloat(acc, 0xFB4, 0);
    gravity->m_speedLimit = params->getParamFloat(acc, 0xFD5, 0);
    gravity->enable();
}

void wnPikminPikminKineticTransactor::changeKineticSub14(void* pools, soModuleAccesser* acc) {
    acc->getKineticModule().unableEnergyAll();
    soParamAccesser* params = PK_PARAMS(acc);
    soKineticEnergyNormal* normal = pkGetEnergy(pools, soIntToType<0>());
    normal->enable();
    float size = acc->getPostureModule().getScale();
    wnKineticEnergyGravity* gravity = pkGetEnergy(pools, soIntToType<1>());
    float speedY = params->getParamFloat(acc, 0xFB5, 0);
    if (size < 1.0f) {
        speedY = speedY * size;
    }
    gravity->m_speedY = speedY;
    float fall = -params->getParamFloat(acc, 0xFB6, 0);
    if (size < 1.0f) {
        fall = fall * size;
    }
    gravity->m_gravity = fall;
    gravity->m_speedLimit = -params->getParamFloat(acc, 0xFB7, 0);
    gravity->enable();
}

void wnPikminPikminKineticTransactor::changeKineticSub15(void* pools, soModuleAccesser* acc) {
    acc->getKineticModule().unableEnergyAll();
    soKineticEnergyNormal* normal = pkGetEnergy(pools, soIntToType<0>());
    PK_RESET_NORMAL(normal);
    normal->enable();
}

void wnPikminPikminKineticTransactor::changeKineticSub16(void* pools, soModuleAccesser* acc) {
    acc->getKineticModule().unableEnergyAll();
    soParamAccesser* params = PK_PARAMS(acc);
    float launchY = params->getParamFloat(acc, 0xFDB, 0);
    float launchX = params->getParamFloat(acc, 0xFD9, 0);
    Vec2f launch(launchX, launchY);
    if (acc->getWorkManageModule().isFlag(0x22000000) == true) {
        launch.m_x = launch.m_x * params->getParamFloat(acc, 0xFB8, 0);
    }
    if (acc->getPostureModule().getLr() < 0.0f) {
        launch.m_x = -launch.m_x;
    }
    float size = acc->getPostureModule().getScale();
    if (size < 1.0f) {
        launch.m_x = launch.m_x * size;
    }
    float angle = acc->getWorkManageModule().getFloat(0x21000000);
    if (angle != 0.0f) {
        launch.rot(-angle, &launch);
        if (launch.m_x * acc->getPostureModule().getLr() < 0.0f) {
            launch.m_x = 0.0f;
        }
    }
    soKineticEnergyNormal* normal = PK_NORMAL(pools);
    wnKineticEnergyGravity* gravity = PK_GRAVITY(pools);
    PK_RESET_NORMAL(normal);
    normal->m_speed = PK_V2(launch.m_x, 0.0f);
    normal->m_speedLimit = PK_V2(params->getParamFloat(acc, 0xFDA, 0), -1.0f);
    normal->enable();
    gravity->m_speedY = launch.m_y;
    gravity->m_gravity = -params->getParamFloat(acc, 0xFD4, 0);
    gravity->m_speedLimit = params->getParamFloat(acc, 0xFD5, 0);
    gravity->enable();
}

static inline void pkSetBrake(soKineticEnergyNormal* normal, const Vec2f& brake) {
    normal->m_brake = brake;
}

static inline void pkSetSpeedLimit(soKineticEnergyNormal* normal, const Vec2f& limit) {
    normal->m_speedLimit = limit;
}

void wnPikminPikminKineticTransactor::changeKineticSub17(void* pools, soModuleAccesser* acc) {
    Vec2f current = acc->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(1));
    acc->getKineticModule().unableEnergyAll();
    soParamAccesser* params = PK_PARAMS(acc);
    // The one-byte soIntToType tag is stored before the pool lookup; a bare offset has no tag.
    soKineticEnergyNormal* normal = pkGetEnergy(pools, soIntToType<0>());
    PK_RESET_NORMAL(normal);
    normal->m_speed = current;
    normal->m_speedTarget = PK_V2(0.0f, 0.0f);
    float brakeY = params->getParamFloat(acc, 0xFC8, 0);
    float brakeX = params->getParamFloat(acc, 0xFC8, 0);
    pkSetBrake(normal, Vec2f(brakeX, brakeY));
    float limitY = params->getParamFloat(acc, 0xFC9, 0);
    float limitX = params->getParamFloat(acc, 0xFC9, 0);
    pkSetSpeedLimit(normal, Vec2f(limitX, limitY));
    normal->enable();
}

void wnPikminPikminKineticTransactor::changeKineticSub18(void* pools, soModuleAccesser* acc) {
    acc->getKineticModule().unableEnergyAll();
    soKineticEnergyNormal* normal;
    soParamAccesser* params = PK_PARAMS(acc);
    normal = pkGetEnergy(pools, soIntToType<0>());
    PK_RESET_NORMAL(normal);
    float speedX = params->getParamFloat(acc, 0xFDC, 0);
    speedX = speedX * acc->getPostureModule().getScale();
    if (acc->getPostureModule().getLr() < 0.0f) {
        speedX = -speedX;
    }
    normal->m_speed = PK_V2(speedX, 0.0f);
    int sign;
    if (acc->getPostureModule().getLr() < 0.0f) {
        sign = -1;
    } else {
        sign = 1;
    }
    float direction = (float)sign;
    float accelBase = params->getParamFloat(acc, 0xFDD, 0);
    accelBase = accelBase * direction;
    accelBase = accelBase * acc->getPostureModule().getScale();
    normal->m_accel = PK_V2(accelBase, 0.0f);
    normal->m_speedTarget = PK_V2(-1.0f, -1.0f);
    normal->m_brake = PK_V2(params->getParamFloat(acc, 0xFDE, 0), -1.0f);
    normal->m_speedLimit = PK_V2(params->getParamFloat(acc, 0xFDF, 0), 0.0f);
    normal->enable();
}

void wnPikminPikminKineticTransactor::changeKineticSub19(void* pools, soModuleAccesser* acc) {
    acc->getKineticModule().unableEnergyAll();
    soKineticEnergyNormal* normal;
    soParamAccesser* params = PK_PARAMS(acc);
    normal = pkGetEnergy(pools, soIntToType<0>());
    PK_RESET_NORMAL(normal);
    float speedX = params->getParamFloat(acc, 0xFD8, 0);
    if (acc->getPostureModule().getLr() >= 0.0f) {
        speedX = -speedX;
    }
    normal->m_speed = PK_V2(speedX, 0.0f);
    normal->enable();
}

void wnPikminPikminKineticTransactor::changeKineticSub20(void* pools, soModuleAccesser* acc) {
    acc->getKineticModule().unableEnergyAll();
    soKineticEnergyNormal* normal = pkGetEnergy(pools, soIntToType<0>());
    PK_RESET_NORMAL(normal);
    float speedX = soValueAccesser::getConstantFloat(acc, 0xFB9, 0);
    if (acc->getPostureModule().getLr() < 0.0f) {
        speedX = -speedX;
    }
    normal->m_speed = PK_V2(speedX, 0.0f);
    normal->enable();
    wnKineticEnergyGravity* gravity = pkGetEnergy(pools, soIntToType<1>());
    gravity->m_speedY = soValueAccesser::getConstantFloat(acc, 0xFBA, 0);
    gravity->m_gravity = -soValueAccesser::getConstantFloat(acc, 0xFD4, 0);
    gravity->m_speedLimit = soValueAccesser::getConstantFloat(acc, 0xFD5, 0);
    gravity->enable();
}

void wnPikminPikminKineticTransactor::changeKineticSub21(void* pools, soModuleAccesser* acc) {
    Vec2f current = acc->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(1));
    wnPikminPikminKineticTransactor empty = {};
    empty.changeKineticSub3(pools, acc);
    soKineticEnergyNormal* normal = pkGetEnergy(pools, soIntToType<0>());
    normal->offConsiderGroundFriction();
    wnKineticEnergyGravity* gravity = pkGetEnergy(pools, soIntToType<1>());
    PK_RESET_GRAVITY(gravity);
    gravity->m_speedY = current.m_y;
}

void wnPikminPikminKineticTransactor::changeKineticSub22(void* pools, soModuleAccesser* acc) {
    acc->getKineticModule().unableEnergyAll();
    Vec2f current = acc->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(1));
    soKineticEnergyNormal* normal = pkGetEnergy(pools, soIntToType<0>());
    normal->m_unk30 = false;
    normal->offConsiderGroundFriction();
    normal->m_speed = PK_V2(current.m_x, 0.0f);
    wnPikminPikminKineticTransactor::getAccel(acc);
    float targetValue = soValueAccesser::getConstantFloat(acc, 0xFC7, 0);
    normal->m_speedTarget = PK_V2(targetValue, targetValue);
    float brakeValue = soValueAccesser::getConstantFloat(acc, 0xFC8, 0);
    normal->m_brake = PK_V2(brakeValue, brakeValue);
    float limitValue = soValueAccesser::getConstantFloat(acc, 0xFC9, 0);
    normal->m_speedLimit = PK_V2(limitValue, limitValue);
    normal->enable();
    wnKineticEnergyGravity* gravity = pkGetEnergy(pools, soIntToType<1>());
    PK_RESET_GRAVITY(gravity);
    gravity->m_speedLimit = limitValue;
    gravity->m_speedY = current.m_y;
}

void wnPikminPikminKineticTransactor::changeKineticSub23(void* pools, soModuleAccesser* acc) {
    acc->getKineticModule().unableEnergyAll();
    Vec2f current = acc->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(1));
    soKineticEnergyNormal* normal = pkGetEnergy(pools, soIntToType<0>());
    PK_RESET_NORMAL(normal);
    normal->m_unk30 = false;
    normal->offConsiderGroundFriction();
    normal->m_speed = PK_V2(current.m_x, 0.0f);
    normal->enable();
}

void wnPikminPikminKineticTransactor::changeKineticSub24(void* pools, soModuleAccesser* acc) {
    acc->getKineticModule().unableEnergyAll();
    Vec2f current = acc->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(1));
    soKineticEnergyNormal* normal = pkGetEnergy(pools, soIntToType<0>());
    PK_RESET_NORMAL(normal);
    normal->m_unk30 = false;
    normal->offConsiderGroundFriction();
    normal->m_speed = PK_V2(current.m_x, 0.0f);
    normal->enable();
    wnKineticEnergyGravity* gravity = pkGetEnergy(pools, soIntToType<1>());
    PK_RESET_GRAVITY(gravity);
    gravity->m_gravity = -soValueAccesser::getConstantFloat(acc, 0xFD4, 0);
    gravity->m_speedLimit = soValueAccesser::getConstantFloat(acc, 0xFD5, 0);
    gravity->m_speedY = current.m_y;
    gravity->enable();
}

float wnPikminPikminKineticTransactor::getStableSpeed(soModuleAccesser* acc) {
    float result;
    if (acc->getWorkManageModule().isFlag(0x12000003) == true) {
        result = soValueAccesser::getConstantFloat(acc, 0xFCB, 0);
    } else {
        result = soValueAccesser::getConstantFloat(acc, 0xFC7, 0);
    }
    return result;
}

float wnPikminPikminKineticTransactor::getBrake(soModuleAccesser* acc) {
    float result;
    if (acc->getWorkManageModule().isFlag(0x12000003) == true) {
        result = soValueAccesser::getConstantFloat(acc, 0xFCC, 0);
    } else {
        result = soValueAccesser::getConstantFloat(acc, 0xFC8, 0);
    }
    return result;
}

float wnPikminPikminKineticTransactor::getLimitSpeed(soModuleAccesser* acc) {
    float result;
    if (acc->getWorkManageModule().isFlag(0x12000003) == true) {
        result = soValueAccesser::getConstantFloat(acc, 0xFCD, 0);
    } else {
        result = soValueAccesser::getConstantFloat(acc, 0xFC9, 0);
    }
    return result;
}

float wnPikminPikminKineticTransactor::getAccel(soModuleAccesser* acc) {
    float result;
    if (acc->getWorkManageModule().isFlag(0x12000003) == true) {
        result = soValueAccesser::getConstantFloat(acc, 0xFCA, 0);
    } else {
        result = soValueAccesser::getConstantFloat(acc, 0xFC6, 0);
    }
    if (acc->getWorkManageModule().getInt(Work_Int_BloomStage) == 1) {
        result = result * soValueAccesser::getConstantFloat(acc, 0xFA8, 0);
    } else if (acc->getWorkManageModule().getInt(Work_Int_BloomStage) == 2) {
        result = result * soValueAccesser::getConstantFloat(acc, 0xFA9, 0);
    }
    return result;
}

void wnPikminPikminKineticTransactor::updateEnergy1(soKineticEnergyNormal* energy, soModuleAccesser* acc) {
    soPostureModule& posture = acc->getPostureModule();
    Vec2f pos(posture.getPos().m_x, posture.getPos().m_y);
    soWorkManageModule& work = acc->getWorkManageModule();
    Vec2f diff = pos - Vec2f(work.getFloat(Work_Float_TargetPosX), work.getFloat(Work_Float_TargetPosY));
    float distSq = diff.lengthSq();
    if (distSq == 0.0f) {
        energy->m_speed = PK_V2(0.0f, 0.0f);
    } else {
        energy->updateEnergy(acc);
        if (energy->getSpeed().lengthSq() > distSq) {
            Vec2f dir = energy->getSpeed();
            dir.normalize();
            scale(&dir, mtSqrtf(distSq));
            energy->m_speed = dir;
        }
    }
}

void wnPikminPikminKineticTransactor::updateEnergy2(soKineticEnergyNormal* energy, soModuleAccesser* acc) {
    soPostureModule& posture = acc->getPostureModule();
    Vec2f pos(posture.getPos().m_x, posture.getPos().m_y);
    soWorkManageModule& work = acc->getWorkManageModule();
    Vec2f diff = pos - Vec2f(work.getFloat(Work_Float_TargetPosX), work.getFloat(Work_Float_TargetPosY));
    float distSq = diff.lengthSq();
    if (distSq == 0.0f) {
        energy->m_speed = PK_V2(0.0f, 0.0f);
    } else {
        u32 flags = acc->getWorkManageModule().getInt(Work_Int_OwnerSlot);
        float accel = wnPikminPikminKineticTransactor::getAccel(acc);
        if ((flags & 2) != 0 || acc->getWorkManageModule().isFlag(0x22000000) == true) {
            accel = accel + soValueAccesser::getConstantFloat(acc, 0xFCF, 0);
        }
        if (acc->getPostureModule().getLr() > 0.0f) {
            accel = -accel;
        }
        energy->m_accel = PK_V2(accel, 0.0f);
        energy->updateEnergy(acc);
        if (energy->getSpeed().lengthSq() > distSq) {
            Vec2f dir = energy->getSpeed();
            dir.normalize();
            scale(&dir, mtSqrtf(distSq));
            energy->m_speed = dir;
        }
    }
}

void wnPikminPikminKineticTransactor::updateEnergy3(soKineticEnergyNormal* energy, soModuleAccesser* acc) {
    soPostureModule& posture = acc->getPostureModule();
    Vec2f pos(posture.getPos().m_x, posture.getPos().m_y);
    soWorkManageModule& work = acc->getWorkManageModule();
    Vec2f target(work.getFloat(Work_Float_TargetPosX), work.getFloat(Work_Float_TargetPosY));
    Vec2f diff = target - pos;
    float distSq = diff.lengthSq();
    if (distSq == 0.0f) {
        energy->m_speed = PK_V2(0.0f, 0.0f);
    } else if (diff.m_x * acc->getPostureModule().getLr() < 0.0f) {
        energy->m_speed = PK_V2(0.0f, 0.0f);
    } else {
        energy->updateEnergy(acc);
        if (energy->m_speedTarget.lengthSq() > distSq) {
            Vec2f dir = energy->getSpeed();
            dir.normalize();
            scale(&dir, mtSqrtf(distSq) * 0.05f);
            energy->m_speed = dir;
        }
    }
}

void wnPikminPikminKineticTransactor::updateEnergy8(soKineticEnergyNormal* energy, soModuleAccesser* acc) {
    soPostureModule& posture = acc->getPostureModule();
    Vec2f pos(posture.getPos().m_x, posture.getPos().m_y);
    soWorkManageModule& work = acc->getWorkManageModule();
    Vec2f diff = Vec2f(work.getFloat(Work_Float_TargetPosX), work.getFloat(Work_Float_TargetPosY)) - pos;
    float distSq = diff.lengthSq();
    if (distSq == 0.0f) {
        energy->m_speed = PK_V2(0.0f, 0.0f);
    } else {
        energy->updateEnergy(acc);
        if (energy->getSpeed().lengthSq() > distSq) {
            Vec2f dir = energy->getSpeed();
            dir.normalize();
            scale(&dir, mtSqrtf(distSq));
            energy->m_speed = dir;
        }
    }
}

void wnPikminPikminKineticTransactor::updateEnergy9(soKineticEnergyNormal* energy, soModuleAccesser* acc) {
    float posX = acc->getPostureModule().getPos().m_x;
    float dx = acc->getWorkManageModule().getFloat(Work_Float_TargetPosX) - posX;
    if (dx == 0.0f) {
        energy->m_speed = PK_V2(0.0f, 0.0f);
    } else {
        int sign;
        if (dx < 0.0f) {
            sign = -1;
        } else {
            sign = 1;
        }
        float direction = (float)sign;
        float accel = wnPikminPikminKineticTransactor::getAccel(acc);
        energy->m_accel = PK_V2(accel * direction, 0.0f);
        energy->updateEnergy(acc);
        if (__fabs(dx) < __fabs(energy->getSpeed().m_x)) {
            energy->m_speed = PK_V2(dx, 0.0f);
        }
    }
}

void wnPikminPikminKineticTransactor::updateEnergy10(soKineticEnergyNormal* energy, soModuleAccesser* acc) {
    if (acc->getWorkManageModule().getInt(0x20000000) >= 0) {
        float speed = 0.1f;
        if ((acc->getWorkManageModule().getInt(Work_Int_OwnerSlot) & 0x10) == 0) {
            speed *= -1.0f;
        }
        energy->m_speed = PK_V2(speed, 0.0f);
    } else {
        energy->m_speed = PK_V2(0.0f, 0.0f);
    }
    energy->updateEnergy(acc);
}

__declspec(weak) void wnPikminPikminKineticTransactor::updateEnergy(wnKineticEnergyGravity* energy, soModuleAccesser* acc) {
    // MATCH-ONLY: a bare enable test is the bit extract. An empty true-branch keeps the suspend test as
    // compare, branch-over, then branch-to-exit.
    if (energy->isEnable()) {
        if (energy->isSuspend() == true) {
        } else if (acc->getKineticModule().getKineticType() == 0x34) {
            wnPikminPikminKineticTransactor empty = {};
            volatile u8 unk15 = 0; // MATCH-ONLY: native clears this unused local byte.
            empty.updateEnergy12(energy, acc);
        } else if (acc->getKineticModule().getKineticType() == 0x35) {
            volatile u8 unk17 = 0; // MATCH-ONLY: native clears this unused local byte.
            volatile u8 unk16 = 0; // MATCH-ONLY: native clears this unused local byte.
            wnPikminPikminKineticTransactor empty = {};
            empty.updateEnergy12(energy, acc);
        } else {
            energy->updateEnergy(acc);
        }
    }
}

__declspec(weak) void wnPikminPikminKineticTransactor::updateEnergy(soKineticEnergyNormal* energy, soModuleAccesser* acc) {
    // MATCH-ONLY: empty true-branch on suspend, same shape as the gravity overload. Case bodies follow
    // the native call order.
    if (!energy->isEnable()) {
        return;
    }
    if (energy->isSuspend() == true) {
    } else switch (acc->getKineticModule().getKineticType()) {
    case 0x21: {
        volatile u8 unk16 = 0; // MATCH-ONLY: native clears this unused local byte.
        wnPikminPikminKineticTransactor empty = {};
        empty.updateEnergy1(energy, acc);
        break;
    }
    case 0x25: {
        volatile u8 unk18 = 0; // MATCH-ONLY: native clears this unused local byte.
        wnPikminPikminKineticTransactor empty = {};
        empty.updateEnergy2(energy, acc);
        break;
    }
    case 0x22: {
        volatile u8 unk1A = 0; // MATCH-ONLY: native clears this unused local byte.
        wnPikminPikminKineticTransactor empty = {};
        empty.updateEnergy3(energy, acc);
        break;
    }
    case 0x23: {
        volatile u8 unk1C = 0; // MATCH-ONLY: native clears this unused local byte.
        wnPikminPikminKineticTransactor empty = {};
        empty.updateEnergy4(energy, acc);
        break;
    }
    case 0x27:
    case 0x28:
    case 0x29: {
        volatile u8 unk1E = 0; // MATCH-ONLY: native clears this unused local byte.
        wnPikminPikminKineticTransactor empty = {};
        empty.updateEnergy5(energy, acc);
        break;
    }
    case 0x2A:
    case 0x30: {
        volatile u8 unk20 = 0; // MATCH-ONLY: native clears this unused local byte.
        wnPikminPikminKineticTransactor empty = {};
        empty.updateEnergy6(energy, acc);
        break;
    }
    case 0x2D: {
        volatile u8 unk22 = 0; // MATCH-ONLY: native clears this unused local byte.
        wnPikminPikminKineticTransactor empty = {};
        empty.updateEnergy7(energy, acc);
        break;
    }
    case 0x32: {
        volatile u8 unk24 = 0; // MATCH-ONLY: native clears this unused local byte.
        wnPikminPikminKineticTransactor empty = {};
        empty.updateEnergy8(energy, acc);
        break;
    }
    case 0x35: {
        volatile u8 unk26 = 0; // MATCH-ONLY: native clears this unused local byte.
        wnPikminPikminKineticTransactor empty = {};
        empty.updateEnergy9(energy, acc);
        break;
    }
    case 0x2C: {
        volatile u8 unk28 = 0; // MATCH-ONLY: native clears this unused local byte.
        wnPikminPikminKineticTransactor empty = {};
        empty.updateEnergy10(energy, acc);
        break;
    }
    default:
        energy->updateEnergy(acc);
        break;
    }
}

// The map names this overload updateEnergy, so the updateEnergy4 spelling cannot pair. Weak, so it is not a
// strong extra while the body is still a few bytes short of that overload.
__declspec(weak) void wnPikminPikminKineticTransactor::updateEnergy4(soKineticEnergyNormal* energy, soModuleAccesser* acc) {
    soPostureModule& posture = acc->getPostureModule();
    Vec2f pos(posture.getPos().m_x, posture.getPos().m_y);
    soWorkManageModule& work = acc->getWorkManageModule();
    Vec2f diff = Vec2f(work.getFloat(Work_Float_TargetPosX), work.getFloat(Work_Float_TargetPosY)) - pos;
    float distSq = diff.lengthSq();
    if (distSq == 0.0f) {
        energy->m_speed = PK_V2(0.0f, 0.0f);
    } else {
        u32 flags = acc->getWorkManageModule().getInt(Work_Int_OwnerSlot);
        if ((flags & 4) != 0 || (flags & 8) != 0) {
            energy->m_speed = diff;
            energy->m_accel = PK_V2(0.0f, 0.0f);
            if ((flags & 4) != 0) {
                float targetValue = soValueAccesser::getConstantFloat(acc, 0xFC7, 0);
                energy->m_speedTarget = PK_V2(targetValue, targetValue);
                float limitValue = soValueAccesser::getConstantFloat(acc, 0xFC9, 0);
                energy->m_speedLimit = PK_V2(limitValue, limitValue);
            } else {
                energy->m_speedTarget = PK_V2(-1.0f, -1.0f);
                energy->m_speedLimit = PK_V2(-1.0f, -1.0f);
            }
        } else {
            if (distSq == 0.0f) {
                energy->m_speed = PK_V2(0.0f, 0.0f);
                energy->m_accel = PK_V2(0.0f, 0.0f);
            } else {
                float targetValue = soValueAccesser::getConstantFloat(acc, 0xFC7, 0);
                energy->m_speedTarget = PK_V2(targetValue, targetValue);
                float limitValue = soValueAccesser::getConstantFloat(acc, 0xFC9, 0);
                energy->m_speedLimit = PK_V2(limitValue, limitValue);
                float speedSq = energy->getSpeed().lengthSq();
                if (speedSq != 0.0f) {
                    Vec2f dir = diff;
                    dir.normalize();
                    scale(&dir, mtSqrtf(speedSq));
                    energy->m_speed = dir;
                }
                Vec2f accelDir = diff;
                accelDir.normalize();
                scale(&accelDir, soValueAccesser::getConstantFloat(acc, 0xFC6, 0));
                energy->m_accel = accelDir;
            }
        }
        energy->updateEnergy(acc);
        if (distSq != 0.0f) {
            if (energy->getSpeed().lengthSq() > distSq) {
                Vec2f dir = energy->getSpeed();
                dir.normalize();
                scale(&dir, mtSqrtf(distSq));
                if (dir.m_y < 0.0f) {
                    dir.m_y = dir.m_y * 1.1f;
                }
                energy->m_speed = dir;
            }
        }
    }
}

void wnPikminPikminKineticTransactor::updateEnergy5(soKineticEnergyNormal* energy, soModuleAccesser* acc) {
    soPostureModule& posture = acc->getPostureModule();
    Vec2f pos(posture.getPos().m_x, posture.getPos().m_y);
    soWorkManageModule& work = acc->getWorkManageModule();
    Vec2f target(work.getFloat(Work_Float_TargetPosX), work.getFloat(Work_Float_TargetPosY));
    float offset = 1.0f;
    if ((acc->getWorkManageModule().getInt(Work_Int_OwnerSlot) & 0x10) == 0) {
        offset *= -1.0f;
    }
    target.m_x = target.m_x + offset;
    Vec2f diff = target - pos;
    double absX = __fabs(diff.m_x);
    float dx = absX;
    if (dx == 0.0f) {
        energy->m_speed = PK_V2(0.0f, 0.0f);
    } else {
        float range = soValueAccesser::getConstantFloat(acc, 0xFA5, 0);
        if (dx >= range) {
            energy->m_speedTarget = PK_V2(soValueAccesser::getConstantFloat(acc, 0xFC7, 0), 0.0f);
        } else {
            energy->m_speedTarget = PK_V2((dx / range) * soValueAccesser::getConstantFloat(acc, 0xFC7, 0), 0.0f);
        }
        PK_V2_LOCAL(accel, soValueAccesser::getConstantFloat(acc, 0xFC6, 0), 0.0f);
        if (diff.m_x < 0.0f) {
            PK_V2_REF(accel) = negate(&PK_V2_REF(accel));
        }
        energy->m_accel = PK_V2_REF(accel);
        energy->updateEnergy(acc);
        Vec2f speed = energy->getSpeed();
        if (speed.lengthSq() > dx * dx) {
            speed.normalize();
            scale(&speed, dx);
            energy->m_speed = speed;
        }
    }
}

void wnPikminPikminKineticTransactor::updateEnergy6(soKineticEnergyNormal* energy, soModuleAccesser* acc) {
    soPostureModule& posture = acc->getPostureModule();
    Vec2f pos(posture.getPos().m_x, posture.getPos().m_y);
    soWorkManageModule& work = acc->getWorkManageModule();
    Vec2f diff = Vec2f(work.getFloat(Work_Float_TargetPosX), work.getFloat(Work_Float_TargetPosY)) - pos;
    float dist = diff.length();
    if (dist == 0.0f) {
        energy->m_speed = PK_V2(0.0f, 0.0f);
    } else {
        int count = acc->getWorkManageModule().getInt(0x1000000A);
        if (count <= 0) {
            count = 1;
        }
        if (count > 1) {
            diff.normalize();
            scale(&diff, dist / (float)count);
        }
        energy->m_speed = diff;
    }
}

void wnPikminPikminKineticTransactor::updateEnergy7(soKineticEnergyNormal* energy, soModuleAccesser* acc) {
    Vec3f move(0.0f, 0.0f, 0.0f);
    if (acc->getMotionModule().isTransMove() == true) {
        acc->getMotionModule().updateTransMoveSpeed();
        const Vec3f& transSpeed = acc->getMotionModule().getTransMoveSpeed();
        move.m_x = transSpeed.m_x;
        move.m_y = transSpeed.m_y;
        move.m_z = transSpeed.m_z;
        move.m_x = move.m_z * acc->getPostureModule().getLr();
        soGroundModule* ground = &acc->getGroundModule();
        if (ground->isTouch(8, 0) == true) {
            Vec2f result = soKineticUtility::projectionNormalFollow(Vec2f(move.m_x, move.m_y), ground->getTouchNormal(8, 0));
            move.m_x = result.m_x;
            move.m_y = result.m_y;
        }
    }
    Vec2f diff = Vec2f(move.m_x, move.m_y) - energy->getSpeed();
    if (acc->getPostureModule().getScale() < 1.0f) {
        float scaleValue = acc->getPostureModule().getScale();
        diff.m_x = diff.m_x * scaleValue;
        diff.m_y = diff.m_y * scaleValue;
    }
    energy->m_accel = diff;
    energy->updateEnergy(acc);
}

// sora_melee: the area manager singleton, its constructor and getWater.
#include <st/st_area_manager.h>
extern stAreaManager* lbl_27_bss_5780;

void wnPikminPikminKineticTransactor::updateEnergy12(wnKineticEnergyGravity* energy, soModuleAccesser* acc) {
    float posY = acc->getPostureModule().getPos().m_y;
    float dy = acc->getWorkManageModule().getFloat(Work_Float_TargetPosY) - posY;
    if (acc->getWorkManageModule().getInt(Work_Int_OwnerConditionFollow) == 6) {
        int sign;
        if (dy < 0.0f) {
            sign = -1;
        } else {
            sign = 1;
        }
        float direction = (float)sign;
        float accel = wnPikminPikminKineticTransactor::getAccel(acc);
        energy->m_gravity = accel * direction;
        energy->updateEnergy(acc);
        double absDy = __fabs(dy);
        if ((float)absDy < (float)__fabs(energy->getSpeed().m_y)) {
            energy->m_speedY = dy;
        }
    } else {
        stAreaManager* manager = lbl_27_bss_5780;
        if (lbl_27_bss_5780 == NULL) {
            manager = new (Heaps::System) stAreaManager();
        }
        lbl_27_bss_5780 = manager;
        manager = lbl_27_bss_5780;
        stWaterData water;
        if (manager->getWater(acc->getWorkManageModule().getInt(0x20000002), &water) == 1) {
            energy->m_gravity = 0.0f;
            Vec3f waterPos = acc->getPostureModule().getPos();
            float up = 0.0f;
            float down = 0.0f;
            float width = 0.0f;
            acc->getGroundModule().getRhombus(&up, &down, &width, 0);
            energy->m_speedY = ((water.m_swimHeight + ((down - up) * 0.5f - 0.1f)) - waterPos.m_y) * 0.25f;
            if (water.m_currentSpeed != 0.0f) {
                Vec3f push(water.m_currentSpeed, 0.0f, 0.0f);
                acc->getKineticModule().addSpeedOutside(soKineticEnergy::Outside_Wind, &push);
            }
            energy->updateEnergy(acc);
        } else {
            energy->m_speedY = 0.0f;
        }
    }
}

// TODO: clean up, give variables real names
namespace jj_1E58C {
typedef unsigned int u32;
typedef unsigned long long u64;

typedef struct
{
    float x;
    float y;
} Vec2;

extern "C" u64 fn_113_1E58C(Vec2 *v)
{
    union
    {
        struct
        {
            float x;
            float y;
        } f;
        struct
        {
            u32 a;
            u32 b;
        } w;
        u64 q;
    } out;

    out.f.x = -v->x;
    out.f.y = -v->y;
    return out.q;
}
}

// TODO: clean up, give variables real names
namespace jj_20B38 {

extern "C" void updateEnergy1__31wnPikminPikminKineticTransactorFP21soKineticEnergyNormalP16soModuleAccesser(s8*, void*, void*);
extern "C" void updateEnergy2__31wnPikminPikminKineticTransactorFP21soKineticEnergyNormalP16soModuleAccesser(s8*, void*, void*);
extern "C" void updateEnergy3__31wnPikminPikminKineticTransactorFP21soKineticEnergyNormalP16soModuleAccesser(s8*, void*, void*);
extern "C" void fn_113_21334(s8*, void*, void*);
extern "C" void updateEnergy5__31wnPikminPikminKineticTransactorFP21soKineticEnergyNormalP16soModuleAccesser(s8*, void*, void*);
extern "C" void updateEnergy6__31wnPikminPikminKineticTransactorFP21soKineticEnergyNormalP16soModuleAccesser(s8*, void*, void*);
extern "C" void updateEnergy7__31wnPikminPikminKineticTransactorFP21soKineticEnergyNormalP16soModuleAccesser(s8*, void*, void*);
extern "C" void updateEnergy8__31wnPikminPikminKineticTransactorFP21soKineticEnergyNormalP16soModuleAccesser(s8*, void*, void*);
extern "C" void updateEnergy9__31wnPikminPikminKineticTransactorFP21soKineticEnergyNormalP16soModuleAccesser(s8*, void*, void*);
extern "C" void updateEnergy10__31wnPikminPikminKineticTransactorFP21soKineticEnergyNormalP16soModuleAccesser(s8*, void*, void*);

struct PikminProcessEntry {
    virtual void slot0();
    virtual void update(soModuleAccesser*);
    unsigned char reserved;
    soEnable enabled;
    unsigned char suspended;
};

struct State {
    s8 a;
    s8 b;
};

extern "C" void fn_113_20B38(PikminProcessEntry* entry, soModuleAccesser* accesser) {
    if (!entry->enabled.isEnable() || entry->suspended == 1) {
        return;
    }
    switch (accesser->getKineticModule().getKineticType()) {
            case 0x21: {
                State state;
                state.a = 0;
                state.b = 0;
                updateEnergy1__31wnPikminPikminKineticTransactorFP21soKineticEnergyNormalP16soModuleAccesser(&state.b, entry, accesser);
                break;
            }
            case 0x25: {
                State state;
                state.a = 0;
                state.b = 0;
                updateEnergy2__31wnPikminPikminKineticTransactorFP21soKineticEnergyNormalP16soModuleAccesser(&state.b, entry, accesser);
                break;
            }
            case 0x22: {
                State state;
                state.a = 0;
                state.b = 0;
                updateEnergy3__31wnPikminPikminKineticTransactorFP21soKineticEnergyNormalP16soModuleAccesser(&state.b, entry, accesser);
                break;
            }
            case 0x23: {
                State state;
                state.a = 0;
                state.b = 0;
                fn_113_21334(&state.b, entry, accesser);
                break;
            }
            case 0x27:
            case 0x28:
            case 0x29: {
                State state;
                state.a = 0;
                state.b = 0;
                updateEnergy5__31wnPikminPikminKineticTransactorFP21soKineticEnergyNormalP16soModuleAccesser(&state.b, entry, accesser);
                break;
            }
            case 0x2A:
            case 0x30: {
                State state;
                state.a = 0;
                state.b = 0;
                updateEnergy6__31wnPikminPikminKineticTransactorFP21soKineticEnergyNormalP16soModuleAccesser(&state.b, entry, accesser);
                break;
            }
            case 0x2D: {
                State state;
                state.a = 0;
                state.b = 0;
                updateEnergy7__31wnPikminPikminKineticTransactorFP21soKineticEnergyNormalP16soModuleAccesser(&state.b, entry, accesser);
                break;
            }
            case 0x32: {
                State state;
                state.a = 0;
                state.b = 0;
                updateEnergy8__31wnPikminPikminKineticTransactorFP21soKineticEnergyNormalP16soModuleAccesser(&state.b, entry, accesser);
                break;
            }
            case 0x35: {
                State state;
                state.a = 0;
                state.b = 0;
                updateEnergy9__31wnPikminPikminKineticTransactorFP21soKineticEnergyNormalP16soModuleAccesser(&state.b, entry, accesser);
                break;
            }
            case 0x2C: {
                State state;
                state.a = 0;
                state.b = 0;
                updateEnergy10__31wnPikminPikminKineticTransactorFP21soKineticEnergyNormalP16soModuleAccesser(&state.b, entry, accesser);
                break;
            }
            default:
                entry->update(accesser);
                break;
    }
}
}

// TODO: clean up, give variables real names
namespace jj_21334 {
struct Vec2 { float x, y; };
struct Vec3 { float x, y, z; };
union U { unsigned long long r; Vec2 v; };

struct PosMod {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual Vec3 getPos();
};
struct WorkMod {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual unsigned int getInt(unsigned int);
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual void v9(); virtual void v10(); virtual void v11();
    virtual float getFloat(unsigned int);
};
struct Mods { char pad[0xc]; PosMod* pos; char pad2[0x64 - 0x10]; WorkMod* work; };
struct Acc { char pad[0xd8]; Mods* mods; };
struct Obj {
    virtual void v0();
    virtual void update(Acc*);
    virtual unsigned long long get();
    int pad0;
    Vec2 a, b, c, pad, d;
};

extern "C" {
extern const float lbl_113_rodata_88[];
Vec2* __ct__5Vec2fFff(Vec2*, float, float);
unsigned long long __mi__FRC5Vec2fRC5Vec2f(const Vec2*, const Vec2*);
float lengthSq__5Vec2fFv(const Vec2*);
void __as__5Vec2fFRC5Vec2f(Vec2*, const Vec2*);
float getConstantFloat__15soValueAccesserFP16soModuleAccesserUlUl(Acc*, unsigned long, unsigned long);
void normalize__5Vec2fFv(Vec2*);
void scale__FP5Vec2ff(Vec2*, float);
}
float mtSqrtf(float);

extern "C" void fn_113_21334(void*, Obj* obj, Acc* acc) {
    const float* c = lbl_113_rodata_88;
    Vec2 pos;
    U diff;
    U n;
    U n2;
    U sv;
    U nl;
    PosMod* pm = acc->mods->pos;
    __ct__5Vec2fFff(&pos, pm->getPos().x, pm->getPos().y);
    WorkMod* w = acc->mods->work;
    float ty = w->getFloat(0x11000005);
    U r;
    Vec2 tgt;
    r.r = __mi__FRC5Vec2fRC5Vec2f(__ct__5Vec2fFff(&tgt, w->getFloat(0x11000004), ty), &pos);
    diff = r;
    float len = lengthSq__5Vec2fFv(&diff.v);
    if (c[2] == len) {
        Vec2 z; z.x = c[2]; z.y = c[2];
        __as__5Vec2fFRC5Vec2f(&obj->a, &z);
        return;
    }
    unsigned int flags = acc->mods->work->getInt(0x10000011);
    unsigned int f4 = flags & 4;
    if (f4 || (flags & 8)) {
        __as__5Vec2fFRC5Vec2f(&obj->a, &diff.v);
        Vec2 z; z.x = c[2]; z.y = c[2];
        __as__5Vec2fFRC5Vec2f(&obj->b, &z);
        if (f4) {
            float f = getConstantFloat__15soValueAccesserFP16soModuleAccesserUlUl(acc, 0xfc7, 0);
            Vec2 v; v.x = f; v.y = f;
            __as__5Vec2fFRC5Vec2f(&obj->c, &v);
            f = getConstantFloat__15soValueAccesserFP16soModuleAccesserUlUl(acc, 0xfc9, 0);
            Vec2 v2; v2.x = f; v2.y = f;
            __as__5Vec2fFRC5Vec2f(&obj->d, &v2);
        } else {
            Vec2 v; v.x = c[3]; v.y = c[3];
            __as__5Vec2fFRC5Vec2f(&obj->c, &v);
            Vec2 v2; v2.x = c[3]; v2.y = c[3];
            __as__5Vec2fFRC5Vec2f(&obj->d, &v2);
        }
    } else if (c[2] != len) {
        float f = getConstantFloat__15soValueAccesserFP16soModuleAccesserUlUl(acc, 0xfc7, 0);
        Vec2 v; v.x = f; v.y = f;
        __as__5Vec2fFRC5Vec2f(&obj->c, &v);
        f = getConstantFloat__15soValueAccesserFP16soModuleAccesserUlUl(acc, 0xfc9, 0);
        Vec2 v2; v2.x = f; v2.y = f;
        __as__5Vec2fFRC5Vec2f(&obj->d, &v2);
        U s;
        s.r = obj->get();
        float sl = lengthSq__5Vec2fFv(&s.v);
        if (c[2] != sl) {
            n = diff;
            normalize__5Vec2fFv(&n.v);
            scale__FP5Vec2ff(&n.v, mtSqrtf(sl));
            __as__5Vec2fFRC5Vec2f(&obj->a, &n.v);
        }
        n2 = diff;
        normalize__5Vec2fFv(&n2.v);
        scale__FP5Vec2ff(&n2.v, getConstantFloat__15soValueAccesserFP16soModuleAccesserUlUl(acc, 0xfc6, 0));
        __as__5Vec2fFRC5Vec2f(&obj->b, &n2.v);
    } else {
        Vec2 z; z.x = c[2]; z.y = c[2];
        __as__5Vec2fFRC5Vec2f(&obj->a, &z);
        Vec2 z2; z2.x = c[2]; z2.y = c[2];
        __as__5Vec2fFRC5Vec2f(&obj->b, &z2);
    }
    obj->update(acc);
    if (c[2] != len) {
        U s;
        s.r = obj->get();
        sv = s;
        if (lengthSq__5Vec2fFv(&sv.v) > len) {
            U s2;
            s2.r = obj->get();
            nl = s2;
            normalize__5Vec2fFv(&nl.v);
            scale__FP5Vec2ff(&nl.v, mtSqrtf(len));
            if (nl.v.y < c[2]) nl.v.y *= c[13];
            __as__5Vec2fFRC5Vec2f(&obj->a, &nl.v);
        }
    }
}
}

