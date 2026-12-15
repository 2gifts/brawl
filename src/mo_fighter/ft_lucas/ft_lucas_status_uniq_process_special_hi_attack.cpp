#define MT_VEC2F_MUL_OUT_OF_LINE // BYTES: the vector scale is the out-of-line Vec2f operator* after execFixPosCounter
#define MT_VEC2F_LENGTH_SQ_OUT_OF_LINE // BYTES: the squared length is the weak out-of-line Vec2f::lengthSq after execFixPosCounter
#define SO_STATUS_UNIQ_PROCESS_OUT_OF_LINE
#include <ft/lucas/ft_lucas_status_uniq_process_special_hi.h>
#include <ft/ft_common_data_accesser.h>
#include <ft/ft_kinetic_energy.h>
#include <so/so_module_accesser.h>
#include <so/link/so_link_module_impl.h>
#include <so/so_kinetic_energy_normal.h>
#include <so/stageobject.h>
#include <math.h>

// The up-special extend parameters of Lucas (extendParam[2] of his fighter data).
// HYPOTHESIS: names from how the flight uses them.
struct ftLucasSpecialHiParam {
    u8 unk00[0x18];
    float launchSpeed; // +0x18
    u8 unk1C[0x4];
    float hitSpeedLoss; // +0x20, subtracted from the flight speed when the attack hits
    u8 unk24[0x4];
    float maxTurnAngle; // +0x28, degrees past 90 the flight may turn along a surface
};

extern "C" float fn_114_C4CC(float x); // the REL's 8-byte absolute value helper (ft_lucas.cpp)

void ftLucasStatusUniqProcessSpecialHiAttack::initStatus(soModuleAccesser* a) {
    soWorkManageModule& work = a->getWorkManageModule();
    soSituationModule& situation = a->getSituationModule();
    soKineticModule& kinetic = a->getKineticModule();
    soPostureModule& posture = a->getPostureModule();
    soGroundModule& ground = a->getGroundModule();
    soModelModule& model = a->getModelModule();
    const ftLucasSpecialHiParam* param =
        static_cast<const ftLucasSpecialHiParam*>(g_ftCommonDataAccesser.getData(Fighter_Lucas)->extendParam[2]);
    float lr = posture.getLr();
    float angle = work.getFloat(0x21000004);
    Vec2f speed;
    if (work.isFlag(0x22000011)) {
        ground.setCorrect(static_cast<soGroundShapeImpl::CorrectKind>(5), 0);
        situation.setKind(Situation_Air, false);
        speed.m_x = lr * (param->launchSpeed * cosf(angle));
        speed.m_y = param->launchSpeed * sinf(angle);
    } else {
        ground.setCorrect(static_cast<soGroundShapeImpl::CorrectKind>(1), 0);
        situation.setKind(Situation_Ground, false);
        speed.m_x = param->launchSpeed * lr;
        speed.m_y = 0.0f;
    }
    ftKineticEnergyStop& flight = dynamic_cast<ftKineticEnergyStop&>(*kinetic.getEnergy(3));
    ftKineticEnergyGravity& gravity = dynamic_cast<ftKineticEnergyGravity&>(*kinetic.getEnergy(1));
    flight.m_speed = speed;
    gravity.m_speedY = 0.0f;
    if (situation.getKind() == Situation_Ground) {
        kinetic.changeKinetic(0x67, a);
    } else {
        kinetic.changeKinetic(0x68, a);
    }
    float rotation = atan2f(speed.m_y, speed.m_x * lr);
    model.setNodeRotateZ(3, 57.29578f * rotation);
    a->getStageObject().updateNodeSRT();
}
void ftLucasStatusUniqProcessSpecialHiAttack::execStatus(soModuleAccesser* a) {
    soKineticModule& kinetic = a->getKineticModule();
    soPostureModule& posture = a->getPostureModule();
    soModelModule& model = a->getModelModule();
    Vec2f speed = kinetic.getEnergy(3)->getSpeed();
    float rotation = atan2f(speed.m_y, speed.m_x * posture.getLr());
    model.setNodeRotateZ(3, 57.29578f * rotation);
}
void ftLucasStatusUniqProcessSpecialHiAttack::execStop(soModuleAccesser* a) {
    execStatus(a);
}
static inline void reflectVec(Vec2f& out, const Vec2f& v, const Vec2f& n) {
    float dot = n.m_x * v.m_x + n.m_y * v.m_y;
    out = v - n * 2.0f * dot;
}

