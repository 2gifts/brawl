#include <types.h>
#include <ft/ft_status_uniq_process_gimmick.h>
#include <so/so_module_accesser.h>
#include <so/so_value_accesser.h>
#include <so/so_kinetic_energy_normal.h>
#include <so/stageobject.h>

void ftStatusUniqProcessGimmickLadder::initLadder(soModuleAccesser* moduleAccesser, soGimmickLadderEventArgs* info) {
    correctX(moduleAccesser, info->m_upperNodePos.m_x, 0);
    if (moduleAccesser->getPostureModule().getLr() == -1.0f) {
        Vec3f rotation = moduleAccesser->getPostureModule().getRot(0);
        rotation.m_y = 180.0f;
        moduleAccesser->getPostureModule().setRot(&rotation, 0);
    }
    moduleAccesser->getStageObject().updateNodeSRT();
}

#include <mt/mt_vector.h>
#include <nw4r/math/math_arithmetic.h>
#include <ft/ft_util.h>
#include <math.h>

inline soMotionChangeParam::soMotionChangeParam(int kind, float frame, float rate, bool a, bool b, bool c, bool d) :
    m_kind(kind), m_frame(frame), m_rate(rate), _12(a), _13(b), _14(c), _15(d) { }

// Climbing: the stick moves the fighter up (motion 0x180) or down (0x181) at its rate, or it hangs (0x17F). Near the
// top of a ladder whose upper exit is restricted it does not climb further. Passable floors are checked only up to
// the ground correction height over the lower node.
void ftStatusUniqProcessGimmickLadder::execLadder(soModuleAccesser* moduleAccesser, soGimmickLadderEventArgs* info) {
    Vec3f pos = moduleAccesser->getPostureModule().getPos();
    Vec2f stick;
    float rate = 1.0f;
    int motionKind = 0x17F;

    adjustLadderMovement(moduleAccesser, info->m_upperNodePos.m_x, info->m_upperNodePos.m_y);
    ftUtil::getStickYRate(moduleAccesser, soValueAccesser::getConstantFloat(moduleAccesser, 0xD16, 0), &stick);
    if (0.0f != stick.m_x) {
        if (stick.m_y > 0.0f) {
            int isTop = 0;
            if (info->m_restrictUpExit) {
                float height = soValueAccesser::getConstantFloat(moduleAccesser, 0xBE5, 0);
                if (info->m_upperNodePos.m_y - (pos.m_y + height * moduleAccesser->getPostureModule().getScale()) <
                    FLT_EPSILON) {
                    isTop = 1;
                }
            }
            if (isTop == 0) {
                rate = stick.m_x;
                motionKind = 0x180;
            }
        } else {
            motionKind = 0x181;
            rate = stick.m_x;
        }
    }
    if (info->m_underNodePos.m_y + s_groundCorrectHeight < pos.m_y) {
        moduleAccesser->getGroundModule().setPassableCheck(false, 0);
    } else {
        moduleAccesser->getGroundModule().setPassableCheck(true, 0);
    }
    moduleAccesser->getMotionModule().setRate(rate);
    if (motionKind != moduleAccesser->getMotionModule().getKind()) {
        moduleAccesser->getMotionModule().changeMotionRequest(&soMotionChangeParam(motionKind, 0.0f, 1.0f, 0, 0, 0, 0));
    }
}

// TODO: clean up, give variables real names
namespace jj_177834 {



class InitialValue {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual u64 getValue(s16*);
};

struct Vec3 {
    f32 x, y, z;
};

struct FloatBase {
    u32 pad[2];
};

class FloatAccess : public FloatBase {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual Vec3 getFloat(u32, u32);
};

class Posture {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual Vec3 getPosition();
};

class ResultHandler {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void dispatch(s32, void*);
};

extern "C" void fixPosLadder__32ftStatusUniqProcessGimmickLadderFP16soModuleAccesserP24soGimmickLadderEventArgs(void*, u8* self, u8* config) {
    s32 result = -1;
    s16 one = 1;

    struct Pair {
        u32 x;
        u32 y;
    };

    Pair copy;
    u64 initialValue =
        (*(InitialValue**)(*(u8**)(self + 0xD8) + 0x7C))->getValue(&one);
    copy = *(Pair*)&initialValue;

    s32 constant = soValueAccesser::getConstantInt(
        (soModuleAccesser*)self, 0x59E2, 0);

    if (constant != 0) {
        FloatAccess* access =
            *(FloatAccess**)(*(u8**)(self + 0xD8) + 4);
        const Vec3& value = access->getFloat(constant, 0);

        if (value.y >= *(f32*)(config + 0xC) &&
            *(f32*)((u8*)&copy + 4) > 0.0f) {
            if (config[0x20] == 0)
                result = 0x95;
        } else if (value.y <= *(f32*)(config + 0x18)) {
            result = 0xE;
        }
    }

    if (result == -1) {
        constant = soValueAccesser::getConstantInt(
            (soModuleAccesser*)self, 0x59E3, 0);

        if (constant != 0) {
            FloatAccess* access =
                *(FloatAccess**)(*(u8**)(self + 0xD8) + 4);
            const Vec3& value = access->getFloat(constant, 0);

            if (value.y >= *(f32*)(config + 0xC) &&
                *(f32*)((u8*)&copy + 4) > 0.0f) {
                if (config[0x20] == 0)
                    result = 0x95;
            } else if (value.y <= *(f32*)(config + 0x18)) {
                result = 0xE;
            }
        }
    }

    if (result == -1) {
        const Vec3& position =
            (*(Posture**)(*(u8**)(self + 0xD8) + 0xC))->getPosition();
        if ((f32)(double)nw4r::math::FAbs(position.x - *(f32*)(config + 8)) >
            1.0f) {
            result = 0xE;
        }
    }

    if (result != -1) {
        (*(ResultHandler**)(*(u8**)(self + 0xD8) + 0x70))
            ->dispatch(result, self);
    }
}
}

void ftStatusUniqProcessGimmickLadder::exitLadder(soModuleAccesser* moduleAccesser) {
    if (moduleAccesser->getWorkManageModule().isFlag(0x22000010)) {
        float lr = moduleAccesser->getPostureModule().getLr();
        float speedX = soValueAccesser::getConstantFloat(moduleAccesser, 0xBD5, 0);
        speedX *= lr;
        Vec2f speed(speedX, 0.0f);
        soKineticEnergyNormal& energy = dynamic_cast<soKineticEnergyNormal&>(*moduleAccesser->getKineticModule().getEnergy(2));
        energy.m_speed = speed;
    }
}
