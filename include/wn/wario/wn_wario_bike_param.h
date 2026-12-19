#pragma once
#include <types.h>

// Proved parameter prefix: accessor10054 indexes fields through offset98.
// Complete backing allocation extent remains unreconstructed; no sizeof use.
// Named fields line up (offset, size and use) with the published Wario bike parameter table; the rest await
// parameter setup/accessor reconstruction. HYPOTHESIS: the names are descriptive, not the original's. Offsets are verified.
struct wnWarioBikeParam {
    float unk0;
    float unk4;
    float unk8;
    float groundTopSpeed;
    float unk10;
    float unk14;
    float airTopSpeed;
    float unk1C;
    float unk20;
    float unk24;
    float unk28;
    s32 unk2C;
    float damageGrowth;
    float unk34;
    float unk38;
    float unk3C;
    float unk40;
    float unk44;
    float unk48;
    float airRotationSpeed;
    float landingBounceHeight;
    float unk54;
    float unk58;
    float maxWheelieAngle;
    float wheelieRotateRate;
    float unk64;
    float unk68;
    float unk6C;
    s32 slowFallOffFrames;
    s32 unk74;
    float unk78;
    s32 turnFallChance;
    s32 unk80;
    float unk84;
    float unk88;
    float unk8C;
    float unk90;
    float unk94;
    float unk98;
};

// The parameter accesser of the bike. WN_WEAPON_BUILDER (the article units): the complete class. BYTES, link order: the
// article unit includes this header ahead of wn_module_accesser_builder.h, the accesser is defined before the kinetic
// energy classes in the original (the order of the RTTI records and weak vtables).
#ifdef WN_WEAPON_BUILDER
#include <wn/wn_extend_param_accesser.h>

class wnWarioBikeParamAccesser : public wnExtendParamAccesser<3999, 34, 23999, 5, 0, 0> {
public:
    // Weak in the native unit (emitted where the bike constructor first needs it), so defined in the class.
    explicit wnWarioBikeParamAccesser(const wnWarioBikeParam* param) __attribute__((never_inline)) :
        wnExtendParamAccesser<3999, 34, 23999, 5, 0, 0>(0x60) {
        m_floats[0] = &param->unk0;
        m_floats[1] = &param->unk4;
        m_floats[2] = &param->unk8;
        m_floats[3] = &param->groundTopSpeed;
        m_floats[4] = &param->unk10;
        m_floats[5] = &param->unk14;
        m_floats[6] = &param->airTopSpeed;
        m_floats[7] = &param->unk1C;
        m_floats[8] = &param->unk20;
        m_floats[9] = &param->unk24;
        m_floats[10] = &param->unk28;
        m_floats[11] = &param->damageGrowth;
        m_floats[12] = &param->unk34;
        m_floats[13] = &param->unk38;
        m_floats[14] = &param->unk3C;
        m_floats[15] = &param->unk40;
        m_floats[16] = &param->unk44;
        m_floats[17] = &param->unk48;
        m_floats[18] = &param->airRotationSpeed;
        m_floats[19] = &param->landingBounceHeight;
        m_floats[20] = &param->unk54;
        m_floats[21] = &param->unk58;
        m_floats[22] = &param->maxWheelieAngle;
        m_floats[23] = &param->wheelieRotateRate;
        m_floats[24] = &param->unk64;
        m_floats[25] = &param->unk68;
        m_floats[26] = &param->unk6C;
        m_floats[27] = &param->unk78;
        m_floats[28] = &param->unk84;
        m_floats[29] = &param->unk88;
        m_floats[30] = &param->unk8C;
        m_floats[31] = &param->unk90;
        m_floats[32] = &param->unk94;
        m_floats[33] = &param->unk98;
        m_ints[0] = &param->unk2C;
        m_ints[1] = &param->slowFallOffFrames;
        m_ints[2] = &param->unk74;
        m_ints[3] = &param->turnFallChance;
        m_ints[4] = &param->unk80;
    }
    virtual ~wnWarioBikeParamAccesser() { }
};
#endif
