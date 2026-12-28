#pragma once

#include <StaticAssert.h>
#include <ft/ft_common_data_accesser.h>
#include <ft/ft_entry.h>
#include <ft/ft_extend_param_accesser.h>
#include <types.h>

// TODO: identify the moves the ExtendParam groups are for
// TODO: UBFIX endianness

struct ftSZerosuitExtendParamClass1 {
    float unk0;
    float unk4;
};

struct ftSZerosuitExtendParamClass2 {
    float unk0;
};

struct ftSZerosuitExtendParamClass3 {
    float unk0;
    int unk4;
    float unk8;
    float unkC;
    float unk10;
    float unk14;
    float unk18;
    float unk1C;
    float unk20;
};

struct ftSZerosuitExtendParamClass4 {
    float unk0;
    float unk4;
};

// SZerosuit's part of ftData: what the extendParam[] slots of its data point to.
struct ftSZerosuitExtendParams {
    const ftSZerosuitExtendParamClass1* group1;
    const ftSZerosuitExtendParamClass2* group2;
    const ftSZerosuitExtendParamClass3* group3;
    const ftSZerosuitExtendParamClass4* group4;
};

class ftSZerosuitExtendParamAccesser : public ftExtendParamAccesserEx<3999, 13, 23999, 1> {
public:
    ftSZerosuitExtendParamAccesser() : ftExtendParamAccesserEx(Fighter_SZeroSuit) { }
    virtual ~ftSZerosuitExtendParamAccesser() { }

    virtual void setup(const u8* extData) {
        ftExtendParamAccesserEx::setup(extData);
        const ftSZerosuitExtendParams& params = *reinterpret_cast<const ftSZerosuitExtendParams*>(reinterpret_cast<const ftData*>(extData)->extendParam);
        for (s32 i = 0; i < NumVariations; i++) {
            m_floats[i][0] = &params.group1->unk0;
            m_floats[i][1] = &params.group1->unk4;
            m_floats[i][2] = &params.group2->unk0;
            m_floats[i][3] = &params.group3->unk0;
            m_floats[i][4] = &params.group3->unk8;
            m_floats[i][5] = &params.group3->unkC;
            m_floats[i][6] = &params.group3->unk10;
            m_floats[i][7] = &params.group3->unk14;
            m_floats[i][8] = &params.group3->unk18;
            m_floats[i][9] = &params.group3->unk1C;
            m_floats[i][10] = &params.group3->unk20;
            m_floats[i][11] = &params.group4->unk0;
            m_floats[i][12] = &params.group4->unk4;
            m_ints[i][0] = &params.group3->unk4;
        }
    }
};

extern ftSZerosuitExtendParamAccesser g_ftSZerosuitExtendParamAccesser;
