#pragma once
#include <types.h>
#include <StaticAssert.h>
#include <wn/wn_extend_param_accesser.h>

// Offsets are established by the native article constructor's accesser setup.
// HYPOTHESIS: fields without names remain opaque; only their offsets and types are used.
struct wnDiddyBarrelParam {
    s32 unk0;
    float unk4;
    float unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    float unk18;
    float unk1C;
    float unk20;
    float unk24;
    float unk28;
    float unk2C;
    s32 unk30;
    float unk34;
    float unk38;
};

static_assert(sizeof(wnDiddyBarrelParam) == 0x3C, "Diddy Barrel parameter extent");

struct wnDiddyBarrelData {
    s32 m_resGroupNo;
    u8 unk4[0x30];
    const wnDiddyBarrelParam* m_param; // +0x34
    u32 m_hitDataStorage;               // +0x38, start of an opaque set; its full extent is unknown
};
static_assert(sizeof(wnDiddyBarrelData) == 0x3C, "Diddy Barrel observed data prefix");

class wnDiddyBarrelParamAccesser : public wnExtendParamAccesser<3999, 10, 23999, 5, 0, 0> {
public:
    explicit wnDiddyBarrelParamAccesser(const wnDiddyBarrelParam* param) __attribute__((never_inline)) :
        wnExtendParamAccesser<3999, 10, 23999, 5, 0, 0>(0x37) {
        m_floats[0] = &param->unk4;
        m_floats[1] = &param->unk8;
        m_floats[2] = &param->unk18;
        m_floats[3] = &param->unk1C;
        m_floats[4] = &param->unk20;
        m_floats[5] = &param->unk24;
        m_floats[6] = &param->unk28;
        m_floats[7] = &param->unk2C;
        m_floats[8] = &param->unk34;
        m_floats[9] = &param->unk38;
        m_ints[0] = &param->unk0;
        m_ints[1] = &param->unkC;
        m_ints[2] = &param->unk10;
        m_ints[3] = &param->unk14;
        m_ints[4] = &param->unk30;
    }
    virtual ~wnDiddyBarrelParamAccesser() { }
};
static_assert(sizeof(wnDiddyBarrelParamAccesser) == 0x64, "Diddy Barrel parameter accesser extent");
