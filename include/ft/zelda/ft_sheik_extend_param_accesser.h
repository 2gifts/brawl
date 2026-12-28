#pragma once

#include <StaticAssert.h>
#include <ft/ft_common_data_accesser.h>
#include <ft/ft_entry.h>
#include <ft/ft_extend_param_accesser.h>
#include <types.h>

// The extend parameter groups of Sheik (thirty floats and nine ints from five groups).

struct ftSheikExtendParamClass1 {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
    float unk10;
};

struct ftSheikExtendParamClass2 {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    float unk18;
};

struct ftSheikExtendParamClass3 {
    float unk0;
    float unk4;
    float unk8;
    int unkC;
    int unk10;
    float unk14;
    float unk18;
    float unk1C;
    float unk20;
    int unk24;
    float unk28;
    float unk2C;
    float unk30;
    float unk34;
    float unk38;
};

struct ftSheikExtendParamClass4 {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
    float unk10;
};

struct ftSheikExtendParamClass5 {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
    float unk10;
    float unk14;
    float unk18;
};

// Sheik's part of ftData: what the extendParam[] slots of its data point to.
struct ftSheikExtendParams {
    const ftSheikExtendParamClass1* group1;
    const ftSheikExtendParamClass2* group2;
    const ftSheikExtendParamClass3* group3;
    const ftSheikExtendParamClass4* group4;
    const ftSheikExtendParamClass5* group5;
};

class ftSheikExtendParamAccesser : public ftExtendParamAccesserEx<3999, 30, 23999, 9> {
public:
    ftSheikExtendParamAccesser() : ftExtendParamAccesserEx(Fighter_Sheik) { }
    virtual ~ftSheikExtendParamAccesser() { }

    virtual void setup(const u8* extData) {
        ftExtendParamAccesserEx<3999, 30, 23999, 9>::setup(extData);
        const ftSheikExtendParams& params = *reinterpret_cast<const ftSheikExtendParams*>(reinterpret_cast<const ftData*>(extData)->extendParam);
        for (s32 i = 0; i < NumVariations; i++) {
            m_floats[i][0] = &params.group1->unk0;
            m_floats[i][1] = &params.group1->unk4;
            m_floats[i][2] = &params.group1->unk8;
            m_floats[i][3] = &params.group1->unkC;
            m_floats[i][4] = &params.group1->unk10;
            m_floats[i][5] = &params.group2->unk18;
            m_floats[i][6] = &params.group3->unk0;
            m_floats[i][7] = &params.group3->unk4;
            m_floats[i][8] = &params.group3->unk8;
            m_floats[i][9] = &params.group3->unk14;
            m_floats[i][10] = &params.group3->unk18;
            m_floats[i][11] = &params.group3->unk1C;
            m_floats[i][12] = &params.group3->unk20;
            m_floats[i][13] = &params.group3->unk28;
            m_floats[i][14] = &params.group3->unk2C;
            m_floats[i][15] = &params.group3->unk30;
            m_floats[i][16] = &params.group3->unk34;
            m_floats[i][17] = &params.group3->unk38;
            m_floats[i][18] = &params.group4->unk0;
            m_floats[i][19] = &params.group4->unk4;
            m_floats[i][20] = &params.group4->unk8;
            m_floats[i][21] = &params.group4->unkC;
            m_floats[i][22] = &params.group4->unk10;
            m_floats[i][23] = &params.group5->unk0;
            m_floats[i][24] = &params.group5->unk4;
            m_floats[i][25] = &params.group5->unk8;
            m_floats[i][26] = &params.group5->unkC;
            m_floats[i][27] = &params.group5->unk10;
            m_floats[i][28] = &params.group5->unk14;
            m_floats[i][29] = &params.group5->unk18;
            m_ints[i][0] = &params.group2->unk0;
            m_ints[i][1] = &params.group2->unk4;
            m_ints[i][2] = &params.group2->unk8;
            m_ints[i][3] = &params.group2->unkC;
            m_ints[i][4] = &params.group2->unk10;
            m_ints[i][5] = &params.group2->unk14;
            m_ints[i][6] = &params.group3->unkC;
            m_ints[i][7] = &params.group3->unk10;
            m_ints[i][8] = &params.group3->unk24;
        }
    }
};
