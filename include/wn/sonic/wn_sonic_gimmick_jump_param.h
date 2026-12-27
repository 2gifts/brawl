#pragma once

#include <StaticAssert.h>
#include <wn/wn_extend_param_accesser.h>

// The parameter block of the spring (eleven floats, ids 4000..4010).
// HYPOTHESIS: meanings of the fields; the article reads them by id through the parameter accesser.
struct wnSonicGimmickJumpParam {
    float unk0[11];
};

class wnSonicGimmickJumpParamAccesser : public wnExtendParamAccesser<3999, 11, 23999, 0, 0, 0> {
public:
    // HYPOTHESIS: article kind id (0x70).
    wnSonicGimmickJumpParamAccesser(const wnSonicGimmickJumpParam* param) :
        wnExtendParamAccesser<3999, 11, 23999, 0, 0, 0>(0x70) {
        m_floats[0] = &param->unk0[0];
        m_floats[1] = &param->unk0[1];
        m_floats[2] = &param->unk0[2];
        m_floats[3] = &param->unk0[3];
        m_floats[4] = &param->unk0[4];
        m_floats[5] = &param->unk0[5];
        m_floats[6] = &param->unk0[6];
        m_floats[7] = &param->unk0[7];
        m_floats[8] = &param->unk0[8];
        m_floats[9] = &param->unk0[9];
        m_floats[10] = &param->unk0[10];
    }
    virtual ~wnSonicGimmickJumpParamAccesser() { }
};
static_assert(sizeof(wnSonicGimmickJumpParamAccesser) == 0x54, "Spring parameter accesser size");
