#pragma once

#include <StaticAssert.h>
#include <ft/ft_entry.h>
#include <ft/ft_extend_param_accesser.h>
#include <ft/ft_common_data_accesser.h>
#include <ft/marth/ft_marth_param.h>
#include <types.h>

// Marth's six ExtendParam groups, one per ftData::extendParam[] slot. The groups are named after the
// status processes that read them; field names marked HYPOTHESIS come from how the values are used.

// Shield Breaker. Field meanings follow the Kirby hat table for Marth's Shield Breaker in BrawlRE.
struct ftMarthExtendParamSpecialN {
    int chargeTime;       // seconds; the loop status runs chargeTime * 30 frames
    int baseDamage;
    int damagePerSecond;  // added once per full 30 frames of charge
    float airSpeedXRatio; // HYPOTHESIS: horizontal momentum kept when started in the air
    float airBrakeX;      // HYPOTHESIS: horizontal deceleration while charging in the air
};

// Dancing Blade.
struct ftMarthExtendParamSpecialS {
    float airSpeedXRatio; // HYPOTHESIS
    float airDecelX;      // HYPOTHESIS: horizontal air deceleration during the move
    float riseSpeedY;     // HYPOTHESIS: vertical speed on the first grounded-to-air entry
    float gravity;        // HYPOTHESIS: air gravity for the move
    float fallSpeedMax;   // HYPOTHESIS: air terminal velocity for the move
};

// Dolphin Slash.
struct ftMarthExtendParamSpecialHi {
    float controlXRatio;  // HYPOTHESIS: scale applied to the controller energy after the launch; also handed on at exit
    float landingLag;     // handed on at exit (see ftMarthWork::SpecialHi_ExitLandingLag)
    float turnStickThreshold; // HYPOTHESIS: stick deflection needed to turn around during the launch window
    float stickThreshold; // HYPOTHESIS
    float angleScale;     // HYPOTHESIS: degrees of steering at full stick
    float airSpeedXRatio; // HYPOTHESIS
    float motionSpeedMul; // written to the motion energy's speed multiplier during the launch
    float gravity;        // HYPOTHESIS: stored negated by the status
    float fallSpeedMax;   // HYPOTHESIS
};

// Counter.
struct ftMarthExtendParamSpecialLw {
    float airSpeedXRatio; // HYPOTHESIS
    float airBrakeX;      // HYPOTHESIS
    float gravity;        // HYPOTHESIS: stored negated by the status
    float fallSpeedMax;   // HYPOTHESIS
    float powerRatio;     // HYPOTHESIS: scales the countered hit's power
    float powerRatioAlt;  // HYPOTHESIS: replaces powerRatio when the ftManager mode is 1
    int hitStopFrame;
    float powerMin;       // HYPOTHESIS
    float powerMax;       // HYPOTHESIS
    float powerMaxAlt;    // HYPOTHESIS: replaces powerMax when the ftManager mode is 1
};

// The Counter shield, passed to soCollisionShieldModule::add by the constructor.
struct ftMarthExtendParamSpecialLwShield {
    int nodeId;
    float offsetX;
    float offsetY;
    float offsetZ;
    float radius;
};

// Final Smash.
struct ftMarthExtendParamFinal {
    float speedX;         // HYPOTHESIS: forward speed (multiplied by lr)
    int unk4;
    float windowStep;     // HYPOTHESIS: distance an HP window moves per frame
    int windowMoveFrames; // HYPOTHESIS
    int windowShowFrames; // HYPOTHESIS
};

// Marth's part of ftData: what the extendParam[] slots of his data point to.
struct ftMarthExtendParams {
    const ftMarthExtendParamSpecialN* specialN;
    const ftMarthExtendParamSpecialS* specialS;
    const ftMarthExtendParamSpecialHi* specialHi;
    const ftMarthExtendParamSpecialLw* specialLw;
    const ftMarthExtendParamSpecialLwShield* specialLwShield;
    const ftMarthExtendParamFinal* final;
};

// TODO: UBFIX endianness

class ftMarthExtendParamAccesser : public ftExtendParamAccesserEx<3999, 31, 23999, 8> {
public:
    ftMarthExtendParamAccesser() : ftExtendParamAccesserEx(Fighter_Marth) { }
    virtual ~ftMarthExtendParamAccesser() { }

    virtual void setup(const u8* extData) {
        ftExtendParamAccesserEx::setup(extData);
        const ftMarthExtendParams& params = *reinterpret_cast<const ftMarthExtendParams*>(reinterpret_cast<const ftData*>(extData)->extendParam);
        for (s32 i = 0; i < NumVariations; i++) {
            m_floats[i][0] = &params.specialN->airSpeedXRatio;
            m_floats[i][1] = &params.specialN->airBrakeX;

            m_floats[i][2] = &params.specialS->airSpeedXRatio;
            m_floats[i][3] = &params.specialS->airDecelX;
            m_floats[i][4] = &params.specialS->riseSpeedY;
            m_floats[i][5] = &params.specialS->gravity;
            m_floats[i][6] = &params.specialS->fallSpeedMax;

            m_floats[i][7] = &params.specialHi->controlXRatio;
            m_floats[i][8] = &params.specialHi->landingLag;
            m_floats[i][9] = &params.specialHi->turnStickThreshold;
            m_floats[i][10] = &params.specialHi->stickThreshold;
            m_floats[i][11] = &params.specialHi->angleScale;
            m_floats[i][12] = &params.specialHi->airSpeedXRatio;
            m_floats[i][13] = &params.specialHi->motionSpeedMul;
            m_floats[i][14] = &params.specialHi->gravity;
            m_floats[i][15] = &params.specialHi->fallSpeedMax;

            m_floats[i][16] = &params.specialLw->airSpeedXRatio;
            m_floats[i][17] = &params.specialLw->airBrakeX;
            m_floats[i][18] = &params.specialLw->gravity;
            m_floats[i][19] = &params.specialLw->fallSpeedMax;
            m_floats[i][20] = &params.specialLw->powerRatio;
            m_floats[i][21] = &params.specialLw->powerRatioAlt;
            m_floats[i][22] = &params.specialLw->powerMin;
            m_floats[i][23] = &params.specialLw->powerMax;
            m_floats[i][24] = &params.specialLw->powerMaxAlt;

            m_floats[i][25] = &params.specialLwShield->offsetX;
            m_floats[i][26] = &params.specialLwShield->offsetY;
            m_floats[i][27] = &params.specialLwShield->offsetZ;
            m_floats[i][28] = &params.specialLwShield->radius;

            m_floats[i][29] = &params.final->speedX;
            m_floats[i][30] = &params.final->windowStep;

            m_ints[i][0] = &params.specialN->chargeTime;
            m_ints[i][1] = &params.specialN->baseDamage;
            m_ints[i][2] = &params.specialN->damagePerSecond;
            m_ints[i][3] = &params.specialLw->hitStopFrame;
            m_ints[i][4] = &params.specialLwShield->nodeId;
            m_ints[i][5] = &params.final->unk4;
            m_ints[i][6] = &params.final->windowMoveFrames;
            m_ints[i][7] = &params.final->windowShowFrames;
        }
    }
};

extern ftMarthExtendParamAccesser g_ftMarthExtendParamAccesser;
