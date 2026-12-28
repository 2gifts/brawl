#pragma once

#include <StaticAssert.h>
#include <ft/ft_common_data_accesser.h>
#include <ft/ft_entry.h>
#include <ft/ft_extend_param_accesser.h>
#include <types.h>

// TODO: identify the special moves the ExtendParam groups are for
// TODO: UBFIX endianness

struct ftLuigiExtendParamClass1 {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
    float unk10;
};

struct ftLuigiExtendParamClass2 {
    float unk0;
    float unk4;
    float unk8;
};

struct ftLuigiExtendParamClass3 {
    float unk0;
    float unk4;
    float unk8;
    int unkC;
    float unk10;
    float unk14;
    float unk18;
    float unk1C;
    float unk20;
    float unk24;
    float unk28;
    float unk2C;
    float unk30;
    float unk34;
    float unk38;
    float unk3C;
    float unk40;
    float unk44;
    int unk48;
    float unk4C;
    float unk50;
    float unk54;
    float unk58;
};

struct ftLuigiExtendParamClass4 {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
    float unk10;
    float unk14;
};

struct ftLuigiExtendParamClass5 {
    float unk0;
    float unk4;
};

struct ftLuigiExtendParamClass6 {
    float unk0;
    float unk4;
};

// Luigi's part of ftData: what the extendParam[] slots of its data point to.
struct ftLuigiExtendParams {
    const ftLuigiExtendParamClass1* group1;
    const ftLuigiExtendParamClass2* group2;
    const ftLuigiExtendParamClass3* group3;
    const ftLuigiExtendParamClass4* group4;
    const ftLuigiExtendParamClass5* group5;
    const ftLuigiExtendParamClass6* group6;
};

class ftLuigiExtendParamAccesser : public ftExtendParamAccesserEx<3999, 39, 23999, 2> {
public:
    ftLuigiExtendParamAccesser() : ftExtendParamAccesserEx(Fighter_Luigi) { }
    virtual ~ftLuigiExtendParamAccesser() { }

    virtual void setup(const u8* extData) {
        ftExtendParamAccesserEx::setup(extData);
        const ftLuigiExtendParams& params = *reinterpret_cast<const ftLuigiExtendParams*>(reinterpret_cast<const ftData*>(extData)->extendParam);
        for (s32 i = 0; i < NumVariations; i++) {
            m_floats[i][0] = &params.group1->unk0;
            m_floats[i][1] = &params.group1->unk4;
            m_floats[i][2] = &params.group1->unk8;
            m_floats[i][3] = &params.group1->unkC;
            m_floats[i][4] = &params.group1->unk10;
            m_floats[i][5] = &params.group2->unk0;
            m_floats[i][6] = &params.group2->unk4;
            m_floats[i][7] = &params.group2->unk8;
            m_floats[i][8] = &params.group3->unk0;
            m_floats[i][9] = &params.group3->unk4;
            m_floats[i][10] = &params.group3->unk8;
            m_floats[i][11] = &params.group3->unk10;
            m_floats[i][12] = &params.group3->unk14;
            m_floats[i][13] = &params.group3->unk18;
            m_floats[i][14] = &params.group3->unk1C;
            m_floats[i][15] = &params.group3->unk20;
            m_floats[i][16] = &params.group3->unk24;
            m_floats[i][17] = &params.group3->unk28;
            m_floats[i][18] = &params.group3->unk2C;
            m_floats[i][19] = &params.group3->unk30;
            m_floats[i][20] = &params.group3->unk34;
            m_floats[i][21] = &params.group3->unk38;
            m_floats[i][22] = &params.group3->unk3C;
            m_floats[i][23] = &params.group3->unk40;
            m_floats[i][24] = &params.group3->unk44;
            m_floats[i][25] = &params.group3->unk4C;
            m_floats[i][26] = &params.group3->unk50;
            m_floats[i][27] = &params.group3->unk54;
            m_floats[i][28] = &params.group3->unk58;
            m_floats[i][29] = &params.group4->unk0;
            m_floats[i][30] = &params.group4->unk4;
            m_floats[i][31] = &params.group4->unk8;
            m_floats[i][32] = &params.group4->unkC;
            m_floats[i][33] = &params.group4->unk10;
            m_floats[i][34] = &params.group4->unk14;
            m_floats[i][35] = &params.group5->unk0;
            m_floats[i][36] = &params.group5->unk4;
            m_floats[i][37] = &params.group6->unk0;
            m_floats[i][38] = &params.group6->unk4;
            m_ints[i][0] = &params.group3->unkC;
            m_ints[i][1] = &params.group3->unk48;
        }
    }
};

extern ftLuigiExtendParamAccesser g_ftLuigiExtendParamAccesser;
