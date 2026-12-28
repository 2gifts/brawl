#pragma once

#include <StaticAssert.h>
#include <ft/ft_common_data_accesser.h>
#include <ft/ft_entry.h>
#include <ft/ft_extend_param_accesser.h>
#include <types.h>

// TODO: identify the special moves the ExtendParam groups are for
// TODO: UBFIX endianness

struct ftIkeExtendParamClass1 {
    int unk0;
    int unk4;
    int unk8;
    float unkC;
    float unk10;
    float unk14;
};

struct ftIkeExtendParamClass2 {
    int unk0;
    int unk4;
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
    float unk34;
    float unk38;
    float unk3C;
    float unk40;
    float unk44;
};

struct ftIkeExtendParamClass3 {
    float unk0;
    float unk4;
    float unk8;
    int unkC;
};

struct ftIkeExtendParamClass4 {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
    float unk10;
    float unk14;
    int unk18;
    float unk1C;
    float unk20;
    float unk24;
};

struct ftIkeExtendParamClass5 {
    int unk0;
    float unk4;
    float unk8;
    float unkC;
    float unk10;
};

struct ftIkeExtendParamClass6 {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
    float unk10;
    float unk14;
    float unk18;
    int unk1C;
    float unk20;
    float unk24;
    float unk28;
    float unk2C;
    float unk30;
    float unk34;
};

// Ike's part of ftData: what the extendParam[] slots of its data point to.
struct ftIkeExtendParams {
    const ftIkeExtendParamClass1* group1;
    const ftIkeExtendParamClass2* group2;
    const ftIkeExtendParamClass3* group3;
    const ftIkeExtendParamClass4* group4;
    const ftIkeExtendParamClass5* group5;
    const ftIkeExtendParamClass6* group6;
};

class ftIkeExtendParamAccesser : public ftExtendParamAccesserEx<3999, 47, 23999, 10> {
public:
    ftIkeExtendParamAccesser() : ftExtendParamAccesserEx(Fighter_Ike) { }
    virtual ~ftIkeExtendParamAccesser() { }

    virtual void setup(const u8* extData) {
        const ftIkeExtendParams& params = *reinterpret_cast<const ftIkeExtendParams*>(reinterpret_cast<const ftData*>(extData)->extendParam);
        for (s32 i = 0; i < NumVariations; i++) {
            m_floats[i][0] = &params.group1->unkC;
            m_floats[i][1] = &params.group1->unk10;
            m_floats[i][2] = &params.group1->unk14;
            m_floats[i][3] = &params.group2->unk8;
            m_floats[i][4] = &params.group2->unkC;
            m_floats[i][5] = &params.group2->unk10;
            m_floats[i][6] = &params.group2->unk14;
            m_floats[i][7] = &params.group2->unk18;
            m_floats[i][8] = &params.group2->unk1C;
            m_floats[i][9] = &params.group2->unk24;
            m_floats[i][10] = &params.group2->unk28;
            m_floats[i][11] = &params.group2->unk2C;
            m_floats[i][12] = &params.group2->unk30;
            m_floats[i][13] = &params.group2->unk34;
            m_floats[i][14] = &params.group2->unk38;
            m_floats[i][15] = &params.group2->unk3C;
            m_floats[i][16] = &params.group2->unk40;
            m_floats[i][17] = &params.group2->unk44;
            m_floats[i][18] = &params.group3->unk0;
            m_floats[i][19] = &params.group3->unk4;
            m_floats[i][20] = &params.group3->unk8;
            m_floats[i][21] = &params.group4->unk0;
            m_floats[i][22] = &params.group4->unk4;
            m_floats[i][23] = &params.group4->unk8;
            m_floats[i][24] = &params.group4->unkC;
            m_floats[i][25] = &params.group4->unk10;
            m_floats[i][26] = &params.group4->unk14;
            m_floats[i][27] = &params.group4->unk1C;
            m_floats[i][28] = &params.group4->unk20;
            m_floats[i][29] = &params.group4->unk24;
            m_floats[i][30] = &params.group5->unk4;
            m_floats[i][31] = &params.group5->unk8;
            m_floats[i][32] = &params.group5->unkC;
            m_floats[i][33] = &params.group5->unk10;
            m_floats[i][34] = &params.group6->unk0;
            m_floats[i][35] = &params.group6->unk4;
            m_floats[i][36] = &params.group6->unk8;
            m_floats[i][37] = &params.group6->unkC;
            m_floats[i][38] = &params.group6->unk10;
            m_floats[i][39] = &params.group6->unk14;
            m_floats[i][40] = &params.group6->unk18;
            m_floats[i][41] = &params.group6->unk20;
            m_floats[i][42] = &params.group6->unk24;
            m_floats[i][43] = &params.group6->unk28;
            m_floats[i][44] = &params.group6->unk2C;
            m_floats[i][45] = &params.group6->unk30;
            m_floats[i][46] = &params.group6->unk34;
            m_ints[i][0] = &params.group1->unk0;
            m_ints[i][1] = &params.group1->unk4;
            m_ints[i][2] = &params.group1->unk8;
            m_ints[i][3] = &params.group2->unk0;
            m_ints[i][4] = &params.group2->unk4;
            m_ints[i][5] = &params.group2->unk20;
            m_ints[i][6] = &params.group3->unkC;
            m_ints[i][7] = &params.group4->unk18;
            m_ints[i][8] = &params.group5->unk0;
            m_ints[i][9] = &params.group6->unk1C;
        }
    }
};

extern ftIkeExtendParamAccesser g_ftIkeExtendParamAccesser;
