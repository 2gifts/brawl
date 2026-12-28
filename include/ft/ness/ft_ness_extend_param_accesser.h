#pragma once

#include <StaticAssert.h>
#include <ft/ft_common_data_accesser.h>
#include <ft/ft_entry.h>
#include <ft/ft_extend_param_accesser.h>
#include <types.h>

// TODO: identify the special moves the ExtendParam groups are for
// TODO: UBFIX endianness

struct ftNessExtendParamClass1 {
    int unk0;
    int unk4;
    int unk8;
    float unkC;
    float unk10;
};

struct ftNessExtendParamClass2 {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
    float unk10;
    float unk14;
    float unk18;
};

struct ftNessExtendParamClass3 {
    float unk0;
    int unk4;
    int unk8;
    int unkC;
    float unk10;
    float unk14;
    float unk18;
    float unk1C;
    float unk20;
    float unk24;
    float unk28;
    float unk2C;
};

struct ftNessExtendParamClass4 {
    int unk0;
    int unk4;
    float unk8;
    float unkC;
    float unk10;
    float unk14;
    float unk18;
};

struct ftNessExtendParamClass5 {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
    float unk10;
};

struct ftNessExtendParamClass6 {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
    float unk10;
    float unk14;
    int unk18;
};

// Ness's part of ftData: what the extendParam[] slots of its data point to.
struct ftNessExtendParams {
    const ftNessExtendParamClass1* group1;
    const ftNessExtendParamClass2* group2;
    const ftNessExtendParamClass3* group3;
    const ftNessExtendParamClass4* group4;
    const ftNessExtendParamClass5* group5;
    const ftNessExtendParamClass6* group6;
};

class ftNessExtendParamAccesser : public ftExtendParamAccesserEx<3999, 34, 23999, 9> {
public:
    ftNessExtendParamAccesser() : ftExtendParamAccesserEx(Fighter_Ness) { }
    virtual ~ftNessExtendParamAccesser() { }

    virtual void setup(const u8* extData) {
        ftExtendParamAccesserEx<3999, 34, 23999, 9>::setup(extData);
        const ftNessExtendParams& params = *reinterpret_cast<const ftNessExtendParams*>(reinterpret_cast<const ftData*>(extData)->extendParam);
        for (s32 i = 0; i < NumVariations; i++) {
            m_floats[i][0] = &params.group1->unkC;
            m_floats[i][1] = &params.group1->unk10;
            m_floats[i][2] = &params.group2->unk0;
            m_floats[i][3] = &params.group2->unk4;
            m_floats[i][4] = &params.group2->unk8;
            m_floats[i][5] = &params.group2->unkC;
            m_floats[i][6] = &params.group2->unk10;
            m_floats[i][7] = &params.group2->unk14;
            m_floats[i][8] = &params.group2->unk18;
            m_floats[i][9] = &params.group3->unk0;
            m_floats[i][10] = &params.group3->unk10;
            m_floats[i][11] = &params.group3->unk14;
            m_floats[i][12] = &params.group3->unk18;
            m_floats[i][13] = &params.group3->unk1C;
            m_floats[i][14] = &params.group3->unk20;
            m_floats[i][15] = &params.group3->unk24;
            m_floats[i][16] = &params.group3->unk28;
            m_floats[i][17] = &params.group3->unk2C;
            m_floats[i][18] = &params.group4->unk8;
            m_floats[i][19] = &params.group4->unkC;
            m_floats[i][20] = &params.group4->unk10;
            m_floats[i][21] = &params.group4->unk14;
            m_floats[i][22] = &params.group4->unk18;
            m_floats[i][23] = &params.group5->unk0;
            m_floats[i][24] = &params.group5->unk4;
            m_floats[i][25] = &params.group5->unk8;
            m_floats[i][26] = &params.group5->unkC;
            m_floats[i][27] = &params.group5->unk10;
            m_floats[i][28] = &params.group6->unk0;
            m_floats[i][29] = &params.group6->unk4;
            m_floats[i][30] = &params.group6->unk8;
            m_floats[i][31] = &params.group6->unkC;
            m_floats[i][32] = &params.group6->unk10;
            m_floats[i][33] = &params.group6->unk14;
            m_ints[i][0] = &params.group1->unk0;
            m_ints[i][1] = &params.group1->unk4;
            m_ints[i][2] = &params.group1->unk8;
            m_ints[i][3] = &params.group3->unk4;
            m_ints[i][4] = &params.group3->unk8;
            m_ints[i][5] = &params.group3->unkC;
            m_ints[i][6] = &params.group4->unk0;
            m_ints[i][7] = &params.group4->unk4;
            m_ints[i][8] = &params.group6->unk18;
        }
    }
};

extern ftNessExtendParamAccesser g_ftNessExtendParamAccesser;
