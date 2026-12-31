#pragma once

#include <StaticAssert.h>
#include <ft/ft_common_data_accesser.h>
#include <ft/ft_entry.h>
#include <ft/ft_extend_param_accesser.h>
#include <types.h>

// TODO: identify the special moves the ExtendParam groups are for
// TODO: UBFIX endianness

struct ftPopoExtendParamClass1 {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
};

struct ftPopoExtendParamClass2 {
    float unk0;
    float unk4;
    float unk8;
};

struct ftPopoExtendParamClass3 {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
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
};

struct ftPopoExtendParamClass4 {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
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
    float unk48;
    float unk4C;
    float unk50;
    float unk54;
};

struct ftPopoExtendParamClass5 {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
    float unk10;
    float unk14;
    float unk18;
    float unk1C;
    float unk20;
    float unk24;
};

struct ftPopoExtendParamClass6 {
    float unk0;
};

// Popo's part of ftData: what the extendParam[] slots of his data point to.
struct ftPopoExtendParams {
    const void* unk0[4]; // HYPOTHESIS: four slots this accessor does not read
    const ftPopoExtendParamClass1* group1;
    const ftPopoExtendParamClass2* group2;
    const ftPopoExtendParamClass3* group3;
    const ftPopoExtendParamClass4* group4;
    const ftPopoExtendParamClass5* group5;
    const ftPopoExtendParamClass6* group6;
};

class ftPopoExtendParamAccesser : public ftExtendParamAccesserEx<3999, 60, 23999, 1> {
public:
    ftPopoExtendParamAccesser() : ftExtendParamAccesserEx(Fighter_Popo) { }
    virtual ~ftPopoExtendParamAccesser() { }

    virtual void setup(const u8* extData) {
        ftExtendParamAccesserEx::setup(extData);
        const ftPopoExtendParams& params = *reinterpret_cast<const ftPopoExtendParams*>(reinterpret_cast<const ftData*>(extData)->extendParam);
        for (s32 i = 0; i < NumVariations; i++) {
            m_floats[i][0] = &params.group1->unk0;
            m_floats[i][1] = &params.group1->unk4;
            m_floats[i][2] = &params.group1->unk8;
            m_floats[i][3] = &params.group1->unkC;
            m_floats[i][4] = &params.group2->unk0;
            m_floats[i][5] = &params.group2->unk4;
            m_floats[i][6] = &params.group2->unk8;
            m_floats[i][7] = &params.group3->unk0;
            m_floats[i][8] = &params.group3->unk4;
            m_floats[i][9] = &params.group3->unk8;
            m_floats[i][10] = &params.group3->unkC;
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
            m_floats[i][27] = &params.group4->unk0;
            m_floats[i][28] = &params.group4->unk4;
            m_floats[i][29] = &params.group4->unk8;
            m_floats[i][30] = &params.group4->unkC;
            m_floats[i][31] = &params.group4->unk10;
            m_floats[i][32] = &params.group4->unk14;
            m_floats[i][33] = &params.group4->unk18;
            m_floats[i][34] = &params.group4->unk1C;
            m_floats[i][35] = &params.group4->unk20;
            m_floats[i][36] = &params.group4->unk24;
            m_floats[i][37] = &params.group4->unk28;
            m_floats[i][38] = &params.group4->unk2C;
            m_floats[i][39] = &params.group4->unk30;
            m_floats[i][40] = &params.group4->unk34;
            m_floats[i][41] = &params.group4->unk38;
            m_floats[i][42] = &params.group4->unk3C;
            m_floats[i][43] = &params.group4->unk40;
            m_floats[i][44] = &params.group4->unk44;
            m_floats[i][45] = &params.group4->unk48;
            m_floats[i][46] = &params.group4->unk4C;
            m_floats[i][47] = &params.group4->unk50;
            m_floats[i][48] = &params.group4->unk54;
            m_floats[i][49] = &params.group5->unk0;
            m_floats[i][50] = &params.group5->unk4;
            m_floats[i][51] = &params.group5->unk8;
            m_floats[i][52] = &params.group5->unkC;
            m_floats[i][53] = &params.group5->unk10;
            m_floats[i][54] = &params.group5->unk14;
            m_floats[i][55] = &params.group5->unk18;
            m_floats[i][56] = &params.group5->unk1C;
            m_floats[i][57] = &params.group5->unk20;
            m_floats[i][58] = &params.group5->unk24;
            m_floats[i][59] = &params.group6->unk0;
            m_ints[i][0] = &params.group3->unk48;
        }
    }
};

extern ftPopoExtendParamAccesser g_ftPopoExtendParamAccesser;