static inline void reflectSpeed(Vec2f& speed, const Vec2f& n) {
    reflectVec(speed, speed, n);
}

// Turns the flight along the ground and walls: a surface too steep to follow ends the attack (status 0x4a), one the
// flight can follow bends its speed along it, a hard hit bounces it off (0x11d), and an attack hit loses speed.
void ftLucasStatusUniqProcessSpecialHiAttack::execFixPosCounter(soModuleAccesser* a) {
    soWorkManageModule& work = a->getWorkManageModule();
    soSituationModule& situation = a->getSituationModule();
    soKineticModule& kinetic = a->getKineticModule();
    soStatusModule& status = a->getStatusModule();
    soPostureModule& posture = a->getPostureModule();
    soGroundModule& ground = a->getGroundModule();
    const ftLucasSpecialHiParam* param =
        static_cast<const ftLucasSpecialHiParam*>(g_ftCommonDataAccesser.getData(Fighter_Lucas)->extendParam[2]);
    ftKineticEnergyStop& flight = dynamic_cast<ftKineticEnergyStop&>(*kinetic.getEnergy(3));
    u32 touch = 0;
    Vec2f speed = flight.getSpeed();
    Vec2f direction;
    direction.normalize(&speed);
    Vec2f normal;

    if (situation.isSituationChanged()) {
        if (situation.getKind() == Situation_Ground) {
            normal = ground.getTouchNormal(8, 0);
            if (direction.angle(&normal) > 0.017453292f * (90.0f + param->maxTurnAngle)) {
                status.changeStatusRequest(0x4a, a);
                return;
            }
            ground.setCorrect(static_cast<soGroundShapeImpl::CorrectKind>(1), 0);
            kinetic.changeKinetic(0x67, a);
        } else {
            if (ground.isTouch(4, 0)) {
                touch = 4;
            } else if (ground.isTouch(2, 0)) {
                touch = 2;
            }
            if (touch != 0) {
                status.changeStatusRequest(0x11b, a);
                return;
            }
            ground.setCorrect(static_cast<soGroundShapeImpl::CorrectKind>(5), 0);
            kinetic.changeKinetic(0x68, a);
        }
    }

    if (situation.getKind() == Situation_Ground) {
        if (ground.isTouch(1, 0)) {
            touch = 1;
        } else if (ground.isTouch(4, 0)) {
            touch = 4;
        } else if (ground.isTouch(2, 0)) {
            touch = 2;
        }
        if (touch != 0) {
            status.changeStatusRequest(0x4a, a);
        } else {
            normal = ground.getTouchNormal(8, 0);
            float slope = atan2f(normal.m_y, normal.m_x) - 1.5707964f;
            float lengthSq = speed.lengthSq();
            float length = lengthSq * rsqrtf(lengthSq);
            speed.m_x = length * (speed.m_x < 0.0f ? -1 : 1);
            speed.m_y = 0.0f;
            speed.rot(slope, &speed);
            flight.m_speed.m_x = speed.m_x;
            flight.m_speed.m_y = speed.m_y;
        }
    } else {
        if (ground.isTouch(1, 0)) {
            touch = 1;
            normal = ground.getTouchNormal(1, 0);
        } else if (ground.isTouch(4, 0)) {
            touch = 4;
            normal = ground.getTouchNormal(4, 0);
        } else if (ground.isTouch(2, 0)) {
            touch = 2;
            normal = ground.getTouchNormal(2, 0);
        }
        if (touch != 0) {
            if (direction.angle(&normal) > 0.017453292f * (90.0f + param->maxTurnAngle)) {
                reflectSpeed(speed, normal);
                flight.m_speed = speed;
                status.changeStatusRequest(0x11d, a);
            } else if (touch == 4 || touch == 2) {
                float surface = atan2f(normal.m_y, normal.m_x);
                while (surface < 0.0f) surface += 6.2831855f;
                while (surface > 6.2831855f) surface -= 6.2831855f;
                float angle = work.getFloat(0x21000004);
                while (angle < 0.0f) angle += 6.2831855f;
                while (angle > 6.2831855f) angle -= 6.2831855f;
                if (touch == 4) {
                    float opposite = 3.1415927f + angle;
                    while (opposite < 0.0f) opposite += 6.2831855f;
                    while (opposite > 6.2831855f) opposite -= 6.2831855f;
                    if (opposite - surface < 0.0f) {
                        surface += 1.5707964f;
                    } else {
                        surface -= 1.5707964f;
                    }
                } else {
                    float opposite = 3.1415927f + surface;
                    while (opposite < 0.0f) opposite += 6.2831855f;
                    while (opposite > 6.2831855f) opposite -= 6.2831855f;
                    if (angle - opposite < 0.0f) {
                        surface += 1.5707964f;
                    } else {
                        surface -= 1.5707964f;
                    }
                }
                speed.rot(surface - angle, &speed);
                flight.m_speed = speed;
                kinetic.changeKinetic(0x68, a);
                work.setFloat(angle, 0x21000004);
            }
        }
    }

    if (status.isCollisionAttackOccer()) {
        Vec2f hitSpeed = flight.getSpeed();
        float hitLength = hitSpeed.length();
        float angle = atan2f(hitSpeed.m_y, hitSpeed.m_x * posture.getLr());
        hitLength -= param->hitSpeedLoss;
        if (hitLength < 0.0001f) {
            hitLength = 0.0001f;
        }
        hitSpeed.m_x = hitLength * cosf(angle) * posture.getLr();
        hitSpeed.m_y = hitLength * sinf(angle);
        flight.m_speed = hitSpeed;
    }
}

