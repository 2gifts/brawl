#pragma once

#include <StaticAssert.h>
#include <ft/ft_common_data_accesser.h>
#include <ft/ft_entry.h>
#include <ft/ft_extend_param_accesser.h>
#include <types.h>

// TODO: identify the special moves the ExtendParam groups are for
// TODO: UBFIX endianness

struct ftDededeExtendParamClass1 {
    int unk0;
    float unk4;
    float unk8;
    float unkC;
    float unk10;
    float unk14;
    float unk18;
    float unk1C;
    int unk20;
    float unk24;
    float unk28;
    float unk2C;
};

struct ftDededeExtendParamClass2 {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
    float unk10;
    int unk14;
    float unk18;
    float unk1C;
    float unk20;
    float unk24;
    int unk28;
    float unk2C;
};

struct ftDededeExtendParamClass3 {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
    float unk10;
    float unk14;
    float unk18;
    float unk1C;
    int unk20;
    int unk24;
    float unk28;
    float unk2C;
    float unk30;
    float unk34;
};

struct ftDededeExtendParamClass4 {
    float unk0;
    int unk4;
    float unk8;
    int unkC;
    int unk10;
};

struct ftDededeExtendParamClass5 {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    float unk14;
    float unk18;
    float unk1C;
    float unk20;
    float unk24;
    float unk28;
    float unk2C;
};

// Dedede's part of ftData: what the extendParam[] slots of its data point to.
struct ftDededeExtendParams {
    const ftDededeExtendParamClass1* group1;
    const ftDededeExtendParamClass2* group2;
    const ftDededeExtendParamClass3* group3;
    const ftDededeExtendParamClass4* group4;
    const ftDededeExtendParamClass5* group5;
};

class ftDededeExtendParamAccesser : public ftExtendParamAccesserEx<3999, 41, 23999, 14> {
public:
    ftDededeExtendParamAccesser() : ftExtendParamAccesserEx(Fighter_Dedede) { }
    virtual ~ftDededeExtendParamAccesser() { }

    virtual void setup(const u8* extData) {
        ftExtendParamAccesserEx<3999, 41, 23999, 14>::setup(extData);
        const ftDededeExtendParams& params = *reinterpret_cast<const ftDededeExtendParams*>(reinterpret_cast<const ftData*>(extData)->extendParam);
        for (s32 i = 0; i < NumVariations; i++) {
            m_floats[i][0] = &params.group1->unk4;
            m_floats[i][1] = &params.group1->unk8;
            m_floats[i][2] = &params.group1->unkC;
            m_floats[i][3] = &params.group1->unk10;
            m_floats[i][4] = &params.group1->unk14;
            m_floats[i][5] = &params.group1->unk18;
            m_floats[i][6] = &params.group1->unk1C;
            m_floats[i][7] = &params.group1->unk24;
            m_floats[i][8] = &params.group1->unk28;
            m_floats[i][9] = &params.group1->unk2C;
            m_floats[i][10] = &params.group2->unk0;
            m_floats[i][11] = &params.group2->unk4;
            m_floats[i][12] = &params.group2->unk8;
            m_floats[i][13] = &params.group2->unkC;
            m_floats[i][14] = &params.group2->unk10;
            m_floats[i][15] = &params.group2->unk18;
            m_floats[i][16] = &params.group2->unk1C;
            m_floats[i][17] = &params.group2->unk20;
            m_floats[i][18] = &params.group2->unk24;
            m_floats[i][19] = &params.group2->unk2C;
            m_floats[i][20] = &params.group3->unk0;
            m_floats[i][21] = &params.group3->unk4;
            m_floats[i][22] = &params.group3->unk8;
            m_floats[i][23] = &params.group3->unkC;
            m_floats[i][24] = &params.group3->unk10;
            m_floats[i][25] = &params.group3->unk14;
            m_floats[i][26] = &params.group3->unk18;
            m_floats[i][27] = &params.group3->unk1C;
            m_floats[i][28] = &params.group3->unk28;
            m_floats[i][29] = &params.group3->unk2C;
            m_floats[i][30] = &params.group3->unk30;
            m_floats[i][31] = &params.group3->unk34;
            m_floats[i][32] = &params.group4->unk0;
            m_floats[i][33] = &params.group4->unk8;
            m_floats[i][34] = &params.group5->unk14;
            m_floats[i][35] = &params.group5->unk18;
            m_floats[i][36] = &params.group5->unk1C;
            m_floats[i][37] = &params.group5->unk20;
            m_floats[i][38] = &params.group5->unk24;
            m_floats[i][39] = &params.group5->unk28;
            m_floats[i][40] = &params.group5->unk2C;
            m_ints[i][0] = &params.group1->unk0;
            m_ints[i][1] = &params.group1->unk20;
            m_ints[i][2] = &params.group2->unk14;
            m_ints[i][3] = &params.group2->unk28;
            m_ints[i][4] = &params.group3->unk20;
            m_ints[i][5] = &params.group3->unk24;
            m_ints[i][6] = &params.group4->unk4;
            m_ints[i][7] = &params.group4->unkC;
            m_ints[i][8] = &params.group4->unk10;
            m_ints[i][9] = &params.group5->unk0;
            m_ints[i][10] = &params.group5->unk4;
            m_ints[i][11] = &params.group5->unk8;
            m_ints[i][12] = &params.group5->unkC;
            m_ints[i][13] = &params.group5->unk10;
        }
    }
};

extern ftDededeExtendParamAccesser g_ftDededeExtendParamAccesser;
