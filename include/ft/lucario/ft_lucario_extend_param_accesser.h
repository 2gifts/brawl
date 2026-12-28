#pragma once

#include <StaticAssert.h>
#include <ft/ft_common_data_accesser.h>
#include <ft/ft_entry.h>
#include <ft/ft_extend_param_accesser.h>
#include <types.h>

// TODO: identify the special moves the ExtendParam groups are for
// TODO: UBFIX endianness

struct ftLucarioExtendParamClass1 {
    int unk0;
    float unk4;
    float unk8;
    float unkC;
    int unk10;
    float unk14;
    float unk18;
    float unk1C;
};

struct ftLucarioExtendParamClass2 {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
};

struct ftLucarioExtendParamClass3 {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
    float unk10;
    float unk14;
    float unk18;
    float unk1C;
};

struct ftLucarioExtendParamClass4 {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
    float unk10;
    float unk14;
};

struct ftLucarioExtendParamClass5 {
    float unk0;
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
    float unk30;
    int unk34;
    float unk38;
};

struct ftLucarioExtendParamClass6 {
    float unk0;
    float unk4;
    float unk8;
    int unkC;
    float unk10;
    float unk14;
    int unk18;
};

struct ftLucarioExtendParamClass7 {
    float unk0;
    float unk4;
    float unk8;
};

struct ftLucarioExtendParamClass8 {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
    float unk10;
    float unk14;
    float unk18;
};

// Lucario's part of ftData: what the extendParam[] slots of its data point to.
struct ftLucarioExtendParams {
    const ftLucarioExtendParamClass1* group1;
    const ftLucarioExtendParamClass2* group2;
    const ftLucarioExtendParamClass3* group3;
    const ftLucarioExtendParamClass4* group4;
    const ftLucarioExtendParamClass5* group5;
    const ftLucarioExtendParamClass6* group6;
    const ftLucarioExtendParamClass7* group7;
    const ftLucarioExtendParamClass8* group8;
};

class ftLucarioExtendParamAccesser : public ftExtendParamAccesserEx<3999, 52, 23999, 6> {
public:
    ftLucarioExtendParamAccesser() : ftExtendParamAccesserEx(Fighter_Lucario) { }
    virtual ~ftLucarioExtendParamAccesser() { }

    virtual void setup(const u8* extData) {
        ftExtendParamAccesserEx::setup(extData);
        const ftLucarioExtendParams& params = *reinterpret_cast<const ftLucarioExtendParams*>(reinterpret_cast<const ftData*>(extData)->extendParam);
        for (s32 i = 0; i < NumVariations; i++) {
            m_floats[i][0] = &params.group1->unk4;
            m_floats[i][1] = &params.group1->unk8;
            m_floats[i][2] = &params.group1->unkC;
            m_floats[i][3] = &params.group1->unk14;
            m_floats[i][4] = &params.group1->unk18;
            m_floats[i][5] = &params.group1->unk1C;
            m_floats[i][6] = &params.group2->unk0;
            m_floats[i][7] = &params.group2->unk4;
            m_floats[i][8] = &params.group2->unk8;
            m_floats[i][9] = &params.group2->unkC;
            m_floats[i][10] = &params.group3->unk0;
            m_floats[i][11] = &params.group3->unk4;
            m_floats[i][12] = &params.group3->unk8;
            m_floats[i][13] = &params.group3->unkC;
            m_floats[i][14] = &params.group3->unk10;
            m_floats[i][15] = &params.group3->unk14;
            m_floats[i][16] = &params.group3->unk18;
            m_floats[i][17] = &params.group3->unk1C;
            m_floats[i][18] = &params.group4->unk0;
            m_floats[i][19] = &params.group4->unk4;
            m_floats[i][20] = &params.group4->unk8;
            m_floats[i][21] = &params.group4->unkC;
            m_floats[i][22] = &params.group4->unk10;
            m_floats[i][23] = &params.group4->unk14;
            m_floats[i][24] = &params.group5->unk0;
            m_floats[i][25] = &params.group5->unk4;
            m_floats[i][26] = &params.group5->unk8;
            m_floats[i][27] = &params.group5->unkC;
            m_floats[i][28] = &params.group5->unk10;
            m_floats[i][29] = &params.group5->unk14;
            m_floats[i][30] = &params.group5->unk18;
            m_floats[i][31] = &params.group5->unk1C;
            m_floats[i][32] = &params.group5->unk24;
            m_floats[i][33] = &params.group5->unk28;
            m_floats[i][34] = &params.group5->unk2C;
            m_floats[i][35] = &params.group5->unk30;
            m_floats[i][36] = &params.group5->unk38;
            m_floats[i][37] = &params.group6->unk0;
            m_floats[i][38] = &params.group6->unk4;
            m_floats[i][39] = &params.group6->unk8;
            m_floats[i][40] = &params.group6->unk10;
            m_floats[i][41] = &params.group6->unk14;
            m_floats[i][42] = &params.group7->unk0;
            m_floats[i][43] = &params.group7->unk4;
            m_floats[i][44] = &params.group7->unk8;
            m_floats[i][45] = &params.group8->unk0;
            m_floats[i][46] = &params.group8->unk4;
            m_floats[i][47] = &params.group8->unk8;
            m_floats[i][48] = &params.group8->unkC;
            m_floats[i][49] = &params.group8->unk10;
            m_floats[i][50] = &params.group8->unk14;
            m_floats[i][51] = &params.group8->unk18;
            m_ints[i][0] = &params.group1->unk0;
            m_ints[i][1] = &params.group1->unk10;
            m_ints[i][2] = &params.group5->unk20;
            m_ints[i][3] = &params.group5->unk34;
            m_ints[i][4] = &params.group6->unkC;
            m_ints[i][5] = &params.group6->unk18;
        }
    }
};

extern ftLucarioExtendParamAccesser g_ftLucarioExtendParamAccesser;