// The header's out-of-line vector helpers; the original emits them here, after execFixPosCounter.
float Vec2f::lengthSq() {
    return m_x * m_x + m_y * m_y;
}

Vec2f operator*(const Vec2f& lhs, const float c) {
    Vec2f res;
    res.m_x = lhs.m_x * c;
    res.m_y = lhs.m_y * c;
    return res;
}

// Leaving the flight into the bounce (0x11e) or the wall hit (0x11b) hands its angle and a spin from it to the next
// status; any other exit straightens the fighter again.
void ftLucasStatusUniqProcessSpecialHiAttack::exitStatus(soModuleAccesser* a, int nextStatus) {
    a->getModelModule().setNodeRotateZ(3, 0.0f);
    if (nextStatus == 0x11e) {
        Vec2f speed = dynamic_cast<ftKineticEnergyStop&>(*a->getKineticModule().getEnergy(3)).getSpeed();
        float angle = atan2f(speed.m_y, speed.m_x * a->getPostureModule().getLr());
        float spin = fn_114_C4CC(0.1f * angle);
        a->getWorkManageModule().setFloat(angle, 0x21000004);
        a->getWorkManageModule().setFloat(spin, 0x21000006);
    } else if (nextStatus == 0x11b) {
        Vec2f speed = dynamic_cast<ftKineticEnergyStop&>(*a->getKineticModule().getEnergy(3)).getSpeed();
        float angle = 1.5707964f - atan2f(speed.m_y, speed.m_x * a->getPostureModule().getLr());
        float spin = fn_114_C4CC(0.1f * angle);
        a->getWorkManageModule().setFloat(angle, 0x21000004);
        a->getWorkManageModule().setFloat(spin, 0x21000006);
    } else {
        soPostureModule& posture = a->getPostureModule();
        Vec3f zero(0.0f, 0.0f, 0.0f);
        posture.setRot(&zero, 0);
    }
}
ftLucasStatusUniqProcessSpecialHiAttack::~ftLucasStatusUniqProcessSpecialHiAttack() {}
ftLucasStatusUniqProcessSpecialHiAttack g_ftLucasStatusUniqProcessSpecialHiAttack;



